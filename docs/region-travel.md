# Region travel rules

[MMO-G03-05](https://github.com/Maeximilion/roads-of-jade/issues/26) builds the prototype caravan region from Huayin over Huazhou to Chang'an. The map and its assets come separately. These are the server rules of travel in that region, in `RegionTravel.cpp`. They run without a world, so the automation tests cover them, and a map supplies their data: walkable ground areas, marked road sections, zone portals and town recall points. Positions are integer centimetres. Every number is a balance proposal for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55); the rules follow the owner's decisions in chat on 2026-12-14.

## Rules

| Rule | Server behaviour |
| --- | --- |
| Road speed | Players, mounts and caravans move 10% faster on a marked road section (within its half width of the polyline); enemies do not. The server checks each reported move against the base speed, the road bonus when the step starts or ends on the road, the elapsed time (at most 1 s per step, so idle time cannot be saved up for a jump) and 5% allowance for latency. Upward movement is limited to 4 m per second; falling is free. A faster step is refused without moving the traveller. |
| Zone change | Only at a portal's defined exit area, never within 15 s of combat, which would let a loading screen end a fight. A loaded caravan must be in the same zone within 30 m and not in combat or defeated; owner and caravan then arrive together at the defined entry point of the next zone, with ownership and load unchanged. An empty caravan within reach comes along; an empty caravan left elsewhere, for example after a return scroll, does not hold its owner back. |
| Ground rescue | A reported position below or above the walkable ground, outside it or in an unknown zone, or a step whose path crosses ground that is not walkable (checked every metre), puts the traveller back on the last valid ground position, at once and without cost. Nothing is gained: no distance, no escape from combat, no cargo moved ahead. A login at an invalid stored position does the same. A start off the ground is refused. |
| Return scroll | As in Silkroad Online: a scroll returns the player to the recall town after 30 s, during which the player stands still; moving and zone changes are refused, damage does not stop the cast, death does. The scroll is spent at the start, also when cancelled. It is refused within 15 s of combat and with a loaded caravan, which would carry cargo ahead; an empty caravan stays where it is. |
| Pack animal speed | `GetCaravanSpeedPercent` gives a pack animal's speed in percent of a running character as in Silkroad Online: 96% for a fast build and 72% for a heavy one. All animals of a build are equally fast: neither the tier (owner decision of 2026-12-23, which replaces the 4% per tier of decision 35) nor the load (decision 93) changes it. The server passes the result as the caravan's base speed to the move check. |
| Route measurement | `MeasureRoute` returns a route's horizontal length and its travel time at a base speed with the road bonus on road segments. The scale test compares main road and detour gate to gate with it once the map exists. |

Combat state, deaths, scroll counts and the recall town come from other server systems (`MarkCombat`, `SetDefeated`, `SetReturnScrolls`, `SetRecallTown`). Cargo itself belongs to [MMO-G05-02](https://github.com/Maeximilion/roads-of-jade/issues/37); here a caravan is a pack animal owned by a player and either loaded or empty.

## Not yet

- The walkable 3D map, its modules and the measured gate-to-gate times with a walking character and a loaded camel (the rest of #26).
- A piece of planned ground can already be walked before the map exists: the [walk probe](walk-probe.md) builds it from a plan and reports where each walk ended.
- Wiring these rules into the dedicated server's movement and the combat encounter.

## Reproduce the checks

Set `$engine` and, if needed, `UE_SDKS_ROOT` using the pinned [Windows toolchain](zone-network-probe.md#build-and-stage), then build the editor as in the [China combat rules probe](china-combat-probe.md#reproduce-the-checks). From the repository root in PowerShell:

```powershell
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
$editor = Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
$report = Join-Path (Split-Path $project) "Saved/Region/$([guid]::NewGuid())"
New-Item -ItemType Directory -Path $report | Out-Null
& $editor $project '-ExecCmds=Automation RunTests RoadsOfJade.Region' `
    '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$report" `
    "-abslog=$(Join-Path $report 'Editor.log')" -unattended -NoP4 -NoSound -NullRHI `
    -NoWriteUserSettings -stdout -FullStdOutLogOutput
if ($LASTEXITCODE -ne 0) { throw 'Automation process failed' }

$results = Get-Content (Join-Path $report 'index.json') -Raw -ErrorAction Stop | ConvertFrom-Json
$expected = 'GroundRescue', 'ReturnScroll', 'RoadSpeed', 'ZoneChange' | ForEach-Object { "RoadsOfJade.Region.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 4 region tests to succeed'
}
```

`RoadSpeed` checks the road bonus, refused fast steps, saved-up idle time, the climb limit and route times on and off the road. `ZoneChange` covers the refusals (unknown portal, wrong zone, away from the exit, combat of the player or the caravan at the exact 15 s edge, caravan too far or in another zone, defeated) and the joint arrival with load and ownership kept. `GroundRescue` falls through the map, leaves the walkable ground, steps across a gap and logs in at invalid positions. `ReturnScroll` covers the refusals, the rooted cast, damage that does not stop it, the arrival, a cancel, death, and an owner who leaves the recall zone without the empty caravan left behind.
