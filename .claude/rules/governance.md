---
paths:
  - "governance/**"
  - "docs/gates.md"
  - "docs/roadmap.md"
---

# Governance and gate files

Loads when a governance file, `docs/gates.md` or `docs/roadmap.md` is read or edited.

- These files hold the owner's authority. Change them only when the owner asks or as `CLAUDE.md` "Owner input" describes (package acceptance records, the gate acceptance draft), always on a separate branch (`docs/gates.md`): implementation never rides in the same PR.
- `automation/gate.py` accepts a change to `gates.json`, `issues.json` or `decision.json` only when the owner opened the PR and the owner's `Activate <gate> <base SHA> <head SHA>` comment names its exact revisions, in every project state; a package acceptance record in `project.json` needs neither. Push the draft branch and let the owner open the PR (unless `gh api user --jq .login` is the owner); push nothing after the `Activate` comment.
- Never write an `Activate` or `Exception` comment yourself. Owner decisions, acceptance dates and record links enter `governance/` only as `CLAUDE.md` "Owner input" describes: a package acceptance record after the package's clean merge, or the gate acceptance draft that the owner's `Activate` comment confirms.
- `decision.json` takes `package_authorized`, `paused` or `accepted` exactly as `docs/gates.md` describes; `automation/gate.py` enforces the rest.
- After any change run `python -m unittest tests/test_gate.py tests/test_project_sync.py` and keep `governance/issues.json` consistent with the GitHub issues (IDs, numbers, dependencies, labels, milestones).
- Proposed new packages (for example from `docs/content-research.md`) stay proposals in docs or chat until the owner registers them.
