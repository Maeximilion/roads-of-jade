# Target combat and base kit

Work package [MMO-G03-01](https://github.com/Maeximilion/roads-of-jade/issues/22) defines the server rules for target selection, range, casting, interruption, cooldowns and focus, and a base kit a new character can win a fight with. The rules live in plain C++ (`game/Source/RoadsOfJade/CombatRules.h`) without a world, like the [zone command state](zone-command-probe.md), so automation tests cover them directly. They move to the planned server-only module once it exists. The [China combat rules probe](china-combat-probe.md) adds the prototype loadouts and documents the remaining in-game comparison. The [combat readability package](https://github.com/Maeximilion/roads-of-jade/issues/27) tracks the effect levels.

## Rules

| Topic | Server rule |
| --- | --- |
| Commands | A client sends only IDs: select a target, cycle to the next enemy, clear the selection, start an ability, cancel a cast. Damage, range, time and the cast target never come from the client. Only a player present in the zone can issue commands; a non-player ID as caster is rejected. |
| Time | The server clock is the only time source and never runs backwards; a late command is evaluated at the current server time. Due actions resolve in time order, casts before enemy attacks at the same millisecond, lower IDs first. The same command sequence produces the same combat log. |
| Selection | Any participant still in the zone can be selected, including the own character, allies, traders, objects and defeated enemies. Cycling picks the nearest visible living enemy within 40 m, ties by ID, and wraps around; with no candidate the selection stays. Clearing removes the selection. Movement does not change it. |
| Target ring | `GetTargetStatus` reports valid, no target, gone (left the zone), not hostile, defeated, hidden (line of sight, decided by the world) or out of range for one ability. |
| Starting an ability | Checked in this order: caster present, caster alive and standing, ability known, ability belongs to the equipped weapon, ability cooldown, enough focus, target selected, then the target status above. A rejected command changes nothing. |
| Queue | During a cast, the channel of the unleashing or the global cooldown the server keeps one ability and starts it at the first free moment, before a swing of the basic attack that is due then. A new ability replaces it. A step, cancelling, a cast that is interrupted or loses its target, sitting down, leaving the zone and defeat drop it. A command is still refused at once when no wait can help: unknown ability, another weapon, or an own cooldown that lasts beyond that moment. At the start everything is checked again with the selection of that moment; if it fails, `QueueRefused` carries the reason and nothing is spent. |
| Out of range | The server walks the character up to the target and then acts, as in Silkroad Online (owner decision 114 of 2026-12-22) and as the basic attack does (decision 64): a step every 0.1 s at the speed on foot, in a straight line, without a distance limit. The target of the press stays the target, whatever is selected on the way. Nothing is spent before the ability starts. A step of the player, cancelling, another ability or an attack ends the walk; a target that is gone, defeated or hidden ends it with `QueueRefused`. The auto attack option changes nothing about it: with the option off the ability acts once on arrival and the character then stands. |
| Cast target | The target the ability starts on is locked for the cast. Selecting another target during the cast does not retarget it. |
| Interruption | Moving, cancelling, leaving the zone or being defeated ends a cast. When the cast completes, the locked target is checked again; a target that has left, fallen, become hidden or moved out of range ends the cast without a hit. A normal hit on the caster does not interrupt. |
| Cost and cooldowns | The 1 s global cooldown starts with the ability and also runs after an interrupted cast. Focus cost and the ability cooldown apply only when the ability lands. Focus is an integer pool of 100 that regains one point per 100 ms. |
| Enemies | The first player to hit an enemy draws its attacks. The enemy attacks at a fixed interval while that player is in its range and visible, and stops when the player falls or leaves. |
| Health | Integer values; a player starts with 100. Damage never takes health below zero. |

## Base kit

China is the only playable origin and its weapon pool is the bow and the hengdao ([character model probe](character-model-probe.md)). Either weapon grants two starter abilities. A new character without a weapon or mastery training has none. Identifiers and values are prototype numbers for the rules test, with feel and balance subject to playtests.

| Ability | Weapon | Range | Cast | Cooldown | Focus | Damage |
| --- | --- | --- | --- | --- | --- | --- |
| `BowShot` | Bow | 30 m | 1.5 s | none | 10 | 14 |
| `PinningArrow` | Bow | 30 m | instant | 8 s | 25 | 10 |
| `HengdaoCut` | Hengdao | 3 m | instant | none | 8 | 12 |
| `RisingSlash` | Hengdao | 3 m | 0.5 s | 6 s | 20 | 22 |

## Reproduce the checks

Use the pinned Windows Unreal toolchain from the [zone probe guide](zone-network-probe.md#build-and-stage) and set `$engine` as described there. From the repository root:

```powershell
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
$build = Join-Path $engine 'Engine/Build/BatchFiles/Build.bat'
& $build RoadsOfJadeEditor Win64 Development "-Project=$project" -Compiler=VisualStudio2022 `
    -MaxParallelActions=12 -UBADisableRemote -NoXGE -NoFASTBuild -NoSNDBS
if ($LASTEXITCODE -ne 0) { throw 'Editor build failed' }

$editor = Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
$report = Join-Path (Split-Path $project) "Saved/CombatRules/$([guid]::NewGuid())"
& $editor $project '-ExecCmds=Automation RunTests RoadsOfJade.Combat.' `
    '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$report" `
    -unattended -NoP4 -NoSound -NullRHI -stdout -FullStdOutLogOutput
if ($LASTEXITCODE -ne 0) { throw 'Automation process failed' }

$results = Get-Content (Join-Path $report 'index.json') -Raw -ErrorAction Stop | ConvertFrom-Json
$expected = 'BaseFight', 'CastAndInterruption', 'QueuedAbility', 'RejectedCommands', 'TargetSelection', 'WalkToCast' |
    ForEach-Object { "RoadsOfJade.Combat.$_" }
if ($results.succeeded -ne $expected.Count -or
    (Compare-Object $expected @($results.tests.fullTestPath))) {
    throw 'Expected all six combat tests to succeed'
}
$results.tests | Select-Object fullTestPath, state
```

`BaseFight` gives every launch weapon a kit, wins a melee fight against an enemy that hits back and a ranged fight at distance with a new level 1 character, and repeats the melee fight to compare both combat logs. `RejectedCommands` sends each refused command and checks that health, focus, cooldowns, casts and the log stay unchanged, including a client naming an enemy as caster and a defeated character. `CastAndInterruption` covers moving, cancelling, a switched selection, a target that hides, moves away, falls to another player or leaves the zone, focus regeneration and a late command. `TargetSelection` covers the cycle order, every target ring state and clearing. `QueuedAbility` covers the start during a cast and the global cooldown, replacing, everything that drops the queued ability, each refusal at the start and client commands that leave it alone. `WalkToCast` covers the pace also under repeated presses, the strike on arrival, the locked target, the ends of the walk except a defeated target, an ability that waited first, and that auto attack switched off neither stops the walk nor lets an attack follow.
