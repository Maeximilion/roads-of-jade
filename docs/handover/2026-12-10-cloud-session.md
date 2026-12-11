# Handover: cloud session of 2026-12-10

This file carries the state of a long cloud session to a new local session. It lives on a draft PR that is not meant to merge; close the draft once the local session has taken the work over. The bypass-hunt findings are in `2026-12-10-pr150-findings.md` next to this file.

## Paste block for the new session

```
Handover: Roads of Jade
Route: claude-opus-5-5 high (automation and hooks guard authority and money; content design)
Package: none (repository tooling and design: PR #150), then G03 packages
Branch: ccr-12800635-0v6z0q at 2f9b9e3, PR #150 (open); handover on the draft PR of branch claude/handover-2026-12-10
Work branch: ccr-12800635-0v6z0q (the head of PR #150). Get it with "git fetch origin" and "git switch ccr-12800635-0v6z0q" (tracks origin/ccr-12800635-0v6z0q). Commit and push only there, plain push, never force. Read claude/handover-2026-12-10 but never commit on it. Work after #150 has merged starts on a new dev-claude/<topic> branch from origin/main.
Gate state: running G03 (PR #151 merged 2026-12-10, eligible MMO-G03-01 to MMO-G03-07)
Done: Claude Code setup, design and exception lanes, acceptance-starts-next-gate, content research parts 1 to 3, G03 activation; 170 tests and source_check pass on 2f9b9e3; every Codex and Graphify thread on #150 resolved except two Codex threads on 2f9b9e3 (open work step 1)
Open: 1. fix the confirmed bypass-hunt findings on #150 (high first), 2. implement the owner's merge rule (Claude merges clean PRs), 3. /ponytail-review of the #150 diff, 4. owner bypass-merges #150, 5. content topics and G03 packages
Next step: read docs/handover/2026-12-10-cloud-session.md and docs/handover/2026-12-10-pr150-findings.md on the handover draft PR, then fix GATE-DESIGN-01 with a test
Owner decisions pending: the open questions of docs/content-research.md (F1 to F27, part 2, part 3); whether to enable Ponytail in the project settings
Do not: expect policy-check to pass on #150 before it lands (the base gate.py lacks the lanes); write Activate or Exception comments; merge #150 (it needs the owner's bypass)
```

## State at handover

- **PR #150** (branch `ccr-12800635-0v6z0q`): Claude Code setup (`CLAUDE.md`, `.claude/`, `tests/test_claude_hooks.py`), the gate changes (design lane, owner exception lane, acceptance starts the next gate) in `automation/gate.py`, `tests/test_gate.py`, `docs/gates.md`, and `docs/content-research.md` parts 1 to 3. Head and checks: see "Values" below. `policy-check` fails by design: GitHub runs the base revision's `automation/gate.py`, which has no lanes yet. All review threads are resolved except the two Codex threads on 2f9b9e3 listed under open work step 1. Codex reviewed 1882033 with no findings; 2f9b9e3 adds only the standing section of part 3 and the owner's karma idea to `docs/content-research.md`, and its Codex review was still running at handover.
- **PR #151** merged by the owner at 21:54 UTC: `governance/gates.json` on `main` is `running`, `active_gate` G03, eligible MMO-G03-01 to MMO-G03-07.
- **Ruleset "Protect main"** (read 2026-12-10): pull request required, merge commits only, review threads must be resolved, required checks `policy-check` and `automation-tests` with strict up-to-date branches, no bypass actors. Branches are deleted after merge.
- **German catalog page** for the owner: a private claude.ai artifact the owner has the link to; it mirrors `docs/content-research.md` in German. The German sources stayed in the cloud session; the repository holds the English text only (`CLAUDE.md`: everything written to the repository is English).

## Branches

| Branch | Role | What to do |
|---|---|---|
| `ccr-12800635-0v6z0q` | Head of PR #150; the cloud session's branch | The local session's work branch until #150 merges: `git fetch origin`, `git switch ccr-12800635-0v6z0q` (creates a local branch that tracks `origin/ccr-12800635-0v6z0q`), then commit and push there with a plain `git push`. Never force-push it once the owner starts the bypass merge. If a push is rejected because the remote moved, `git fetch origin ccr-12800635-0v6z0q` and `git merge --no-edit FETCH_HEAD`, then push again. |
| `claude/handover-2026-12-10` | Head of draft PR #152 | Read only: `git show origin/claude/handover-2026-12-10:docs/handover/<file>`. Close #152 once the work is taken over. |
| `main` | Protected; G03 running since #151 | Never commit or push on it. Keep the local `main` fast-forwarded (`AGENTS.md`). |
| `dev-claude/<topic>` | New work after #150 has merged | Branch from current `origin/main` (`CONTRIBUTING.md`), one package or design topic per branch and PR, for example `dev-claude/g03-01-...` for `/task MMO-G03-01` or `dev-claude/content-estates` for the next content topic. GitHub deletes `ccr-12800635-0v6z0q` after #150 merges. |

## Owner decisions and instructions from this session

Recorded in the repository already:

- Content decisions 1 to 8 in `docs/content-research.md` ("Owner decisions so far").
- Design is never blocked; only programming is gated: the design lane (`docs/gates.md`, `CLAUDE.md` hard rule 1).
- Tooling lands through the owner exception lane with the comment `Exception <base SHA> <head SHA>`.
- No pause: the acceptance of a gate may start the next gate in the same decision (`docs/gates.md`); G03 was started with all seven packages.
- Hook trust: keep the project hooks with the documented trust rule (`CLAUDE.md` conventions, PR #150 description).

New in this session and not yet in the repository:

1. **Claude merges clean PRs** (owner, 2026-12-10, in chat: "Ich möchte dass du es machst wenn die PRs clean sind also reviewed und fixed"). Proposed conditions, to be written into `CLAUDE.md` and `AGENTS.md` and enforced by the command guard, following the owner's Maex-Voice-Agent `merge_gate.sh`:
   - `policy-check` and `automation-tests` green on the exact head;
   - the Codex review of that head finished with no open finding, every review thread resolved, `mergeable_state` clean;
   - the merge runs only as `gh pr merge <n> --merge --match-head-commit <full head SHA>`;
   - never with a ruleset bypass; a governance PR only after the owner's `Activate` comment for that head.
   Today `CLAUDE.md` ("Merging", "Never") and `.claude/hooks/command_guard.py` forbid every merge by Claude; change both in #150, because #150 lands through the owner's bypass anyway and `AGENTS.md` lies outside the exception lane.
2. **Karma model, recorded as the owner's idea, not a decision** (owner chose "only as an idea"): job PvP (Thief against Trader on a run, Hunter against Thief) costs no karma because the job is consent; forced PvP only with a modifier key and click; the flag starts with the first damage dealt and expires while no further player is attacked; a kill extends it; below 0 karma the flag is permanent. Claude's suggested additions: self-defence and attacks on flagged players stay free; no forced attacks on characters under level 30 (or a heavy karma cost); a larger cost for killing much lower levels; recovery through time, PvE and quests, never through standing points; the threshold (0 or a small buffer) is open. It is added to the standing section of part 3 in `docs/content-research.md`.
3. **Closed questions** with `AskUserQuestion` are welcome again (the owner answered several in the evening of 2026-12-10).
4. **Local work from now on**: the owner continues on the Windows machine. Ponytail is a user-level plugin there.

## Open work, in order

1. **Bypass-hunt findings on #150** (`2026-12-10-pr150-findings.md`): 41 confirmed, 5 high. Fix each with a test that fails without the fix, run the full suite and `python automation/source_check.py HEAD`, push, answer nothing on GitHub unless a thread exists. High first: GATE-DESIGN-01 (gameplay data, AI and input assets in design folders), GATE-DESIGN-02 (World Partition external actors), CG-01 (`#` hides later lines), SS-01 and CMD-01 (paused-state texts omit the design lane). Then the medium ones; the low ones need deliberate evasion and can be documented instead of fixed where a fix would be large.
   Two open Codex threads on #150 (head 2f9b9e3) belong to this step and stay unresolved until the fix lands: `automation/gate.py` reads `docs/provenance/README.md` as a record and matches substrings, so the README's example path `art-source/props/cargo-case.blend` passes (same as GATE-PROV-02; exclude the README and match whole backtick tokens), and `.claude/commands/start.md` step 3 and `.claude/commands/task.md` step 1 read governance from the working tree instead of `origin/main` (read them with `git show origin/main:<path>` after `git fetch origin`, as the session start hook does). Answer each thread with the fix and resolve it.
2. **Merge rule** (decision 1 above): `CLAUDE.md`, `AGENTS.md`, `.claude/hooks/command_guard.py` and `tests/test_claude_hooks.py`.
3. **`/ponytail-review`** of the #150 diff in the local session, triaged like any review.
4. **Owner merges #150 with a one-time bypass**: Settings, Rules, Rulesets, "Protect main", Bypass list, Add bypass, Repository admin, mode "For pull requests only", Save; on #150 tick "Merge without waiting for requirements to be met (bypass rules)", Merge pull request, Confirm; then remove the bypass entry and Save. After that design PRs pass on their own and tooling PRs pass with the owner's `Exception` comment.
5. **Content**, one topic at a time (decision 8): estates, housing, fortresses, quality and unstuck, sound; the 28 open questions of the Shadow Sovereign section and the open questions of the standing section in part 3.
6. **G03 packages** MMO-G03-01 to MMO-G03-07 are eligible: `/task MMO-G03-xx`. Read `docs/content-research.md` section 12 for requirements that belong into G03 now (for example appearance separate from equipment in MMO-G03-02, conditional event loot rows in MMO-G03-04).

## Ponytail

- Ponytail (github.com/DietrichGebert/ponytail, MIT) is a Claude Code plugin: `/ponytail-review`, `/ponytail-audit`, the band above the prompt and a local task board. It is enabled in the owner's user-level `~/.claude/settings.json`, so it was missing in the cloud session.
- The board is a local page that fills itself: after each turn of a local Claude Code session the plugin writes `~/.config/ponytail/band/<project>.csv`. Roads of Jade appears after the first turn of a local session in the repository folder; `/ponytail band import` adds earlier local sessions. The band does not show in cloud sessions (plugin README).
- Enabling it for every session of this repository (project `.claude/settings.json`, `enabledPlugins` and `extraKnownMarketplaces`) is not documented by the plugin and would run third-party hooks in every session; ask the owner before adding it.

## Do not

- Expect `policy-check` to pass on #150, or try to make it pass: it lands only through the owner's bypass.
- Write `Activate` or `Exception` comments, or owner decisions into `governance/`.
- Merge #150 yourself; it needs the bypass. Until the merge rule is implemented, `CLAUDE.md` still forbids merges by Claude.
- Rebase or force-push #150 after the owner starts the bypass merge.
- Claim Unreal checks in a Linux session; they run on the owner's Windows machine.

## Values

- PR #150 head: 2f9b9e3f5d5628f76f5bbcc8cdd1a23fc8afe1f3
- Handover: draft PR of branch `claude/handover-2026-12-10` (this file)
