import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

HOOK_SCRIPT = Path(__file__).resolve().parents[1] / "automation" / "session_start_sync.py"


class SessionStartSyncTest(unittest.TestCase):
    def _git(self, cwd: Path, *args: str) -> str:
        return subprocess.run(
            ["git", *args],
            cwd=cwd,
            capture_output=True,
            text=True,
            check=True,
        ).stdout.strip()

    def _run_hook(self, cwd: Path, payload: dict | None = None) -> dict:
        stdin_text = json.dumps(payload if payload is not None else {"cwd": str(cwd)})
        proc = subprocess.run(
            [sys.executable, str(HOOK_SCRIPT)],
            cwd=HOOK_SCRIPT.parent,
            input=stdin_text,
            capture_output=True,
            text=True,
            check=True,
        )
        data = json.loads(proc.stdout)
        self.assertIn("injectSteps", data)
        self.assertEqual(len(data["injectSteps"]), 1)
        return data

    def _setup_remote_and_clones(self, root: Path) -> tuple[Path, Path, Path]:
        remote, first, second = root / "origin.git", root / "first", root / "second"
        self._git(root, "init", "--bare", "--initial-branch=main", str(remote))
        for checkout in (first, second):
            self._git(root, "clone", str(remote), str(checkout))
            self._git(checkout, "config", "user.name", "Fixture")
            self._git(checkout, "config", "user.email", "fixture@example.invalid")
            self._git(checkout, "config", "commit.gpgsign", "false")
            self._git(checkout, "config", "core.hooksPath", str(root / "unused-hooks"))
        (second / "readme.txt").write_text("v1\n", encoding="utf-8")
        self._git(second, "add", "readme.txt")
        self._git(second, "commit", "-m", "Initial commit")
        self._git(second, "push", "origin", "main")
        self._git(first, "pull", "--ff-only", "origin", "main")
        return remote, first, second

    def test_fast_forwards_main_and_reports_clean_state(self):
        with tempfile.TemporaryDirectory() as temp:
            _, first, second = self._setup_remote_and_clones(Path(temp))
            (second / "readme.txt").write_text("v2\n", encoding="utf-8")
            self._git(second, "add", "readme.txt")
            self._git(second, "commit", "-m", "Advance main")
            self._git(second, "push", "origin", "main")

            data = self._run_hook(first)
            msg = data["injectSteps"][0]["systemMessage"]["systemMessage"]
            self.assertIn("sync_main: main at", msg)
            self.assertIn("branch=main (clean, tracking origin/main (ahead 0, behind 0))", msg)
            self.assertEqual((first / "readme.txt").read_text(encoding="utf-8"), "v2\n")

    def test_reports_dirty_state_without_failing(self):
        with tempfile.TemporaryDirectory() as temp:
            _, first, _ = self._setup_remote_and_clones(Path(temp))
            (first / "dirty.txt").write_text("keep\n", encoding="utf-8")

            data = self._run_hook(first)
            msg = data["injectSteps"][0]["systemMessage"]["systemMessage"]
            self.assertIn("sync_main warning: Local changes", msg)
            self.assertIn("1 uncommitted change(s)", msg)
            self.assertEqual((first / "dirty.txt").read_text(encoding="utf-8"), "keep\n")

    def test_reports_unpushed_commits_on_topic_branch(self):
        with tempfile.TemporaryDirectory() as temp:
            _, first, _ = self._setup_remote_and_clones(Path(temp))
            self._git(first, "switch", "-c", "topic")
            (first / "topic.txt").write_text("work\n", encoding="utf-8")
            self._git(first, "add", "topic.txt")
            self._git(first, "commit", "-m", "Topic commit")

            data = self._run_hook(first)
            msg = data["injectSteps"][0]["systemMessage"]["systemMessage"]
            self.assertIn("branch=topic (clean, no upstream tracking branch)", msg)
