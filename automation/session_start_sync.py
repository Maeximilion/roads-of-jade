"""Antigravity SessionStart hook: fetch origin, fast-forward main, and report repo state."""

import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

SYNC_TIMEOUT_SECONDS = 20
GIT_TIMEOUT_SECONDS = 5


def _git(cwd: Path, *args: str) -> subprocess.CompletedProcess[str] | None:
    try:
        return subprocess.run(
            ["git", *args],
            cwd=cwd,
            capture_output=True,
            text=True,
            timeout=GIT_TIMEOUT_SECONDS,
            check=False,
        )
    except (OSError, subprocess.SubprocessError):
        return None


def _resolve_repo_root(payload: dict) -> Path:
    cwd_value = payload.get("cwd")
    if isinstance(cwd_value, str) and cwd_value:
        candidate = Path(cwd_value)
        if candidate.is_dir():
            return candidate
    return Path(__file__).resolve().parents[1]


def _trusted_sync_helper(root: Path) -> str | None:
    """Read automation/sync_main.py only from refs/remotes/origin/main, never from the mutable working tree."""
    try:
        result = subprocess.run(
            ["git", "show", "refs/remotes/origin/main:automation/sync_main.py"],
            cwd=root,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="strict",
            timeout=GIT_TIMEOUT_SECONDS,
            check=False,
        )
    except (OSError, UnicodeDecodeError, subprocess.SubprocessError):
        return None
    return result.stdout if result.returncode == 0 and result.stdout.strip() else None


def _run_sync_main(root: Path) -> str:
    helper = _trusted_sync_helper(root)
    if helper is None:
        return "sync_main skipped: automation/sync_main.py is not readable from origin/main"

    env = dict(os.environ, GIT_TERMINAL_PROMPT="0", GCM_INTERACTIVE="never")
    try:
        # Use files instead of pipes so a stalled child git process holding inherited FDs cannot delay timeout exit on Windows.
        with tempfile.TemporaryFile() as out, tempfile.TemporaryFile() as err:
            result = subprocess.run(
                [sys.executable, "-I", "-"],
                input=helper,
                cwd=root,
                stdout=out,
                stderr=err,
                text=True,
                encoding="utf-8",
                timeout=SYNC_TIMEOUT_SECONDS,
                env=env,
                check=False,
            )
            out.seek(0)
            err.seek(0)
            stdout = out.read().decode("utf-8", "replace")
            stderr = err.read().decode("utf-8", "replace")
    except (OSError, subprocess.SubprocessError) as error:
        return f"sync_main did not run ({error.__class__.__name__})"

    streams = (stdout, stderr) if result.returncode == 0 else (stderr, stdout)
    lines = (streams[0].strip() or streams[1].strip() or f"exit {result.returncode}").splitlines()
    prefix = "sync_main" if result.returncode == 0 else "sync_main warning"
    return f"{prefix}: {lines[-1]}"


def build_status_message(repo_root: Path) -> str:
    """Sync main via trusted sync_main.py and summarize branch, dirty state, and divergence."""
    sync_line = _run_sync_main(repo_root)

    branch_proc = _git(repo_root, "branch", "--show-current")
    branch = (branch_proc.stdout.strip() or "(detached HEAD)") if branch_proc and branch_proc.returncode == 0 else "(unknown branch)"

    status_proc = _git(repo_root, "status", "--porcelain")
    if status_proc and status_proc.returncode == 0:
        dirty_lines = [line for line in status_proc.stdout.splitlines() if line.strip()]
        dirty_summary = f"{len(dirty_lines)} uncommitted change(s)" if dirty_lines else "clean"
    else:
        dirty_summary = "status unknown"

    upstream_proc = _git(repo_root, "rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{upstream}")
    if upstream_proc and upstream_proc.returncode == 0:
        upstream = upstream_proc.stdout.strip()
        counts_proc = _git(repo_root, "rev-list", "--left-right", "--count", f"{upstream}...HEAD")
        if counts_proc and counts_proc.returncode == 0:
            parts = counts_proc.stdout.strip().split()
            if len(parts) == 2:
                behind, ahead = parts
                tracking_summary = f"tracking {upstream} (ahead {ahead}, behind {behind})"
            else:
                tracking_summary = f"tracking {upstream}"
        else:
            tracking_summary = f"tracking {upstream}"
    else:
        tracking_summary = "no upstream tracking branch"

    return f"[SessionStart Git Sync] {sync_line} | branch={branch} ({dirty_summary}, {tracking_summary})"


def main() -> int:
    raw = sys.stdin.read().strip()
    try:
        payload = json.loads(raw) if raw else {}
    except json.JSONDecodeError:
        payload = {}
    if not isinstance(payload, dict):
        payload = {}

    repo_root = _resolve_repo_root(payload)
    message = build_status_message(repo_root)
    output = {
        "injectSteps": [
            {
                "systemMessage": {
                    "systemMessage": message,
                }
            }
        ]
    }
    print(json.dumps(output))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
