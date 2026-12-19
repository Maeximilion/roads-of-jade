# Combat test arena (placeholder)

Part 2 of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) builds a first combat HUD in C++ and a plain local arena to play one fight with it. The HUD follows the template of 2026-12-15; the [current template](design/combat-hud.md) of 2026-12-19 replaced it and is not built yet. **The arena is a placeholder for judging feel and readability.** Ground, player and enemy are engine primitives (a plane, a cylinder and a box); there are no models, no imported assets, no animation, no effects and no sound. The HUD draws boxes, lines and text; its icons are short words. None of this is art and none of it is final.

## Start

Build the editor once as in [target combat](target-combat.md#reproduce-the-checks) and set `$engine` as described there. Then, from the repository root in PowerShell:

```powershell
& (Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor.exe') (Resolve-Path 'game/RoadsOfJade.uproject').Path '/Engine/Maps/Entry?game=/Script/RoadsOfJade.CombatArenaMode' -game -windowed -ResX=1920 -ResY=1080
```

Close the window to end. Slot content, page, the own bar's position and options and the HUD size are saved to `game/Saved/CombatArena/ActionBars.json` (untracked); delete the file to get the first layout back. A damaged file is reset part by part and the log names it.

## Controls

| Input | Action |
| --- | --- |
| 1 to 0 | Use the slot of the shown main page |
| Alt with 1 to 0 | Use the slot of the own bar |
| F1 to F4, or the page buttons | Show page 1 to 4 of the main bar |
| Tab | Unleash (sends `Unleash`; the server decides) |
| K | Open or close the ability window |
| W, A, S, D | Walk (placeholder movement; a walk interrupts a cast, as the rules say) |
| Left click on a slot | Use it; moving more than 6 pixels starts a drag instead |
| Drag between slots | Swap, also between both bars; from the ability window it replaces |
| Drag beside the bars | Empty the slot |
| Grip of the own bar | Drag the bar; the arrow folds it, the circle opens its options |

The own bar's options are orientation, lines, size (80, 100, 120%), transparent, lock slots, lock bar and the HUD size (100 or 125%). Lock slots covers both bars and the ability window.

## What the arena does for you

- The player is a level 12 China character with the hengdao, Fire and Ice: `HengdaoCut`, `RisingSlash`, `HengdaoGuard`, `FireBolt`, `FrostGuard`, three kinds of potion and sitting.
- The opponent is always the Unique Ershu at level 12, so it has a skill (`ErshuGlideStrike`) and a kill fills the whole cord. The skill is drawn at random, on average on every fourth attack: it can come twice in a row or not at all in a short fight. Five seconds after a kill a fresh one appears; a defeat restarts the fight after five seconds and keeps the orbs.
- The arena selects each new opponent as the target, at any distance. Target keys and clicking an enemy are not part of this placeholder.
- One `FCombatEncounter` runs in the game mode, which is the authority. The controller sends content IDs through server calls, the game mode decides them and a refused command comes back with its reason. The HUD reads the encounter directly, which only works where the authority runs (here: one local process).

## Check run

`-RojArenaCheck=<folder>` plays a short scripted fight (fire bolt, then cuts, a guard against the skill, the unleashing), opens both windows, switches to the 125% HUD with a horizontal own bar on page F2, saves 31 screenshots with the HUD to the folder and quits. It always plays the same seeded fight, with a basic strike first and then skills in a row; a normal start draws a new one. Add `-RenderOffscreen` to run it without a window. It changes nothing in the saved bars.

## Tests

The bar model and the route from slot content to a command (`ActionBars.h`) run without a world. Run them like the [combat signal tests](combat-signals.md#reproduce-the-checks) with the filter `RoadsOfJade.ActionBars`; six tests are expected. `AssignSwapClear`, `Locks` and `Pages` cover filling, swapping between bars, clearing, both locks and a drag that keeps its source across a page change. `OwnBarPlacement` drags the own bar past every edge and grows it, and it stays inside the screen. `SaveAndLoad` round-trips the saved file and feeds it damaged text, unknown content and out-of-range or mistyped fields. `UseContent` sends sitting, standing, a refused potion, an unknown ID and an unknown caster to the encounter.

The arena's own rule, the target selection at any distance, is covered by `RoadsOfJade.CombatArena.OpponentSelected`.

## Open

- Real icons, frames, typeface, animation, effects, sound and the effect levels (own, group, others).
- The readability tests with people of the acceptance criteria: 1080p low, 1440p with the larger HUD, without colour, with reduced volume.
- Network wiring: replicating the encounter state to a remote client, so the HUD runs on a client that is not the authority.
- Where bars and options are stored per character (G04), more than one own bar, rebinding, the focus rules for chat and menus, controller support.
- German and Polish texts: the HUD texts are localizable (`RoadsOfJadeHud` namespace) but not gathered or translated yet.
- Not yet built: Space to jump, Ctrl to crouch, the return scroll in the ability window, a round cooldown sweep (the placeholder shrinks a dark box), the shockwave and transformation of the unleashing.
- The focus bar adds the server's regeneration rule between two commands, as the next command would; it shows no value the rules do not give.
