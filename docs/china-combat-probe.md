# China combat rules probe

[MMO-G03-02](https://github.com/Maeximilion/roads-of-jade/issues/23) adds prototype loadouts to the native [target combat encounter](target-combat.md). A new character can equip either origin weapon and use its two starter abilities. Armor is independent of weapon and element training. The same profile can choose Trader, Hunter or Thief from level 30.

## Masteries and armor

The trial grants three mastery ranks per regular level, capped at level 60 for China. A level 30 character can spend 90 ranks across one weapon line and up to two elements. Levels 60 and above share the 180-rank ceiling. Zero-rank entries are omitted. Only the equipped weapon's trained line gives its mastery ability. Either weapon's starter kit remains available on equip. Fire, Ice and Lightning are fictional combat schools.

This trial unlocks actions at the first positive rank. Attributes and each ability's focus cost and cooldown are separate. [#50](https://github.com/Maeximilion/roads-of-jade/issues/50) owns the broader power ceiling and [#55](https://github.com/Maeximilion/roads-of-jade/issues/55) owns the balance comparisons.

| Mastery | Action | Trial values |
| --- | --- | --- |
| Bow | `SteadyAim` | Instant self buff. Bow damage ×1.25 for 6 s. 12 focus, 12 s cooldown. |
| Hengdao | `HengdaoGuard` | Instant self buff. Incoming damage ×0.70 for 6 s. 12 focus, 12 s cooldown. |
| Fire | `FireBolt` | 20 m, 1 s cast, 24 spell damage. 10 focus, no own cooldown. |
| Ice | `FrostGuard` | Instant self buff. Incoming damage ×0.50 for 6 s. 15 focus, 12 s cooldown. |
| Lightning | `Spark` | Instant at 12 m, 16 spell damage. 16 focus, 5 s cooldown. |

| Armor | Incoming enemy attack damage | Outgoing elemental damage |
| --- | ---: | ---: |
| Light cloth | 100% | 100% |
| Medium | 85% | 90% |
| Heavy | 65% | 75% |

An unarmored profile uses the neutral multipliers. Damage multipliers round down, with a minimum of one for a positive hit. Prototype values live in `CharacterProfile.cpp` and `CombatRules.cpp`.

## Equipment, respecs and reconnects

The server validates mastery allocations before replacing them. The encounter validates stored ranks again on entry and profile updates. An invalid allocation grants only the equipped starter kit. Each combatant has one self-buff slot. A successful new self buff replaces the previous one and leaves enemy selection untouched.

The encounter resolves actions due at a timestamp before an equipment or profile update at that timestamp. Removing an ability before its cast completes interrupts it. A buff that is still allowed keeps its original expiry. An unlearned buff or a buff tied to an unequipped weapon is removed. Re-equipping never restores a removed buff. Defeat clears the active buff.

The reconnect probe reuses the same server combatant after leaving the zone and revalidates against the current profile. It preserves health, focus progression, and cooldowns. A permitted buff can continue only until its original expiry. Time spent outside the zone counts. The current probe exercises an in-memory server lifecycle. Login transport and persistence across a server restart need later integration.

## Scripted solo encounters

### Weapon choice

Use level 1, 100 health, no mastery allocation and either starter weapon. Auto attack is off; with it on, the character walks into reach instead of being refused. The enemy stands at 12 m, has 32 health and swings for 9 damage at 2.5 m every second after the first hit.

| Build | Decision and input | Observed result |
| --- | --- | --- |
| Bow | Start `BowShot` at 0 s, move at 0.5 s to interrupt it, and release the instant `PinningArrow` at 1 s for 10 damage. Reposition at 1.2 s, then stand still and fire `BowShot` at 2 s and 3.5 s. | Win at 5 s with 100 health. |
| Hengdao | Try `RisingSlash` at 12 m and get an out-of-range result. Close to 2.5 m at 1 s, commit to the 0.5 s cast for 22 damage, then finish with `HengdaoCut` at 2.5 s after the enemy's return hit. | Win at 2.5 s with 91 health. |

The trial uses the starter kit from #22. `PinningArrow` is the quick-shot identifier from that kit. Its trial behavior is an instant hit.

### Armor comparison

Change only armor protection on the same level 30 profile with one Fire rank, 100 starting health and 100 focus. The encounter has no item grades, so both builds use the same equipment tier. The enemy starts 1 m away with 600 health and deals 20 base damage every second after the first hit. Start Fire Bolt at 0, 1 and 2 s. The three casts land at 1, 2 and 3 s. Remain in range until defeated.

| Armor | Observed time to defeat from start | Observed damage in three casts |
| --- | ---: | ---: |
| Light cloth | 6 s | 72 |
| Medium | 7 s | 63 |
| Heavy | 9 s | 54 |

## Reproduce the checks

Set `$engine` and, if needed, `UE_SDKS_ROOT` using the pinned [Windows toolchain](zone-network-probe.md#build-and-stage). From the repository root in PowerShell:

```powershell
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
$build = Join-Path $engine 'Engine/Build/BatchFiles/Build.bat'
& $build RoadsOfJadeEditor Win64 Development "-Project=$project" -Compiler=VisualStudio2022 `
    -WaitMutex -NoHotReloadFromIDE -NoEngineChanges -MaxParallelActions=4 `
    -UBADisableRemote -NoXGE -NoFASTBuild -NoSNDBS
if ($LASTEXITCODE -ne 0) { throw 'Editor build failed' }

$editor = Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
$report = Join-Path (Split-Path $project) "Saved/ChinaCombat/$([guid]::NewGuid())"
New-Item -ItemType Directory -Path $report | Out-Null
& $editor $project '-ExecCmds=Automation RunTests RoadsOfJade' `
    '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$report" `
    "-abslog=$(Join-Path $report 'Editor.log')" -unattended -NoP4 -NoSound -NullRHI `
    -NoWriteUserSettings -stdout -FullStdOutLogOutput
if ($LASTEXITCODE -ne 0) { throw 'Automation process failed' }

$results = Get-Content (Join-Path $report 'index.json') -Raw -ErrorAction Stop | ConvertFrom-Json
$expected = @(
    'Character.CityRecommendations', 'Character.JobAndArmor', 'Character.OriginWeaponPool',
    'ChinaCombat.Allocation', 'ChinaCombat.ArmorTrial', 'ChinaCombat.BuffLifecycle',
    'ChinaCombat.JobsAndArmor', 'ChinaCombat.SoloWeaponChoices',
    'Combat.BaseFight', 'Combat.CastAndInterruption', 'Combat.RejectedCommands',
    'Combat.TargetSelection', 'Encounter.EventLoot', 'Encounter.HateAndClaims', 'Encounter.PlayerHealth',
    'Encounter.SoloLifecycle', 'Encounter.TierData', 'Region.GroundRescue', 'Region.ReturnScroll',
    'Region.RoadSpeed', 'Region.ZoneChange', 'ZoneCommands.StateTransitions'
) | ForEach-Object { "RoadsOfJade.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 22 project tests to succeed'
}
```

`ArmorTrial` logs survival milliseconds, Fire Bolt hits and total spell damage and repeats each trial to compare the event logs. `BuffLifecycle` covers the effects during a fight, rejected commands, weapon changes, respecs and reconnects with active, unlearned and expired buffs. The existing `Combat` and `Character` suites exercise #22 and the base profile model.

## In-game acceptance still open

Run the same two solo scripts from the ordinary third-person camera in Huayin with the same character, enemy, lighting and starting distance. Use a bow silhouette for the moving quick shot and a Tang-inspired single-edged blade silhouette for the close-range cut. The blade is a historical inspiration, with a final silhouette to be selected after the comparison. Compare light cloth and heavy armor with the same Fire Bolt timing.

Review the wind-up, release, hit and interruption for each weapon alongside the attack sounds at the same playback level. Check whether each action is identifiable from normal combat distance and whether the armor and buff states read during movement. The automation runs have sound and rendering disabled. Animation, audio, silhouettes and Maxi's personal acceptance remain open.
