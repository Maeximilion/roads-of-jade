"""PreToolUse hook for Bash: block merges and pushes that the repository reserves for others.

AGENTS.md authorizes Codex to merge on the owner's behalf, and CONTRIBUTING.md sends every change
through a topic branch and a PR. Claude Code therefore never merges a PR, pushes to main or
force-pushes. Exit code 2 blocks the call and returns the reason to Claude; anything else passes.
"""

import json
import re
import sys

MERGE = re.compile(r"\bgh\s+pr\s+merge\b|\bgh\s+api\b[^\n]*\bpulls/\d+/merge\b|/pulls/\d+/merge\b[^\n]*-X\s*PUT")
PUSH = re.compile(r"\bgit\s+push\b(?P<args>[^\n;&|]*)")
MAIN_TARGET = re.compile(r"(?:^|\s|:)(?:refs/heads/)?main(?:\s|$)")
FORCE = re.compile(r"(?:^|\s)(?:--force(?:=|\s|$)|-f(?:\s|$)|\+\S)")

REASONS = {
    "merge": "Blocked: Claude Code does not merge in this repository. AGENTS.md authorizes Codex (on the owner's "
             "behalf) to merge ready PRs. Hand the PR over with its head SHA and check state. If the command "
             "only mentions a merge in text (a commit message or a doc), write that text to a file first.",
    "main": "Blocked: nothing is pushed to main. Push the topic branch and open a PR (CONTRIBUTING.md).",
    "force": "Blocked: no force-push. Merge origin into the branch instead, or ask the owner.",
}


def verdict(command):
    if MERGE.search(command):
        return REASONS["merge"]
    for push in PUSH.finditer(command):
        args = push.group("args")
        if MAIN_TARGET.search(args):
            return REASONS["main"]
        if FORCE.search(args):
            return REASONS["force"]
    return None


def main():
    try:
        event = json.load(sys.stdin)
    except ValueError:
        return 0
    command = (event.get("tool_input") or {}).get("command") or ""
    reason = verdict(command)
    if reason:
        print(reason, file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
