---
paths:
  - "automation/**"
  - "tests/**"
  - ".github/**"
  - ".githooks/**"
  - ".claude/hooks/**"
---

# Automation, CI and hooks

Loads when automation, tests, workflows or hooks are read or edited.

- Python 3.11+ standard library only, unless a dependency passed the provenance procedure.
- Tests use synthetic data and make no network requests; every script in `automation/` and every hook in `.claude/hooks/` has a test in `tests/`.
- Gate, review, budget and sync code guards authority and money: route it to Opus `high` (`CLAUDE.md` "Model routing") and test the refusal paths, not only the happy path.
- Workflows keep actions pinned to full commit SHAs, least-privilege `permissions`, and never run candidate code with secrets (see `pr-validation.yml`).
- Review ledger, provider evidence and budget figures stay in the private ledger repository (`docs/review.md`).
- Hooks never block a session on their own failure: a broken session start hook prints a line and exits 0; only the command guard blocks, with exit code 2 and a reason.
