---
paths:
  - "governance/**"
  - "docs/gates.md"
  - "docs/roadmap.md"
---

# Governance and gate files

Loads when a governance file, `docs/gates.md` or `docs/roadmap.md` is read or edited.

- These files hold the owner's authority. Change them only when the owner asks, and then only as a draft in a separate governance PR (`docs/gates.md`): implementation never rides in the same PR.
- Never write an owner decision, acceptance date, record link or `Activate` comment yourself. Leave placeholders the owner fills, and say so in the PR.
- `decision.json` takes `package_authorized`, `paused` or `accepted` exactly as `docs/gates.md` describes; `automation/gate.py` enforces the rest.
- After any change run `python -m unittest tests/test_gate.py tests/test_project_sync.py` and keep `governance/issues.json` consistent with the GitHub issues (IDs, numbers, dependencies, labels, milestones).
- Proposed new packages (for example from `docs/content-research.md`) stay proposals in docs or chat until the owner registers them.
