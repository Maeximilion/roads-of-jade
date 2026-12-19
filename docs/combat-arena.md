# Combat test arena (placeholder)

Part 2 of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) builds a first combat HUD in C++ and a plain local arena to play one fight with it. The HUD follows the combat part of the [template](design/combat-hud.md) of 2026-12-19. **The arena is a placeholder for judging feel and readability.** Ground, player and enemy are engine primitives (a plane, a cylinder and a box); there are no models, no imported assets, no animation, no effects and no sound. The HUD is drawn from filled shapes, colour gradients, lines and text in code; its icons are short words. None of this is art and none of it is final.

## Start

Build the editor once as in [target combat](target-combat.md#reproduce-the-checks) and set `$engine` as described there. Then, from the repository root in PowerShell:

```powershell
& (Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor.exe') (Resolve-Path 'game/RoadsOfJade.uproject').Path '/Engine/Maps/Entry?game=/Script/RoadsOfJade.CombatArenaMode' -game -windowed -ResX=1920 -ResY=1080
```

Close the window to end. Slot content, page, the own bar's position and options and the size and arrangement of the HUD are saved to `game/Saved/CombatArena/ActionBars.json` (untracked); delete the file to get the first layout back. A damaged file is reset part by part and the log names it.

## Controls

| Input | Action |
| --- | --- |
| 1 to 0 | Use the slot of the shown main page |
| Alt with 1 to 0 | Use the slot of the own bar |
| F1 to F4, or the arrows beside the slots | Show page 1 to 4 of the main bar |
| Tab, or the round button at a full cord | Unleash (sends `Unleash`; the server decides) |
| K, or the book | Open or close the ability window |
| Menu button, or the gear at the own bar | HUD settings |
| Esc | Close the menu, then the top-most window |
| W, A, S, D | Walk (placeholder movement; a walk interrupts a cast, as the rules say) |
| Left click on a slot | Use it; moving more than 6 pixels starts a drag instead |
| Drag between slots | Swap, also between both bars; from the ability window it replaces |
| Drag beside the bars | Empty the slot |
| Grip of the own bar | Drag the bar; the arrow folds it |
| Title of a window | Drag the window; it stays inside the screen and clear of the main bar |

The HUD settings hold the size from 70 to 150% in steps of 5 (it applies when the slider is released), arrangement A or B, and the own bar's options: orientation, lines, transparent, lock slots, lock bar and its size (80, 100, 120%). Lock slots covers both bars and the ability window.

## What the arena does for you

- The player is a level 12 China character with the hengdao, Fire and Ice: `HengdaoCut`, `RisingSlash`, `HengdaoGuard`, `FireBolt`, `FrostGuard`, three kinds of potion and sitting.
- The opponent is always the Unique Ershu at level 12, so it has a skill (`ErshuGlideStrike`) and a kill fills the whole cord. The skill is drawn at random, on average on every fourth attack: it can come twice in a row or not at all in a short fight. Five seconds after a kill a fresh one appears; a defeat restarts the fight after five seconds and keeps the orbs.
- The arena selects each new opponent as the target, at any distance. Target keys and clicking an enemy are not part of this placeholder.
- One `FCombatEncounter` runs in the game mode, which is the authority. The controller sends content IDs through server calls, the game mode decides them and a refused command comes back with its reason. The HUD reads the encounter directly, which only works where the authority runs (here: one local process).

## Check run

`-RojArenaCheck=<folder>` plays a short scripted fight (fire bolt, then cuts, a guard against the skill, a full cord for three seconds, the unleashing), opens both windows, then the menu with a horizontal own bar on page F2, saves 31 screenshots with the HUD to the folder and quits. The player is level 1 there, so that the fight also reaches low health. `-RojArenaHud=<size><A or B>`, for example `-RojArenaHud=150B`, sets size and arrangement for the check. It always plays the same seeded fight, with a basic strike first and then skills in a row; a normal start draws a new one. Add `-RenderOffscreen -ForceRes` to run it without a window at the full resolution. It changes nothing in the saved settings.

## Tests

Run them like the [combat signal tests](combat-signals.md#reproduce-the-checks) with these filters:

| Filter | Tests | Covers |
| --- | ---: | --- |
| `RoadsOfJade.ActionBars` | 7 | Filling, swapping and clearing slots, locks, pages, the place of the own bar at every HUD size, the steps of the HUD size, the saved file with damaged, mistyped and out-of-range fields, and the route from slot content to a command with refusals |
| `RoadsOfJade.HudMotion` | 2 | The sliding bar with its ghost at any frame rate, and the order in which the cord burns down |
| `RoadsOfJade.CombatHud` | 3 | The HUD in an arena world under mouse events: click, drag and lost drag on slots, the settings window, the size slider, moving the bar and a window, Esc, and the round button in both arrangements |
| `RoadsOfJade.CombatArena` | 1 | Each new opponent becomes the target at any distance |

## What differs from the template

- **No blur** behind the windows; they are darker instead.
- **Typeface:** the engine's own sans serif everywhere. The serif for names and titles needs a font with a provenance record.
- **Icons** are words, the **portrait** is a simple head and shoulders, the dividers have a small knot instead of the cloud scroll.
- **Flames** are drawn shapes with a few sparks, not particles. The shockwave and the aura around the character are missing.
- **Experience:** the ten segments stay empty and the text shows the sum the server granted. How much experience a level needs is not decided yet. Skill points are not shown for the same reason.
- **Not shown:** minimap, chat, group frames, and the buttons for character, inventory and shop. Their places stay free.

## Open

- Real icons, frames, typeface, animation, effects, sound and the effect levels (own, group, others).
- The readability tests with people of the acceptance criteria: 1080p low, 1440p with the larger HUD, without colour, with reduced volume.
- Network wiring: replicating the encounter state to a remote client, so the HUD runs on a client that is not the authority.
- Where bars and options are stored per character (G04), more than one own bar, rebinding, the focus rules for chat and menus, controller support.
- German and Polish texts: the HUD texts are localizable (`RoadsOfJadeHud` namespace) but not gathered or translated yet.
- Not yet built: Space to jump, Ctrl to crouch, the return scroll in the ability window, the shockwave and transformation of the unleashing.
- The focus bar adds the server's regeneration rule between two commands, as the next command would; it shows no value the rules do not give.
