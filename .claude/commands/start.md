Session start for Roads of Jade. Change nothing in this command.

1. The SessionStart hook already printed the gate state, the main sync result and today's agent limit. If the sync line says "warning" on the owner's machine (local changes, unpublished commits on `main`), report it first and fix it with the owner before other work. In a cloud session "No checkout of main was found" is expected.
2. `git status -sb`. Report leftovers in one line each (uncommitted files, a stash, a local branch whose remote is gone); never stash, reset or delete them without the owner's word.
3. Gate state from `governance/gates.json`:
   - `running`: list the eligible packages with title and issue number from `governance/issues.json`, and their `dependencies`; a dependency counts as done when `governance/project.json` has `evidence.<id>.accepted`.
   - `paused`: name the completed gates and `resume_target` (or `suspended_gate`). Say that no implementation PR can pass `policy-check` until the owner resumes the gate with a governance change and an `Activate <gate> <base SHA> <head SHA>` comment (`docs/gates.md`). Offer work that needs no repository change (design in chat or as an artifact, `/content`) or a governance draft the owner asks for.
4. Open PRs: `gh api 'repos/Maeximilion/roads-of-jade/pulls?state=open&per_page=100' --jq '.[] | [.number, .head.ref, .title] | @tsv'`. Name any that wait for review triage or the owner.
5. Summarize in at most six lines: completed gates, active or next gate, open PRs, blockers.
6. Suggest one to three next steps (ready packages, or owner decisions that unblock the next gate), mark one as the recommendation with one sentence why, and name its model and effort from `CLAUDE.md` "Model routing".
7. Wait for the owner's choice.
