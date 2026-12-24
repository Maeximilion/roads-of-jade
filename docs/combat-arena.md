# Combat test arena (placeholder)

Part 2 of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) builds a first combat HUD in C++ and a plain local arena to play one fight with it. The HUD follows the combat part of the [template](design/combat-hud.md) of 2026-12-19. **The arena is a placeholder for judging feel and readability.** Ground, player and enemy are engine primitives (a plane, a cylinder and a box); there are no models, no imported assets, no animation, no effects and no sound; [sounds and effects](combat-effects.md) can come from a plugin on your computer. The HUD is drawn from filled shapes, colour gradients, lines and text in code; its icons are short words. None of this is art and none of it is final.

## Start

Build the editor once as in [target combat](target-combat.md#reproduce-the-checks) and set `$engine` as described there. Then, from the repository root in PowerShell:

```powershell
& (Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor.exe') (Resolve-Path 'game/RoadsOfJade.uproject').Path '/Engine/Maps/Entry?game=/Script/RoadsOfJade.CombatArenaMode' -game -windowed -ResX=1920 -ResY=1080
```

Close the window to end. Slot content, page, the own bar's position and options, the size and arrangement of the HUD, the auto attack option, the effect levels and the switch for the numbers of others are saved to `game/Saved/CombatArena/ActionBars.json` (untracked); the HUD settings bring the first layout of the slots back; delete the file to reset everything. A damaged file is reset part by part and the log names it.

## Local stand-ins (optional)

The arena can show models of your own computer instead of the cylinder and the box. They are show only: positions, ranges, the target ring and every rule stay the same, and nothing of them belongs in this repository. Without the switch, or when the asset is missing, the arena looks as described above; a missing asset is named in the log.

1. Keep the models in a content-only plugin outside every clone: a folder with a `.uplugin` file that has `"CanContainContent": true`, and its `Content` folder. If it holds animation clips, the file also lists the engine plugin `AnimationData` under `Plugins`.
2. Create a data asset of the class `ArenaStandIns` in it:

| Field | Content |
| --- | --- |
| `PlayerMesh` | A skeletal mesh |
| `PlayerMoves` | A blend space over the ground speed in cm/s: standing, walking, running. The arena walks at 500 and doubles that while unleashed. The feet stay on the ground when each clip runs at the pace of its speed; the arena already allows for the larger unleashed figure. |
| `PlayerStrikes`, `Strikes` | A clip of [strikes](#strikes-and-flinches) without root motion, optional, and for each strike `Start`, `Hit`, `End` in seconds of the clip, `HoldSeconds` and, for a trail, the cut from `SwingStart` to `SwingEnd`, if the strike cuts twice also `SecondHit` and a second cut from `SecondSwingStart` to `SecondSwingEnd`. It needs `PlayerMoves` |
| `PlayerStance` | A loop for the time between the strikes of a fight, without root motion, optional. It needs `PlayerMoves`. Without it the figure holds the first moment of `PlayerStrikes` and sways a little |
| `PlayerOutfit` | An actor class that dresses the player, optional: clothes, head or hair of its own. An actor of it hangs on the component that shows `PlayerMesh`, takes the pose from there and may hide that model; the weapon stays in the hand of `PlayerMesh`. The class can come from a code plugin on the same computer. The [portrait](#portrait) wears another actor of it |
| `OpponentMesh` | A static mesh |
| `OpponentFigure` | A skeletal mesh instead of it, optional; a hit bends it. Bones it knows: `pelvis`, `spine_01` to `spine_03`, `neck`, `head`, `jaw`, two ears, `tail_01` to `tail_05` and four legs (`GetFlinchPose` in `ArenaStrike.cpp`) |
| `WeaponMesh` | A static mesh in the player's hand, optional. Origin in the middle of the grip, blade along +Z, edge to +X. The sockets `BladeBase` and `BladeTip` name the blade's ends; without them it runs from the origin to the top |
| `WeaponBone`, `WeaponPlacement` | The bone or socket that holds it, `hand_r` unless changed, and offset, turn and scale there |
| `PlayerPlacement`, `OpponentPlacement` | Offset, turn and scale that put the model on the ground at the origin, facing +X |

3. Add both switches to the start command above:

```powershell
'-PLUGIN=<folder>/ArenaStandIns.uplugin' '-RojArenaStandIns=/ArenaStandIns/StandIns.StandIns'
```

The player turns to where it runs and at rest to the opponent; the opponent faces the player and slides to each step the rules make. One model is enough; the other side keeps its primitive. Spells and a defeat have no animation. The size of a model is a placeholder: it changes no range and decides nothing about the enemy.

### Strikes and flinches

Decision 132 approved the strike with the fire blade and the reaction of the hit enemy. Both are show only: the server decides when a blow lands and never waits for the picture.

- **Foreseen blows:** the client knows the interval of a running attack, a queued ability and the end of a cast, so the strike winds up early and the blade lands in the frame of the server's hit. If the target leaves, hides or dies, or another action goes first, the strike breaks off.
- **Sudden blows:** the first blow of an attack and an ability without a cast that did not have to wait hit at once. Their strike starts 0.06 s before its hit, so the blade lands that much later than the number. The sound and the effect of the hit and the reaction of the opponent wait for the blade. A killed opponent stands until then. Without a weapon in the hand nothing waits.
- **Which strike:** the attack takes them in random order as in Silkroad Online, never the same one twice in a row; an ability with the weapon always takes the last one, the big strike. Spells have none. The order is show only, the server does not know it. Every strike has to begin and end in the same stance.
- **Stance:** as long as the player or the opponent attacks the other, and for 3 s after, the figure stands in its fighting stance with the blade up instead of at ease. Who sits down or is defeated drops it at once. Who runs, runs as always.
- **Two cuts:** a strike can cut twice (decision 151). Each cut has a trail of its own and none burns on the way back between them. The [two hits](combat-signals.md#the-players-basic-attack) of the basic attack belong to them, the first to `Hit`, the second to `SecondHit`; number, sound, effect and flinch come with each. The server lands them 0.35 s apart, so the clip should too: where its blade comes a little later, as after a sudden blow or the stop, sound, effect and flinch wait for it as for the first. Without `SecondHit` the second hit waits for nothing. An ability shows both cuts but hits once.
- **Stop:** at the hit the movement runs at 6% of its speed for `HoldSeconds`.
- **Running:** the legs run on, everything from `spine_01` up strikes.
- **Flinch:** the big strike throws the opponent back, any other hit moves it to about a third of that. A mesh without bones is pushed and tilted; a figure with bones gives way in body and head, its paws stay on the ground, and ears and tail swing on.

### Portrait

With a model for the player, the ring at the top left of the HUD shows its face, with everything it wears. A double of the figure stands far above the arena, at rest, in the light of the arena and a lamp of its own. Its pictures, as in the reference still ones, are taken when the figure appears and when its mesh, a material or an attached part changes, three times within 4 s because textures still load, and never otherwise. Until the first new one, the old one stays. Each time there are two: at rest on black, and unleashed, with jade light on hair and shoulders and an aura behind the figure. The HUD blends from one to the other over 3 s, lets vapour rise beside the face and a soft light breathe around the ring, and leads back within the last second; a defeat ends it at once. With signals only, vapour and glow stay away. A morph or a new value in the same material does not count as a change yet. Without a model the ring keeps its drawn head and shoulders.

## Names in a job suit (optional)

`-RojArenaJob=<Trader, Hunter or Thief>` shows how a disguise looks; the arena has no jobs, so the aliases are made up. The own frame goes by the alias, with the sign of the job and its level. Over the head stand the sign and the alias behind a star, for the stand-in players too, without guild and level. `GetShownName` decides this on the server: nobody but the owner learns the job level, and nobody else ever the name behind the alias (owner, 2026-12-23, as in the reference).

## Other players (optional)

`-RojArenaOthers=<1 to 9>` puts stand-in players beside the player, in two rows left and right of the way to the opponent, for judging the player's own signals among competing effects. Each fights a target of its own that never dies and never strikes, uses the attack and three abilities and unleashes again and again; one of them acts every 0.4 s. The player starts with a full cord, so with nine of them ten can be unleashed side by side.

They are strangers and exist only in the arena: no group, no healing, no loot. They change nothing about the player's own fight, and heavy attacks pass them by. In the scripted check only the first opponent draws the same attacks as without them, because the draw depends on the enemy's number. They are blue cylinders with a box each, or the [local stand-ins](#local-stand-ins-optional) with their weapon. For the [effect levels](combat-signals.md#effect-levels) they count as others. The HUD shows [the damage they deal](design/combat-hud.md) as well, until its switch hides it.

## Controls

| Input | Action |
| --- | --- |
| 1 to 0 | Use the slot of the shown main page; out of reach the server first walks the player up to the target |
| Alt with 1 to 0 | Use the slot of the own bar |
| F1 to F4, or the arrows beside the slots | Show page 1 to 4 of the main bar |
| Attack slot (key 1 in the first layout), or left click on the targeted enemy | Attack; with auto attack the server repeats it and walks the player up to the target |
| Tab, or the round button at a full cord | Unleash (sends `Unleash`; the server decides) |
| K, or the book | Open or close the ability window |
| Arrow keys in the ability window | Choose an entry; the next key 1 to 0, with Alt for the own bar, places it instead of using the slot. Any mouse press, Esc and closing the window take the choice back |
| Del in the ability window | The next key 1 to 0, with Alt for the own bar, empties its slot |
| Plus and minus at the minimap | Show 39 to 158 m around the player, in eleven steps |
| Menu button, or the gear at the own bar | HUD settings |
| Esc | Close the menu, take back a choice in the ability window, then close the top-most window; with none open, cancel the cast or the attack |
| W, A, S, D | Walk as the camera looks (placeholder movement; a walk interrupts a cast and ends an attack, as the rules say) |
| Mouse wheel | Distance of the camera; over a window, a list or a slot it does nothing |
| Left click on a slot | Use it; moving more than 6 pixels starts a drag instead |
| Drag between slots | Swap, also between both bars; from the ability window it replaces |
| Drag beside the bars | Empty the slot |
| Grip of the own bar | Drag the bar; the arrow folds it |
| Title of a window | Drag the window; it stays inside the screen and clear of the main bar |

The HUD settings hold the size from 70 to 150% in steps of 5 (it applies when the slider is released), arrangement A or B, and the own bar's options: orientation, lines, transparent, lock slots, lock bar and its size (80, 100, 120%), auto attack on or off, and the [effect level](combat-signals.md#effect-levels) for the player, the group and others (a click goes to the next), and whether the damage numbers of others are shown. Lock slots covers both bars and the ability window.

## What the arena does for you

- The player is a level 12 China character with the hengdao, Fire and Ice: `HengdaoCut`, `RisingSlash`, `HengdaoGuard`, `FireBolt`, `FrostGuard`, three kinds of potion, the basic attack and sitting.
- The camera stays behind the player, a little to the left, and turns with the target. It starts at 6.5 m; the wheel sets 3 to 16 m. These are placeholders for this arena and no rule for the game's camera.
- The opponent is the Unique Ershu at level 12, so its heavy attack `ErshuGlideStrike` is announced and a kill fills the whole cord. A yellow lane on the ground shows where it lands; whoever stands beside it at the impact takes nothing. It is drawn at random, on average on every fourth attack: it can come twice in a row or not at all in a short fight. Five seconds after a kill a fresh one appears; a defeat restarts the fight after five seconds and keeps the orbs.
- `-RojArenaOpponent=RoadBandit` or `FieldRat` on the start command brings ordinary enemies instead; each draws its tier, mostly Normal. The bandit's heavy cleave hits 3 m around it. Until enemies have animations and sounds, their attacks show no warning, so the cleave cannot be read yet. They are always the box, because a local model stands for the Ershu.
- The arena selects each new opponent as the target, at any distance. Target keys and selecting another enemy with a click are not part of this placeholder.
- One `FCombatEncounter` runs in the game mode, which is the authority. The controller sends content IDs through server calls, the game mode decides them and a refused command comes back with its reason. Steps from the player's keys are reported to the rules; steps the server takes for the player only move the figure. The HUD reads the encounter directly, which only works where the authority runs (here: one local process).

## Check run

`-RojArenaCheck=<folder>` plays a short scripted fight (fire bolt, then a click on the opponent that starts the basic attack, now and then a cut that hands back to it, a guard against the heavy attack, a full cord for three seconds, the unleashing), runs a few steps to the side, opens both windows with an entry chosen as by keyboard, attacks from afar so that the player walks up by itself, then opens the menu with a horizontal own bar on page F2, saves 31 screenshots with the HUD to the folder and quits. The player is level 1 there, so that the fight also reaches low health. `-RojArenaHud=<size><A or B>`, for example `-RojArenaHud=150B`, sets size and arrangement for the check. It always plays the same seeded fight, with a light attack first and then heavy ones in a row, and with `-RojArenaOpponent=RoadBandit` a Champion that does the same; a normal start draws a new one. Add `-RenderOffscreen -ForceRes` to run it without a window at the full resolution. It always shows the first layout and neither reads nor changes the saved settings.

`-RojArenaScene=<seconds>` plays the same fight without screenshots, windows and menu and quits after that time, for films and frame times. `-RojArenaEffectLevels=<own><group><others>`, each 0 (signals only), 1 (Standard) or 2 (Ultra), for example `200`, sets the [effect levels](combat-signals.md#effect-levels) for the scene or the check. With `-benchmark -fps=30 -dumpmovie` the engine writes every picture without the HUD, with `-csvCaptureFrames=<many>` and without `-benchmark` its frame times; `-UserDir=<folder>` keeps both out of the checkout. Leave out the first seconds, in which the assets load.

`-RojArenaLevel=<file>` records all sound of a scene and writes the peak, the loudest 400 ms and the samples at full scale or above, where a sound card would crackle, and how many voices the mixer used at once, after the limits. It needs an audio device, so leave out `-NoSound`; the sound can be heard. Measured on 2026-12-23 with draft sounds, `-RojArenaScene=20`, effects at Standard: the player alone peak about -10 dB and at most 3 voices (12.5 s recorded); ten players who unleash (`-RojArenaOthers=9`) peak -4.5 to -5.9 dB in several runs and at most 10 voices (19 s recorded); nothing reached full scale. Measure again with the final sounds.

## Tests

Run them like the [combat signal tests](combat-signals.md#reproduce-the-checks) with these filters:

| Filter | Tests | Covers |
| --- | ---: | --- |
| `RoadsOfJade.ActionBars` | 7 | Filling, swapping and clearing slots, locks, pages, the place of the own bar at every HUD size, the steps of the HUD size, the saved file with damaged, mistyped and out-of-range fields, and the route from slot content to a command with refusals |
| `RoadsOfJade.HudMotion` | 2 | The sliding bar with its ghost at any frame rate, and the order in which the cord burns down |
| `RoadsOfJade.CombatHud` | 9 | What the server gives the minimap and what it keeps back (hidden players, objects, everybody beyond 160 m), and the steps of its zoom; Filling and emptying slots by keyboard and the ways out of it; The marks of a slot (too far, a target that cannot be struck, too little focus, cooldowns, waiting, casting, attacking, sitting, amount), the 0.7 s of an interrupted cast and the words of the refusals; the way back to the first layout; Tab with an empty and a full cord, pressed again during the channel and while unleashed; the HUD in an arena world under mouse events: click, drag and lost drag on slots, the settings window, the size slider, moving the bar and a window, Esc, the attack slot, a click that queues, the auto attack option, the effect levels, who gets the mouse wheel, the round button in both arrangements, that only a Unique's heavy attack is announced, that its lane lies where the server hits, and whose damage numbers are shown |
| `RoadsOfJade.Readability` | 2 | The questions about own hits: when they come, half and half, right, wrong and unanswered, none during the practice; Which heavy attacks count as walked out of or as a hit, in several fights and beside another player, and the median and 95% of the response times, and a trial with practice, its end and its result |
| `RoadsOfJade.CombatArena` | 15 | Where a hit meets a box, a round body and a figure with bones in three positions, and that both sides are hit on what is shown for them, primitive or model; The random order of the strikes, the big one for abilities, and that the second hit waits for the second cut; A killed opponent stands until the blade has landed; The portrait takes new pictures for another mesh, material or part and rests otherwise; Each new opponent becomes the target at any distance; walking follows the camera's view and the pawn the server's steps; the wheel keeps the camera between its nearest and farthest distance; an unleashed player grows and shrinks while place, reach, the area where it is hit and the camera stay the same; the fighting stance is taken in a fight and held through a pause; a strike lands with the hit it was foreseen for, breaks off without a target and follows sudden blows; the foreseen swing is the server's; a hit moves the opponent while its paws stay; stand-ins follow the fight and a weapon hangs in the hand with the ends and direction of its blade, shown with engine meshes, so the test needs no local model; nine other players strike and unleash without changing the own fight |

## What differs from the template

- **No blur** behind the windows; they are darker instead.
- **Typeface:** the engine's own sans serif everywhere. The serif for names and titles needs a font with a provenance record.
- **Icons** are words, the **portrait** without a model for the player is a simple head and shoulders, the dividers have a small knot instead of the cloud scroll.
- **Flames, vapour and glow** of the HUD are drawn shapes with soft edges, not particles. The unleashed figure is 12% larger, over one second and back at the end; the shockwave, the aura, the stronger posture and the glowing weapon are missing.
- **Experience:** the ten segments stay empty and the text shows the sum the server granted. How much experience a level needs is not decided yet. Skill points are not shown for the same reason.
- **Minimap:** the ground is bare, with a line every 10 m (every 50 m farther out) and the floor of the arena a little lighter; the terrain comes with the map of [#26](https://github.com/Maeximilion/roads-of-jade/issues/26). There is no world map yet and therefore no button for it, and no signs for a group or a quest.
- **Not shown:** chat, group frames, and the buttons for character, inventory and shop. Their places stay free.

## Open

- Real icons, frames, typeface and animation, and the assets for [sounds and effects](combat-effects.md).
- The readability tests with people of the acceptance criteria. The [test sheet](readability-test.md) and the counting (`-RojArenaReadability=`) are ready.
- Network wiring: replicating the encounter state to a remote client, so the HUD runs on a client that is not the authority.
- Where bars and options are stored per character (G04), more than one own bar, rebinding, the focus rules for chat and menus, controller support.
- German and Polish texts: the HUD texts are localizable (`RoadsOfJadeHud` namespace) but not gathered or translated yet.
- Not yet built: Space to jump, Ctrl to crouch, the return scroll in the ability window, the shockwave and the stronger posture of the transformation. Its aura and glowing weapon appear only with local [effects](combat-effects.md) and a local weapon.
- The focus bar adds the server's regeneration rule between two commands, as the next command would; it shows no value the rules do not give.
