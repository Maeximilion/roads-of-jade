# Character body types: Adam and Eve, then presets

Status: owner decision in chat on 2026-12-11. The preset work itself is later design work and has no gate package yet.

## Decision

1. **Two base models first.** The project builds one male and one female character model (the Huayin pair in [draft PR #147](https://github.com/Maeximilion/roads-of-jade/pull/147)). Nothing in the current model work has to be adapted to body type presets.
2. **Names of the base body types.** Once the two models look right and meet the quality bar, they become the template body types: **Adam** for the male model, **Eve** for the female model.
3. **Body type presets come later.** The character creator gets presets derived from Adam and Eve. This work starts only when the design is much further along.
4. **Female presets:** five body shapes, each derived from Eve:
   - Hourglass
   - Apple
   - Inverted triangle
   - Pear
   - Rectangle
5. **Male presets:** a matching set derived from Adam. The owner has not yet named them. Candidates to propose when the work starts: Trapezoid, Inverted triangle, Rectangle, Triangle and Oval.

## Constraints for the later preset work

- A preset changes appearance only. Collision capsule, hitboxes, animation timing and the readability of a job role stay the same for every preset (hard rule 3 in `CLAUDE.md`, cosmetic safety spec in `docs/content-research.md`).
- Presets share Adam's or Eve's skeleton and topology, so clothing, armor and animations fit every preset without separate meshes per preset. Morph targets or corrective blend shapes are the expected method. Mesh merge drops morph targets, so distant characters may use a baked mesh per preset; measure the cost on target hardware (`docs/content-research.md`, "Technical pipeline in UE5").
- The appearance record stores a stable preset ID and never a display name. The server validates it like every other appearance field (MMO-G03-02, #23).
- Every preset is directed and reviewed, not generated in bulk (hard rule 7), and its sources are recorded under `docs/provenance/`.

## Open points

- The male preset set and its names.
- Whether presets also allow fine sliders within each shape, and their limits.
- The package that delivers the character creator. It has none today; `docs/content-research.md` places the editor after G08 with its own estimate.
