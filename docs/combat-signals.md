# Combat signals and the unleashing

[MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) makes hits and the skills of Uniques readable and adds the unleashing on Tab. This page describes the server half: what happens when, and which events a client shows. It extends the [PvE encounter rules](pve-encounters.md) in `CombatRules.cpp` and `EncounterRules.cpp` and runs without a world. The owner's decisions 48 to 52, 56, 62, 64 and 65 in [content research](content-research.md) settle the mechanics; Silkroad Online is the reference ([mechanics reference](design/sro-mechanics-reference.md)). Every number is a balance proposal for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55).

## Enemy attacks

| Step | Rule |
| --- | --- |
| Wind-up | Every attack of an enemy in reach starts with a wind-up: `AttackWindUp` names the enemy, the locked target, the skill (none for the basic strike) and the time to the strike. The enemy stands still meanwhile. |
| Strike | There is no miss. Whoever was in reach when the wind-up started is hit, also after walking away. A guard raised before the strike lowers its damage. |
| No strike | When the target is gone, defeated or hidden at the strike, or the enemy is defeated or removed, a `CastInterrupted` with the same IDs and the reason ends the signal. |
| Skill | Every tier above Normal has its family's own skill: a longer wind-up and double damage. Each attack draws at random whether it is the skill, with a prototype chance of 25%, so skills can follow each other directly (decision 56). The server draws by enemy, life and attack number; no client command changes the result. |
| Cadence | The interval runs from strike to strike; a skill's longer wind-up delays its strike. |

What the player sees of it: only a Unique's skills are announced (decision 65). The wind-up and its event stay for every attack, because they will drive the enemy's attack animation. Until those animations exist, nothing shows an ordinary enemy's blow coming.

Each family has its own pace. Small animals strike faster and weaker, heavy creatures slower and harder, and the basic damage per second stays between 4 and 5. No heavy family exists yet.

| Family | Damage | Interval | Wind-up | Skill | Skill wind-up |
| --- | ---: | ---: | ---: | --- | ---: |
| `FieldRat` | 6 | 1.5 s | 0.3 s | `FieldRatLeap` | 1 s |
| `RoadBandit` | 9 | 2 s | 0.5 s | `RoadBanditCleave` | 1.5 s |
| `Ershu` (Unique) | 10 | 2 s | 0.5 s | `ErshuGlideStrike` | 1.5 s |

## The player's basic attack

Each weapon has a basic attack: no cast, no focus, no mastery, physical damage. As in Silkroad Online one command starts it and the server repeats it (decision 62). The values are prototypes, not a balance decision.

| Attack | Weapon | Damage | Interval | Reach |
| --- | --- | ---: | ---: | ---: |
| `HengdaoBasic` | Hengdao | 8 | 1.5 s | 3 m |
| `BowBasic` | Bow | 9 | 2 s | 30 m |

| Step | Rule |
| --- | --- |
| Start | `StartAttack` attacks the selected enemy. It is refused without a weapon, without a living, visible enemy, with auto attack off also out of reach, against a player, during a cast or the channel, while seated or changing posture, from a defeated or absent character, and while the same attack already runs. `AttackStarted` names attack, target and interval. |
| Repeat | The first swing comes at once, then one per interval. The interval also counts across a stop and a new start, so clicking never attacks faster. A weapon buff and the unleashing scale a swing like a weapon ability. |
| Following | Out of reach, at the start or later, the server walks the character towards the target as soon as the next swing is due, until it is in reach (decision 64). It takes a step every 0.1 s at the speed on foot, 5 m/s as a prototype and double while unleashed, in a straight line like the enemies' chase. Whatever ends the attack ends the walk. Stopping and starting again walks no faster, and no client reports a position for it. With auto attack off nobody walks by itself. |
| Waiting | A hidden target is not lost, but gives no direction: the attack waits and goes on once it shows itself. The channel of the unleashing and the shared cooldown of an ability hold the next swing back. A swing starts no cooldown for abilities. |
| End | `AttackEnded` carries the reason: the target or the player is defeated or gone, a step, sitting, `CancelCast`, no weapon any more, or an ability that took its place. Selecting another enemy changes nothing until it is attacked. |
| Hand-over | An ability with the flag `bHandsOver` goes on into the basic attack after its hit, if the enemy lives. Today these are `HengdaoCut` and `RisingSlash`; arrows, bolts and buffs do not have it. |
| Switched off | `SetAutoAttack` carries the player's option. The client shows it as on from the start; the server repeats nothing until the client has stated it. Off, the command gives one swing, nothing repeats and no ability hands over. Switching off ends a running attack. |

This is our reading of decisions 62 and 64. It differs from the original where the rules lack something or the answer left it open:

- **No way around obstacles and no distance limit** while following; both come with the region map.
- **An ability starts at once** and does not wait for the running swing, because a swing has no length yet.
- **A step ends the attack,** so the player presses attack again after moving.
- **Off means** one swing per command; the original gives no model for it.

## The unleashing

| Step | Rule |
| --- | --- |
| Orbs | Five orbs fill the bar. Only killed enemies give them, by chance: 8% per kill for one orb, 40% for a Giant or Party Giant; a Unique fills the whole bar. From six levels above the enemy the chance falls by 0.25 percentage points per level to at least 0.25%, before the Giant's factor. |
| Who rolls | Everyone with at least 10% of the hate on the enemy rolls for themselves; on a Unique, at least 1% of its maximum health in credited damage or support is needed. The player must be present and alive. A full bar and a running unleashing gain nothing. `OrbGained` names the enemy the orb flies from and the player's new count. |
| Channel | Tab sends `Unleash`. With a full bar it starts a 1.5 s channel (`UnleashChannel`). Movement and hits do not stop it; sitting is blocked, potions are not, and an ability waits in the [queue](target-combat.md#rules) for its end. Death or leaving the zone ends it, and the orbs stay. |
| Transformation | The end of the channel spends the orbs (`Unleashed`): 60 s of double damage with weapon and spells and double speed on foot. The shockwave is a visible and audible signal of this event and affects nobody. |
| End | After 60 s or at death (`UnleashEnded`). The time also runs while the player is absent. |

The server refuses the command without a full bar, while seated or changing posture, during a cast, during the channel or the unleashing, and from a defeated or absent character. The orb roll is seeded by kill and player, and a kill is decided once, so a repeated report adds nothing. `GetMoveSpeedPercent` gives the movement check the speed on foot; mounts and caravans keep their own speed.

## Effect levels

A client draws the effects of the player, of the group and of all others at one of four levels each. The rule is `ShowEffectLayer` in `EffectLevels.h`; it runs without a world and changes only what is drawn. Every effect is built from layers of four classes:

| Class | Meaning | Signals only | Reduced | Standard | Ultra |
| --- | --- | --- | --- | --- | --- |
| `Signal` | Danger, direction, start, area, hit | full | full | full | full |
| `Body` | The effect itself | hidden | small and short | full | full |
| `Decor` | Sparks, dust, afterglow | hidden | hidden | full | full |
| `Extra` | Extra fullness for Ultra | hidden | hidden | hidden | full |

- **`Signal` is never suppressed,** at no level, distance or number.
- **Distance and number take only decoration,** and only that of the group and others: `Decor` ends at 30 m or once 24 of their effects play, `Extra` at 15 m or 8. The player's own effects keep theirs. These four numbers are start values for the measurements of #27, not decided.
- Enemies, and a group member who has become hostile, count as others.
- An effect asks once per layer when it starts: the result is hidden, small (smaller and shorter than authored) or full.

The player sets the levels in the HUD settings; they are saved with the other options. All three start at Standard until the owner has compared the levels; their number and names are open too. Today the only decoration is the short flash over the screen at the start of the unleashing: it plays from Standard on.

## Not yet

- The client half beyond the placeholder [combat test arena](combat-arena.md), which binds Tab and shows the cord, the orb flight and the attack signs: transformation, shockwave, enemy wind-up animation, sound and effects. The [effect levels](#effect-levels) wait for them.
- The readability tests with people: low preset, reduced volume, competing effects, raid sample.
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
$expected = 'Orbs', 'SkillDraw', 'Unleash', 'WindUp' | ForEach-Object { "RoadsOfJade.CombatSignal.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 4 combat signal tests to succeed'
}
```

`WindUp` checks the family data, the announced strike and its log, a Champion with a guard raised during its skill and each way a strike ends without a hit. `SkillDraw` covers a chance of 0 and 1000 per mille, the measured share and skills in a row over 100 seeded fights, the cadence between strikes, the same draw for the same seed, and the same draw while a client floods the server with commands. `Orbs` measures the chance over 2,000 kills at four level gaps and covers the Giant's factor, the participation limits, a defeated or absent fighter and a repeated kill report. `Unleash` covers the refused commands, the channel under hits and movement, double damage and speed with their end, and death or leaving at each stage.

The effect levels have one test, `RoadsOfJade.EffectLevels.Layers`: the table for every source, both limits at and beyond their edge, and that signals and the player's own decoration stay in any crowd.

The basic attack has its own five tests; run the same command with the filter `RoadsOfJade.AutoAttack` and expect `Cadence`, `Ends`, `Follows`, `HandOver` and `RejectedCommands`. `Cadence` covers the interval, restarts in quick succession, waiting for a hidden target, the unleashing and its channel. `Ends` covers each end with its reason and that no swing follows. `Follows` covers the pace, also under repeated commands and unleashed, the strike on arrival, a start from afar and each end of the walk. `HandOver` covers abilities with and without the flag, an interrupted cast, a killing blow and the option switched off. `RejectedCommands` covers every refused start and a flood of repeated starts.
