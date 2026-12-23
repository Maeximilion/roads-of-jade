"""SessionStart hook: main sync, gate state and today's agent limit in one non-blocking message.

Prints one JSON object for Claude Code: a systemMessage for the user and the same text as
additionalContext for Claude. It never blocks a session: every failure becomes a line of text.
The sync runs first, so the gate state is read from the governance files it may have updated.
Environment overrides for tests: ROJ_SKIP_SYNC=1 skips the network sync, AGENT_LIMIT_DAY sets
the weekday (English name).
"""

from datetime import datetime, timedelta, timezone
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

SYNC_TIMEOUT_SECONDS = 30


def project_root():
    configured = os.environ.get("CLAUDE_PROJECT_DIR")
    return Path(configured) if configured else Path(__file__).resolve().parents[2]


def names(value):
    return [str(item) for item in value] if isinstance(value, list) else []


def committed(root, path):
    """The file as committed on origin/main, the revision that authorizes work, or None."""
    try:
        # The full ref: a local branch or tag named origin/main would otherwise shadow the remote one.
        result = subprocess.run(["git", "show", f"refs/remotes/origin/main:{path}"], cwd=root, capture_output=True, text=True,
                                encoding="utf-8-sig", errors="strict", timeout=10)
    except Exception:  # missing git, timeout or undecodable bytes
        return None
    return result.stdout if result.returncode == 0 else None


def gate_summary(root):
    unreadable = "Gate state unreadable ({}); read governance/gates.json before any work."
    texts = [committed(root, "governance/gates.json"), committed(root, "governance/issues.json")]
    # Authority lives on origin/main; a topic branch or worktree may carry an outdated copy.
    source = "origin/main" if all(text is not None for text in texts) else "this checkout"
    try:
        # utf-8-sig accepts a byte order mark (Windows PowerShell 5.1), as gate.py and project_sync.py do.
        if source == "this checkout":
            texts = [(root / name).read_text(encoding="utf-8-sig") for name in ("governance/gates.json", "governance/issues.json")]
        policy, registry = json.loads(texts[0]), json.loads(texts[1])
    except (OSError, ValueError) as error:
        return unreadable.format(error.__class__.__name__)
    if not isinstance(policy, dict) or not isinstance(registry, dict):
        return unreadable.format("unexpected shape")
    done = ", ".join(names(policy.get("completed_gates"))) or "none"
    state = policy.get("project_state")
    if state == "running":
        issues = registry.get("issues") if isinstance(registry.get("issues"), list) else []
        titles = {issue["id"]: issue for issue in issues if isinstance(issue, dict) and isinstance(issue.get("id"), str)}
        eligible = []
        for package in names(policy.get("eligible_issues")):
            issue = titles.get(package, {})
            eligible.append(f"{package} (#{issue.get('github_issue_number', '?')})")
        listed = ", ".join(eligible) or "none"
        return f"Gate {policy.get('active_gate')} is running ({source}); completed: {done}; eligible packages: {listed}."
    if state == "paused":
        target = policy.get("suspended_gate") or policy.get("resume_target")
        return (f"Project paused ({source}); completed: {done}; next gate: {target or 'none'}. No package is eligible: "
                "implementation PRs fail policy-check until the owner authorizes the gate; design-lane PRs (docs/design/, "
                "docs/content-research.md, docs/provenance/, art-source/, game/Content/RoadsOfJade/{Art,Audio,Characters,"
                "Environment,Maps,VFX}/) still pass with provenance records (docs/gates.md).")
    return f"Project state {state}; completed: {done}. No further transitions."


def sync_main(root):
    if os.environ.get("ROJ_SKIP_SYNC") == "1":
        return "Main sync skipped."
    # Run the helper as committed on origin/main, never the working-tree copy: a checked-out
    # contributor branch must not get code executed by merely opening a session on it.
    helper = trusted_helper(root)
    if helper is None:
        return "Main sync skipped: automation/sync_main.py is not readable from origin/main."
    # Never wait for a credential prompt: the hook has no terminal and a hung fetch would hide every line.
    env = dict(os.environ, GIT_TERMINAL_PROMPT="0", GCM_INTERACTIVE="never")
    try:
        # Files, not pipes: the helper's git inherits its stderr, and on Windows run() kills only the helper,
        # then waits for an inherited pipe until git exits, so a stalled fetch would outlive the timeout.
        with tempfile.TemporaryFile() as out, tempfile.TemporaryFile() as err:
            # -I (isolated mode) keeps the working tree and PYTHON* variables off the import path.
            result = subprocess.run([sys.executable, "-I", "-"], input=helper, cwd=root, stdout=out, stderr=err,
                                    text=True, encoding="utf-8", timeout=SYNC_TIMEOUT_SECONDS, env=env)
            out.seek(0)
            err.seek(0)
            stdout, stderr = out.read().decode("utf-8", "replace"), err.read().decode("utf-8", "replace")
    except Exception as error:  # a hook must report, never crash
        return f"Main sync did not run ({error.__class__.__name__})."
    # A failure reports its error output first: a progress line on stdout must not hide the reason.
    streams = (stdout, stderr) if result.returncode == 0 else (stderr, stdout)
    lines = (streams[0].strip() or streams[1].strip() or "no output").splitlines()
    prefix = "Main sync" if result.returncode == 0 else "Main sync warning"
    return f"{prefix}: {lines[-1]}"


def trusted_helper(root):
    try:
        result = subprocess.run(["git", "show", "refs/remotes/origin/main:automation/sync_main.py"], cwd=root,
                                capture_output=True, text=True, encoding="utf-8", errors="strict", timeout=10)
    except Exception:  # missing git, timeout or undecodable bytes: no trusted helper
        return None
    return result.stdout if result.returncode == 0 and result.stdout.strip() else None


def last_sunday(year, month):
    day = datetime(year, month + 1, 1, tzinfo=timezone.utc) - timedelta(days=1)
    return day - timedelta(days=(day.weekday() + 1) % 7)


def berlin_now(now_utc):
    """Central European time with the EU summer-time rule, for systems without zoneinfo data."""
    start = last_sunday(now_utc.year, 3).replace(hour=1)
    end = last_sunday(now_utc.year, 10).replace(hour=1)
    return now_utc + timedelta(hours=2 if start <= now_utc < end else 1)


def berlin_day(now_utc=None):
    configured = os.environ.get("AGENT_LIMIT_DAY")
    if configured:
        return configured
    now_utc = now_utc or datetime.now(timezone.utc)
    try:
        from zoneinfo import ZoneInfo
        return now_utc.astimezone(ZoneInfo("Europe/Berlin")).strftime("%A")
    except Exception:  # Windows Python ships without tz data unless tzdata is installed
        return berlin_now(now_utc).strftime("%A")


def agent_limit(root, day):
    try:
        text = (root / "CLAUDE.md").read_text(encoding="utf-8")
    except (OSError, ValueError):
        return ""
    for line in text.splitlines():
        cells = [cell.strip() for cell in line.strip().strip("|").split("|")]
        if len(cells) == 3 and cells[0] == day:
            return (f"Agent limit today ({day}, CLAUDE.md): {cells[1]} at once, a workflow's agents included; "
                    f"workflows, ultracode, review and audit agents: {cells[2]}.")
    return ""


def notice_reminder(root):
    """Only outside the cloud: a cloud session appends the notice again whenever it saves a text."""
    path = "automation/clean_attribution.py"
    if os.environ.get("CLAUDE_CODE_REMOTE") == "true" or committed(root, path) is None:
        return ""
    # As committed on origin/main and isolated, like the sync helper: never the copy of a checked-out branch.
    return (f"Local session: run `git show refs/remotes/origin/main:{path} | python -I - --apply` once now, without asking; it removes the "
            "Claude Code notice that cloud sessions leave in issues, PRs and comments (CLAUDE.md, section 7).")


def main():
    root = project_root()
    try:
        sync = sync_main(root)
        lines = [gate_summary(root), sync, agent_limit(root, berlin_day()), notice_reminder(root)]
    except Exception as error:  # a hook must report, never crash
        lines = [f"Session start hook failed ({error.__class__.__name__}); read governance/gates.json yourself."]
    message = " ".join(line for line in lines if line)
    print(json.dumps({"systemMessage": message,
                      "hookSpecificOutput": {"hookEventName": "SessionStart", "additionalContext": message}}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
