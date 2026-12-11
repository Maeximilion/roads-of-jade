# Gate states

The [gate policy](../governance/gates.json) on main controls which work packages can enter the repository. Each package in the [issue registry](../governance/issues.json) belongs to one gate. The project board displays the resulting status. Closing an issue or reaching a milestone date does not change the active gate.

| State | Active gate | Permitted work |
|---|---|---|
| Running | The first unfinished gate | At least one listed package in that gate |
| Paused during a gate | None | An owner-authorized change to resume the suspended gate |
| Paused after acceptance | None | Only when the owner chose a pause: an owner-authorized change to activate the immediate successor |
| Completed | None | No further transitions |

Pause G04 before acceptance and the policy records `suspended_gate: G04`. When the owner accepts G08 and pauses, the completed history includes G08 and `resume_target` points to G09. In both cases the work list is empty until a separate activation. The owner can also end the project after accepting a gate. G11 has no successor.

Record a change to the running policy in `governance/decision.json` with the owner, gate, date and a reference to the decision. Use `package_authorized` to change eligible packages within the same gate, `paused` to suspend an unfinished gate, and `accepted` to accept a gate. Keep these decisions in a separate governance PR from the implementation they assess.

To resume, the owner identifies the target and the exact revisions in a comment on the governance PR using `Activate <gate> <base SHA> <head SHA>`. The guard and review preparation check the owner, revisions and allowed files. Refresh the authorization when either revision changes. A merge of a green implementation PR does not grant product acceptance or activate its successor.

## Design lane: ideas, design, art, sound and maps are never blocked

The gates control programming. Design never waits for a gate (owner decision of 2026-12-10). A PR that changes only these paths passes `policy-check` in every project state, without a package and without a comment:

- `docs/design/` for design documents (systems, lore, sound concepts, map and level layouts) and `docs/content-research.md`
- `docs/provenance/` for provenance records
- `art-source/` for editable originals (models, textures, audio sources, concept art)
- `game/Content/RoadsOfJade/Art/`, `Audio/`, `Characters/`, `Environment/`, `Maps/` and `VFX/` for imported engine assets and maps
- `game/Content/__ExternalActors__/RoadsOfJade/Maps/` and `game/Content/__ExternalObjects__/RoadsOfJade/Maps/` for the per-actor packages of World Partition maps

Every added or modified file under `art-source/` or `game/Content/` must be named by its full path, quoted in backticks, in a record under `docs/provenance/` in the same revision, in every PR including packaged work; the check refuses the PR otherwise. The procedure `docs/provenance/README.md` is no record. External material still needs the owner-reviewed source register first (`docs/provenance/README.md`). Gameplay logic and data stay behind the gates even inside these folders: an engine asset named with a Blueprint-family, data, AI or input prefix (`BP_`, `BPI_`, `BPF_`, `BPML_`, `WBP_`, `ABP_`, `GA_`, `GE_`, `EUW_`, `EUB_`, `DT_`, `DA_`, `CT_`, `BT_`, `BB_`, `ST_`, `IA_`, `IMC_`) or a non-map `.uasset` whose content defines its own Blueprint class (a generated class named `<asset name>_C` or its class default object `Default__<asset name>_C`; art that only references a Blueprint, such as an animation with a notify, stays design) or names a data table, curve table, behavior tree, blackboard, state tree, input action or input mapping context leaves the design lane and needs a gate package. Art may use C++ classes of the game module (a notify, asset user data), so the content scan does not treat the module as logic; a data asset of a game class is recognised by its `DA_` name or the `Data/` folder. So do a non-map `.uasset` stored as a Git LFS pointer and any symlink or submodule (added, changed or removed, in any folder), because the check cannot read their content. Prefixes, the `.uasset` suffix and the `art-source/` and `game/Content/` folders of the provenance check match regardless of case. Maps count as design (owner decision); keep gameplay rules out of level scripts. A World Partition map's actor and object packages count as part of the map: the record that names `game/Content/RoadsOfJade/Maps/<map>.umap` covers the packages under `<map>/` in both external folders, and their content is not scanned for the data, AI and input classes above, so a placed Blueprint actor stays level design. The name prefix check (every prefix above), the own Blueprint class check and the Git LFS check still apply to them. Gameplay data (`game/Content/RoadsOfJade/Data/`), UI widgets, C++ under `game/Source/`, configuration under `game/Config/`, automation, workflows and governance stay behind the gates.

Known limits: the provenance check matches paths, not meaning. A note that names a path to reject it still counts as its record, so review judges whether a record approves an asset. World Partition actor and object packages are not scanned for data, AI and input classes, so such an asset saved under those folders with a name outside the prefixes above is not recognised; the editor saves only placed actors there. The Blueprint scan reads the stored blob and expects the class name the editor derives from the file name, so a Blueprint renamed outside the editor or stored through a clean filter other than Git LFS (for example compressed) is recognised only by its name prefix.

## Owner exception lane for tooling

Some work belongs to no gate package and is no design work: the Claude Code working setup (`CLAUDE.md`, `.claude/`, `tests/test_claude_hooks.py`) and the source register `governance/source-policy.json`, so the owner can approve external art, sound and fonts in any project state. A PR that changes only these paths, optionally together with design-lane paths and `.gitignore`, passes `policy-check` in any project state when the owner comments `Exception <base SHA> <head SHA>` on it, with the PR's exact base and head revisions. A symlink or submodule stays refused in this lane too, even under `.claude/`, because the check cannot read its content; it needs a gate package. Game code, the other governance files, automation, workflows and other docs stay outside the lane and follow the gate rules.

The comment binds to one revision pair: after a new push, or when the base moves, the owner comments again. PR validation does not run on comments, so re-run the failed `policy-check` job or edit the PR description afterwards. Both lanes only satisfy the CI policy check. Neither makes a PR eligible for the automatic paid review (`automation/review.py` keeps the gate rules), so Codex reviews such PRs and a paid review stays a manual owner decision.

## Why the project shows "paused" between gates

Accepting a gate and activating the next one are separate owner decisions (`automation/gate.py`, "Accept and activate in separate owner decisions"). After an acceptance the policy therefore reads `paused` with `resume_target` set to the next gate until the owner activates it. It is a waiting state for programming, not a stop: the design lane stays open throughout.

G01 originally ran under a limited repository-setup exception. The [G00 owner decision](https://github.com/Maeximilion/roads-of-jade/issues/7) and [its import into main](https://github.com/Maeximilion/roads-of-jade/pull/87) document the transition to the regular sequence.
