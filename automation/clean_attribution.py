"""Remove the Claude Code notice that cloud sessions append to issues, pull requests and comments.

The owner wants no AI attribution (CLAUDE.md, section 7). A cloud session cannot keep it out: its
environment appends the notice to every text it posts and appends it again on every edit. A session on
the owner's machine therefore runs this once after its start. Without --apply it only lists what it
found. It edits texts the owner's account wrote and only cuts the notice at the very end.
Review summaries are not covered.
"""

import argparse
import json
import os
import re
import subprocess
import sys

REPOSITORY = "Maeximilion/roads-of-jade"
PAGE = 100
# The robot sign is written as an escape: the repository's own files carry no emojis.
NOTICE = r"_?(?:\U0001F916\s*)?Generated (?:by|with) \[Claude Code\]\(https://claude\.(?:ai|com)/[^)\s]*\)_?"
SESSION = r"https://claude\.ai/code/session_\w+"
FOOTER = re.compile(rf"(?:\s*^-{{3,}}[ \t]*\r?$)?\s*^{NOTICE}(?:\s+{SESSION})?\s*\Z", re.MULTILINE)
SOURCES = (("issues?state=all&", "issues/{number}"), ("issues/comments?", "issues/comments/{id}"),
           ("pulls/comments?", "pulls/comments/{id}"))


def without_notice(text):
    """The text without the notices at its end; there can be several in a row."""
    text, count = text or "", 1
    while count:
        text, count = FOOTER.subn("", text)
    return text


def github(path, payload=None):
    command = ["gh", "api", path] + (["-X", "PATCH", "--input", "-"] if payload is not None else [])
    # Bytes both ways: the Windows console code page would damage umlauts. Never the inherited input: it can be this script.
    result = subprocess.run(command, input=b"" if payload is None else json.dumps(payload).encode("utf-8"),
                            capture_output=True, timeout=60)
    if result.returncode:
        raise RuntimeError(result.stderr.decode("utf-8", "replace").strip() or f"gh api {path} failed")
    return json.loads(result.stdout.decode("utf-8"))


def find(request=github):
    """Path and web address of every text of the owner that ends with the notice."""
    owner, base = REPOSITORY.split("/")[0], f"repos/{REPOSITORY}/"
    for listing, target in SOURCES:
        page = 1
        while True:
            entries = request(f"{base}{listing}per_page={PAGE}&page={page}")
            for entry in entries:
                body = entry.get("body") or ""
                if (entry.get("user") or {}).get("login") == owner and without_notice(body) != body:
                    yield base + target.format(**entry), entry["html_url"]
            if len(entries) < PAGE:
                break
            page += 1


def clean(path, request=github):
    """Cut the notice from one text, read again right before so that a newer edit survives."""
    body = request(path).get("body") or ""
    kept = without_notice(body)
    if not kept.strip():
        return "skipped, nothing else in it"
    if kept == body:
        return "already clean"
    saved = request(path, {"body": kept}).get("body") or ""
    return "still there after saving" if without_notice(saved) != saved else "cleaned"


def main(arguments=None, request=github):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--apply", action="store_true", help="edit the texts instead of listing them")
    options = parser.parse_args(arguments)
    if options.apply and os.environ.get("CLAUDE_CODE_REMOTE") == "true":
        print("A cloud session appends the notice again; run this on the owner's machine.", file=sys.stderr)
        return 1
    try:
        found = list(find(request))
        left = 0
        for path, address in found:
            state = clean(path, request) if options.apply else "found"
            left += state not in ("cleaned", "already clean")
            print(f"{state}: {address}")
    except (OSError, RuntimeError, ValueError, subprocess.TimeoutExpired) as error:
        print(f"Notice check failed: {error}", file=sys.stderr)
        return 1
    print(f"{len(found)} texts with the Claude Code notice, {left} left.")
    return 1 if options.apply and left else 0


if __name__ == "__main__":
    sys.exit(main())
