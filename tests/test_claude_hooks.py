"""Synthetic tests for the Claude Code hooks in .claude/hooks (no network, no real session)."""

import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
HOOKS = ROOT / ".claude" / "hooks"


def load(name):
    spec = importlib.util.spec_from_file_location(f"claude_hook_{name}", HOOKS / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


session_start = load("session_start")
command_guard = load("command_guard")


def write_governance(root, policy, issues):
    (root / "governance").mkdir()
    (root / "governance" / "gates.json").write_text(json.dumps(policy), encoding="utf-8")
    (root / "governance" / "issues.json").write_text(json.dumps({"schema_version": 1, "issues": issues}), encoding="utf-8")


class GateSummaryTests(unittest.TestCase):
    def test_paused_project_names_next_gate_and_policy_block(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            write_governance(root, {"project_state": "paused", "active_gate": None, "completed_gates": ["G00", "G01"],
                                    "suspended_gate": None, "resume_target": "G02", "eligible_issues": []}, [])
            summary = session_start.gate_summary(root)
        self.assertIn("Project paused", summary)
        self.assertIn("next gate: G02", summary)
        self.assertIn("policy-check", summary)

    def test_running_gate_lists_eligible_packages_with_issue_numbers(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            write_governance(root, {"project_state": "running", "active_gate": "G03", "completed_gates": ["G02"],
                                    "eligible_issues": ["MMO-G03-01", "MMO-G03-09"]},
                             [{"id": "MMO-G03-01", "github_issue_number": 22}])
            summary = session_start.gate_summary(root)
        self.assertIn("Gate G03 is running", summary)
        self.assertIn("MMO-G03-01 (#22)", summary)
        self.assertIn("MMO-G03-09 (#?)", summary)

    def test_unreadable_governance_does_not_raise(self):
        with tempfile.TemporaryDirectory() as folder:
            summary = session_start.gate_summary(Path(folder))
        self.assertIn("Gate state unreadable", summary)

    def test_repository_policy_is_summarized(self):
        self.assertNotIn("unreadable", session_start.gate_summary(ROOT))


class AgentLimitTests(unittest.TestCase):
    def test_each_weekday_has_a_row_in_claude_md(self):
        for day in ("Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"):
            with self.subTest(day=day):
                self.assertIn(f"({day}, CLAUDE.md)", session_start.agent_limit(ROOT, day))

    def test_unknown_day_and_missing_file_give_no_line(self):
        self.assertEqual(session_start.agent_limit(ROOT, "Someday"), "")
        with tempfile.TemporaryDirectory() as folder:
            self.assertEqual(session_start.agent_limit(Path(folder), "Monday"), "")


class SessionStartOutputTests(unittest.TestCase):
    def test_main_prints_one_hook_json_without_network(self):
        env = dict(os.environ, ROJ_SKIP_SYNC="1", AGENT_LIMIT_DAY="Thursday", CLAUDE_PROJECT_DIR=str(ROOT))
        result = subprocess.run([sys.executable, str(HOOKS / "session_start.py")], capture_output=True, text=True,
                                env=env, timeout=30, check=False)
        self.assertEqual(result.returncode, 0, result.stderr)
        payload = json.loads(result.stdout)
        self.assertEqual(payload["hookSpecificOutput"]["hookEventName"], "SessionStart")
        self.assertEqual(payload["systemMessage"], payload["hookSpecificOutput"]["additionalContext"])
        self.assertIn("Main sync skipped.", payload["systemMessage"])
        self.assertIn("(Thursday, CLAUDE.md): 5 at once", payload["systemMessage"])

    def test_sync_failure_becomes_a_warning_line(self):
        failed = subprocess.CompletedProcess([], 1, stdout="", stderr="No checkout of main was found. Fetch completed.")
        with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}), mock.patch.object(session_start.subprocess, "run", return_value=failed):
            line = session_start.sync_main(ROOT)
        self.assertEqual(line, "Main sync warning: No checkout of main was found. Fetch completed.")

    def test_sync_timeout_does_not_raise(self):
        with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}), \
                mock.patch.object(session_start.subprocess, "run", side_effect=subprocess.TimeoutExpired("git", 45)):
            self.assertIn("did not run", session_start.sync_main(ROOT))


class CommandGuardTests(unittest.TestCase):
    def test_blocks_merges(self):
        for command in ("gh pr merge 12 --merge", "cd x && gh  pr merge 3",
                        "gh api -X PUT repos/o/r/pulls/12/merge -f merge_method=squash",
                        "curl https://api.github.com/repos/o/r/pulls/12/merge -X PUT"):
            with self.subTest(command=command):
                self.assertIn("does not merge", command_guard.verdict(command))

    def test_blocks_pushes_to_main(self):
        for command in ("git push origin main", "git push origin HEAD:main", "git push -u origin refs/heads/main",
                        "git fetch && git push origin feature:refs/heads/main"):
            with self.subTest(command=command):
                self.assertIn("nothing is pushed to main", command_guard.verdict(command))

    def test_blocks_force_pushes(self):
        for command in ("git push -f origin topic", "git push --force origin topic", "git push origin +topic"):
            with self.subTest(command=command):
                self.assertIn("no force-push", command_guard.verdict(command))

    def test_allows_ordinary_work(self):
        for command in ("git push -u origin dev-claude/main-menu", "git push -u origin HEAD",
                        "git push --force-with-lease origin dev-claude/topic", "gh pr view 12",
                        "git fetch --prune origin && git switch main", "gh api repos/o/r/pulls/12/reviews",
                        "python -m unittest discover -s tests -p 'test_*.py'"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command))

    def test_hook_exit_codes(self):
        def run(payload):
            return subprocess.run([sys.executable, str(HOOKS / "command_guard.py")], input=payload, capture_output=True,
                                  text=True, timeout=30, check=False)
        blocked = run(json.dumps({"tool_name": "Bash", "tool_input": {"command": "gh pr merge 1"}}))
        self.assertEqual(blocked.returncode, 2)
        self.assertIn("Codex", blocked.stderr)
        self.assertEqual(run(json.dumps({"tool_name": "Bash", "tool_input": {"command": "git status"}})).returncode, 0)
        self.assertEqual(run("not json").returncode, 0)


if __name__ == "__main__":
    unittest.main()
