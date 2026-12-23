---
name: "source-command-done"
description: "Migrated source command `done`"
---

# source-command-done

Use this skill when the user asks to run the migrated source command `done`.

## Command Template

Close out the current branch into a ready PR.

1. Scope: `git diff origin/main...HEAD --stat`. Every file belongs to the package's acceptance criteria and the README layout; no asset or dependency without its provenance record; no governance change mixed into implementation. A package acceptance record PR (`AGENTS.md` "Owner input") changes only `governance/project.json`.
2. Checks on the exact head, actually run, with revision, command and outcome recorded:
   - `python -m unittest discover -s tests -p "test_*.py"`
   - `python automation/source_check.py HEAD`
   - Unreal changes: the Windows build and automation test command, or "outstanding" with that command.
3. Docs: update what the change affects (`docs/game.md`, probe or benchmark docs, README links, `AGENTS.md` when a working rule changed).
4. Commit with Conventional Commits in English. No AI attribution lines; check `git log -1 --format=%B`.
5. Push the topic branch: `git push -u origin HEAD`. Fetch again and confirm the published head SHA.
6. Open the PR as ready for review against `main` (or the prerequisite branch of a stack). The body uses the headings of `.github/PULL_REQUEST_TEMPLATE.md`: What changed, Why, Verification (tested revision, commands, results, outstanding checks), Issue with exactly one line `Closes #<number>`. Where `gh pr create` is unavailable use `gh api repos/Maeximilion/roads-of-jade/pulls -f title=... -f head=... -f base=main -f body=...`.
6a. Metadata (`AGENTS.md` "Git"): `gh pr edit <n> --add-assignee Maeximilion --add-label "<issue labels without status:>" --milestone "<issue milestone>" --add-project "Roads of Jade"`; the `Closes` line sets Development. Confirm with `gh pr view <n> --json assignees,labels,milestone,projectItems,closingIssuesReferences`.
7. Reviews (`docs/review.md`): check every finding against the code. Confirmed: fix with a test and push (the head moves, so checks and review run again). Wrong or outdated: answer in its thread with evidence.
7a. PRs without a package (`docs/gates.md`): a design-lane PR (only `docs/design/`, `docs/content-research.md`, `docs/provenance/`, `art-source/` and the art, audio, character, environment, map and VFX folders under `game/Content/RoadsOfJade/`, plus a map's World Partition packages) needs no package and no comment, only a provenance record that names every changed asset by its full path in backticks; Blueprint, data, AI and input assets (`docs/gates.md`) still need a package; omit the `Closes` line. A PR that touches anything outside `game/` and `governance/` (tooling, automation, tests, workflows, docs other than the design lane) needs the owner's comment `Exception <base SHA> <head SHA>` after the final push, followed by a re-run of the failed `policy-check` job. Never post that comment yourself.
7b. Clean up (`AGENTS.md` section 11): delete what this work replaced or made useless outside the repository, keep what that section protects, and name in the report the final state, the working copy, what was deleted and the space it freed.
8. Merge only when every condition of `AGENTS.md` ("Merging") holds on the current head, with `gh pr merge <n> --merge --match-head-commit <full head SHA>`, then fetch and fast-forward the local `main`. For a package PR, record its acceptance next as `AGENTS.md` "Owner input" describes, and once the whole gate is recorded prepare the gate acceptance (`/gate`). Otherwise do not merge: report the PR number, head SHA, check state and open findings.
