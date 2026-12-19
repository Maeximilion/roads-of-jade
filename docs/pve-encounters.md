# Authoritative PvE encounters

[MMO-G03-04](https://github.com/Maeximilion/roads-of-jade/issues/25) turned the [China encounter tiers](china-encounter-tiers.md) into server rules; [MMO-G03-05](https://github.com/Maeximilion/roads-of-jade/issues/26) brought them in line with the owner's decisions 17 to 25 in [content research](content-research.md). They extend the native [target combat encounter](target-combat.md) in `CombatRules.cpp` and keep the tier, family, spawn and loot data in `EncounterRules.cpp`. Everything runs without a world, so the automation tests cover it. Mechanics follow Silkroad Online as a reference ([mechanics reference](design/sro-mechanics-reference.md)); every value below is a balance proposal for playtests ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55)).

## Lifecycle

The server owns each step. Clients send IDs only.

| Step | Rule |
| --- | --- |
| Spawn | A spawn zone names a family, an area level, candidate places and how many enemies are active at once; a Unique zone always spawns its Unique. Each ordinary spawn rolls its tier: Champion about 8.4% and Giant about 1.5% (decision 19), and a party enemy with a very small base chance of 0.5% for everyone or 49.5% on a spawn point that a group kill armed (decision 18). A tier locked at the level falls back to the next lower one: a Party Giant below 30 becomes a Giant, a Giant at 10 a Champion, a Champion below 10 a Normal. A party enemy disarms the spawn point; a party roll that the level turns into a plain tier keeps it armed. Each enemy takes a free candidate place; the server refuses a zone with fewer distinct places than active enemies. |
| Aggro by hate | Each hit adds hate of the damage times 1.15 (decision 24). The enemy keeps a target and one challenger. The challenger takes over with more hate, or when the target has not hit the enemy for two attack intervals; a third attacker takes over only from farther away than the target. When the target dies, leaves or runs beyond the leash, the enemy turns to the present player with the most hate; with nobody left it resets. |
| Chase | An enemy out of reach moves in a straight line towards its target on its attack cadence and attacks once in range. Each attack has a wind-up, which the player sees only for a Unique's skill (decision 65), and tiers above Normal have their family's skill, drawn at random per attack ([combat signals](combat-signals.md)). Navigation follows with the region map. |
| Leash and reset | Each family has a leash range around the enemy's place. A reset returns the enemy to its place at full health and starts a new life; hate, claim and contributions of the old life no longer count. |
| Defeat | The kill is recorded with enemy, life, tier, level, loot profile, place, time, claim holder, aggro holder and each player's hate, and the rewards are decided once. A kill by two or more players with hate arms the spawn point; until groups exist (#142) that stands in for a group kill. The enemy respawns at a free place within its tier's window: Normal 1 to 2 min, Champion 10 to 20 min, Giant 45 to 90 min, Party 15 to 30 min, Party Champion 30 to 60 min, Party Giant 2 to 4 h and Unique 3 to 6 h. |

Tier stats are percentages of the family's Normal values: health 200, 2,000, 1,000, 2,000 and 20,000; damage 100, 150 and 120; experience 200, 1,500, 750, 1,500 and 11,250 (Champion, Giant, Party, Party Champion, Party Giant). Size is data for the client's silhouette scale and never changes reach. A Unique family carries its own values; the Ershu has 150 health and 10 damage every 2 s.

| Family | Health | Damage | Interval | Reach | Move | Leash | Experience |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `FieldRat` | 60 | 6 | 1.5 s | 2.5 m | 4 m/s | 25 m | 10 |
| `RoadBandit` | 70 | 9 | 2 s | 2.5 m | 4.5 m/s | 30 m | 12 |
| `Ershu` (Unique) | 150 | 10 | 2 s | 2.5 m | 5 m/s | 30 m | 60 |

## Player health, regeneration and potions

Maximum health is 100 at level 1 plus 20 per level (320 at level 12, 1,680 at level 80) until the attributes of decision 22 arrive with [#50](https://github.com/Maeximilion/roads-of-jade/issues/50). A level up raises the maximum, not current health.

Regeneration ticks every 4 s (decision 20): 0.8% of maximum health while standing still, 8% while sitting, at least 1 point, nothing in a tick that saw a move or an attack within the last 4 s. Sitting down and standing up take 1.5 s, without regeneration and without abilities. A hit or a move stands a sitting player up. Focus keeps its own regeneration until it becomes mana.

| Potion | Kind | From level | Effect | Lock |
| --- | --- | ---: | --- | ---: |
| `HealthPotion1` to `HealthPotion5` | Grade | 1, 15, 30, 45, 60 | 60, 110, 185, 285 or 410 times 1.02^(level - 1), in five equal steps over 4 s; a second potion's steps wait behind the first's | 1.1 s |
| `HealthGrain` | Percent | 1 | 25% of maximum health at once | 25 s |
| `VigorGrain` | Vigor | 1 | 25% of maximum health and focus at once | 60 s |
| `RegenerationPotion` | Regeneration | 1 | regeneration rate +100% for 10 min | 10 min |

Each kind has its own lock (decision 21). The server sets the potion counts; the inventory follows in G04. Percentage, vigor and regeneration potions come only from crafting or an expensive merchant, never the shop. Grade amounts follow Silkroad Online's ladder at half its size for today's health. The server refuses an unknown potion, none left, a level too low, a running lock, full health and a defeated or absent player. The armor trial of the [China combat rules probe](china-combat-probe.md) keeps the flat 100 health it measured.

## The player's basic attack

Each weapon has a basic attack that the server repeats until the enemy is defeated or the player does something else, with an option to switch that off ([combat signals](combat-signals.md#the-players-basic-attack), decision 62). The server walks the character after a target out of reach (decision 64). Its swings count as damage like any ability: they add hate, claim and contribution and stop standing regeneration. How enemies attack is unchanged.

## Loot claim and rewards

On every tier except the Unique (decision 23):

- **Claim.** The first attacker of an enemy life holds the loot claim. It passes to the player holding aggro at the kill when the claim holder has been dead, logged out or beyond the leash for more than 60 s, or holds less than 10% of the enemy's hate at the kill.
- **One roll** (decision 17). The kill rolls each matching loot row once. A group gets no more loot than a solo player; only party enemies drop more.
- **Pickup.** The claim holder alone for 60 s, then the aggro holder at the kill alone for 60 s, then everyone; when both are the same player the drop is free after 60 s. A full inventory, reported by the server's inventory, leaves the drop on the ground; pickup needs a living, present player within 3 m.
- **Experience** (decision 25). Each player with hate receives the enemy's experience in proportion to that hate.

The named Unique keeps personal loot and experience for every eligible participant: own effective damage or accepted support in that life ([#54](https://github.com/Maeximilion/roads-of-jade/issues/54)). Loot rows key by tier ID, or by the family ID for a named Unique. Coins follow the catalog per tier and double in the level 30 to 54 band and triple from level 55. A row with an event applies only while that event is active; a row with a UTC window only to kills inside it, start included and end excluded.

Grant keys are `<enemy>:<life>:<player>:Experience`, `<enemy>:<life>:<loot row>` for an ordinary kill and `<enemy>:<life>:<player>:<loot row>` for a Unique. The loot row ID is the row's idempotency key and must never change once shipped; the roll is seeded by the key. The server decides a kill's rewards once: a repeated or late kill report, a support report after the kill and an event switched on afterwards change nothing.

## Contributions

The server logs each contribution with enemy, life, phase, source, target, kind, intended amount and actual effect: a player's effective damage on an enemy, and an enemy's attack on a player with the intended damage before armor and buffs separate from the health lost. Other server systems report support once per key: interrupt and intercept need an engaged enemy; healing, consumed shields, buff effects, cleanses and revives need a beneficiary this enemy has hurt in this life. Support adds no hate yet; the [support rewards](design/support-rewards.md) design and decisions 26 to 28 settle how it will.

## Not in this package

- Support hate, the support pool and the support line ([support rewards](design/support-rewards.md)); group sharing by the founder's choice ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)); attributes and mana ([#50](https://github.com/Maeximilion/roads-of-jade/issues/50)).
- The regional encounter budget and raider scaling by cargo value.
- Taunt skills and their safeguard against hate exploits.
- Persistence of grants, drops, potion counts and keepsake fragment counts, drop despawn and the inventory: G04.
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
$expected = 'EventLoot', 'HateAndClaims', 'PlayerHealth', 'SoloLifecycle', 'TierData' |
    ForEach-Object { "RoadsOfJade.Encounter.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 5 encounter tests to succeed'
}
```

`TierData` checks the tier table against the catalog, the measured spawn rates over 100,000 rolls, the level fallbacks, the spawned stats of every tier, the refused zones and the coins and guaranteed items per tier and level band. `SoloLifecycle` follows a level 12 Hengdao character against a field rat through spawn, chase, leash reset, standing and sitting regeneration, refused potion commands, kill, grant keys, pickup and respawn. `HateAndClaims` covers the hate seats, the experience split, one roll per kill, spawn arming and a party respawn, staged pickup between claim and aggro holder, the 60 s claim lapse when gone or beyond the leash, the 10% hate floor and support reports. `EventLoot` kills at both edges of an event window, with the event off and with a window but no event. `PlayerHealth` covers health by level, potion steps and locks, the regeneration potion and a hit that stands a sitting player up.
