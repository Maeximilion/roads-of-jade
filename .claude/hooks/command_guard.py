"""PreToolUse hook: block unpinned merges, pushes to main and force-pushes to branches Claude does not own.

CONTRIBUTING.md sends every change through a topic branch and a PR. Claude Code merges a clean PR only as
`gh pr merge <number> --merge --match-head-commit <full head SHA>` (owner, 2026-12-10), after the pre-merge
checks of CLAUDE.md ("Merging"); every other merge (another strategy, --admin, --auto, the REST or GraphQL API,
merge tools of MCP connectors) is blocked. The guard checks only the command's shape, not the checks. Claude
never pushes to main and force-pushes (only with a lease) solely to its own session branch: the dev-claude/,
claude/ or ccr- branch checked out where the push runs.

The command is split into shell segments and tokens with shlex, so text inside quotes (a grep
pattern, a commit message) is never read as a command. Exit code 2 blocks the call and returns the
reason to Claude; unreadable input also blocks, because a guard has to fail closed.

Known limits: the guard catches mistakes, not deliberate evasion. It does not read files or pipes that feed
commands or queries (`bash script.sh`, `echo ... | bash` unless a heredoc feeds the pipe, `... | iex`,
`gh api graphql -F query=@merge.graphql`), programs started with their arguments in a list
(`Start-Process git -ArgumentList ...`), gh aliases (`gh alias set m 'pr merge --admin'`), or environment
variables exported in an earlier command (`export GIT_DIR=...`, `$env:GIT_DIR = ...`), bash functions and traps
(`p() { git push origin HEAD; }; ...; p`, `trap '...' EXIT`), PowerShell script blocks run by another command
(`% { Set-Location ... }`, `Invoke-Command { ... }`) or a nested shell's start folder (`pwsh -WorkingDirectory`).
A cd in the last element of a bash pipeline stays in force, as zsh runs it.
"""

import json
import os
import re
import shlex
import subprocess
import sys

OWN_BRANCH = re.compile(r"^(?:dev-claude/|claude/|ccr-)")
HEREDOC = re.compile(r"(?<!<)<<-?\s*['\"]?([A-Za-z_][A-Za-z0-9_]*)['\"]?")  # not the here-string <<<
ARITHMETIC = re.compile(r"\$?\(\((?:[^()]|\([^()]*\))*\)\)")
# "." runs a PowerShell scriptblock (`. { ... }`); in bash it sources a file, which the guard does not read.
PREFIX_WORDS = {"!", "{", "}", "then", "do", "else", "elif", "if", "while", "until", "&", "."}
# Commands that run another command after their own options and values (`env -i git push`).
WRAPPERS = {"command", "exec", "nohup", "time", "sudo", "doas", "env", "builtin", "nice", "ionice", "timeout",
            "stdbuf", "setsid", "taskset", "chrt", "xargs", "unbuffer"}
ASSIGNMENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*=")
GIT_OPTIONS_WITH_VALUE = {"-C", "-c", "--git-dir", "--work-tree", "--namespace", "--exec-path", "--config-env",
                          "--super-prefix"}
REBASE_OPTIONS_WITH_VALUE = {"--onto", "-s", "--strategy", "-X", "--strategy-option", "-x", "--exec"}
CREATE_OPTIONS = {"-c", "-C", "-b", "-B", "--create", "--force-create", "--orphan"}
# Options of git switch and checkout that take no value and create no branch; any other option (-qB, -Bmain,
# --create=main, --trac, --conflict merge, --pathspec-from-file) may name or switch the branch, so the guard
# cannot tell where the checkout goes.
SWITCH_FLAGS = {"-q", "--quiet", "-f", "--force", "-m", "--merge", "--detach", "-d", "-t", "--track", "--track=direct",
                "--track=inherit", "--no-track", "--guess", "--no-guess", "--progress", "--no-progress",
                "--ignore-other-worktrees", "--overwrite-ignore", "--no-overwrite-ignore", "--recurse-submodules",
                "--no-recurse-submodules", "--discard-changes", "--overlay", "--no-overlay",
                "--ignore-skip-worktree-bits", "-p", "--patch", "--ours", "--theirs", "-2", "-3", "-"}
# Options of cd, pushd and Set-Location that change nothing about the folder; any other one may make the shell
# refuse the change (`sl -Bogus C:\topic`) or move the stack.
LOCATION_OPTIONS = {"-l", "-p", "--", "-path", "-literalpath", "-passthru"}
# PowerShell aliases of the location cmdlets, read like cd, pushd and popd.
POWERSHELL_LOCATION = {"sl": "set-location", "chdir": "set-location", "push-location": "pushd", "pop-location": "popd"}
# popd with an empty stack and `cd -` lead to a directory the guard does not know; git cannot run there.
UNKNOWN_DIRECTORY = os.path.normpath("/?unknown-directory")
PUSH_OPTIONS_WITH_VALUE = {"--repo", "--receive-pack", "--exec", "--push-option", "--recurse-submodules"}
PUSH_LONG_OPTIONS = {"--force", "--force-with-lease", "--force-if-includes", "--mirror", "--all", "--branches", "--delete",
                     "--prune"} | PUSH_OPTIONS_WITH_VALUE
GH_API_OPTIONS_WITH_VALUE = {"-X", "--method", "-f", "--raw-field", "-F", "--field", "-H", "--header", "--input",
                             "-q", "--jq", "-t", "--template", "--hostname", "--cache", "-p", "--preview"}
PR_MERGE = re.compile(r"(?:^|/)pulls/\d+/merge/?(?:$|[?#])")
BRANCH_MERGE = re.compile(r"(?:^|/)repos/[^/\s]+/[^/\s]+/merges/?(?:$|[?#])")
MERGE_MUTATION = re.compile(r"\b(?:mergePullRequest|enablePullRequestAutoMerge|mergeBranch)\b")
MERGE_TOOL = re.compile(r"merge", re.IGNORECASE)
MCP_WRITE_TOOL = re.compile(r"push_files|create_or_update_file|delete_file|create_branch", re.IGNORECASE)
REF_MAIN = re.compile(r"(?:^|/)git/refs/heads/main/?$")
CONTENTS = re.compile(r"(?:^|/)repos/[^/\s]+/[^/\s]+/contents(?:/|$)")
HTTP_CLIENTS = {"curl", "wget", "invoke-restmethod", "invoke-webrequest", "irm", "iwr"}
CURL_SHORT_OPTIONS_WITH_VALUE = set("AbcCdDeEFHKmoPQrtTuUwxXyYz")
SHELLS = {"bash", "sh", "zsh", "dash", "pwsh", "powershell", "cmd"}
SHELL_COMMAND_FLAGS = {"-c", "-command"}
SHELL_COMMAND_CLUSTER = re.compile(r"-[A-Za-z]*c[A-Za-z]*")  # bash -c, -lc, -ec, -euxc
CHECKED = {"git", "gh", "cd", "pushd", "popd", "set-location"} | HTTP_CLIENTS | SHELLS

REASONS = {
    "merge": "Blocked: Claude merges only as `gh pr merge <number> --merge --match-head-commit <full 40-character "
             "head SHA>` (with -R/--repo at most) after the pre-merge checks in CLAUDE.md (\"Merging\"). "
             "Other strategies, --admin, --auto, API or GraphQL merges and MCP merge tools are refused.",
    "main": "Blocked: nothing is pushed to main. Push the topic branch and open a PR (CONTRIBUTING.md).",
    "force": "Blocked: no --force, -f or +refspec push. Use --force-with-lease on your own session branch "
             "(dev-claude/, claude/, ccr-), or merge origin into the branch instead.",
    "lease": "Blocked: a lease push may only target your own session branch (dev-claude/, claude/, ccr-), the one "
             "checked out where the push runs. Never rewrite another session's or Codex's branch.",
    "bulk": "Blocked: --mirror, --all, --branches, --delete, --prune and deleting refspecs touch branches beyond "
            "the topic branch. Push one named branch.",
    "refspec": "Blocked: this push names no single branch. A wildcard refspec, push.default=matching or a "
               "wildcard remote push mapping can update many branches, main included. Name the branch: "
               "git push origin <branch>.",
    "explicit": "Blocked: git configuration comes from GIT_CONFIG_* environment variables or another git directory "
                "(--git-dir, GIT_DIR), which the guard cannot read. Name source and destination explicitly: "
                "git push origin <branch>:<branch>.",
    "unresolved": "Blocked: the guard could not determine which branch this push updates (detached HEAD, a variable, a "
                  "missing checkout or an unreadable path). Name it explicitly: git push origin <branch>:<branch>.",
    "unparsed": "Blocked: the command guard could not parse a command that mentions push or merge. Split it into "
                "simpler commands, or write long text to a file first.",
    "input": "Blocked: the command guard could not read its input as UTF-8 JSON.",
}


def strip_heredocs(text, bodies=None):
    """Drop heredoc bodies so their text is never read as commands. With a `bodies` list, collect
    (the text before the body's <<, the body) in it."""
    kept, pending, quote = [], [], None
    for line in text.split("\n"):
        if pending:
            if line.strip() == pending[0][0]:
                _, prefix, body = pending.pop(0)
                if bodies is not None:
                    bodies.append((prefix, "\n".join(body)))
            else:
                pending[0][2].append(line)
            continue
        kept.append(line)
        # A << in quotes, in a comment or in $((...)) arithmetic opens no heredoc; a quote may span lines.
        code, quote = code_of(line, quote)
        code = ARITHMETIC.sub(lambda match: " " * len(match.group()), code)
        pending.extend((match.group(1), line[:match.start()], []) for match in HEREDOC.finditer(line)
                       if code[match.start()] == "<")
    # An opener without its terminator is no heredoc the guard can trust: check every line instead.
    return text if pending else "\n".join(kept)


def code_of(line, quote=None):
    """`line` with quoted text, escaped characters and a comment blanked to spaces, and the quotes and `$(` still open
    at its end; `quote` holds those open at its start. A `$(` inside double quotes is code up to its `)`, as in bash
    (`-m "$(cat <<'EOF' ...`). Blanking more than the shell would only checks more lines."""
    code, index, stack = [], 0, quote or ""
    while index < len(line):
        char, top = line[index], stack[-1:]
        if char == "\\" and top != "'":
            code.append(" " * len(line[index:index + 2]))
            index += 2
            continue
        if top == '"' and line.startswith("$(", index):
            stack += "("
            code.append("$(")
            index += 2
            continue
        if top in ("'", '"'):
            stack = stack[:-1] if char == top else stack
            char = " "
        elif char in "'\"":
            stack, char = stack + char, " "
        elif char == "#" and (index == 0 or line[index - 1] in " \t;&|()"):
            code.append(" " * (len(line) - index))
            break
        elif top == "(" and char in "()":
            stack = stack + "(" if char == "(" else stack[:-1]
        code.append(char)
        index += 1
    return "".join(code), stack


def strip_comments(text, shell="bash"):
    """Drop comments: from a '#' that starts a word outside quotes to the end of its line."""
    escape = "`" if shell == "powershell" else "\\"
    kept, quote, index = [], None, 0
    while index < len(text):
        char = text[index]
        if char == escape and quote != "'":
            kept.append(text[index:index + 2])
            index += 2
            continue
        if quote:
            quote = None if char == quote else quote
        elif char in "'\"":
            quote = char
        elif char == "#" and (index == 0 or text[index - 1] in " \t\n;&|()"):
            end = text.find("\n", index)
            index = len(text) if end == -1 else end
            continue
        kept.append(char)
        index += 1
    return "".join(kept)


def segments(command, shell="bash"):
    """(separator, words) per simple command; the separator is the punctuation before it, such as "&&" or ")&&"."""
    text = strip_heredocs(command.replace("\r\n", "\n"))
    if shell == "powershell":
        # A backtick at the end of a line continues it. PowerShell has no backslash escapes: keep Windows
        # paths such as C:\work\repo intact.
        text = strip_comments(text.replace("`\n", " "), shell).replace("\\", "\\\\")
    else:
        text = strip_comments(text.replace("\\\n", " "), shell)
    # A line that ends in |, || or && continues on the next one; after & the next line is the next command either way.
    text = re.sub(r"([|&])[ \t]*\n", r"\1 ", text)
    lexer = shlex.shlex(text.replace("\n", " ; "), posix=True, punctuation_chars=";&|()<>")
    # Comments are gone already; shlex would also start one at a '#' inside a word (step#1, ${#x}).
    lexer.commenters = ""
    lexer.whitespace_split = True
    current, target, separator = [], False, ""
    for token in lexer:
        punctuation = bool(token) and set(token) <= set(";&|()<>")
        if target and not punctuation:
            target = False
            continue
        target = False
        if punctuation and set(token) & set("<>") and (not set(token) & set(";|()") or token == ">|"):
            # A redirection (main>log, 2>&1, &>log, >|log) and its target are no arguments; digits before it are its fd.
            if current and current[-1].isdigit():
                current.pop()
            start = command_start(current)
            if token == "<<<" and start < len(current) and program(current[start]) in SHELLS:
                current.append(token)  # a here-string is a shell's script: keep it and its word
            else:
                target = True
        elif punctuation:
            if current:
                yield separator, current
                separator = ""
            separator, current = separator + token, []
        else:
            current.append(token)
    if current:
        yield separator, current


def runs_script(prefix, shell):
    """Whether the command before a heredoc's << is a shell, which runs the heredoc as its script."""
    try:
        words = list(segments(prefix, shell))[-1][1]
    except (ValueError, IndexError):
        return False
    start = command_start(words)
    return start < len(words) and program(words[start]) in SHELLS


def command_start(segment):
    index = 0
    while index < len(segment) and (segment[index] in PREFIX_WORDS or ASSIGNMENT.match(segment[index])):
        index += 1
    if index < len(segment) and program(segment[index]) in WRAPPERS:
        # Skip the wrapper's own options and values: the command it runs is the next one the guard checks.
        for later in range(index + 1, len(segment)):
            if program(segment[later]) in CHECKED:
                return later
    return index


def wrapper_options(prefix):
    """`env -C dir` changes the directory and `env -S 'cmd'` runs a split string; return both."""
    directory, split = None, None
    if not any(program(token) == "env" for token in prefix):
        return directory, split
    for index, token in enumerate(prefix):
        following = prefix[index + 1] if index + 1 < len(prefix) else None
        if token in ("-C", "--chdir"):
            directory = following
        elif token.startswith("--chdir="):
            directory = token.split("=", 1)[1]
        elif token in ("-S", "--split-string"):
            split = following
        elif token.startswith("--split-string="):
            split = token.split("=", 1)[1]
    return directory, split


def program(word):
    name = os.path.basename(word.replace("\\", "/")).lower()
    return name[:-4] if name.endswith(".exe") else name


def git_subcommand(args):
    """Skip git's global options; return (-C directory, -c overrides, subcommand, its arguments)."""
    index, directory, overrides = 0, None, {}
    while index < len(args) and args[index].startswith("-"):
        if args[index] in GIT_OPTIONS_WITH_VALUE:
            value = args[index + 1] if index + 1 < len(args) else ""
            if args[index] == "-C":
                directory = value
            elif args[index] == "-c" and "=" in value:
                key, _, setting = value.partition("=")
                overrides.setdefault(key.lower(), []).append(setting)
            index += 2
        else:
            index += 1
    if index >= len(args):
        return directory, overrides, None, []
    return directory, overrides, args[index], args[index + 1:]


def with_overrides(read, overrides):
    """Command-scoped `git -c` values come last, so they win the last-value rule for scalar settings."""
    return lambda key: read(key) + overrides.get(key.lower(), [])


def switched_branch(subcommand, args, where):
    """Where a `git switch`, `checkout` or `rebase` moves the checkout: a branch, None when it stays on its branch,
    "" when the guard cannot tell (the previous branch, a detached HEAD, `git rebase <upstream> <branch>`)."""
    words, index = [], 0
    while index < len(args):
        if args[index] in REBASE_OPTIONS_WITH_VALUE and subcommand == "rebase":
            index += 1
        elif args[index] in CREATE_OPTIONS and subcommand != "rebase":
            return args[index + 1] if index + 1 < len(args) else None
        elif args[index] == "--":
            # `git checkout [<tree-ish>] -- <paths>` restores files and stays on the branch; without paths, and in
            # `git switch -- <branch>`, the word before or after it is the branch.
            return None if subcommand == "checkout" and index + 1 < len(args) else ""
        elif args[index].startswith("-") and subcommand != "rebase" and args[index] not in SWITCH_FLAGS:
            return ""
        elif not args[index].startswith("-"):
            words.append(args[index])
        index += 1
    if subcommand == "rebase":
        # With a <branch> argument (after <upstream>, or alone with --root), rebase checks that branch out first.
        return "" if len(words) >= 2 or (words and "--root" in args) else None
    # @{-1} is the previous branch like "-"; main@{1} and @{u} detach the HEAD.
    if "-" in args or "--detach" in args or (subcommand == "switch" and "-d" in args) or (words and "@{" in words[0]):
        return ""
    if not words:
        return None
    if any(arg in ("-t", "--track") or arg.startswith("--track=") for arg in args):
        # --track without a new name creates the branch named after the remote one: origin/main gives main,
        # even when a path of that name exists.
        return re.sub(r"^(?:refs/)?(?:remotes/)?[^/]+/", "", words[0])
    if subcommand == "checkout" and any(arg in ("-p", "--patch", "--ours", "--theirs", "-2", "-3") for arg in args):
        return None  # patch mode and the sides of a conflict restore paths; git refuses them for a switch
    if subcommand == "checkout" and (len(words) > 1 or words[0] in (".", "HEAD", "@")
                                     or any(char in words[0] for char in "*?[")):  # a glob, which no branch name holds
        return None  # `git checkout [<tree-ish>] <paths>` restores files, HEAD and @ stay on the branch
    if subcommand == "checkout" and (os.path.exists(os.path.join(where, words[0]))
                                     or git_output(where, "ls-files", "--", words[0])):
        # A word that names a path, on disk or tracked, switches to a branch of that name if one exists when git
        # runs (an earlier `git branch` in the command may create or rename it), and older versions or other
        # checkout.guess settings create one from a remote (origin/main): the guard cannot tell which.
        return ""
    return words[0]


def git_output(directory, *args):
    """A git command's output, "" when it fails or cannot run."""
    try:
        result = subprocess.run(["git", *args], cwd=directory or None, capture_output=True, text=True,
                                encoding="utf-8", errors="replace", timeout=5)
    except (OSError, subprocess.SubprocessError):
        return ""
    return result.stdout.strip() if result.returncode == 0 else ""


def checkout_of(directory):
    """The top folder of the checkout that holds `directory`, so a switch counts in all of its folders."""
    try:
        result = subprocess.run(["git", "rev-parse", "--show-toplevel"], cwd=directory or None, capture_output=True,
                                text=True, encoding="utf-8", errors="replace", timeout=5)
    except (OSError, subprocess.SubprocessError):
        return directory
    top = result.stdout.strip() if result.returncode == 0 else ""
    return os.path.normpath(top) if top else directory


def last(values):
    """Git's precedence for scalar settings: the last value found wins (system, global, local, -c)."""
    return values[-1] if values else None


def full_ref(name):
    return name if name.startswith("refs/") else "refs/heads/" + name


def mapped_destination(source, mappings):
    """(destination, forced) the first remote.<name>.push mapping that matches an explicit source gives,
    or (None, False). A wildcard mapping such as refs/heads/*:refs/heads/x-* translates the name, as git does."""
    source = full_ref(source)
    for mapping in mappings:
        src, _, dst = mapping.lstrip("+").partition(":")
        if not dst:
            continue
        src = full_ref(src)
        if "*" in src:
            head, _, tail = src.partition("*")
            if len(source) >= len(head) + len(tail) and source.startswith(head) and source.endswith(tail):
                return dst.replace("*", source[len(head):len(source) - len(tail)], 1), mapping.startswith("+")
        elif src == source:
            return dst, mapping.startswith("+")
    return None, False


def default_destinations(remote, branch, config):
    """Where `git push [remote]` without refspecs goes, or None when it cannot be established."""
    remote = (remote or last(config(f"branch.{branch}.pushRemote")) or last(config("remote.pushDefault"))
              or last(config(f"branch.{branch}.remote")) or "origin")
    mappings = config(f"remote.{remote}.push")
    if mappings:
        # A leading "+" in a configured mapping forces the update, like an explicit +refspec.
        destinations, forced = [], any(mapping.startswith("+") for mapping in mappings)
        for mapping in mappings:
            src, _, dst = mapping.lstrip("+").partition(":")
            dst = dst or src
            if "*" in src or "*" in dst:
                return None, False
            destinations.append(branch if dst in ("HEAD", "@") else dst)
        return destinations, forced
    mode = last(config("push.default")) or "simple"
    if mode in ("upstream", "tracking"):
        return [last(config(f"branch.{branch}.merge")) or branch], False
    if mode == "matching":
        return None, False
    return ([] if mode == "nothing" else [branch]), False


def check_push(args, current, config=lambda key: [], explicit_only=False):
    force = lease = repo_given = False
    repo = None
    positional = []
    index = 0
    while index < len(args):
        arg = args[index]
        if arg == "--":
            positional.extend(args[index + 1:])
            break
        if arg.startswith("--"):
            name = arg.split("=", 1)[0]
            # git accepts an unambiguous prefix of a long option: --force-w is --force-with-lease, --del is --delete.
            matches = [option for option in PUSH_LONG_OPTIONS if option.startswith(name)]
            name = matches[0] if name not in PUSH_LONG_OPTIONS and len(matches) == 1 else name
            if name == "--force":
                force = True
            elif name in ("--force-with-lease", "--force-if-includes"):
                lease = True
            elif name in ("--mirror", "--all", "--branches", "--delete", "--prune"):
                return REASONS["bulk"]
            if name == "--repo":
                repo_given = True
                repo = arg.split("=", 1)[1] if "=" in arg else (args[index + 1] if index + 1 < len(args) else None)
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
    remote = repo if repo_given else (positional[0] if positional else None)
    if any("$" in word or "`" in word for word in refspecs + [remote or ""]):
        return REASONS["unresolved"]  # a variable or substitution is only known when the shell runs
    mappings = config(f"remote.{remote or 'origin'}.push")
    destinations = []
    for refspec in refspecs:
        if refspec.startswith("+"):
            force, refspec = True, refspec[1:]
        if refspec.startswith(":"):
            return REASONS["bulk"]
        if "*" in refspec:
            # A pattern refspec pushes every matching branch (git push docs), which can include main.
            return REASONS["refspec"]
        destination = refspec.split(":", 1)[1] if ":" in refspec else refspec
        if destination in ("HEAD", "@"):
            destination = current() or ""
        if ":" not in refspec:
            if explicit_only:
                return REASONS["explicit"]
            mapped, forced = mapped_destination(destination, mappings)
            if not mapped and refspec not in ("HEAD", "@") and last(config("push.default")) in ("upstream", "tracking"):
                # A local branch name goes to its upstream, as refspec_append_mapped() in git's builtin/push.c does.
                mapped = last(config(f"branch.{refspec.removeprefix('refs/heads/')}.merge"))
            destination, force = mapped or destination, force or forced
        destinations.append(destination)
    if not refspecs and explicit_only:
        return REASONS["explicit"]
    if not refspecs:
        defaults, forced = default_destinations(remote, current() or "", config)
        force = force or forced
        if defaults is None:
            return REASONS["refspec"]
        destinations.extend(defaults)
    # git expands a destination such as heads/main through refs/%s, so it names the branch main too.
    destinations = [destination.removeprefix("refs/").removeprefix("heads/") for destination in destinations]
    if "main" in destinations:
        return REASONS["main"]
    if any(not destination for destination in destinations):
        return REASONS["unresolved"]
    if force:
        return REASONS["force"]
    if lease:
        own = current()  # another session's claude/ or ccr- branch has the same prefix, so compare the name
        if not all(destination == own and OWN_BRANCH.match(destination) for destination in destinations):
            return REASONS["lease"]
    return None


GH_GLOBAL_OPTIONS_WITH_VALUE = {"-R", "--repo", "--hostname"}
FULL_SHA = re.compile(r"[0-9a-f]{40}")


def skip_gh_options(args):
    index = 0
    while index < len(args) and args[index].startswith("-"):
        index += 2 if args[index] in GH_GLOBAL_OPTIONS_WITH_VALUE else 1
    return args[index:]


def gh_words(args):
    """gh's arguments without the options before its command and a `pr` subcommand: `gh -R o/r pr -R o/r merge 5`
    and `gh pr merge 5` both give pr merge 5."""
    args = skip_gh_options(args)
    return args[:1] + skip_gh_options(args[1:]) if args[:1] == ["pr"] else args


def pinned_merge(args):
    """Whether gh's arguments are exactly `pr merge <number> --merge --match-head-commit <full SHA>` in any order,
    with -R/--repo at most. gh reads options anywhere, also before `pr`, so every token is checked."""
    words, flags, index = [], [], 0
    while index < len(args):
        name, equals, value = args[index].partition("=")
        if name in ("-R", "--repo", "--match-head-commit"):
            if not equals:
                index += 1
                value = args[index] if index < len(args) else ""
            if name == "--match-head-commit":
                flags.append(name)
                if not FULL_SHA.fullmatch(value):
                    return False
            elif not value or value.startswith("-"):
                return False
        elif args[index].startswith("-"):
            flags.append(args[index])
        else:
            words.append(args[index])
        index += 1
    return (len(words) == 3 and words[:2] == ["pr", "merge"] and re.fullmatch(r"[0-9]+", words[2]) is not None
            and sorted(flags) == ["--match-head-commit", "--merge"])


def check_gh(args, command, appended=False):
    """`appended`: xargs adds arguments the guard cannot see (`--admin`), so no merge passes through it."""
    if gh_words(args)[:2] == ["pr", "merge"]:
        return None if pinned_merge(args) and not appended else REASONS["merge"]
    args = gh_words(args)
    if not args or args[0] != "api":
        return None
    method, endpoint, fields, index = None, None, [], 1
    while index < len(args):
        arg = args[index]
        name, _, inline = arg.partition("=")
        if arg.startswith("-X") and len(arg) > 2:  # compact form: -XPUT
            method, index = arg[2:].upper(), index + 1
            continue
        if arg[:2] in ("-f", "-F") and len(arg) > 2 and not arg.startswith("--"):  # compact form: -fkey=value
            fields, index = fields + [arg[2:]], index + 1
            continue
        if arg.startswith("-") and (name in GH_API_OPTIONS_WITH_VALUE or arg in GH_API_OPTIONS_WITH_VALUE):
            value = inline if inline and arg.startswith("--") else (args[index + 1] if index + 1 < len(args) else "")
            if name in ("-X", "--method"):
                method = value.upper()
            if name in ("-f", "--raw-field", "-F", "--field", "--input"):
                fields.append(value)
            index += 1 if inline and arg.startswith("--") else 2
            continue
        if not arg.startswith("-") and endpoint is None:
            endpoint = arg.split("api.github.com/", 1)[-1].lstrip("/")
        index += 1
    method = method or ("POST" if fields else "GET")
    return merge_request(method, [endpoint or ""], command, fields)


def check_http(args, client, command):
    method, bodies, upload, urls = None, [], False, []
    for index, arg in enumerate(args):
        lowered = arg.lower()
        following = args[index + 1] if index + 1 < len(args) else ""
        if arg in ("-X", "--request") or lowered == "-method":
            method = following.upper()
        elif arg.startswith("-X") and len(arg) > 2:  # compact form: -XPUT
            method = arg[2:].upper()
        elif lowered.startswith("--request=") or lowered.startswith("--method="):
            method = arg.split("=", 1)[1].upper()
        elif lowered in ("-d", "--data", "--data-raw", "--data-binary", "--data-ascii", "--data-urlencode", "--json",
                         "--form", "--form-string", "-body", "--post-data"):
            bodies.append(following)
        elif arg == "--upload-file":
            upload = True
        elif client == "curl" and arg.startswith("-") and not arg.startswith("--"):
            # A short-option cluster such as -sX PUT or -fsSLXPUT: the first option that takes a value ends it.
            for position, letter in enumerate(arg[1:], 1):
                if letter in CURL_SHORT_OPTIONS_WITH_VALUE:
                    if letter == "X":
                        method = (arg[position + 1:] or following).upper()
                    upload = upload or letter == "T"
                    bodies += [arg[position + 1:] or following] if letter in "dF" else []
                    break
        elif "://" in arg or arg.startswith("api.github.com"):
            urls.append(arg.split("api.github.com/", 1)[-1])
    method = method or ("PUT" if upload else "POST" if bodies else "GET")
    return merge_request(method, urls, command, bodies)


def named_branch(fields, command):
    """The branch a contents write names: a gh field branch=<name> or the "branch" key of a JSON body.
    A body read from stdin (`-`, `@-`) may be a heredoc of the command and is then the whole body
    (gh sends its fields as query parameters); other files are not read."""
    if "-" in fields or "@-" in fields:
        heredocs = []
        strip_heredocs(command.replace("\r\n", "\n"), heredocs)
        fields = [body for _, body in heredocs]
    for text in reversed(fields):  # the last of repeated fields wins
        if text.startswith("branch="):
            return text.removeprefix("branch=")
        try:
            body = json.loads(text)
        except ValueError:
            continue
        if isinstance(body, dict) and isinstance(body.get("branch"), str):
            return body["branch"]
    return None


def merge_request(method, endpoints, command, fields):
    """`command` is the whole command with its heredoc bodies: a GraphQL query may come from stdin or a heredoc.
    `fields` are the request's own field and body arguments."""
    for endpoint in endpoints:
        path = endpoint.split("?", 1)[0]
        if PR_MERGE.search(path) and method in ("PUT", "POST"):
            return REASONS["merge"]
        if BRANCH_MERGE.search(path) and method == "POST":
            return REASONS["merge"]
        if path.rstrip("/").endswith("graphql") and MERGE_MUTATION.search(command):
            return REASONS["merge"]
        if REF_MAIN.search(path) and method != "GET":
            return REASONS["main"]
        if CONTENTS.search(path) and method in ("PUT", "DELETE"):
            # A contents write without a branch field goes to the default branch, main.
            named = named_branch(fields, command)
            # gh -F branch=@file reads the name from a file the guard does not read.
            if not named or named.startswith("@") or named.removeprefix("refs/heads/") == "main":
                return REASONS["main"]
    return None


def current_branch(directory):
    try:
        # Not rev-parse --abbrev-ref: with a tag named main it prints heads/main.
        result = subprocess.run(["git", "symbolic-ref", "-q", "HEAD"], cwd=directory or None,
                                capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=5)
    except (OSError, subprocess.SubprocessError):
        return None
    ref = result.stdout.strip() if result.returncode == 0 else ""
    # A detached HEAD is no symbolic ref: no branch to resolve.
    return ref.removeprefix("refs/heads/") if ref.startswith("refs/heads/") else None


def substitutions(command, shell="bash"):
    """Texts of command substitutions (backticks and $(...)) outside single quotes."""
    found, index, quote = [], 0, None
    while index < len(command):
        char = command[index]
        if quote == "'":
            quote = None if char == "'" else quote
        elif char == "'" and quote is None:
            quote = "'"
        elif char == '"':
            quote = None if quote == '"' else '"'
        elif char == "\\" and shell != "powershell":
            index += 1
        elif char == "`" and shell != "powershell":  # in PowerShell the backtick is the escape character
            end = command.find("`", index + 1)
            if end == -1:
                break
            found.append(command[index + 1:end])
            index = end
        elif command.startswith("$(", index):
            depth, end = 1, index + 2
            while end < len(command) and depth:
                depth += {"(": 1, ")": -1}.get(command[end], 0)
                end += 1
            found.append(command[index + 2:end - 1])
            index = end - 1
        index += 1
    return found


def place(base, directory):
    return os.path.normpath(os.path.join(base or ".", directory)) if directory else os.path.normpath(base or ".")


def git_config(directory):
    def read(key):
        try:
            result = subprocess.run(["git", "config", "--get-all", key], cwd=directory or None, capture_output=True,
                                    text=True, encoding="utf-8", errors="replace", timeout=5)
        except (OSError, subprocess.SubprocessError):
            return []
        # One value per line: an alias value such as "push origin HEAD" holds spaces.
        return result.stdout.splitlines() if result.returncode == 0 else []
    return read


def verdict(command, cwd=None, branch=None, config=None, depth=0, simulated=None, shell="bash"):
    """Return the reason to block, or None. `branch` and `config` override the repository's (tests)."""
    # Nested shells, eval and "!" aliases share the repositories' state: a switch inside one holds after it.
    simulated = {} if simulated is None else simulated

    def nested(text, where, nested_shell="bash"):
        """Check a nested command; a switch in it may have failed, so the branches before it stay candidates."""
        earlier = {key: list(names) for key, names in simulated.items()}
        reason = verdict(text, where, branch, config, depth + 1, simulated, nested_shell)
        for key, names in simulated.items():
            names += [name for name in earlier.get(key, [None]) if name not in names]
        return reason

    tainted = set()  # checkouts a command substitution switches: it runs at a point the guard does not order
    if depth < 3:
        # Command substitutions run too: `echo \`git push origin main\`` is checked like the push itself.
        for text in substitutions(strip_comments(strip_heredocs(command), shell), shell):
            state = {key: list(names) for key, names in simulated.items()}
            reason = verdict(text, cwd, branch, config, depth + 1, state, shell)
            if reason:
                return reason
            tainted |= {key for key in state if state[key] != simulated.get(key)}
    bodies = []
    strip_heredocs(command.replace("\r\n", "\n"), bodies)
    scripts = [body for prefix, body in bodies if runs_script(prefix, shell)]
    try:
        parsed = list(segments(command, shell))
    except ValueError:
        return REASONS["unparsed"] if re.search(r"\b(?:push|merges?|mergePullRequest)\b", command) else None
    here, subshells, pushed = cwd, [], []
    # checkout -> the branches it may be on: None stands for its branch before the command, "" for an unknown one.
    before = {}  # checkout -> every branch it was on during the switches since the last separator other than &&

    def move(where, target):
        key = checkout_of(where)
        existing = where
        while existing and not os.path.isdir(existing) and os.path.dirname(existing) != existing:
            existing = os.path.dirname(existing)
        if existing != where and git_output(existing, "rev-parse", "--show-toplevel"):
            # A folder an earlier command makes (mkdir t, git init child) sits in this checkout or is a repository
            # of its own: the guard cannot tell which, so the branch of the checkout around it becomes unknown.
            move(existing, "")
        # A later switch in an && chain may fail: the branch each earlier one reached stays a candidate.
        earlier = before.setdefault(key, [])
        earlier += [name for name in simulated.get(key, [None]) if name not in earlier]
        simulated[key] = [target]

    element = listed = (here, [])  # where the current pipeline element and and-or list started
    compounds = []  # (element, listed) where each open { }, if, for, while, until, select or case started
    for separator, segment in parsed:
        plain = separator.replace("(", "").replace(")", "")
        piped = plain in ("|", "|&")
        if shell != "powershell" and (piped or (plain[:1] == "&" and plain[:2] != "&&")):
            # bash runs a pipeline element and a background job in a subshell: a cd in it ends with it. The last
            # pipeline element keeps its cd (zsh runs it in place); PowerShell runs a whole pipeline in place.
            here, pushed = element if piped else listed
            pushed = list(pushed)
        for char in separator:
            if char == "(":
                subshells.append(here)
            elif char == ")" and subshells:
                here = subshells.pop()  # a cd inside ( ) ends with the subshell
        element = (here, list(pushed))
        if plain not in ("&&", "||", "|", "|&"):
            listed = element
        if separator.strip("()") != "&&":
            # This command also runs when an earlier switch failed: the branch before it stays a candidate.
            for key, earlier in before.items():
                simulated[key] = simulated[key] + [name for name in earlier if name not in simulated[key]]
            before.clear()
        for token in segment:
            # A compound command piped or put in the background runs in one subshell: a cd in it ends with it.
            if token in ("{", "if", "for", "while", "until", "select", "case"):
                compounds.append((element, listed))
            elif token in ("}", "fi", "done", "esac"):
                element, listed = compounds.pop() if compounds else (element, listed)
            elif token not in PREFIX_WORDS:
                break
        start = command_start(segment)
        if start >= len(segment):
            continue
        word, args = program(segment[start]), segment[start + 1:]
        if shell == "powershell":
            word = POWERSHELL_LOCATION.get(word, word)
        # When the wrapper runs no command the guard checks (env -S 'cmd'), read the wrapper's own options.
        moved_to, split = wrapper_options(segment if word in WRAPPERS else segment[:start])
        # xargs adds arguments that are only known when it runs.
        via_xargs = any(program(token) == "xargs" for token in segment[:start])
        if split and depth < 3:
            reason = nested(split, place(here, moved_to), shell)
            if reason:
                return reason
        if word in ("cd", "pushd", "popd", "set-location") and any(
                arg[:1] in ("+", "-") and arg.lower() not in LOCATION_OPTIONS and arg != "-" for arg in args):
            here = UNKNOWN_DIRECTORY  # options the guard does not follow (pushd -n, popd +1, -StackName, sl -Bogus)
        elif word == "pushd" and not args:
            if shell == "powershell":
                pushed.append(here)  # Push-Location alone saves the folder and stays
            elif pushed:
                here, pushed[-1] = pushed[-1], here  # bash's pushd alone swaps the two top folders
        elif word == "popd" or (word in ("cd", "set-location") and args == ["-"]):
            here = pushed.pop() if word == "popd" and pushed else UNKNOWN_DIRECTORY
        elif word in ("cd", "pushd", "set-location") and args:
            if word == "pushd":
                pushed.append(here)
            # Two folders (`cd a b`, `sl missing C:\topic`) make bash and PowerShell refuse the change.
            folders = [arg for arg in args if not arg.startswith("-")]
            here = place(here, args[-1]) if len(folders) <= 1 else UNKNOWN_DIRECTORY
        elif word == "git":
            directory, overrides, subcommand, rest = git_subcommand(args)
            # Configuration injected through the environment cannot be resolved here.
            environment_config = any(token.split("=", 1)[0].startswith("GIT_CONFIG") for token in segment[:start])
            # Another git directory has its own HEAD and configuration, which the guard does not read.
            other_git_dir = any(token.split("=", 1)[0] in ("GIT_DIR", "--git-dir")
                                for token in segment[:start] + args[:len(args) - len(rest)])
            where = place(place(here, moved_to), directory)
            read = with_overrides(config or git_config(where), overrides)
            seen = set()
            while subcommand and subcommand not in ("push", "switch", "checkout", "rebase", *seen):
                # An alias runs another git command (alias.p=push) or, after "!", a shell command with the arguments.
                seen.add(subcommand)
                alias = last(read(f"alias.{subcommand}"))
                if not alias:
                    break
                if alias.startswith("!"):
                    reason = depth < 3 and nested(f"{alias[1:]} {shlex.join(rest)}", where)
                    if reason:
                        return reason
                    break
                # An alias may start with git options that change no environment (alias.p='-p push'); git refuses
                # the others (-C, -c, --git-dir) in an alias.
                _, _, subcommand, words = git_subcommand(shlex.split(alias))
                rest = words + rest
            if subcommand == "send-pack" or (subcommand == "subtree" and "push" in rest):
                return REASONS["unresolved"]  # plumbing and subtree pushes name refs the guard does not resolve
            if via_xargs and subcommand == "push":
                return REASONS["unresolved"]
            if subcommand in ("switch", "checkout", "rebase"):
                moved = "" if via_xargs else switched_branch(subcommand, rest, where)
                if moved is not None:
                    move(where, moved)
            elif (subcommand == "branch" and any(arg in ("-m", "-M") or (len(arg) > 3 and "--move".startswith(arg))
                                                 or re.fullmatch(r"-[acCdDfilqrtv]*[mM][acCdDfilqrtvmM]*", arg)
                                                 for arg in rest)
                  or subcommand == "bisect" or (subcommand == "stash" and rest[:1] == ["branch"])
                  or (subcommand == "symbolic-ref" and len([arg for arg in rest if not arg.startswith("-")]) >= 2)):
                # A rename (git branch -M main), bisect, stash branch or a written HEAD may move the branch.
                move(where, "")
            elif subcommand == "worktree" and rest[:1] in (["add"], ["move"]):
                move(where, "")  # the new folder may sit inside this checkout and holds a branch of its own
                for arg in rest[1:]:
                    if not arg.startswith("-"):
                        move(place(where, arg), "")
            elif subcommand == "push":
                key = checkout_of(where)
                for candidate in [""] if other_git_dir or key in tainted else simulated.get(key, [None]):
                    def current(candidate=candidate, where=where):
                        return candidate if candidate is not None else branch or current_branch(where)
                    reason = check_push(rest, current, read, explicit_only=environment_config or other_git_dir)
                    if reason:
                        return reason
        elif word == "gh":
            if gh_words(args)[:2] == ["pr", "checkout"] or gh_words(args)[:1] == ["co"]:
                move(place(here, moved_to), "")  # the PR's branch, which may be anyone's
            reason = check_gh(args, command, via_xargs)
            if reason:
                return reason
        elif word in HTTP_CLIENTS:
            reason = check_http(args, word, command)
            if reason:
                return reason
        elif word in ("eval", "invoke-expression", "iex") and depth < 3:
            # eval and Invoke-Expression run their arguments, joined by spaces, as a command.
            text = " ".join(arg for arg in args if arg.lower() != "-command")
            reason = nested(text, here, shell)
            if reason:
                return reason
        elif word in SHELLS and depth < 3:
            # A nested shell (`bash -c "..."`, `pwsh -Command "..."`, `cmd /c ...`, `bash <<EOF`, `bash <<< "..."`,
            # `cat <<EOF | bash`) is checked like a top-level command. It starts where this command has moved to, with the same switches. cmd keeps
            # Windows paths as PowerShell does, so it is read like PowerShell.
            nested_shell = "powershell" if word in ("pwsh", "powershell", "cmd") else "bash"
            for index, arg in enumerate(args[:-1]):
                if word == "cmd" and arg.lower() in ("/c", "/k", "//c", "//k"):
                    script = " ".join(args[index + 1:])  # cmd runs the rest of its line
                elif arg == "<<<" or arg.lower() in SHELL_COMMAND_FLAGS or (
                        nested_shell == "bash" and SHELL_COMMAND_CLUSTER.fullmatch(arg)):
                    script = args[index + 1]
                else:
                    continue
                reason = nested(script, here, nested_shell)
                if reason:
                    return reason
                break
            else:
                # A shell reading a pipe may run any heredoc of the command (`cat <<EOF | bash`).
                for script in [body for _, body in bodies] if piped else scripts:
                    reason = nested(script, here, nested_shell)
                    if reason:
                        return reason
    return None


def mcp_reason(tool, tool_input):
    """MCP connector tools: no merges, and no file or branch write to main or, without a branch, the default branch."""
    if MERGE_TOOL.search(tool):
        return REASONS["merge"]
    if MCP_WRITE_TOOL.search(tool):
        branch = tool_input.get("branch")
        if not isinstance(branch, str) or branch.removeprefix("refs/heads/") in ("", "main"):
            return REASONS["main"]
    return None


def main():
    try:
        event = json.loads(sys.stdin.buffer.read().decode("utf-8"))
        if not isinstance(event, dict):
            raise ValueError("event is not an object")
        tool, tool_input, cwd = event.get("tool_name") or "", event.get("tool_input") or {}, event.get("cwd")
        if not isinstance(tool_input, dict):
            raise ValueError("tool_input is not an object")
        command = tool_input.get("command") or ""
        if not isinstance(tool, str) or not isinstance(command, str) or not isinstance(cwd, (str, type(None))):
            raise ValueError("unexpected field types")
    except (UnicodeDecodeError, ValueError):
        print(REASONS["input"], file=sys.stderr)
        return 2
    try:
        if tool.startswith("mcp__"):
            reason = mcp_reason(tool, tool_input)
        else:
            reason = verdict(command, cwd=cwd, shell="powershell" if tool == "PowerShell" else "bash")
    except Exception as error:  # a guard that cannot decide blocks
        print(f"Blocked: the command guard failed ({error.__class__.__name__}). Simplify the command or report "
              "the guard bug.", file=sys.stderr)
        return 2
    if reason:
        print(reason, file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
