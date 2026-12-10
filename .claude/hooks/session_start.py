"""SessionStart hook: gate state, main sync and today's agent limit in one non-blocking message.

Prints one JSON object for Claude Code: a systemMessage for the user and the same text as
additionalContext for Claude. It never blocks a session: every failure becomes a line of text.
Environment overrides for tests: ROJ_SKIP_SYNC=1 skips the network sync, AGENT_LIMIT_DAY sets
the weekday (English name).
"""

from datetime import datetime, timedelta, timezone
import json
import os
from pathlib import Path
import re
import subprocess
import sys


def project_root():
    configured = os.environ.get("CLAUDE_PROJECT_DIR")
    return Path(configured) if configured else Path(__file__).resolve().parents[2]


def gate_summary(root):
    try:
        policy = json.loads((root / "governance/gates.json").read_text(encoding="utf-8"))
        registry = json.loads((root / "governance/issues.json").read_text(encoding="utf-8"))
    except (OSError, ValueError) as error:
        return f"Gate state unreadable ({error.__class__.__name__}); read governance/gates.json before any work."
    done = ", ".join(policy.get("completed_gates") or []) or "none"
    state = policy.get("project_state")
    if state == "running":
        titles = {issue["id"]: issue for issue in registry.get("issues", [])}
        eligible = []
        for package in policy.get("eligible_issues") or []:
            issue = titles.get(package, {})
            eligible.append(f"{package} (#{issue.get('github_issue_number', '?')})")
        listed = ", ".join(eligible) or "none"
        return f"Gate {policy.get('active_gate')} is running; completed: {done}; eligible packages: {listed}."
    if state == "paused":
        target = policy.get("suspended_gate") or policy.get("resume_target")
        return (f"Project paused; completed: {done}; next gate: {target or 'none'}. No package is eligible: "
                "PRs fail policy-check until the owner authorizes the gate (docs/gates.md).")
    return f"Project state {state}; completed: {done}. No further transitions."


def sync_main(root):
    if os.environ.get("ROJ_SKIP_SYNC") == "1":
        return "Main sync skipped."
    script = root / "automation/sync_main.py"
    if not script.is_file():
        return "Main sync unavailable: automation/sync_main.py is missing."
    try:
        result = subprocess.run([sys.executable, str(script)], cwd=root, capture_output=True, text=True, timeout=45)
    except (OSError, subprocess.SubprocessError) as error:
        return f"Main sync did not run ({error.__class__.__name__})."
    lines = (result.stdout.strip() or result.stderr.strip() or "no output").splitlines()
    prefix = "Main sync" if result.returncode == 0 else "Main sync warning"
    return f"{prefix}: {lines[-1]}"


def berlin_day():
    configured = os.environ.get("AGENT_LIMIT_DAY")
    if configured:
        return configured
    try:
        from zoneinfo import ZoneInfo
        return datetime.now(ZoneInfo("Europe/Berlin")).strftime("%A")
    except Exception:  # zoneinfo data can be missing on Windows; CET is close enough for a weekday
        return (datetime.now(timezone.utc) + timedelta(hours=1)).strftime("%A")


def agent_limit(root, day):
    try:
        text = (root / "CLAUDE.md").read_text(encoding="utf-8")
    except OSError:
        return ""
    for line in text.splitlines():
        cells = [cell.strip() for cell in line.strip().strip("|").split("|")]
        if len(cells) == 3 and cells[0] == day:
            return f"Agent limit today ({day}, CLAUDE.md): {cells[1]} at once, a workflow's agents included; workflows, ultracode, review and audit agents: {cells[2]}."
    return ""


def main():
    root = project_root()
    lines = [gate_summary(root), sync_main(root), agent_limit(root, berlin_day())]
    message = " ".join(line for line in lines if line)
    print(json.dumps({"systemMessage": message,
                      "hookSpecificOutput": {"hookEventName": "SessionStart", "additionalContext": message}}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
