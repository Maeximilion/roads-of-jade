---
paths:
  - "game/**"
---

# Unreal C++ and game content

Loads when a file under `game/` is read or edited.

- Game code starts only for a package of the active gate (`CLAUDE.md` hard rule 1).
- English identifiers in C++ and Blueprints; player-facing text only through Unreal localization tables, never hard-coded strings.
- The server decides visibility, combat outcomes, cargo, currency and item ownership. Client code sends commands and renders results; validate every command on the server and test at least one rejected command (pattern: `ZoneCommandStateTests.cpp`).
- Keep pure rules in plain C++ types that run without a world (pattern: `CharacterRules`, `ZoneCommandState`) so automation tests can cover them; server-only rules move to the planned `RoadsOfJadeServer` module.
- Origin data and job data stay separate (`CharacterProfile`, MMO-G02-05). Cosmetic appearance stays separate from gameplay stats: a cosmetic ID changes how a character, mount or caravan looks, never its silhouette class, hitbox, detection or role readability.
- Replicate stable IDs and values, not display strings or meshes.
- No asset enters `game/Content/` without its provenance record (`docs/provenance/README.md`); editable originals go to `art-source/`.
- Builds and automation tests run on Windows. In a Linux or cloud session, write the tests and record the run as outstanding with its command.
