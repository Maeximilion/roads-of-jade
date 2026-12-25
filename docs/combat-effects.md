# Combat sounds and effects

The client half of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) that can be heard and seen. `ACombatEffects` reads the server's [event log](combat-signals.md) with a cursor of its own, as the HUD does, and starts sounds and Niagara systems. It decides nothing: without it the fight is the same. The [effect levels](combat-signals.md#effect-levels) say per layer what is shown.

The repository holds no sound and no effect yet. A data asset of the class `CombatEffectSet` names them; it and everything it uses can live in a content plugin of one computer, outside every clone, like the [stand-in models](combat-arena.md#local-stand-ins-optional). Without it the [test arena](combat-arena.md) stays silent.

```powershell
'-PLUGIN=<folder>/CombatEffects.uplugin' '-RojArenaEffects=/CombatEffects/Effects.Effects'
```

The plugin file lists `Niagara` under `Plugins`. `-LogCmds="LogCombatEffects Verbose"` names every sound and effect that starts.

## Cues

| Cue | When | Where | How long |
| --- | --- | --- | --- |
| `UnleashChannel` | The channel starts | At the character, moves with the player's own | To the success or the abort |
| `UnleashAbort` | Death or leaving during the channel | At the character | A moment |
| `UnleashSuccess` | `Unleashed` | At the character | A moment |
| `UnleashAura` | From the success | At the character, moves with the player's own | To the end |
| `UnleashEnd` | The unleashing ends, also at death | At the character | A moment |
| `Swing` | A player's weapon hits, for each hit of a blow | At the attacker | A moment, together with `Hit` or up to 0.1 s before it, when the blade comes later |
| `Hit` | Every hit; one with the blade of a figure that strikes [waits for the blade](combat-arena.md#strikes-and-flinches) | Where it meets the [surface of the target](#where-a-hit-shows), +X along the blow | A moment |
| `HeavyWindUp` | Any enemy starts a heavy attack | At the enemy, +X to its target | To the impact |
| `DangerArea` | The same for a Unique only (decision 87) | The locked area on the ground | To the impact |
| `HeavyImpact` | The impact, also when it hits nobody | The locked area on the ground | A moment |
| `WeaponGlow` | A player wears a weapon that glows | On the blade: origin at its base, +X to the tip, +Z to the edge; moves with it | Until it is put away, death or leaving |

A lane starts at its beginning with +X along it, a circle at its centre. Everything except `Hit` and `WeaponGlow` stands on the ground. Light enemy attacks have no cue before their hit.

### Where a hit shows

A hit with the weapon shows at the point of the target's surface nearest to the outer half of the blade, in the picture in which the hit plays. Without a blade, for a spell or a bite, it is the side that faces the attacker at half height. The damage number starts at the same point. This is show only: reach and hits stay with the server, so the blade may be a step away from that point.

- The arena looks for it on the mesh as it is posed now (`FindHitPoint` in `HitPoint.cpp`), on about 1200 points of the lowest level of detail that has 500. One search takes about 0.15 ms, or 0.3 ms on a figure in nine parts, and a hit needs two. Of a figure in several parts, such as clothes that replace its model, the visible ones count. Meshes with few points, such as the arena's box, or whose points cannot be read count as their bounding box. A packaged game reads only meshes that allow CPU access; the box of a figure lies partly in the air beside it, so set this for models that are fought. Without a mesh a hit shows 1 m above the ground at the target.
- A system gets `User.Schlag`, optional: the direction in the world in which the tip of the blade cuts, against the figure; without a blade the direction of the blow.

### The glow of a weapon

`Subject` is the reason: an element (`Fire`, `Ice`, `Lightning`) or an upgrade (`Plus3`, `Plus5`, `Plus7`). Each reason starts its own entry, so an element and an upgrade glow together. When the unleashing begins or ends the glow ends and starts anew, so an entry with `bUnleashed` can hold another version for that time. A weapon without a reason glows only while its player is unleashed, with an empty `Subject`. A new fight and another effect level, for the player or for others, also start it anew.

The blade belongs to the [local stand-in](combat-arena.md#local-stand-ins-optional) of the arena. The server knows neither elements nor upgrades of a weapon yet, so a switch names the reasons:

```powershell
'-RojArenaWeapon=Fire+Plus7' '-RojArenaWeaponStage=4'
```

The second switch is optional: the stage of the weapon's element, 1 to 5 (decision 143). Every system of `WeaponGlow` and of a `Hit` with the weapon gets it as `User.Stufe`, so that the blade and its hits burn alike. It is 0 without the switch and for spells; a system then takes its own default.

`User.Length` is the length of the blade at the figure's normal size and `User.Seconds` and `User.Width` are 0, because neither is known. The effect takes on the size of the figure, which grows while unleashed, and not the scale that fits the model into the hand.

Two more values, both optional, follow the blade in every frame: `User.Tempo` is the speed of its middle against its base in cm/s as a world vector, `User.Schwung` runs from 0 at rest to 1 at 1100 cm/s, measured against the figure: who only runs does not swing. The effect moves after the pose of the figure, so the flames do not trail the blade.

Three more describe the strike of a [figure](combat-arena.md#strikes-and-flinches), for a trail behind the blade:

| Value | Meaning |
| --- | --- |
| `User.Hieb` | A number above 0 while the blade cuts, another one for every cut, also for the second one of a strike; -1 outside of a cut; 0 when the stand-ins name no cut for this strike, then an effect has to go by the speed of the blade |
| `User.Kraft` | While `User.Hieb` is above 0: 0 to 1, smoothly from 3 to 11 m/s of the tip against the figure, in the time of the clip; it keeps its value while the movement almost stands at the hit, so the trail does not tear. Otherwise 0 |
| `User.Gross` | 1 while `User.Hieb` is above 0 and the strike is the big one, else 0 |

## The aura

Every system of `UnleashAura` gets `User.Leib` in every frame, optional: the way from its origin on the ground to the bone `pelvis` of the figure in centimetres, in the world's axes and always level. In a lunge the body leaves the place of the feet, and the aura can follow it. A figure without that bone or without a weapon sets nothing.

The systems of `UnleashChannel`, `UnleashSuccess` and `UnleashAura` also get fifteen joints of the figure in every frame, optional: `User.G0` to `User.G14`, the way from the origin of the system in centimetres and in the world's axes. In this order: `upperarm`, `lowerarm`, `hand` on the left, then on the right, `thigh`, `calf`, `foot` on the left, then on the right, `pelvis`, `spine_05`, `head`.

## The light on the body

Who unleashes can glow (`UnleashSkin.h`). The set names the materials; without `Skins` and `SkinHair` nothing changes, so a set decides whether this look is used. It is show only and follows the state the server tells.

- **`Skins`:** the start of a slot's name and a material, which lies as an overlay on that slot of everything on the figure except its weapon. What is hidden takes it too, so simpler hair that a figure shows far away shines when it changes to it. The first entry that fits counts, an empty name fits all, and an entry without a material keeps its slots dark, for example eyelashes. All slots with the same material share one, because each costs its values in every frame.
- **`SkinHair`:** strands take no overlay. A copy of them with this material is made when the channel begins, which takes about 25 ms once, and takes the place of the hair while the light is on. Strands that the figure hides at that moment get theirs when they come back. Both show for the first three pictures, because strands are drawn later than they are shown, and while the light fades. When the figure itself hides its strands, as for simpler hair far away, the copy goes too. Hair that is a mesh goes through `Skins`.
- **Who:** the player always. Others only at `Ultra`, the three nearest to the camera. The effects of the cues do not depend on this.
- **When:** the materials get five values. A channel that is aborted lets go of the light in 0.3 s; after the end it is gone in 0.8 s.

| Value | Meaning |
|---|---|
| `Lad` | What is loaded, 0 to 1: the feet to the trunk in the first 0.9 s of the channel, then arms and head |
| `Herz` | The glow in the chest, highest at the success |
| `Glimm` | How bright the loaded light shines; it dims before the success |
| `An` | The change that begins with the success, 0 to 1 in 0.2 s |
| `Rest` | What is left of it after the end, 1 to 0 |

## The set

- **`Effects`:** the first entry that fits is played, so special entries stand before general ones. `Subject` is an attack, ability or weapon, for `WeaponGlow` its reason, `Surface` what is hit, `bUnleashed` an attack during the unleashing, `Reason` a `Hit` with a weapon that glows for it, for example `Fire`, so that an enemy or a plain weapon strikes no fire; left empty they fit everything. Nothing that fits means silence.
- **Layers:** `Signal`, `Body`, `Decor` and `Extra`, each with takes and one Niagara system, both optional. A take never plays twice in a row.
- **`Numbers` and `Colors`:** values for the user parameters of the entry's systems, optional, by their names without the prefix `User`. One system with other values is another effect. Before every start a system goes back to its own defaults and then takes the values of its entry, so nothing of the effect it showed before stays. What the game sets itself comes last: `Seconds`, `Length`, `Width`, `Stufe` and the values of the sections above are no use here.
- **`Anchor`:** `Place` is where the cue happens. `Hip`, `Hand` and `Shield` are the bones `pelvis` and `hand_r` and the socket `Shield`, or `lowerarm_l` without it, of the figure that causes the cue. The effect moves with the bone and grows with the figure, but keeps its direction. A figure without that bone or without a weapon keeps the place of the cue; so does `WeaponGlow`, which is on the blade.
- **`Surfaces`:** enemy family to surface, for example `FieldRat` to `Fur`. The server knows no materials.
- **`Danger`, `Own`, `Group`, `Others`, `Decor`:** sound class, attenuation, concurrency and volume. `Danger` carries `HeavyWindUp`, `DangerArea` and `HeavyImpact`, `Decor` the layers `Decor` and `Extra`; otherwise it depends on who causes the cue.
- **Voices:** a route without a concurrency of its own gets a limit: 6 sounds at once for danger, 6 for the player, 6 for all others together, 4 for decoration and 3 for what lasts on others, such as auras and glowing blades, 25 of the engine's 32 voices. What lasts on the player has no limit, because a stopped aura would not start again; keep it to 7 sounds in a set. Each counts for itself, so a crowd never takes a voice from a warning or from the player. When a limit is full the farthest sound stops, for the player the oldest and for decoration the quietest. A lasting sound of somebody else that was stopped stays silent until it starts anew. Distance is measured from the camera.

A system gets three numbers, all optional: `User.Seconds` to the impact or the end, and `User.Length` and `User.Width` in centimetres (a lane's length and full width, a circle's diameter twice). **For a moment without an area all three are 0,** so a system has to fall back to its own values, or it stays invisible. A lasting sound fades out within 30 ms. A lasting system has to fade by itself after its deactivation, a moment has to end by itself. If the entry that plays for `DangerArea` has an effect in `Signal`, it replaces the arena's yellow lane.

## Server

`Niagara` is enabled for the project and denied to the server target; the module leaves it out there, and `ACombatEffects` is never created on a dedicated server.

## Not yet

- **Remote clients:** the events are read where the authority runs, as the HUD does. A client on a server needs them replicated first.
- **Start of a cast and critical hits:** the server reports neither, so neither has a cue.
- **Elements and upgrades from the server:** the arena gives every weapon the reasons of the switch, also those of the [other players](combat-arena.md#other-players-optional).
- **Groups:** nobody is in a group before [#142](https://github.com/Maeximilion/roads-of-jade/issues/142); until then everyone else counts as others.
- **Cooking:** effects inside the project would need their folder in the client's cook; none are there yet.
- **Measured:** picture and sound at most 50 ms apart, ten unleashed players side by side, and frame times wait for the real assets.

## Tests

Run them like the [combat signal tests](combat-signals.md#reproduce-the-checks) with the filter `RoadsOfJade.CombatEffects`; they need no asset.

| Test | Covers |
| --- | --- |
| `Cues` | Every cue of the event log from real fights: both hits of a blow, the unleashing with success, abort by death and by leaving, a cut and a spell, light and heavy attacks of a bandit and the Ershu, an impact into the void and an enemy removed during its wind-up |
| `Choice` | The order of entries by weapon, ability, surface and unleashing, takes without a repeat, and that a dedicated server starts nothing |
| `Parts` | Volumes by source, danger, decoration and effect level, the takes in play, place, direction and size of hits, lanes and circles, and when the yellow lane steps back |
| `WeaponGlow` | The glow of two reasons at once, its other version while unleashed, a plain blade, its end when put away, at death and on leaving, its new start in the next fight, and another player's weapon with the level for others |
| `Blade` | The stage at the blade and at hits with the weapon, not at spells; the movement of a blade at rest, running, after a restart, turning in the hand and carried by the arm; the way from the feet to the body for the aura; the strength of the trail in the time of the clip, and that a blade far away keeps its layers |
| `Values` | An entry gives its values, the next one with the same system keeps none of them, and one without values has the defaults of the system; the bones of the anchors, and that an effect there moves and grows with the figure without turning |
| `UnleashLight` | The five values through the channel, the success, the time after it and the end, an abort without a change, a new channel right after; the player and at Ultra the three nearest others; which hair is seen, never none |
| `UnleashSkin` | The overlay on the figure and its clothes with one shared material, also on what is hidden, not on the weapon; slots kept dark; nothing left afterwards, also when clothes went first; the joints for the effects. The lit copy of strands is only checked in the game, because the project has no strands |
| `HitWaitsForBlade` | A sudden hit plays when the blade has landed and only once, a foreseen one at once; an ability that takes the blade releases the hit before it; another fight forgets what waited |
| `Voices` | The five limits count apart, what lasts on the player has none and fit into the engine's voices, the set may bring its own, and how the level of a recording is measured |
| `Lasting` | What lasts starts and ends with its cue, leaves with its player, and another fight begins in silence. That a sound really stops is only checked with an audio device: run this test once without `-NoSound` |
