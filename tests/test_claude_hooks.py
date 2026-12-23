"""Synthetic tests for the Claude Code hooks in .claude/hooks (no network, no real session)."""

import contextlib
from datetime import datetime, timezone
import importlib.util
import io
import json
import os
import re
from pathlib import Path
import subprocess
import sys
import tempfile
import time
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
        self.assertIn("implementation PRs fail policy-check", summary)
        # The design lane stays open while paused (docs/gates.md); the summary must not hide it.
        self.assertIn("design-lane PRs", summary)
        self.assertIn("art-source/", summary)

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

    def test_unexpected_shapes_do_not_raise(self):
        for policy, issues in (([], []), ({"project_state": "running", "eligible_issues": "MMO-G03-01"}, "x"),
                               ({"project_state": "paused", "completed_gates": "G02", "resume_target": "G03"}, [])):
            with self.subTest(policy=policy), tempfile.TemporaryDirectory() as folder:
                root = Path(folder)
                (root / "governance").mkdir()
                (root / "governance" / "gates.json").write_text(json.dumps(policy), encoding="utf-8")
                (root / "governance" / "issues.json").write_text(json.dumps(issues), encoding="utf-8")
                summary = session_start.gate_summary(root)
                self.assertNotIn("G, 0", summary)
                self.assertTrue(summary.startswith(("Gate state unreadable", "Gate", "Project")), summary)

    def test_unhashable_issue_ids_do_not_hide_the_summary(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            write_governance(root, {"project_state": "running", "active_gate": "G03", "completed_gates": ["G02"],
                                    "eligible_issues": ["MMO-G03-01"]},
                             [{"id": ["bad"], "github_issue_number": 1}, {"id": "MMO-G03-01", "github_issue_number": 22}])
            self.assertIn("MMO-G03-01 (#22)", session_start.gate_summary(root))

    def test_gate_state_comes_from_origin_main_not_the_branch(self):
        def git(*args, cwd):
            subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", *args], cwd=cwd,
                           check=True, capture_output=True, timeout=30)
        with tempfile.TemporaryDirectory() as folder:
            base = Path(folder)
            git("init", "--bare", "origin.git", cwd=base)
            git("clone", str(base / "origin.git"), "work", cwd=base)
            work = base / "work"
            write_governance(work, {"project_state": "paused", "completed_gates": ["G02"], "resume_target": "G03",
                                    "eligible_issues": []}, [])
            git("add", ".", cwd=work)
            git("commit", "-m", "paused", cwd=work)
            git("push", "origin", "HEAD:main", cwd=work)
            git("fetch", "origin", cwd=work)
            (work / "governance" / "gates.json").write_text(json.dumps(
                {"project_state": "running", "active_gate": "G03", "completed_gates": ["G02"],
                 "eligible_issues": ["MMO-G03-01"]}), encoding="utf-8")
            summary = session_start.gate_summary(work)
            # A local branch named origin/main (a fork PR's head, for example) must not shadow the remote ref.
            git("commit", "-am", "forged", cwd=work)
            git("branch", "origin/main", cwd=work)
            shadowed = session_start.gate_summary(work)
        self.assertTrue(summary.startswith("Project paused (origin/main)"), summary)
        self.assertTrue(shadowed.startswith("Project paused (origin/main)"), shadowed)

    def test_byte_order_mark_is_accepted_like_gate_py(self):
        # Windows PowerShell 5.1 writes UTF-8 with a BOM; gate.py and project_sync.py accept it.
        def git(*args, cwd):
            subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", *args], cwd=cwd,
                           check=True, capture_output=True, timeout=30)
        with tempfile.TemporaryDirectory() as folder:
            base = Path(folder)
            git("init", "--bare", "origin.git", cwd=base)
            git("clone", str(base / "origin.git"), "work", cwd=base)
            work = base / "work"
            write_governance(work, {"project_state": "paused", "completed_gates": ["G02"], "resume_target": "G03",
                                    "eligible_issues": []}, [])
            gates = work / "governance" / "gates.json"
            gates.write_bytes(b"\xef\xbb\xbf" + gates.read_bytes())
            checkout = session_start.gate_summary(work)
            git("add", ".", cwd=work)
            git("commit", "-m", "bom", cwd=work)
            git("push", "origin", "HEAD:main", cwd=work)
            committed = session_start.gate_summary(work)
        self.assertTrue(checkout.startswith("Project paused (this checkout)"), checkout)
        self.assertTrue(committed.startswith("Project paused (origin/main)"), committed)

    def test_repository_policy_is_summarized(self):
        self.assertNotIn("unreadable", session_start.gate_summary(ROOT))


class AgentLimitTests(unittest.TestCase):
    def test_each_weekday_has_a_row_in_claude_md(self):
        for day in ("Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"):
            with self.subTest(day=day):
                self.assertIn(f"({day}, CLAUDE.md)", session_start.agent_limit(ROOT, day))

    def test_undecodable_claude_md_gives_no_line(self):
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / "CLAUDE.md").write_bytes(b"| Monday | \xff | x |")
            self.assertEqual(session_start.agent_limit(Path(folder), "Monday"), "")

    def test_unknown_day_and_missing_file_give_no_line(self):
        self.assertEqual(session_start.agent_limit(ROOT, "Someday"), "")
        with tempfile.TemporaryDirectory() as folder:
            self.assertEqual(session_start.agent_limit(Path(folder), "Monday"), "")


class SessionStartOutputTests(unittest.TestCase):
    def test_main_prints_one_hook_json_without_network(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            write_governance(root, {"project_state": "paused", "completed_gates": ["G02"], "resume_target": "G03",
                                    "eligible_issues": []}, [])
            (root / "CLAUDE.md").write_text("| Thursday | 7 | sometimes |\n", encoding="utf-8")
            env = dict(os.environ, ROJ_SKIP_SYNC="1", AGENT_LIMIT_DAY="Thursday", CLAUDE_PROJECT_DIR=folder)
            result = subprocess.run([sys.executable, str(HOOKS / "session_start.py")], capture_output=True, text=True,
                                    env=env, timeout=30, check=False)
        self.assertEqual(result.returncode, 0, result.stderr)
        payload = json.loads(result.stdout)
        self.assertEqual(payload["hookSpecificOutput"]["hookEventName"], "SessionStart")
        self.assertEqual(payload["systemMessage"], payload["hookSpecificOutput"]["additionalContext"])
        self.assertIn("Main sync skipped.", payload["systemMessage"])
        self.assertIn("(Thursday, CLAUDE.md): 7 at once", payload["systemMessage"])
        self.assertIn("next gate: G03", payload["systemMessage"])

    def test_only_a_local_session_is_told_to_remove_the_claude_notice(self):
        for remote, expected in (("true", False), ("false", True), ("", True)):
            with self.subTest(remote=remote), mock.patch.dict(os.environ, {"CLAUDE_CODE_REMOTE": remote}), \
                    mock.patch.object(session_start, "committed", return_value="print('x')"):
                self.assertEqual("clean_attribution.py" in session_start.notice_reminder(ROOT), expected)

    def test_the_notice_cleanup_runs_only_as_committed_on_main(self):
        with mock.patch.dict(os.environ, {"CLAUDE_CODE_REMOTE": "false"}):
            with mock.patch.object(session_start, "committed", return_value="print('x')"):
                reminder = session_start.notice_reminder(ROOT)
            with mock.patch.object(session_start, "committed", return_value=None):
                self.assertEqual(session_start.notice_reminder(ROOT), "")
        # A checked-out contributor branch must not get its own copy executed.
        self.assertIn("`git show refs/remotes/origin/main:automation/clean_attribution.py | python -I - --apply`", reminder)
        self.assertNotIn("python automation/", reminder)

    def test_failed_sync_reports_stderr_over_progress_output(self):
        helper = "import sys\nprint('fetching origin')\nsys.exit('Local changes in x. Fetch completed.')\n"
        with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}), \
                mock.patch.object(session_start, "trusted_helper", return_value=helper):
            self.assertEqual(session_start.sync_main(ROOT), "Main sync warning: Local changes in x. Fetch completed.")

    def test_sync_failure_becomes_a_warning_line(self):
        helper = "import sys\nsys.exit('No checkout of main was found. Fetch completed.')\n"
        with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}), \
                mock.patch.object(session_start, "trusted_helper", return_value=helper):
            line = session_start.sync_main(ROOT)
        self.assertEqual(line, "Main sync warning: No checkout of main was found. Fetch completed.")

    def test_sync_timeout_does_not_raise(self):
        with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}), \
                mock.patch.object(session_start, "trusted_helper", return_value="print('x')"), \
                mock.patch.object(session_start.subprocess, "run", side_effect=subprocess.TimeoutExpired("git", 45)):
            self.assertIn("did not run", session_start.sync_main(ROOT))

    def test_sync_timeout_returns_while_a_grandchild_holds_the_output(self):
        # sync_main.py's git inherits the helper's stderr. On Windows, run() kills only the helper and then
        # waited for that inherited pipe until git exited, so a stalled fetch outlived the timeout.
        helper = "import subprocess, sys\nsubprocess.check_output([sys.executable, '-c', 'import time; time.sleep(8)'])\n"
        with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}), \
                mock.patch.object(session_start, "trusted_helper", return_value=helper), \
                mock.patch.object(session_start, "SYNC_TIMEOUT_SECONDS", 1):
            started = time.monotonic()
            line = session_start.sync_main(ROOT)
        self.assertEqual(line, "Main sync did not run (TimeoutExpired).")
        self.assertLess(time.monotonic() - started, 5)

    def test_sync_runs_the_helper_from_origin_main_not_the_checkout(self):
        def git(*args, cwd):
            subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", *args], cwd=cwd,
                           check=True, capture_output=True, timeout=30)
        with tempfile.TemporaryDirectory() as folder:
            base = Path(folder)
            git("init", "--bare", "origin.git", cwd=base)
            git("clone", str(base / "origin.git"), "work", cwd=base)
            work = base / "work"
            (work / "automation").mkdir()
            helper = work / "automation" / "sync_main.py"
            helper.write_text('print("trusted helper")\n', encoding="utf-8")
            git("add", ".", cwd=work)
            git("commit", "-m", "helper", cwd=work)
            git("push", "origin", "HEAD:main", cwd=work)
            helper.write_text('print("untrusted helper")\n', encoding="utf-8")
            with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}):
                self.assertEqual(session_start.sync_main(work), "Main sync: trusted helper")
            helper.write_text("import os, sys\nprint('' in sys.path or os.getcwd() in [os.path.abspath(p) for p in sys.path if p])\n",
                              encoding="utf-8")
            git("commit", "-am", "probe", cwd=work)
            git("push", "origin", "HEAD:main", cwd=work)
            with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}):
                self.assertEqual(session_start.sync_main(work), "Main sync: False")
                self.assertIn("not readable from origin/main", session_start.sync_main(base))
            helper.write_text('print("untrusted helper")\n', encoding="utf-8")
            git("commit", "-am", "forged", cwd=work)
            git("branch", "origin/main", cwd=work)
            with mock.patch.dict(os.environ, {"ROJ_SKIP_SYNC": "0"}):
                self.assertEqual(session_start.sync_main(work), "Main sync: False")


class SessionStartOrderTests(unittest.TestCase):
    def test_gate_state_is_read_after_the_sync(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            write_governance(root, {"project_state": "paused", "completed_gates": ["G02"], "resume_target": "G03",
                                    "eligible_issues": []}, [])

            def pull_activation(_root):
                (root / "governance" / "gates.json").write_text(json.dumps(
                    {"project_state": "running", "active_gate": "G03", "completed_gates": ["G02"],
                     "eligible_issues": []}), encoding="utf-8")
                return "Main sync: main at abc"
            out = io.StringIO()
            with mock.patch.dict(os.environ, {"CLAUDE_PROJECT_DIR": folder, "AGENT_LIMIT_DAY": "Monday"}), \
                    mock.patch.object(session_start, "sync_main", side_effect=pull_activation), \
                    contextlib.redirect_stdout(out):
                session_start.main()
        message = json.loads(out.getvalue())["systemMessage"]
        self.assertTrue(message.startswith("Gate G03 is running"), message)

    def test_weekday_fallback_follows_berlin_summer_time(self):
        cases = [(datetime(2027, 6, 6, 22, 30, tzinfo=timezone.utc), "Monday"),
                 (datetime(2027, 1, 3, 23, 30, tzinfo=timezone.utc), "Monday"),
                 (datetime(2027, 1, 3, 22, 30, tzinfo=timezone.utc), "Sunday"),
                 (datetime(2027, 3, 28, 0, 30, tzinfo=timezone.utc), "Sunday"),
                 (datetime(2027, 10, 30, 22, 30, tzinfo=timezone.utc), "Sunday")]
        for now, day in cases:
            with self.subTest(now=now):
                self.assertEqual(session_start.berlin_now(now).strftime("%A"), day)


def no_config(_key):
    return []


def config_of(values):
    return lambda key: values.get(key, [])


class CommandGuardTests(unittest.TestCase):
    def assert_blocked(self, commands, reason, branch="dev-claude/topic", config=no_config):
        for command in commands:
            with self.subTest(command=command):
                self.assertEqual(command_guard.verdict(command, branch=branch, config=config),
                                 command_guard.REASONS[reason])

    def test_pushes_without_refspec_follow_the_git_configuration(self):
        self.assert_blocked(["git push", "git push origin"], "main", config=config_of(
            {"push.default": ["upstream"], "branch.dev-claude/topic.merge": ["refs/heads/main"]}))
        self.assert_blocked(["git push", "git push origin"], "main", config=config_of(
            {"remote.origin.push": ["refs/heads/dev-claude/topic:refs/heads/main"]}))
        self.assert_blocked(["git push origin dev-claude/topic"], "main", config=config_of(
            {"remote.origin.push": ["refs/heads/dev-claude/topic:refs/heads/main"]}))
        upstream_main = {"push.default": ["upstream"], "branch.dev-claude/topic.merge": ["refs/heads/main"]}
        self.assert_blocked(["git push -u origin dev-claude/topic", "git push origin refs/heads/dev-claude/topic"], "main",
                            config=config_of(upstream_main))
        self.assert_blocked(["git -c push.default=tracking push origin dev-claude/topic"], "main", config=config_of(
            {"branch.dev-claude/topic.merge": ["refs/heads/main"]}))
        self.assertIsNone(command_guard.verdict("git push origin HEAD", branch="dev-claude/topic",
                                                config=config_of(upstream_main)))
        self.assert_blocked(["git push"], "refspec", config=config_of({"push.default": ["matching"]}))
        self.assert_blocked(["git push"], "refspec", config=config_of({"remote.origin.push": ["refs/heads/*:refs/heads/*"]}))
        for values in ({}, {"push.default": ["simple"]}, {"push.default": ["upstream"],
                       "branch.dev-claude/topic.merge": ["refs/heads/dev-claude/topic"]}):
            with self.subTest(values=values):
                self.assertIsNone(command_guard.verdict("git push", branch="dev-claude/topic", config=config_of(values)))
        self.assertIsNone(command_guard.verdict("git push origin dev-claude/topic", branch="dev-claude/topic",
                                                config=config_of({"push.default": ["matching"]})))

    def test_nested_shells_repo_option_and_last_value_precedence(self):
        self.assert_blocked(["cd /repo && git switch main && bash -c 'git push'",
                             "git switch main && sh -c \"git push origin HEAD\""], "main")
        self.assert_blocked(["git push --repo=publish", "git push --repo publish"], "main",
                            config=config_of({"remote.publish.push": ["HEAD:main"]}))
        self.assert_blocked(["git push"], "main", config=config_of(
            {"push.default": ["current", "upstream"], "branch.dev-claude/topic.merge": ["refs/heads/main"]}))
        self.assertIsNone(command_guard.verdict("git push", branch="dev-claude/topic", config=config_of(
            {"push.default": ["upstream", "current"], "branch.dev-claude/topic.merge": ["refs/heads/main"]})))

    def test_combined_shell_flags_and_heredoc_scripts_are_checked(self):
        self.assert_blocked(["bash -ec 'git fetch -q origin && git push origin HEAD:main'", "sh -xc 'git push origin main'",
                             "bash -euxc 'git push origin main'", "bash <<'EOF'\nset -e\ngit push origin HEAD:main\nEOF",
                             "sh -s <<EOF\ngit push origin HEAD:main\nEOF", "cd x && bash << EOF\ngit push origin main\nEOF"],
                            "main")
        # A here-string or a heredoc piped into a shell is its script.
        self.assert_blocked(["bash <<< 'git push -q origin main'", "sh<<<\"git push origin HEAD:main\"",
                             "cat <<'EOT' | bash\ngit push -q origin main\nEOT",
                             "cat <<EOT | sed s/x/y/ | sh -s\ngit push origin HEAD:main\nEOT"], "main")
        self.assertIsNone(command_guard.verdict("git commit -F - <<< 'never git push origin main'",
                                                branch="dev-claude/topic", config=no_config))
        for command in ("bash ./build.sh && cat <<'EOF'\ngit push origin main\nEOF", "bash --rcfile x -i",
                        "python - <<'EOF'\nprint('git push origin main')\nEOF"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_powershell_paths_and_unresolved_destinations(self):
        self.assertEqual(list(command_guard.segments("git -C C:\\work\\repo push origin HEAD", "powershell")),
                         [("", ["git", "-C", "C:\\work\\repo", "push", "origin", "HEAD"])])
        self.assertEqual(command_guard.substitutions("echo `git push origin main`", "powershell"), [])
        self.assertEqual(command_guard.verdict("cd C:\\work\\repo; git switch main; git push origin HEAD",
                                               config=no_config, shell="powershell"), command_guard.REASONS["main"])
        self.assertIsNone(command_guard.verdict('git commit -m "line one`nline two"', config=no_config,
                                                shell="powershell"))
        for command, reason in (("git push origin `\n HEAD:main", "main"), ("gh pr `\n merge 150", "merge")):
            with self.subTest(command=command):
                self.assertEqual(command_guard.verdict(command, config=no_config, shell="powershell"),
                                 command_guard.REASONS[reason])
        missing = str(Path(tempfile.gettempdir()) / "no-such-checkout-for-guard-tests")
        for command in ("git push origin HEAD", "git push", f"git -C {missing} push origin HEAD"):
            with self.subTest(command=command):
                self.assertEqual(command_guard.verdict(command, cwd=missing, config=no_config),
                                 command_guard.REASONS["unresolved"])
        with mock.patch.object(command_guard, "current_branch", return_value=None):
            self.assertEqual(command_guard.verdict("git push origin HEAD", config=no_config),
                             command_guard.REASONS["unresolved"])

    def test_wrappers_compact_flags_and_arithmetic(self):
        self.assert_blocked(["env -i git push origin main", "env -u HOME git push origin main",
                             "sudo -u me git push origin main", "timeout 30 git push origin main",
                             "nice -n 5 git push origin main", "env -S 'git push origin main'",
                             "echo $((1<<n))\ngit push origin main", "x=$((1 << 2)); git push origin main",
                             "cat <<EOF\ngit push origin main"], "main")
        self.assert_blocked(["curl -XPUT https://api.github.com/repos/o/r/pulls/12/merge",
                             "gh api -XPUT repos/o/r/pulls/12/merge", "gh api repos/o/r/pulls/12/merge -fmerge_method=squash"],
                            "merge")
        for command in ("env FOO=1 python -m unittest", "timeout 5 git status",
                        "cd /a && git switch main && env -C /b git push origin HEAD"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_detached_head_is_not_a_branch(self):
        detached = subprocess.CompletedProcess([], 0, stdout="HEAD\n", stderr="")
        with mock.patch.object(command_guard.subprocess, "run", return_value=detached):
            self.assertIsNone(command_guard.current_branch("."))

    def test_a_tag_named_main_does_not_hide_the_branch(self):
        with tempfile.TemporaryDirectory() as folder:
            def git(*args):
                subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", *args], cwd=folder, check=True,
                               capture_output=True)
            git("init", "-q", "-b", "main")
            git("commit", "-q", "--allow-empty", "-m", "start")
            git("tag", "main")
            self.assertEqual(command_guard.current_branch(folder), "main")
            self.assertEqual(command_guard.verdict("git push origin HEAD", cwd=folder, config=no_config),
                             command_guard.REASONS["main"])

    def test_wildcard_refspecs_are_refused(self):
        self.assert_blocked(["git push origin 'refs/heads/*:refs/heads/*'", "git push origin refs/heads/*:refs/heads/*",
                             "git push origin '+refs/heads/*:refs/heads/*'", "git push origin 'refs/heads/*'",
                             "git push origin 'refs/heads/dev-claude/*:refs/heads/dev-claude/*'",
                             "git push --repo=origin 'refs/heads/*:refs/heads/*'",
                             "git push origin dev-claude/topic 'refs/heads/*:refs/heads/*'"], "refspec")

    def test_wildcard_mappings_translate_explicit_sources(self):
        self.assert_blocked(["git push origin in"], "main", config=config_of(
            {"remote.origin.push": ["refs/heads/*:refs/heads/ma*"]}))
        self.assert_blocked(["git push origin dev-claude/topic"], "force", config=config_of(
            {"remote.origin.push": ["+refs/heads/*:refs/heads/*"]}))
        self.assert_blocked(["git push --force-with-lease origin dev-claude/topic"], "lease", config=config_of(
            {"remote.origin.push": ["refs/heads/dev-claude/*:refs/heads/dev-codex/*"]}))
        self.assertIsNone(command_guard.verdict("git push origin dev-claude/topic", branch="dev-claude/topic",
                                                config=config_of({"remote.origin.push": ["refs/heads/*:refs/heads/*"]})))
        self.assertEqual(command_guard.mapped_destination("dev-claude/topic", ["refs/heads/other/*:refs/heads/x/*"]),
                         (None, False))

    def test_forced_configured_mappings_count_as_force(self):
        self.assert_blocked(["git push", "git push origin"], "force", config=config_of(
            {"remote.origin.push": ["+refs/heads/dev-claude/topic:refs/heads/dev-codex/other"]}))
        self.assert_blocked(["git push origin dev-claude/topic"], "force", config=config_of(
            {"remote.origin.push": ["+refs/heads/dev-claude/topic:refs/heads/dev-claude/topic"]}))
        self.assertIsNone(command_guard.verdict("git push", branch="dev-claude/topic", config=config_of(
            {"remote.origin.push": ["refs/heads/dev-claude/topic:refs/heads/dev-claude/topic"]})))

    def test_command_scoped_and_environment_configuration_is_honoured(self):
        self.assert_blocked(["git -c remote.origin.push=HEAD:main push", "git -c push.default=upstream push"], "main",
                            config=config_of({"branch.dev-claude/topic.merge": ["refs/heads/main"]}))
        self.assert_blocked(["git -c push.default=matching push"], "refspec")
        self.assert_blocked(["GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=remote.origin.push GIT_CONFIG_VALUE_0=HEAD:main git push",
                             "GIT_CONFIG_COUNT=1 git push origin dev-claude/topic"], "explicit")
        self.assert_blocked(["GIT_CONFIG_COUNT=1 git push origin dev-claude/topic:main"], "main")
        self.assertIsNone(command_guard.verdict("GIT_CONFIG_COUNT=1 git push origin dev-claude/topic:dev-claude/topic",
                                                branch="dev-claude/topic", config=no_config))

    def test_blocks_merges(self):
        self.assert_blocked([
            "gh pr merge 12 --merge", "cd x && gh  pr merge 3",
            "gh api -X PUT repos/o/r/pulls/12/merge -f merge_method=squash",
            "gh api repos/o/r/pulls/12/merge -f merge_method=squash",
            "gh api --method=PUT /repos/o/r/pulls/12/merge",
            "curl -X PUT https://api.github.com/repos/o/r/pulls/12/merge",
            "curl --request PUT https://api.github.com/repos/o/r/pulls/12/merge",
            "curl https://api.github.com/repos/o/r/pulls/12/merge -X PUT",
            "gh api repos/o/r/merges -f base=main -f head=topic",
            "gh api graphql -f query='mutation{mergePullRequest(input:{pullRequestId:\"x\"}){clientMutationId}}'",
            "gh api graphql -f query='mutation{enablePullRequestAutoMerge(input:{pullRequestId:\"x\"}){clientMutationId}}'",
            "Invoke-RestMethod -Method Put -Uri https://api.github.com/repos/o/r/pulls/12/merge",
            "gh -R org/repo pr merge 5", "gh --repo org/repo pr merge 5 --squash",
            "gh pr -R o/r merge 5", "gh pr --repo=o/r merge 5 --squash", "gh pr --repo o/r merge 5", "gh pr -Ro/r merge 5",
            "curl -sX PUT https://api.github.com/repos/o/r/pulls/5/merge",
            "curl -sXPUT https://api.github.com/repos/o/r/pulls/5/merge",
            "curl -fsSLX PUT https://api.github.com/repos/o/r/pulls/5/merge",
            "curl -sX POST https://api.github.com/repos/o/r/merges",
            "curl -T body.json https://api.github.com/repos/o/r/pulls/5/merge",
            "curl --upload-file body.json https://api.github.com/repos/o/r/pulls/5/merge",
            "curl --data-urlencode base=main https://api.github.com/repos/o/r/merges",
            "curl --data-ascii base=main https://api.github.com/repos/o/r/merges",
            "curl --form base=main https://api.github.com/repos/o/r/merges",
            "curl --form-string base=main https://api.github.com/repos/o/r/merges",
            "curl -F base=main https://api.github.com/repos/o/r/merges",
        ], "merge")

    def test_merges_only_as_a_merge_commit_pinned_to_the_full_head(self):
        sha = "0123456789abcdef0123456789abcdef01234567"
        for command in (f"gh pr merge 12 --merge --match-head-commit {sha}",
                        f"gh pr merge --match-head-commit {sha} 12 --merge",
                        f"gh pr merge 12 --merge --match-head-commit={sha} --repo Maeximilion/roads-of-jade",
                        f"gh -R o/r pr merge 12 --merge --match-head-commit {sha}",
                        f"gh pr merge 12 -R o/r --match-head-commit {sha} --merge"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))
                self.assertIsNone(command_guard.verdict(command, config=no_config, shell="powershell"))
        self.assert_blocked([
            f"gh pr merge 12 --squash --match-head-commit {sha}", f"gh pr merge 12 --rebase --match-head-commit {sha}",
            f"gh pr merge 12 --merge --squash --match-head-commit {sha}", f"gh pr merge 12 -m --match-head-commit {sha}",
            f"gh pr merge 12 --merge --match-head-commit {sha} --admin", f"gh pr --admin merge 12 --merge --match-head-commit {sha}",
            f"gh --admin pr merge 12 --merge --match-head-commit {sha}",
            f"gh pr merge 12 --merge --match-head-commit {sha} --auto", f"gh pr merge 12 --auto --merge",
            "gh pr merge 12 --merge", f"gh pr merge 12 --merge --match-head-commit {sha[:7]}",
            f"gh pr merge 12 --merge --match-head-commit {sha.upper()}", f"gh pr merge 12 --merge --match-head-commit {sha}0",
            "gh pr merge 12 --merge --match-head-commit", "gh pr merge 12 --merge --match-head-commit $SHA",
            f"gh pr merge 12 --merge --match-head-commit {sha} --match-head-commit {sha}",
            f"gh pr merge --merge --match-head-commit {sha}", f"gh pr merge topic --merge --match-head-commit {sha}",
            f"gh pr merge 12 13 --merge --match-head-commit {sha}", f"gh pr merge $N --merge --match-head-commit {sha}",
            f"gh pr merge 12 --merge=false --match-head-commit {sha}", f"gh pr merge 12 --merge --match-head-commit {sha} -d",
            f"gh pr merge 12 --merge --match-head-commit {sha} --disable-auto",
            f"gh pr merge 12 --merge --match-head-commit {sha} --",
            f"echo --admin | xargs gh pr merge 12 --merge --match-head-commit {sha}",
            f"gh api -X PUT repos/o/r/pulls/12/merge -f merge_method=merge -f sha={sha}",
        ], "merge")
        self.assertEqual(command_guard.mcp_reason("mcp__github__merge_pull_request", {"sha": sha}),
                         command_guard.REASONS["merge"])

    def test_graphql_merges_in_heredocs_and_pipes(self):
        mutation = 'mutation { mergePullRequest(input: {pullRequestId: "PR_x", mergeMethod: SQUASH}) { clientMutationId } }'
        self.assert_blocked([f"gh api graphql -F query=@- <<'EOF'\n{mutation}\nEOF",
                             "gh api graphql --input - <<EOF\n{\"query\": \"mutation { enablePullRequestAutoMerge(input: {}) "
                             "{ clientMutationId } }\"}\nEOF",
                             f"curl -X POST https://api.github.com/graphql -d @- <<EOF\n{mutation}\nEOF",
                             f"echo '{mutation}' | gh api graphql -F query=@-"], "merge")
        self.assertIsNone(command_guard.verdict("gh api graphql -F query=@- <<'EOF'\nquery { viewer { login } }\nEOF",
                                                branch="dev-claude/topic", config=no_config))

    def test_api_writes_to_main_are_pushes(self):
        self.assert_blocked(["gh api -X PATCH repos/o/r/git/refs/heads/main -f sha=abc -F force=true",
                             "gh api -X DELETE repos/o/r/git/refs/heads/main",
                             "curl -X PATCH https://api.github.com/repos/o/r/git/refs/heads/main -d '{\"sha\": \"abc\"}'",
                             "gh api -X PUT repos/o/r/contents/docs/x.md -f branch=main -f message=x -f content=eA==",
                             "gh api -X PUT repos/o/r/contents/docs/x.md -f message=x -f content=eA==",
                             "gh api -X DELETE repos/o/r/contents/docs/x.md -f message=x -f sha=abc",
                             # A branch=<name> text outside gh's own fields names no branch.
                             "gh api -X PUT repos/o/r/contents/docs/x.md -f message='bump branch=dev' -f content=eA==",
                             "gh api -X PUT repos/o/r/contents/docs/x.md -f message=x -f content=eA== # branch=dev",
                             "cat <<EOF\n{\"branch\": \"dev\"}\nEOF\ngh api -X PUT repos/o/r/contents/docs/x.md -f message=x",
                             "curl -X PUT https://api.github.com/repos/o/r/contents/x.md -d '{\"message\": \"'branch': dev\"}'",
                             "gh api -X PUT repos/o/r/contents/docs/x.md -f branch=dev -f branch=main -f message=x",
                             "gh api -X PUT repos/o/r/contents/docs/x.md -F branch=@name.txt -f message=x",
                             "gh api -X PUT repos/o/r/contents/docs/x.md -f branch=dev --input - <<EOF\n{\"message\": \"x\"}\nEOF"],
                            "main")
        for command in ("gh api -X PUT repos/o/r/contents/docs/x.md -f branch=dev-claude/topic -f message=x -f content=eA==",
                        "gh api -X PUT repos/o/r/contents/docs/x.md --raw-field=branch=dev-claude/topic -f message=x",
                        "gh api -X PUT repos/o/r/contents/docs/x.md --input - <<EOF\n"
                        "{\"branch\": \"dev-claude/topic\", \"message\": \"x\"}\nEOF",
                        "curl -X PUT https://api.github.com/repos/o/r/contents/x.md -d '{\"branch\": \"dev-claude/topic\"}'",
                        "gh api repos/o/r/git/refs/heads/main", "gh api repos/o/r/contents/docs/x.md",
                        "gh api -X PATCH repos/o/r/git/refs/heads/dev-claude/topic -f sha=abc"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_mcp_file_and_branch_writes_are_hooked_and_checked(self):
        settings = json.loads((ROOT / ".claude" / "settings.json").read_text(encoding="utf-8"))
        matchers = [entry["matcher"] for entry in settings["hooks"]["PreToolUse"]]
        for tool in ("mcp__github__push_files", "mcp__github__create_or_update_file", "mcp__github__delete_file",
                     "mcp__github__create_branch", "mcp__github__merge_pull_request"):
            with self.subTest(tool=tool):
                self.assertTrue(any(re.fullmatch(matcher, tool) for matcher in matchers))
        self.assertFalse(any(re.fullmatch(matcher, "mcp__github__get_file_contents") for matcher in matchers))
        for tool, tool_input, blocked in (("mcp__github__push_files", {"branch": "main", "files": []}, True),
                                          ("mcp__github__create_or_update_file", {"path": "x"}, True),
                                          ("mcp__github__delete_file", {"branch": "refs/heads/main"}, True),
                                          ("mcp__github__create_branch", {"branch": "main"}, True),
                                          ("mcp__github__push_files", {"branch": "dev-claude/topic"}, False)):
            with self.subTest(tool=tool, tool_input=tool_input):
                self.assertEqual(command_guard.mcp_reason(tool, tool_input),
                                 command_guard.REASONS["main"] if blocked else None)

    def test_blocks_pushes_to_main(self):
        self.assert_blocked([
            "git push origin main", "git push origin HEAD:main", "git push -u origin refs/heads/main",
            "git fetch && git push origin feature:refs/heads/main",
            "git -C /home/user/roads-of-jade push origin main", "git -c push.default=current push origin main",
            'git push origin "main"', "git push origin 'HEAD:main'", "(git push origin main)",
            "git push \\\n  origin main", "git switch main && git push", "git checkout main; git push -u origin HEAD",
            "git push --repo=origin main", "git push --repo origin main", "git push --repo=origin HEAD:main",
            "bash -c 'git push origin main'", "sh -lc \"cd x && git push origin HEAD:main\"",
            "pwsh -Command \"git push origin main\"",
        ], "main")
        self.assert_blocked(["git push -u origin HEAD", "git push"], "main", branch="main")

    def test_blocks_pushes_hidden_in_substitutions(self):
        self.assert_blocked(["echo `git push origin main`", 'echo "$(git push origin main)"',
                             "x=$(cd /r && git push origin HEAD:main)"], "main")
        self.assertIsNone(command_guard.verdict("git commit -m 'never run `git push origin main`'",
                                                branch="dev-claude/topic", config=no_config))

    def test_refspecs_from_substitutions_or_variables_are_unresolved(self):
        self.assert_blocked(['git push -u origin "$(git branch --show-current)"',
                             "git push -u origin $(git rev-parse --abbrev-ref HEAD)",
                             "git push origin `git branch --show-current`", 'git push origin "$BRANCH"',
                             "git push origin ${BRANCH}:${BRANCH}", "git push $REMOTE"], "unresolved", branch="main")

    def test_redirections_are_not_arguments(self):
        self.assert_blocked(["git push origin HEAD:main>/dev/null 2>&1", "git push origin main>push.log",
                             "git push origin HEAD:main<in", "git push origin main 2>>err.log",
                             "git push origin >|log HEAD:main", "git push origin 2>|err HEAD:main"], "main")
        for command in ("git push --force-with-lease origin dev-claude/topic 2>&1", "git push -u origin HEAD >push.log 2>&1",
                        "git push origin dev-claude/topic &>push.log"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_branch_switches_are_tracked_per_checkout(self):
        self.assert_blocked(["git -C /other switch dev-claude/x && git -C /repo push origin HEAD",
                             "cd /other && git switch dev-claude/x && cd /repo && git push origin HEAD"], "main", branch="main")
        self.assert_blocked(["cd /repo && git switch main && git push"], "main")
        self.assertIsNone(command_guard.verdict("cd /other && git switch main && cd /repo && git push origin HEAD",
                                                branch="dev-claude/topic", config=no_config))

    def test_a_switch_counts_only_when_the_push_needs_it_to_succeed(self):
        self.assert_blocked(["git switch dev-claude/new-topic\ngit push -u origin HEAD",
                             "git branch dev-claude/fix\ngit switch -c dev-claude/fix\ngit push -u origin HEAD",
                             "git switch -c dev-claude/x || git push origin HEAD",
                             "git switch -c dev-claude/x && git status; git push origin HEAD"], "main", branch="main")
        # A switch that succeeded earlier in the && chain stays a candidate when a later one fails.
        self.assert_blocked(["git switch main && git switch -c dev-claude/new; git push -q origin HEAD",
                             "git switch main && git switch dev-claude/nonexistent; git push origin HEAD",
                             "git switch main && git switch dev-claude/a && git switch dev-claude/b\ngit push origin HEAD"],
                            "main")
        self.assert_blocked(["git switch -c dev-claude/x\ngit push --force-with-lease origin HEAD"], "lease",
                            branch="dev-codex/other")
        for command, branch in (("git switch -c dev-claude/x && git push -u origin HEAD", "main"),
                                ("git switch -c dev-claude/x && git push --force-with-lease origin HEAD", "dev-codex/other"),
                                ("git switch main; git switch -c dev-claude/x && git push origin HEAD", "dev-claude/y")):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch=branch, config=no_config))

    def test_subshells_and_popd_restore_the_directory(self):
        branches = {os.path.normpath("/main"): "main", os.path.normpath("/wt"): "dev-claude/wt"}
        with mock.patch.object(command_guard, "current_branch", side_effect=branches.get):
            for command, reason in (("cd /main && (cd /wt && git status -s) && git push -u origin HEAD", "main"),
                                    ("cd /main && pushd /wt && git status -s && popd && git push -u origin HEAD", "main"),
                                    ("cd /main && (cd /wt && git status -s) && git push", "main"),
                                    ("cd /wt && popd && git push origin HEAD", "unresolved"),
                                    ("cd /main && cd /wt && cd - && git push origin HEAD", "unresolved")):
                with self.subTest(command=command):
                    self.assertEqual(command_guard.verdict(command, config=no_config), command_guard.REASONS[reason])
            self.assertIsNone(command_guard.verdict("cd /main && (cd /wt && git push -u origin HEAD)", config=no_config))

    def test_a_cd_in_a_pipeline_element_or_background_job_ends_with_it(self):
        branches = {os.path.normpath("/main"): "main", os.path.normpath("/wt"): "dev-claude/wt"}
        with mock.patch.object(command_guard, "current_branch", side_effect=branches.get):
            for command in ("cd /main && cd /wt | true; git push -u origin HEAD", "cd /main; cd /wt & git push origin HEAD",
                            "cd /main; cd /wt && git status & git push origin HEAD",
                            "cd /main; (cd /wt | true) && git push origin HEAD",
                            # A compound command in a pipeline or before & runs in a subshell; a newline after | or
                            # && continues the line.
                            "cd /main; { cd /wt; true; } | cat; git push -q origin HEAD",
                            "cd /main; { cd /wt; } & git push origin HEAD",
                            "cd /main; if cd /wt; then true; fi | cat; git push origin HEAD",
                            "cd /main; for d in a; do cd /wt; done 2>&1 | tee log; git push origin HEAD",
                            "cd /main; cd /wt |\ngit push origin HEAD", "cd /main; cd /wt | # note\n git push origin HEAD"):
                with self.subTest(command=command):
                    self.assertEqual(command_guard.verdict(command, config=no_config), command_guard.REASONS["main"])
            for command in ("cd /main; cd /wt && git status | cat && git push origin HEAD",
                            "cd /main; true | cd /wt; git push origin HEAD",  # zsh runs the last element in place
                            "cd /main; { cd /wt; true; }; git push origin HEAD",
                            "cd /main; { true; } | cat; cd /wt; git push origin HEAD",
                            "cd /main; if true; then cd /wt; fi && git push origin HEAD",
                            "cd /main &&\ncd /wt && git push origin HEAD"):
                with self.subTest(command=command):
                    self.assertIsNone(command_guard.verdict(command, config=no_config))
            # PowerShell runs a pipeline in place: Set-Location stays in force.
            self.assertIsNone(command_guard.verdict("cd /main; cd /wt | Out-Null; git push origin HEAD", config=no_config,
                                                    shell="powershell"))

    def test_a_switch_counts_in_every_folder_of_its_checkout(self):
        with tempfile.TemporaryDirectory() as folder:
            subprocess.run(["git", "init", "-q", folder], check=True, capture_output=True)
            os.mkdir(os.path.join(folder, "docs"))
            for command in ("git switch main && git merge --ff-only dev-claude/topic && cd docs && git push",
                            "git switch main && git -C docs push origin HEAD",
                            "cd docs && git switch main && cd .. && git push origin HEAD"):
                with self.subTest(command=command):
                    self.assertEqual(command_guard.verdict(command, cwd=folder, branch="dev-claude/topic", config=no_config),
                                     command_guard.REASONS["main"])

    def test_checkouts_that_keep_or_hide_the_branch(self):
        with tempfile.TemporaryDirectory() as folder:
            Path(folder, "a").write_text("a", encoding="utf-8")
            for command in ("git checkout . && git push -u origin HEAD",
                            "git checkout dev-claude/x -- a && git push origin HEAD",
                            "git checkout dev-claude/x a && git push origin HEAD"):
                with self.subTest(command=command):
                    self.assertEqual(command_guard.verdict(command, cwd=folder, branch="main", config=no_config),
                                     command_guard.REASONS["main"])
            # A single word that names a path may also name a branch when git runs.
            self.assertEqual(command_guard.verdict("git checkout a && git push -u origin HEAD", cwd=folder,
                                                   branch="main", config=no_config), command_guard.REASONS["unresolved"])
        with tempfile.TemporaryDirectory() as folder:
            # A glob is a path: git stays on main. A deleted tracked file may also name a remote branch that git
            # guesses, and an empty --pathspec-from-file switches the branch, so the guard cannot tell.
            git = ["git", "-C", folder, "-c", "user.name=t", "-c", "user.email=t@example.invalid"]
            subprocess.run(["git", "init", "-q", "-b", "main", folder], check=True, capture_output=True)
            os.makedirs(os.path.join(folder, "origin"))
            for name in ("gone", "main", "x.md", "origin/main"):
                Path(folder, name).write_text(name, encoding="utf-8")
            subprocess.run(git + ["add", "."], check=True, capture_output=True)
            subprocess.run(git + ["commit", "-q", "-m", "c"], check=True, capture_output=True)
            for name in ("gone", "main", "origin/main"):
                os.remove(os.path.join(folder, name))
            self.assertEqual(command_guard.verdict("git checkout '*.md' && git push -u origin HEAD", cwd=folder,
                                                   branch="main", config=no_config), command_guard.REASONS["main"])
            Path(folder, "empty").write_text("", encoding="utf-8")
            for command, branch in (("git checkout gone && git push -u origin HEAD", "main"),
                                    ("git checkout dev-claude/x --pathspec-from-file=list && git push origin HEAD", "main"),
                                    ("git checkout main --pathspec-from-file=empty && git push origin HEAD",
                                     "dev-claude/topic")):
                with self.subTest(command=command):
                    self.assertEqual(command_guard.verdict(command, cwd=folder, branch=branch, config=no_config),
                                     command_guard.REASONS["unresolved"])
            self.assertEqual(command_guard.verdict("git checkout main && git push origin HEAD", cwd=folder,
                                                   branch="dev-claude/topic", config=no_config),
                             command_guard.REASONS["unresolved"])
            # --track always creates a branch, whatever paths exist.
            for command in ("git checkout -t origin/main && git push origin HEAD",
                            "git checkout --track origin/main && git push origin HEAD"):
                with self.subTest(command=command):
                    self.assertEqual(command_guard.verdict(command, cwd=folder, branch="dev-claude/topic",
                                                           config=no_config),
                                     command_guard.REASONS["main"])
            # Without a local main, older git guesses main from a remote (origin or team/origin) despite the file.
            subprocess.run(git + ["update-ref", "refs/remotes/team/origin/main", "HEAD"], check=True,
                           capture_output=True)
            subprocess.run(git + ["switch", "-q", "-c", "dev-claude/topic"], check=True, capture_output=True)
            subprocess.run(git + ["branch", "-q", "-D", "main"], check=True, capture_output=True)
            self.assertEqual(command_guard.verdict("git checkout main && git merge --ff-only dev-claude/topic && "
                                                   "git push team/origin HEAD", cwd=folder, config=no_config),
                             command_guard.REASONS["unresolved"])
        self.assert_blocked(["git checkout -t origin/main && git merge --ff-only dev-claude/topic && git push origin HEAD",
                             "git switch --track origin/main && git push", "git checkout --track=direct origin/main && git push"],
                            "main")
        self.assert_blocked(["gh pr checkout 140 && git commit --amend --no-edit && git push --force-with-lease origin HEAD",
                             "gh co 140 && git push --force-with-lease", "gh pr -R o/r checkout 140 && git push origin HEAD",
                             "git rebase -q HEAD dev-codex/other && git push --force-with-lease origin HEAD",
                             "git rebase origin/main main && git push origin HEAD",
                             "git switch - && git push origin HEAD", "git checkout - && git push",
                             "git rebase -q --root dev-codex/other && git push -q --force-with-lease origin HEAD",
                             "git checkout -q @{-1} && git push -q origin HEAD", "git switch @{-2} && git push",
                             "git checkout main@{1} && git push origin HEAD",
                             "git switch --detach origin/main && git push origin HEAD"], "unresolved")
        for command in ("git rebase origin/main && git push --force-with-lease origin HEAD",
                        "git rebase -i --root && git push --force-with-lease origin HEAD"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_checkout_options_paths_and_locations(self):
        with tempfile.TemporaryDirectory() as folder:
            repo, other = os.path.join(folder, "repo"), os.path.join(folder, "other")
            git = ["git", "-C", repo, "-c", "user.name=t", "-c", "user.email=t@example.invalid"]
            subprocess.run(["git", "init", "-q", "-b", "main", repo], check=True, capture_output=True)
            os.makedirs(os.path.join(repo, "src", "main"))
            os.makedirs(os.path.join(repo, "sl"))
            Path(repo, "src", "main", "A.java").write_text("a", encoding="utf-8")
            Path(repo, "empty.lst").write_text("", encoding="utf-8")
            subprocess.run(git + ["add", "."], check=True, capture_output=True)
            subprocess.run(git + ["commit", "-q", "-m", "c"], check=True, capture_output=True)
            subprocess.run(git + ["update-ref", "refs/remotes/origin/main", "HEAD"], check=True, capture_output=True)
            subprocess.run(git + ["branch", "src"], check=True, capture_output=True)
            subprocess.run(git + ["worktree", "add", "-q", "-b", "dev-claude/topic", other], check=True,
                           capture_output=True)

            def check(command, reason, cwd=other, shell="bash"):
                with self.subTest(command=command, cwd=cwd):
                    self.assertEqual(command_guard.verdict(command, cwd=cwd, config=no_config, shell=shell),
                                     reason and command_guard.REASONS[reason])

            # Options that take a value or name the branch: the guard cannot tell where the checkout goes.
            for command in ("git checkout --conflict merge main", "git switch --conflict merge main",
                            "git checkout -Bmain origin/main", "git switch --create=main",
                            "git checkout -qB main origin/main", "git checkout --trac origin/main",
                            "git checkout --pathspec-from empty.lst main", "git checkout main --",
                            "git switch -- main", "git branch -M main", "git branch --move dev-claude/topic main",
                            "git branch -m src old && git checkout src", "git bisect start && git bisect reset main",
                            "git stash branch main", "git symbolic-ref HEAD refs/heads/main",
                            "git worktree add build/wt main && cd build/wt", f"pushd -n '{repo}'",
                            f"pushd '{repo}' && popd +1"):
                check(command + " && git push origin HEAD", "unresolved")
            # A switch in a nested shell, eval or "!" alias holds after it; pushd alone swaps the top folders.
            for command in ("bash -c 'git switch main'", "eval 'git switch main'",
                            "git -c 'alias.sw=!git switch' sw main", f"pushd '{repo}' && pushd '{other}' && pushd"):
                check(command + " && git push origin HEAD", "main")
            check(f"Push-Location -Path '{repo}'; git push origin HEAD", "main", shell="powershell")
            check(f"Push-Location '{repo}'; Push-Location; git push origin HEAD", "main", shell="powershell")
            # Two folders make the change fail: the shell stays where it is.
            check(f"sl missing '{other}'; git push origin HEAD", "unresolved", cwd=repo, shell="powershell")
            check(f"cd missing '{other}'; git push origin HEAD", "unresolved", cwd=repo)
            check(f"sl -Bogus '{other}'; git push origin HEAD", "unresolved", cwd=repo, shell="powershell")
            check(f"Set-Location -Path '{repo}'; git push origin HEAD", "main", shell="powershell")
            check(f"cd -P '{repo}' && git push origin HEAD", "main")
            # A nested switch may fail, so the branch before it stays a candidate; a substitution's switch runs at a
            # point the guard does not order.
            check("bash -c 'git switch dev-claude/none'; git push origin HEAD", "main", cwd=repo)
            check("git switch dev-claude/topic && echo $(git switch main) && git push origin HEAD", "unresolved")
            # A word that names a path and a branch: git decides when it runs, after any earlier rename.
            check("git checkout main && git push origin HEAD", "unresolved", cwd=os.path.join(other, "src"))
            check("git -C src checkout main && git push origin HEAD", "unresolved")
            check("git checkout src && git push origin HEAD", "unresolved", cwd=repo)
            # HEAD and @ stay on the branch.
            # A folder made earlier in the command may be its own repository: its switch leaves the branch unknown.
            check("mkdir t && git -C t checkout main && git push origin HEAD", "unresolved")
            check("git init -q child && git -C child switch -c dev-claude/x && git push origin HEAD", "unresolved",
                  cwd=repo)
            # Patch mode stays on the branch even when a local branch names the folder; a wrapper's option value
            # is no command.
            check("git checkout -p src && git push origin HEAD", "main", cwd=repo)
            check("env -C sl git push origin HEAD", "main", cwd=repo)
            for command in ("git checkout HEAD && git push origin HEAD", "git checkout @ && git push origin HEAD"):
                check(command, "main", cwd=repo)
            # PowerShell location aliases move like cd, pushd and popd.
            for command in (f"Push-Location '{repo}'; git push origin HEAD", f"sl '{repo}'; git push origin HEAD",
                            f"chdir '{repo}'; git push origin HEAD"):
                check(command, "main", shell="powershell")
            check(f"Push-Location '{repo}'; Pop-Location; git push origin HEAD", None, shell="powershell")
            # Ordinary topic work stays allowed.
            for command in ("git switch -c dev-claude/new origin/main && git push -u origin HEAD",
                            "git checkout -q dev-claude/topic && git push origin HEAD",
                            "git checkout -- empty.lst && git push origin HEAD",
                            "git checkout --theirs empty.lst && git push origin HEAD",
                            "git branch --sort -committerdate && git push origin HEAD",
                            "git symbolic-ref -q HEAD && git push origin HEAD"):
                check(command, None)

    def test_blocks_force_pushes(self):
        self.assert_blocked([
            "git push -f origin topic", "git push --force origin topic", "git push origin +topic",
            "git --no-pager push --force origin topic", "git push -fu origin topic", "git push -uf origin topic",
        ], "force")

    def test_blocks_bulk_and_deleting_pushes(self):
        self.assert_blocked(["git push --mirror origin", "git push --all origin", "git push origin --delete x",
                             "git push origin :x", "git push -d origin x", "git push --prune origin"], "bulk")

    def test_lease_pushes_only_to_own_session_branches(self):
        self.assert_blocked(["git push --force-with-lease origin dev-codex/someone-else",
                             "git push --repo=origin --force-with-lease dev-codex/someone-else",
                             "git push --force-with-lease origin topic",
                             "git push --force-with-lease origin ccr-12800635-0v6z0q",
                             "git push --force-with-lease origin HEAD:claude/other-session"], "lease")
        for command in ("git push --force-with-lease origin dev-claude/topic", "git push --force-with-lease",
                        "git push --force-with-lease origin HEAD"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_heads_prefixed_destinations_name_the_branch(self):
        self.assert_blocked(["git push origin HEAD:heads/main", "git push origin heads/main",
                             "git push origin dev-claude/topic:refs/heads/main"], "main")
        self.assert_blocked(["git push --force-with-lease origin HEAD:heads/dev-codex/other"], "lease")
        for command in ("git push origin HEAD:refs/heads/heads/main",
                        "git push --force-with-lease origin HEAD:heads/dev-claude/topic"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_aliases_and_push_plumbing_are_pushes(self):
        aliases = config_of({"alias.pu": ["push"], "alias.pp": ["pu origin HEAD:main"], "alias.sh": ["!git push origin"],
                             "alias.st": ["status"]})
        self.assert_blocked(["git -c alias.p=push p origin HEAD:main", "git pu origin HEAD:main", "git pp",
                             "git sh HEAD:main", "git -c alias.p='-p push' p -q origin HEAD:main",
                             "git -c alias.p='--paginate pu' p origin HEAD:main"], "main", config=aliases)
        self.assert_blocked(["git send-pack ../origin.git HEAD:refs/heads/main", "git subtree push -P lib origin main"],
                            "unresolved")
        for command in ("git pu origin dev-claude/topic", "git st", "git status"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=aliases))

    def test_abbreviated_long_options_count(self):
        self.assert_blocked(["git push --force-w origin HEAD:dev-codex/other",
                             "git push --force-with origin HEAD:dev-codex/other"], "lease")
        self.assert_blocked(["git push --del origin x", "git push --mirr origin", "git push --pru origin"], "bulk")
        self.assertIsNone(command_guard.verdict("git push --dry-run --set-upstream origin dev-claude/topic",
                                                branch="dev-claude/topic", config=no_config))

    def test_eval_elif_and_xargs_pushes_are_checked(self):
        self.assert_blocked(["eval 'git push origin HEAD:main'", "eval git push origin HEAD:main",
                             "if false; then :; elif git push origin HEAD:main; then :; fi"], "main")
        self.assert_blocked(["echo HEAD:main | xargs git push origin", "B=main; git push origin HEAD:$B",
                             "echo main | xargs git switch && git push origin HEAD"], "unresolved")
        self.assertIsNone(command_guard.verdict("git ls-files -z | xargs -0 grep -n push",
                                                branch="dev-claude/topic", config=no_config))

    def test_another_git_directory_needs_explicit_refspecs(self):
        self.assert_blocked(["git --git-dir=../work/.git/worktrees/mainwt --work-tree=../mainwt push origin HEAD",
                             "GIT_DIR=../work/.git/worktrees/mainwt git push origin HEAD", "git --git-dir ../x push",
                             "env GIT_DIR=../x git push"], "explicit")
        self.assert_blocked(["git --git-dir=../x push origin HEAD:main"], "main")
        self.assert_blocked(["git --git-dir=../x push origin dev-claude/x:HEAD"], "unresolved")
        for command in ("git --git-dir=../x push origin HEAD:dev-claude/topic", "git --work-tree=../wt push origin HEAD"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_cmd_and_invoke_expression_are_nested_shells(self):
        for command in ("cmd /c git push origin HEAD:main", 'cmd.exe /C "git push origin main"',
                        "Invoke-Expression 'git push origin main'", 'iex "git push origin main"',
                        "Invoke-Expression -Command 'git push origin main'", ". { git push origin HEAD:main }"):
            with self.subTest(command=command):
                self.assertEqual(command_guard.verdict(command, branch="dev-claude/topic", config=no_config,
                                                       shell="powershell"), command_guard.REASONS["main"])
        self.assert_blocked(["cmd //c 'git push origin main'"], "main")
        self.assertIsNone(command_guard.verdict("cmd /c dir C:\\work", config=no_config, shell="powershell"))

    def test_allows_ordinary_work_and_text_that_only_mentions_commands(self):
        for command in ("git push -u origin dev-claude/main-menu", "git push -u origin HEAD",
                        "gh pr view 12", "git fetch --prune origin && git switch main",
                        "gh api repos/o/r/pulls/12/reviews", "gh api repos/o/r/pulls/12/merge",
                        "grep -rn 'gh pr merge' docs/", 'rg -n "gh pr merge" .',
                        "git commit -m 'docs: never git push --force here'",
                        "git commit -F - <<'EOF'\nit's fine: never gh pr merge or git push origin main\nEOF",
                        "curl -x proxy:8080 https://api.github.com/repos/o/r/pulls/12",
                        "curl -sH 'X-Test: PUT' https://api.github.com/repos/o/r/pulls/12/merge",
                        "echo \"it's", "python -m unittest discover -s tests -p 'test_*.py'"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_comments_hide_no_later_line(self):
        self.assert_blocked(["# publish the topic branch\ngit push origin HEAD:main",
                             "git status # check state\ngit push origin HEAD:main",
                             "echo step#1\ngit push origin HEAD:main",
                             "files=(a b); echo ${#files[@]}; git push origin HEAD:main",
                             "# let's push\ngit push origin main"], "main")
        # A heredoc opener in a comment, in quotes or a here-string (<<<) opens no heredoc that hides later lines.
        self.assert_blocked(["# usage: cat <<EOF\ngit push -q origin main\nEOF", "cat <<<EOF\ngit push origin HEAD:main\nEOF",
                             "echo \"<<EOF\"\ngit push origin HEAD:main\nEOF", "echo '<<EOF'\ngit push origin HEAD:main\nEOF",
                             "echo \"a\n<<EOF\"\ngit push origin HEAD:main\nEOF"], "main")
        # A heredoc in $(...) inside double quotes is a heredoc: bash reads the substitution as code.
        self.assert_blocked(["echo \"$(echo \"<<EOF\")\"\ngit push origin HEAD:main\nEOF",
                             "git commit -m \"$(cat <<'EOF'\nfix: x\nEOF\n)\"\ngit push origin HEAD:main"], "main")
        for command in ("git commit -m \"$(cat <<'EOF'\nfix: 27\" monitor layout\nEOF\n)\" && git push -u origin HEAD",
                        "git commit -m \"$(cat <<'EOF'\nfix: (a) it's \"x\nEOF\n)\" && git push -u origin HEAD"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))
        self.assert_blocked(["# hand over\ngh pr merge 150 --squash"], "merge")
        self.assert_blocked(["git fetch origin # update refs\ngit push --force origin ccr-topic"], "force")
        self.assertEqual(command_guard.verdict("# push\ngit push origin main", config=no_config, shell="powershell"),
                         command_guard.REASONS["main"])
        for command in ("# let's push\ngit push origin dev-claude/topic", 'git commit -m "fix #12"',
                        "echo '# not a comment' && git push origin dev-claude/topic # git push origin main"):
            with self.subTest(command=command):
                self.assertIsNone(command_guard.verdict(command, branch="dev-claude/topic", config=no_config))

    def test_unparseable_command_about_pushing_fails_closed(self):
        self.assertEqual(command_guard.verdict('git push origin "main', branch="dev-claude/topic", config=no_config),
                         command_guard.REASONS["unparsed"])

    def test_hook_exit_codes(self):
        def run(payload):
            data = payload if isinstance(payload, bytes) else json.dumps(payload, ensure_ascii=False).encode("utf-8")
            # Simulate the Windows default code page for text streams: the guard must read raw UTF-8 bytes.
            env = dict(os.environ, PYTHONIOENCODING="cp1252")
            return subprocess.run([sys.executable, str(HOOKS / "command_guard.py")], input=data, env=env,
                                  capture_output=True, timeout=30, check=False)
        blocked = run({"tool_name": "Bash", "tool_input": {"command": "gh pr merge 1"}})
        self.assertEqual(blocked.returncode, 2)
        self.assertIn(b"--match-head-commit", blocked.stderr)
        pinned = run({"tool_name": "Bash", "tool_input": {
            "command": "gh pr merge 1 --merge --match-head-commit 0123456789abcdef0123456789abcdef01234567"}})
        self.assertEqual(pinned.returncode, 0)
        self.assertEqual(run({"tool_name": "Bash", "tool_input": {"command": "git status"}}).returncode, 0)
        # U+201D is the bytes E2 80 9D; 0x9D does not exist in cp1252, the Windows default code page.
        quoted = run({"tool_name": "Bash", "tool_input": {"command": "git push origin main && echo \u201ddone\u201d"}})
        self.assertEqual(quoted.returncode, 2)
        self.assertIn(b"main", quoted.stderr)
        self.assertEqual(run(b"not json").returncode, 2)
        self.assertEqual(run(b"\xff\xfe").returncode, 2)
        self.assertEqual(run({"tool_name": "mcp__github__merge_pull_request", "tool_input": {}}).returncode, 2)
        self.assertEqual(run({"tool_name": "mcp__github__get_pull_request", "tool_input": {}}).returncode, 0)
        self.assertEqual(run({"tool_name": "mcp__github__push_files", "tool_input": {"branch": "main"}}).returncode, 2)
        windows = run({"tool_name": "PowerShell", "tool_input": {"command": "git -C C:\\work\\roads-of-jade push origin HEAD"}})
        self.assertEqual(windows.returncode, 2)
        for malformed in ({"tool_name": "Bash", "tool_input": {"command": ["git", "push"]}},
                          {"tool_name": 7, "tool_input": {"command": "git status"}},
                          {"tool_name": "Bash", "tool_input": ["git status"]}, ["not", "an", "object"]):
            with self.subTest(malformed=malformed):
                self.assertEqual(run(malformed).returncode, 2)


if __name__ == "__main__":
    unittest.main()
