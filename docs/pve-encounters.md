# Authoritative PvE encounters

[MMO-G03-04](https://github.com/Maeximilion/roads-of-jade/issues/25) turns the [China encounter tiers](china-encounter-tiers.md) into server rules. They extend the native [target combat encounter](target-combat.md) in `CombatRules.cpp` and add the tier, family and loot data in `EncounterRules.cpp`. Everything runs without a world, so the automation tests cover it. Every value below is a balance proposal for playtests ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55)), not a measured result.

## Lifecycle

The server owns each step. Clients send IDs only.

| Step | Rule |
| --- | --- |
| Spawn | A spawn zone names a family, an area level, a tier, candidate places and how many enemies are active at once. Each enemy takes a free candidate place. A zone may upgrade a spawn to a second tier with a chance in per mille (Normal to Champion at 5%, Party to Party Champion at 10% in the catalog). The server refuses a zone whose tier or upgrade tier is locked at its level, or that has fewer distinct places than active enemies. Every spawn is logged with its tier ID and level. |
| Aggro | The first hitter takes aggro. When the target dies, leaves or runs beyond the leash, the enemy turns to the remaining player with the most damage in this life. With nobody left it resets. |
| Chase | An enemy out of reach moves in a straight line towards its target on its attack cadence and attacks once in range. Navigation follows with the region map ([#26](https://github.com/Maeximilion/roads-of-jade/issues/26)). |
| Leash and reset | Each family has a leash range around the enemy's place. A reset returns the enemy to its place at full health and starts a new life. Contributions from the old life no longer count. |
| Defeat | The kill is recorded with enemy, life, tier, level, loot profile, place and time, and the rewards are decided once. The enemy respawns at a free place within its tier's window: Normal 1 to 2 min, Champion 10 to 20 min, Giant 45 to 90 min, Party 15 to 30 min, Party Champion 30 to 60 min, Party Giant 2 to 4 h and Unique 3 to 6 h. |

Tier stats are percentages of the family's Normal values: health 200, 2,000, 1,000, 2,000 and 20,000; damage 100, 150 and 120; experience 200, 1,500, 750, 1,500 and 11,250 (Champion, Giant, Party, Party Champion, Party Giant). Size is data for the client's silhouette scale and never changes reach. A Unique family carries its own values; the Ershu has 150 health and 10 damage every 2 s. Unlock levels: Champion and Party 10, Giant 11, Party Champion 20, Party Giant 30.

| Family | Health | Damage | Interval | Reach | Move | Leash | Experience |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `FieldRat` | 60 | 8 | 2 s | 2.5 m | 4 m/s | 25 m | 10 |
| `RoadBandit` | 70 | 9 | 2 s | 2.5 m | 4.5 m/s | 30 m | 12 |
| `Ershu` (Unique) | 150 | 10 | 2 s | 2.5 m | 5 m/s | 30 m | 60 |

## Player health

Maximum health is 100 at level 1 plus 20 per level (320 at level 12, 1,680 at level 80). A level up raises the maximum, not current health. Five seconds after the last hit a player regains 2% of maximum health per second. A health potion restores 40% of maximum health, has a 15 s cooldown and is refused at full health, without a potion or while defeated. The server sets the potion count; the inventory follows in G04. The armor trial of the [China combat rules probe](china-combat-probe.md) keeps the flat 100 health it measured.

## Contributions and eligibility

The server logs each contribution with enemy, life, phase, source, target, kind, intended amount and actual effect. A hit on an enemy records the player's effective damage. An enemy's attack records the intended damage before armor and buffs separately from the health lost. Other server systems report support once per key: interrupt and intercept need an engaged enemy; healing, consumed shields, buff effects, cleanses and revives need a beneficiary this enemy has hurt in this life. The server refuses support without effect, self-support, a reused key, an unknown or defeated enemy and a report from anyone but a present player.

A player is eligible for a kill with own effective damage or accepted support in that life. Group membership and the last hit add nothing. [#54](https://github.com/Maeximilion/roads-of-jade/issues/54) sets the Unique's phases and builds its chests and contribution meter on this log.

## Rewards

Rewards are personal. For each eligible player the server grants the enemy's experience and rolls every loot row whose profile and level band match the kill. Loot rows key by tier ID, or by the family ID for a named Unique, so the Ershu has its own rows. Coins follow the catalog per tier and double in the level 30 to 54 band and triple from level 55. A row with an event applies only while that event is active. A row with a UTC window applies only to kills inside it, start included and end excluded; a window bounds its row even without an event.

Each grant carries the key `<enemy>:<life>:<player>:<loot row or Experience>`. The loot row ID is the row's idempotency key and must never change once shipped. The roll is seeded by that key, so a replay gives the same result. The server decides a kill's rewards once; a repeated or late kill report, a support report after the kill and an event switched on afterwards change nothing.

A drop lies at the kill place. Its owner may pick it up at once and after a reconnect; every other player may pick it up 2 minutes after the kill. A full inventory, reported by the server's inventory, leaves the drop on the ground. Pickup needs a living, present player within 3 m.

## Not in this package

- The regional encounter budget and raider scaling by cargo value: later packages.
- Enemy wind-up timing, which did not become a criterion of #25, and the attack signals of [#27](https://github.com/Maeximilion/roads-of-jade/issues/27).
- Threat beyond first hit and the fallback above, party membership and shared loot rules: later packages.
- Persistence of grants, drops and keepsake fragment counts, drop despawn and the inventory: G04.
- The playable Ershu fight, its companion waves and chests: [#54](https://github.com/Maeximilion/roads-of-jade/issues/54).

## Reproduce the checks

Set `$engine` and, if needed, `UE_SDKS_ROOT` using the pinned [Windows toolchain](zone-network-probe.md#build-and-stage), then build the editor as in the [China combat rules probe](china-combat-probe.md#reproduce-the-checks). From the repository root in PowerShell:

```powershell
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
$editor = Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
$report = Join-Path (Split-Path $project) "Saved/Encounter/$([guid]::NewGuid())"
New-Item -ItemType Directory -Path $report | Out-Null
& $editor $project '-ExecCmds=Automation RunTests RoadsOfJade.Encounter' `
    '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$report" `
    "-abslog=$(Join-Path $report 'Editor.log')" -unattended -NoP4 -NoSound -NullRHI `
    -NoWriteUserSettings -stdout -FullStdOutLogOutput
if ($LASTEXITCODE -ne 0) { throw 'Automation process failed' }

$results = Get-Content (Join-Path $report 'index.json') -Raw -ErrorAction Stop | ConvertFrom-Json
$expected = 'EventLoot', 'GroupLoot', 'PlayerHealth', 'SoloLifecycle', 'TierData' |
    ForEach-Object { "RoadsOfJade.Encounter.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 5 encounter tests to succeed'
}
```

`TierData` checks the tier table against the catalog, the spawned stats of every tier, the refused zones and the coins and guaranteed items per tier and level band. `SoloLifecycle` follows a level 12 Hengdao character against a field rat through spawn, chase, leash reset, regeneration, potions, kill, grant keys, pickup and respawn. `GroupLoot` has four China characters defeat a Party bandit with a helper's healing report, a disconnecting aggro holder and a bystander, then checks eligibility, personal coins, release after 2 minutes and a full inventory. `EventLoot` kills at both edges of an event window and with the event off. `PlayerHealth` covers health by level, level changes, regeneration and defeat.
