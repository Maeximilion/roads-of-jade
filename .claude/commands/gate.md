Gate evidence check for $ARGUMENTS (for example G03). Read-only unless the owner asks for the governance draft in step 5.

1. Packages: all entries of `governance/issues.json` with `gate` $ARGUMENTS. For each: issue state (`gh api repos/Maeximilion/roads-of-jade/issues/<number> --jq '{state, title}'`), its acceptance criteria, `evidence` in `governance/project.json`, and the merged PRs and docs that prove the criteria.
2. Deliverable: the gate's row in `docs/roadmap.md` and any measurable target there (for G02 the P95 frame-time targets). Name the recorded run on `main` for each number, or say it is missing.
3. Give the owner a table in German: package | evidence | missing. Then the open risks.
4. Offer the saved workflow `gate-review` (`.claude/workflows/gate-review.js`, read-only, a skeptic per lens) in one line; run it only on the owner's word.
5. Acceptance and activation are the owner's (`docs/gates.md`). Only when the owner asks: draft `governance/decision.json` and `governance/gates.json` as a separate governance PR, leaving the owner's record link, date and `Activate` comment to the owner. Never write an owner decision yourself.
