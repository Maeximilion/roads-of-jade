"""Antigravity SessionStart hook: fetch origin, fast-forward main, and report repo state."""

import json
from pathlib import Path
import subprocess
import sys

SYNC_MAIN = Path(__file__).resolve().with_name("sync_main.py")


def _git(cwd: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        ["git", *args],
        cwd=cwd,
        capture_output=True,
        text=True,
        check=False,
    )


def _resolve_repo_root(payload: dict) -> Path:
    cwd_value = payload.get("cwd")
    if isinstance(cwd_value, str) and cwd_value:
        candidate = Path(cwd_value)
        if candidate.is_dir():
            return candidate
    return Path(__file__).resolve().parents[1]


def build_status_message(repo_root: Path) -> str:
    """Sync main via sync_main.py and summarize branch, dirty state, and divergence."""
    sync_proc = subprocess.run(
        [sys.executable, str(SYNC_MAIN)],
        cwd=repo_root,
        capture_output=True,
        text=True,
        check=False,
    )
    if sync_proc.returncode == 0:
        sync_line = f"sync_main: {sync_proc.stdout.strip() or 'ok'}"
    else:
        detail = sync_proc.stderr.strip() or sync_proc.stdout.strip() or f"exit {sync_proc.returncode}"
        sync_line = f"sync_main warning: {detail}"

    branch_proc = _git(repo_root, "branch", "--show-current")
    branch = branch_proc.stdout.strip() or "(detached HEAD)"

    status_proc = _git(repo_root, "status", "--porcelain")
    dirty_lines = [line for line in status_proc.stdout.splitlines() if line.strip()]
    dirty_summary = f"{len(dirty_lines)} uncommitted change(s)" if dirty_lines else "clean"

    upstream_proc = _git(repo_root, "rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{upstream}")
    if upstream_proc.returncode == 0:
        upstream = upstream_proc.stdout.strip()
        counts_proc = _git(repo_root, "rev-list", "--left-right", "--count", f"{upstream}...HEAD")
        if counts_proc.returncode == 0:
            behind, ahead = counts_proc.stdout.strip().split()
            tracking_summary = f"tracking {upstream} (ahead {ahead}, behind {behind})"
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
