"""PreToolUse hook: block merges, pushes to main and force-pushes to branches Claude does not own.

AGENTS.md authorizes Codex to merge on the owner's behalf, and CONTRIBUTING.md sends every change
through a topic branch and a PR. Claude Code therefore never merges a PR, never pushes to main, and
force-pushes (only with a lease) solely to its own session branches (dev-claude/, claude/, ccr-).

The command is split into shell segments and tokens with shlex, so text inside quotes (a grep
pattern, a commit message) is never read as a command. Exit code 2 blocks the call and returns the
reason to Claude; unreadable input also blocks, because a guard has to fail closed.
"""

import json
import os
import re
import shlex
import subprocess
import sys

OWN_BRANCH = re.compile(r"^(?:dev-claude/|claude/|ccr-)")
HEREDOC = re.compile(r"<<-?\s*['\"]?([A-Za-z_][A-Za-z0-9_]*)['\"]?")
PREFIX_WORDS = {"command", "exec", "nohup", "time", "sudo", "env", "builtin", "!", "{", "}", "then", "do",
                "else", "if", "while", "until", "xargs", "&"}
ASSIGNMENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*=")
GIT_OPTIONS_WITH_VALUE = {"-C", "-c", "--git-dir", "--work-tree", "--namespace", "--exec-path", "--config-env",
                          "--super-prefix"}
PUSH_OPTIONS_WITH_VALUE = {"--repo", "--receive-pack", "--exec", "--push-option", "--recurse-submodules"}
GH_API_OPTIONS_WITH_VALUE = {"-X", "--method", "-f", "--raw-field", "-F", "--field", "-H", "--header", "--input",
                             "-q", "--jq", "-t", "--template", "--hostname", "--cache", "-p", "--preview"}
PR_MERGE = re.compile(r"(?:^|/)pulls/\d+/merge/?(?:$|[?#])")
BRANCH_MERGE = re.compile(r"(?:^|/)repos/[^/\s]+/[^/\s]+/merges/?(?:$|[?#])")
MERGE_MUTATION = re.compile(r"\b(?:mergePullRequest|enablePullRequestAutoMerge|mergeBranch)\b")
MERGE_TOOL = re.compile(r"merge", re.IGNORECASE)
HTTP_CLIENTS = {"curl", "wget", "invoke-restmethod", "invoke-webrequest", "irm", "iwr"}

REASONS = {
    "merge": "Blocked: Claude Code does not merge in this repository. AGENTS.md authorizes Codex (on the owner's "
             "behalf) to merge ready PRs. Hand the PR over with its head SHA and check state.",
    "main": "Blocked: nothing is pushed to main. Push the topic branch and open a PR (CONTRIBUTING.md).",
    "force": "Blocked: no --force, -f or +refspec push. Use --force-with-lease on your own session branch "
             "(dev-claude/, claude/, ccr-), or merge origin into the branch instead.",
    "lease": "Blocked: a lease push may only target your own session branch (dev-claude/, claude/, ccr-). "
             "Never rewrite another session's or Codex's branch.",
    "bulk": "Blocked: --mirror, --all, --branches, --delete, --prune and deleting refspecs touch branches beyond "
            "the topic branch. Push one named branch.",
    "unparsed": "Blocked: the command guard could not parse a command that mentions push or merge. Split it into "
                "simpler commands, or write long text to a file first.",
    "input": "Blocked: the command guard could not read its input as UTF-8 JSON.",
}


def strip_heredocs(text):
    """Drop heredoc bodies so their text is never read as commands."""
    kept, pending = [], []
    for line in text.split("\n"):
        if pending:
            if line.strip() == pending[0]:
                pending.pop(0)
            continue
        kept.append(line)
        pending.extend(match.group(1) for match in HEREDOC.finditer(line))
    return "\n".join(kept)


def segments(command):
    text = strip_heredocs(command.replace("\r\n", "\n").replace("\\\n", " "))
    lexer = shlex.shlex(text.replace("\n", " ; "), posix=True, punctuation_chars=";&|()")
    lexer.whitespace_split = True
    current = []
    for token in lexer:
        if token and set(token) <= set(";&|()"):
            if current:
                yield current
            current = []
        else:
            current.append(token)
    if current:
        yield current


def command_start(segment):
    index = 0
    while index < len(segment) and (segment[index] in PREFIX_WORDS or ASSIGNMENT.match(segment[index])):
        index += 1
    return index


def program(word):
    name = os.path.basename(word.replace("\\", "/")).lower()
    return name[:-4] if name.endswith(".exe") else name


def git_subcommand(args):
    """Skip git's global options; return (-C directory, subcommand, its arguments)."""
    index, directory = 0, None
    while index < len(args) and args[index].startswith("-"):
        if args[index] in GIT_OPTIONS_WITH_VALUE:
            if args[index] == "-C" and index + 1 < len(args):
                directory = args[index + 1]
            index += 2
        else:
            index += 1
    if index >= len(args):
        return directory, None, []
    return directory, args[index], args[index + 1:]


def switched_branch(subcommand, args):
    """The branch a `git switch` or `git checkout` segment moves to, if it names one."""
    for index, arg in enumerate(args):
        if arg == "--":
            return None
        if arg in ("-c", "-C", "-b", "-B", "--create", "--force-create") and index + 1 < len(args):
            return args[index + 1]
        if not arg.startswith("-"):
            return arg
    return None


def check_push(args, current):
    force = lease = repo_given = False
    positional = []
    index = 0
    while index < len(args):
        arg = args[index]
        if arg == "--":
            positional.extend(args[index + 1:])
            break
        if arg.startswith("--"):
            name = arg.split("=", 1)[0]
            if name == "--force":
                force = True
            elif name in ("--force-with-lease", "--force-if-includes"):
                lease = True
            elif name in ("--mirror", "--all", "--branches", "--delete", "--prune"):
                return REASONS["bulk"]
            if name == "--repo":
                repo_given = True
            if name in PUSH_OPTIONS_WITH_VALUE and "=" not in arg:
                index += 1
        elif arg.startswith("-") and len(arg) > 1:
            if "f" in arg[1:]:
                force = True
            if "d" in arg[1:]:
                return REASONS["bulk"]
            if arg.endswith("o"):
                index += 1
        else:
            positional.append(arg)
        index += 1
    # With --repo the repository is not positional, so every positional argument is a refspec.
    refspecs = positional if repo_given else positional[1:]
    destinations = []
    for refspec in refspecs:
        if refspec.startswith("+"):
            force, refspec = True, refspec[1:]
        if refspec.startswith(":"):
            return REASONS["bulk"]
        destination = refspec.split(":", 1)[1] if ":" in refspec else refspec
        if destination in ("HEAD", "@"):
            destination = current() or ""
        destinations.append(destination.removeprefix("refs/heads/"))
    if not refspecs:
        destinations.append(current() or "")
    if "main" in destinations:
        return REASONS["main"]
    if force:
        return REASONS["force"]
    if lease and not all(OWN_BRANCH.match(destination) for destination in destinations):
        return REASONS["lease"]
    return None


GH_GLOBAL_OPTIONS_WITH_VALUE = {"-R", "--repo", "--hostname"}


def check_gh(args):
    # Skip options that may precede the subcommand, such as `gh -R owner/repo pr merge 5`.
    index = 0
    while index < len(args) and args[index].startswith("-"):
        index += 2 if args[index] in GH_GLOBAL_OPTIONS_WITH_VALUE else 1
    args = args[index:]
    if len(args) >= 2 and args[0] == "pr" and args[1] == "merge":
        return REASONS["merge"]
    if not args or args[0] != "api":
        return None
    method, endpoint, has_fields, index = None, None, False, 1
    while index < len(args):
        arg = args[index]
        name, _, inline = arg.partition("=")
        if arg.startswith("-") and (name in GH_API_OPTIONS_WITH_VALUE or arg in GH_API_OPTIONS_WITH_VALUE):
            value = inline if inline and arg.startswith("--") else (args[index + 1] if index + 1 < len(args) else "")
            if name in ("-X", "--method"):
                method = value.upper()
            if name in ("-f", "--raw-field", "-F", "--field", "--input"):
                has_fields = True
            index += 1 if inline and arg.startswith("--") else 2
            continue
        if not arg.startswith("-") and endpoint is None:
            endpoint = arg.split("api.github.com/", 1)[-1].lstrip("/")
        index += 1
    method = method or ("POST" if has_fields else "GET")
    return merge_request(method, [endpoint or ""], " ".join(args))


def check_http(args):
    method, has_body, urls = None, False, []
    for index, arg in enumerate(args):
        lowered = arg.lower()
        following = args[index + 1] if index + 1 < len(args) else ""
        if arg in ("-X", "--request") or lowered == "-method":
            method = following.upper()
        elif lowered.startswith("--request=") or lowered.startswith("--method="):
            method = arg.split("=", 1)[1].upper()
        elif lowered in ("-d", "--data", "--data-raw", "--data-binary", "--json", "-body", "--post-data"):
            has_body = True
        elif "://" in arg or arg.startswith("api.github.com"):
            urls.append(arg.split("api.github.com/", 1)[-1])
    method = method or ("POST" if has_body else "GET")
    return merge_request(method, urls, " ".join(args))


def merge_request(method, endpoints, text):
    for endpoint in endpoints:
        path = endpoint.split("?", 1)[0]
        if PR_MERGE.search(path) and method in ("PUT", "POST"):
            return REASONS["merge"]
        if BRANCH_MERGE.search(path) and method == "POST":
            return REASONS["merge"]
        if path.rstrip("/").endswith("graphql") and MERGE_MUTATION.search(text):
            return REASONS["merge"]
    return None


def current_branch(directory):
    try:
        result = subprocess.run(["git", "rev-parse", "--abbrev-ref", "HEAD"], cwd=directory or None,
                                capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=5)
    except (OSError, subprocess.SubprocessError):
        return None
    return result.stdout.strip() if result.returncode == 0 else None


def verdict(command, cwd=None, branch=None):
    """Return the reason to block, or None. `branch` overrides the checked-out branch (tests)."""
    try:
        parsed = list(segments(command))
    except ValueError:
        return REASONS["unparsed"] if re.search(r"\b(?:push|merges?|mergePullRequest)\b", command) else None
    simulated = None
    for segment in parsed:
        start = command_start(segment)
        if start >= len(segment):
            continue
        word, args = program(segment[start]), segment[start + 1:]
        if word == "git":
            directory, subcommand, rest = git_subcommand(args)
            if subcommand in ("switch", "checkout"):
                simulated = switched_branch(subcommand, rest) or simulated
            elif subcommand == "push":
                where = os.path.join(cwd or "", directory) if directory else cwd

                def current(where=where):
                    return simulated or branch or current_branch(where)
                reason = check_push(rest, current)
                if reason:
                    return reason
        elif word == "gh":
            reason = check_gh(args)
            if reason:
                return reason
        elif word in HTTP_CLIENTS:
            reason = check_http(args)
            if reason:
                return reason
    return None


def main():
    try:
        event = json.loads(sys.stdin.buffer.read().decode("utf-8"))
        tool = event.get("tool_name") or ""
        command = (event.get("tool_input") or {}).get("command") or ""
    except (UnicodeDecodeError, ValueError, AttributeError):
        print(REASONS["input"], file=sys.stderr)
        return 2
    if tool.startswith("mcp__"):
        reason = REASONS["merge"] if MERGE_TOOL.search(tool) else None
    else:
        reason = verdict(command, cwd=event.get("cwd"))
    if reason:
        print(reason, file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
