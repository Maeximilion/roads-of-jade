# Combat signals and the unleashing

[MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) makes wind-up, hit and danger readable and adds the unleashing on Tab. This page describes the server half: what happens when, and which events a client shows. It extends the [PvE encounter rules](pve-encounters.md) in `CombatRules.cpp` and `EncounterRules.cpp` and runs without a world. The owner's decisions 48 to 52 and 56 in [content research](content-research.md) settle the mechanics; Silkroad Online is the reference ([mechanics reference](design/sro-mechanics-reference.md)). Every number is a balance proposal for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55).

## Enemy attacks

| Step | Rule |
| --- | --- |
| Wind-up | An enemy in reach announces its attack: `AttackWindUp` names the enemy, the locked target, the skill (none for the basic strike) and the time to the strike. The enemy stands still meanwhile. |
| Strike | There is no miss. Whoever was in reach when the wind-up started is hit, also after walking away. A guard raised before the strike lowers its damage. |
| No strike | When the target is gone, defeated or hidden at the strike, or the enemy is defeated or removed, a `CastInterrupted` with the same IDs and the reason ends the signal. |
| Skill | Every tier above Normal has its family's own skill: a longer wind-up and double damage. Each attack draws at random whether it is the skill, with a prototype chance of 25%, so skills can follow each other directly (decision 56). The server draws by enemy, life and attack number; no client command changes the result. |
| Cadence | The interval runs from strike to strike; a skill's longer wind-up delays its strike. |

Each family has its own pace. Small animals strike faster and weaker, heavy creatures slower and harder, and the basic damage per second stays between 4 and 5. No heavy family exists yet.

| Family | Damage | Interval | Wind-up | Skill | Skill wind-up |
| --- | ---: | ---: | ---: | --- | ---: |
| `FieldRat` | 6 | 1.5 s | 0.3 s | `FieldRatLeap` | 1 s |
| `RoadBandit` | 9 | 2 s | 0.5 s | `RoadBanditCleave` | 1.5 s |
| `Ershu` (Unique) | 10 | 2 s | 0.5 s | `ErshuGlideStrike` | 1.5 s |

## The unleashing

| Step | Rule |
| --- | --- |
| Orbs | Five orbs fill the bar. Only killed enemies give them, by chance: 8% per kill for one orb, 40% for a Giant or Party Giant; a Unique fills the whole bar. From six levels above the enemy the chance falls by 0.25 percentage points per level to at least 0.25%, before the Giant's factor. |
| Who rolls | Everyone with at least 10% of the hate on the enemy rolls for themselves; on a Unique, at least 1% of its maximum health in credited damage or support is needed. The player must be present and alive. A full bar and a running unleashing gain nothing. `OrbGained` names the enemy the orb flies from and the player's new count. |
| Channel | Tab sends `Unleash`. With a full bar it starts a 1.5 s channel (`UnleashChannel`). Movement and hits do not stop it; abilities and sitting are blocked, potions are not. Death or leaving the zone ends it, and the orbs stay. |
| Transformation | The end of the channel spends the orbs (`Unleashed`): 60 s of double damage with weapon and spells and double speed on foot. The shockwave is a visible and audible signal of this event and affects nobody. |
| End | After 60 s or at death (`UnleashEnded`). The time also runs while the player is absent. |

The server refuses the command without a full bar, while seated or changing posture, during a cast, during the channel or the unleashing, and from a defeated or absent character. The orb roll is seeded by kill and player, and a kill is decided once, so a repeated report adds nothing. `GetMoveSpeedPercent` gives the movement check the speed on foot; mounts and caravans keep their own speed.

## Not yet

- The client half beyond the placeholder [combat test arena](combat-arena.md), which binds Tab and shows the cord, the orb flight and the attack signs: transformation, shockwave, enemy wind-up animation, sound and effects, and the effect levels for the player's own, the group's and other characters.
- The readability tests with people: low preset, reduced volume, competing effects, raid sample.
- Support credit for orbs on ordinary enemies: with groups ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)).
- The unleashing against players: full effect (decision 48). These rules have no PvP yet.
- Light and shadow unleashing for the Yang and Yin paths and quest lines that improve duration and bonuses (decision 48, [#102](https://github.com/Maeximilion/roads-of-jade/issues/102)).
- Stored orbs across sessions: G04.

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
