# Combat signals and the unleashing

[MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) makes hits and heavy attacks readable and adds the unleashing on Tab. This page describes the server half: what happens when, and which events a client shows. It extends the [PvE encounter rules](pve-encounters.md) in `CombatRules.cpp` and `EncounterRules.cpp` and runs without a world. The owner's decisions 48 to 52, 56, 62, 64, 65 and 87 in [content research](content-research.md) settle the mechanics; Silkroad Online is the reference ([mechanics reference](design/sro-mechanics-reference.md)). Every number is a balance proposal for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55).

## Enemy attacks

Every species has light and heavy attacks or only light ones (decision 87). The species alone decides: a Normal enemy, a Champion, a Giant and the party tiers of one species fight with the same attacks.

| Step | Rule |
| --- | --- |
| Wind-up | Every attack of an enemy in reach starts with a wind-up: `AttackWindUp` names the enemy, the target, the attack and the time to the impact. The enemy stands still meanwhile. |
| Light impact | It never misses: whoever was in reach when the wind-up started is hit, also after walking away. |
| Heavy impact | It hits an area. Place, direction and size are fixed when the wind-up starts, who is hit is decided at the impact: every player inside, also one who was not the target or walked in late, but nobody who is hidden. Whoever left in time takes nothing. `AreaStruck` carries the number of players hit, also 0, and a `Hit` for each follows. |
| Guard | A guard raised before the impact lowers the damage of both. |
| No impact | An enemy that is defeated or removed ends its attack with a `CastInterrupted`. So does a light attack whose target is gone, defeated or hidden at the impact. A heavy one still strikes its area. |
| Draw | Each attack is drawn at random by weight, one in four heavy, so heavy ones can follow each other directly (decision 56). The server draws by enemy, life and attack number; no client command changes the result. |
| Cadence | The interval runs from one light impact to the next; a heavy attack's longer wind-up delays its impact, so two in a row land 3 s apart. |

| Family | Damage | Interval | Light attack | Wind-up | Heavy attack | Wind-up | Damage | Area |
| --- | ---: | ---: | --- | ---: | --- | ---: | ---: | --- |
| `FieldRat` | 6 | 1.5 s | `FieldRatBite` | 0.3 s | none | | | |
| `RoadBandit` | 9 | 2 s | `RoadBanditSlash` | 0.5 s | `RoadBanditCleave` | 1.5 s | 200% | Circle of 3 m around the bandit |
| `Ershu` (Unique) | 10 | 2 s | `ErshuBite` | 0.5 s | `ErshuGlideStrike` | 1.5 s | 200% | Lane from the Ershu through the target's place, 6 m long, 1 m to each side |

The heavy wind-up follows the proposal of [#188](https://github.com/Maeximilion/roads-of-jade/issues/188): at least the way out on foot plus half a second, never below 1 s. Each family has its own pace: small animals strike faster and weaker, large creatures slower and harder, and the light damage per second stays between 4 and 5. No family of large creatures exists yet.

**What the player sees.** Movement and sound will announce every heavy attack; only a Unique also shows its area on the ground. The animations and sounds do not exist yet, so today nothing shows an ordinary enemy's blow coming, also not a bandit's cleave. For them a client needs the attack's ID and time from `AttackWindUp`, and for the ground the locked area (`AreaFromCm`, `AreaToCm`, and length and width from the family data).

## The player's basic attack

Each weapon has a basic attack: no cast, no focus, no mastery, physical damage. As in Silkroad Online one command starts it and the server repeats it (decision 62). The values are prototypes, not a balance decision; only the pace of the hengdao follows Silkroad Online (decision 151).

| Attack | Weapon | Damage per hit | Hits | Interval | Reach |
| --- | --- | ---: | --- | ---: | ---: |
| `HengdaoBasic` | Hengdao | 4 | 2, 0.35 s apart | 1.2 s | 3 m |
| `BowBasic` | Bow | 9 | 1 | 2 s | 30 m |

| Step | Rule |
| --- | --- |
| Start | `StartAttack` attacks the selected enemy. It is refused without a weapon, without a living, visible enemy, with auto attack off also out of reach, against a player, during a cast or the channel, while seated or changing posture, from a defeated or absent character, and while the same attack already runs. `AttackStarted` names attack, target and interval. |
| Repeat | The first swing comes at once, then one per interval. The interval also counts across a stop and a new start, so clicking never attacks faster. A weapon buff and the unleashing scale a swing like a weapon ability. |
| Two hits | As in Silkroad Online a blow with the hengdao hits twice. The second hit falls due at its own time and counts for itself, with the buffs of that moment; `Hit` carries its place in the blow as `HitIndex`. A blow that has begun runs to its end: cancelling, a step, sitting or an ability only keep the next one from coming, and reach is checked at its start. The second hit strikes nobody when the target has fallen, left or hidden since then, or when the attacker has fallen or left. |
| Following | Out of reach, at the start or later, the server walks the character towards the target as soon as the next swing is due, until it is in reach (decision 64). It takes a step every 0.1 s at the speed on foot, 5 m/s as a prototype and double while unleashed, in a straight line like the enemies' chase. Whatever ends the attack ends the walk. Stopping and starting again walks no faster, and no client reports a position for it. With auto attack off the attack walks nobody; an ability out of reach [walks up either way](target-combat.md) (decision 114). |
| Waiting | A hidden target is not lost, but gives no direction: the attack waits and goes on once it shows itself. The channel of the unleashing and the shared cooldown of an ability hold the next swing back. A swing starts no cooldown for abilities. |
| End | `AttackEnded` carries the reason: the target or the player is defeated or gone, a step, sitting, `CancelCast`, no weapon any more, or an ability that took its place. Selecting another enemy changes nothing until it is attacked. |
| Hand-over | An ability with the flag `bHandsOver` goes on into the basic attack after its hit, if the enemy lives. Today these are `HengdaoCut` and `RisingSlash`; arrows, bolts and buffs do not have it. |
| Switched off | `SetAutoAttack` carries the player's option. The client shows it as on from the start; the server repeats nothing until the client has stated it. Off, the command gives one swing, nothing repeats and no ability hands over. Switching off ends a running attack, but not the walk of an ability. |

This is our reading of decisions 62 and 64. It differs from the original where the rules lack something or the answer left it open:

- **No way around obstacles and no distance limit** while following; both come with the region map.
- **An ability starts at once** and does not wait for the running swing; the second hit of that swing still lands beside it. In the original the ability waits.
- **A step ends the attack,** so the player presses attack again after moving.
- **Off means** one swing per command; the original gives no model for it.

## The unleashing

| Step | Rule |
| --- | --- |
| Orbs | Five orbs fill the bar. Only killed enemies give them, by chance: 8% per kill for one orb, 40% for a Giant or Party Giant; a Unique fills the whole bar. From six levels above the enemy the chance falls by 0.25 percentage points per level to at least 0.25%, before the Giant's factor. |
| Who rolls | Everyone with at least 10% of the hate on the enemy rolls for themselves; on a Unique, at least 1% of its maximum health in credited damage or support is needed. The player must be present and alive. A full bar and a running unleashing gain nothing. `OrbGained` names the enemy the orb flies from and the player's new count. |
| Channel | Tab sends `Unleash`. With a full bar it starts a 1.5 s channel (`UnleashChannel`). Movement and hits do not stop it; sitting is blocked, potions are not, and an ability waits in the [queue](target-combat.md#rules) for its end. Death or leaving the zone ends it, and the orbs stay. |
| Transformation | The end of the channel spends the orbs (`Unleashed`): 60 s of double damage with weapon and spells and double speed on foot. The shockwave is a visible and audible signal of this event and affects nobody. The visible figure grows by 12% within a second and shrinks again at the end (decision 76); no rule knows its size, so reach and the place where it is hit stay the same. |
| End | After 60 s or at death (`UnleashEnded`). The time also runs while the player is absent. |

The server refuses the command without a full bar, while seated or changing posture, during a cast, during the channel or the unleashing, and from a defeated or absent character. The orb roll is seeded by kill and player, and a kill is decided once, so a repeated report adds nothing. `GetMoveSpeedPercent` gives the movement check the speed on foot; mounts and caravans keep their own speed.

## Effect levels

A client draws the effects of the player, of the group and of all others at one of three levels each (owner decision 130). The rule is `ShowEffectLayer` in `EffectLevels.h`; it runs without a world and changes only what is drawn. Every effect is built from layers of four classes:

| Class | Meaning | Signals only | Standard | Ultra |
| --- | --- | --- | --- | --- |
| `Signal` | Danger, direction, start, area, hit | shown | shown | shown |
| `Body` | The effect itself | hidden | shown | shown |
| `Decor` | Sparks, dust, afterglow | hidden | shown | shown |
| `Extra` | Extra fullness for Ultra | hidden | hidden | shown |

- **`Signal` is never suppressed,** at no level, distance or number.
- **Distance and number take only decoration,** and only that of the group and others: `Decor` ends at 30 m, `Extra` at 15 m, and both once a number of their effects play: 24 at Standard, 120 at Ultra. The player's own effects keep theirs, and a burning blade counts only by number: it walks about, so the distance at its start would say nothing. The ranges and the 24 are start values; 120 is measured, see below.
- **The 120** come from the [arena scene](combat-arena.md#other-players-optional) with ten burning blades at Ultra on 2026-12-23. Of 161 hits, 13 had their sparks at a limit of 24, 21 at 60, and about 158 at 120, 240 and without a limit. Nine blades of four layers hold 36 places all the time. A larger crowd will reach the limit again; then decoration goes first, never a signal.
- Enemies, and a group member who has become hostile, count as others.
- An effect asks once per layer when it starts, and each layer that plays counts as one effect.

The player sets the levels in the HUD settings; they are saved with the other options. All three start at Standard. There was a fourth level, Reduced, between Signals only and Standard until the owner had compared them on 2026-12-23; a save that still holds it gives Standard. The [sounds and effects](combat-effects.md) of a fight ask this rule. Without them the only decoration is in the HUD: the short flash over the screen at the start of the unleashing, and the vapour and glow around portrait and beads while it lasts. They play from Standard on.

## Not yet

- The client half beyond the placeholder [combat test arena](combat-arena.md), which binds Tab and shows the cord, the orb flight, the growth while unleashed and the attack signs: the rest of the transformation (aura, posture, glowing weapon), shockwave, enemy wind-up animation, and the sounds and effects themselves. The layer that [plays them](combat-effects.md) and the [effect levels](#effect-levels) wait for these assets.
- The [readability tests](readability-test.md) with people: low preset, reduced volume, competing effects, raid sample.
- Support credit for orbs on ordinary enemies: with groups ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)).
- The unleashing against players: full effect (decision 48). These rules have no PvP yet.
- Light and shadow unleashing for the Yang and Yin paths and quest lines that improve duration and bonuses (decision 48, [#102](https://github.com/Maeximilion/roads-of-jade/issues/102)).
- Stored orbs across sessions: G04.
- Auto attack against players, in job PvP and in the open world: not decided, so the rules refuse it. Also open: whether the attack resumes by itself after the player's own step, whether bow abilities should hand over (the reference does not name them), and damage, interval and reach of each weapon ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55)).

## Reproduce the checks

Set `$engine` and, if needed, `UE_SDKS_ROOT` using the pinned [Windows toolchain](zone-network-probe.md#build-and-stage), then build the editor as in the [China combat rules probe](china-combat-probe.md#reproduce-the-checks). From the repository root in PowerShell:

```powershell
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
$editor = Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
$report = Join-Path (Split-Path $project) "Saved/CombatSignal/$([guid]::NewGuid())"
New-Item -ItemType Directory -Path $report | Out-Null
& $editor $project '-ExecCmds=Automation RunTests RoadsOfJade.CombatSignal' `
    '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$report" `
    "-abslog=$(Join-Path $report 'Editor.log')" -unattended -NoP4 -NoSound -NullRHI `
    -NoWriteUserSettings -stdout -FullStdOutLogOutput
if ($LASTEXITCODE -ne 0) { throw 'Automation process failed' }

$results = Get-Content (Join-Path $report 'index.json') -Raw -ErrorAction Stop | ConvertFrom-Json
$expected = 'HeavyArea', 'Orbs', 'SkillDraw', 'Unleash', 'WindUp' | ForEach-Object { "RoadsOfJade.CombatSignal.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 5 combat signal tests to succeed'
}
```

`WindUp` checks the family data, the light strike that hits a target walking away and its log, a guard raised during a heavy attack and each way an attack ends without an impact. `HeavyArea` covers both areas at and beyond their edge in the last millisecond, a lane in another direction and after a chase, a step that comes too late, an enemy moved during its wind-up, a player who walks in, a target that is gone, hidden or defeated, two areas over each other, a target on the enemy's own spot, and a Giant whose species has no heavy attack. `SkillDraw` covers the weights 0 and 100%, the measured share and heavy attacks in a row over 100 seeded fights, the cadence between impacts, the same draw for the same seed and for every tier, and the same draw while a client floods the server with commands. `Orbs` measures the chance over 2,000 kills at four level gaps and covers the Giant's factor, the participation limits, a defeated or absent fighter and a repeated kill report. `Unleash` covers the refused commands, the channel under hits and movement, double damage and speed with their end, and death or leaving at each stage.

The effect levels have one test, `RoadsOfJade.EffectLevels.Layers`: the table for every source, both limits at and beyond their edge, and that signals and the player's own decoration stay in any crowd.

The basic attack has its own six tests; run the same command with the filter `RoadsOfJade.AutoAttack` and expect `Cadence`, `Ends`, `Follows`, `HandOver`, `RejectedCommands` and `TwoHits`. `Cadence` covers the interval, restarts in quick succession, waiting for a hidden target, the unleashing and its channel. `Ends` covers each end with its reason and that no swing follows. `Follows` covers the pace, also under repeated commands and unleashed, the strike on arrival, a start from afar and each end of the walk. `HandOver` covers abilities with and without the flag, an interrupted cast, a killing blow and the option switched off. `RejectedCommands` covers every refused start and a flood of repeated starts. `TwoHits` covers the time and damage of both hits, the same fight in long and short steps, and what may happen between them: death, leaving and hiding of the target, a cancel, a step, an ability and refused commands of the player, the end of the unleashing and the own death.
