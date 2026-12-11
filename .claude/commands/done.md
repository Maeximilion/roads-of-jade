Close out the current branch into a ready PR.

1. Scope: `git diff origin/main...HEAD --stat`. Every file belongs to the package's acceptance criteria and the README layout; no asset or dependency without its provenance record; no governance change mixed into implementation.
2. Checks on the exact head, actually run, with revision, command and outcome recorded:
   - `python -m unittest discover -s tests -p "test_*.py"`
   - `python automation/source_check.py HEAD`
   - Unreal changes: the Windows build and automation test command, or "outstanding" with that command.
3. Docs: update what the change affects (`docs/game.md`, probe or benchmark docs, README links, `CLAUDE.md` when a working rule changed).
4. Commit with Conventional Commits in English. No AI attribution lines; check `git log -1 --format=%B`.
5. Push the topic branch: `git push -u origin HEAD`. Fetch again and confirm the published head SHA.
6. Open the PR as ready for review against `main` (or the prerequisite branch of a stack). The body uses the headings of `.github/PULL_REQUEST_TEMPLATE.md`: What changed, Why, Verification (tested revision, commands, results, outstanding checks), Issue with exactly one line `Closes #<number>`. Where `gh pr create` is unavailable use `gh api repos/Maeximilion/roads-of-jade/pulls -f title=... -f head=... -f base=main -f body=...`.
7. Reviews (`docs/review.md`): check every finding against the code. Confirmed: fix with a test and push (the head moves, so checks and review run again). Wrong or outdated: answer in its thread with evidence.
7a. PRs without a package (`docs/gates.md`): a design-lane PR (only `docs/design/`, `docs/content-research.md`, `docs/provenance/`, `art-source/` and the art, audio, character, environment, map and VFX folders under `game/Content/RoadsOfJade/`, plus a map's World Partition packages) needs no package and no comment, only a provenance record that names every changed asset by its full path in backticks; Blueprint, data, AI and input assets (`docs/gates.md`) still need a package; omit the `Closes` line. A PR that also touches tooling (`CLAUDE.md`, `.claude/`, `tests/test_claude_hooks.py`, `.gitignore`) needs the owner's comment `Exception <base SHA> <head SHA>` after the final push, followed by a re-run of the failed `policy-check` job. Never post that comment yourself.
8. Merge only when every condition of `CLAUDE.md` ("Merging") holds on the current head, with `gh pr merge <n> --merge --match-head-commit <full head SHA>`, then fetch and fast-forward the local `main`. For a package PR, record its acceptance next as `CLAUDE.md` "Owner input" describes, and once the whole gate is recorded prepare the gate acceptance (`/gate`). Otherwise do not merge: report the PR number, head SHA, check state and open findings.
