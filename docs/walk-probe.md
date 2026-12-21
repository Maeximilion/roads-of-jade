# Walk probe

[MMO-G03-05](https://github.com/Maeximilion/roads-of-jade/issues/26) asks that planned ground is walked before it counts: a hole on an intended way blocks its acceptance, and a finding must be found again by its coordinates. The walk probe does that for a piece of plan before any map exists. It builds the plan's triangles as ground in this project, lets the engine's standard character walk every listed way, and reports where each walk ended. It is in `WalkProbe.cpp`.

**The ground is a measuring surface, not a map.** It has no material, no models and no assets. What you see is exactly what collides: the plan's triangles and nothing below them, so a hole in the plan is a hole in the ground.

## The plan

A plan is a JSON file in local centimetres with X north, Y east and Z up, the axes of the town plans and of Unreal:

```json
{
  "vertices": [[0, -300, 0], [2300, -300, 0], [2300, 300, 0], [0, 300, 0]],
  "triangles": [[0, 1, 2], [0, 2, 3]],
  "routes": [{ "id": "A-B", "points": [[200, 0], [2000, 0]] }]
}
```

Triangles name three different vertices, counted from 0, in either winding. A route needs an id and at least two points; the figure starts on the ground at the first point and walks straight from point to point. A plan that breaks one of these rules is refused with its reason. Real plans stay outside this repository; the tests use a synthetic kink.

## What a walk reports

| Field | Meaning |
| --- | --- |
| `end` | `Arrived`; `LeftGround` when there is no ground at the start, or on the way none straight below the figure, ground more than a step (45 cm) below the last ground it walked on, or more than 0.1 s in the air, as on a slope too steep to walk; `TimedOut` when it stayed on the ground but did not arrive in twice the time the route needs plus 5 s, for example in front of an edge it cannot climb |
| `stoppedCm` | Where the feet stood at the end. After `LeftGround`: the last point of the ground below the figure, which is the place to look at |
| `seconds`, `walkedCm`, `routeCm` | The time of the walk, the way the figure really took and the length of the route as planned |

The figure is the engine's `ACharacter` (a capsule of 34 cm radius and 88 cm half height) at the walking speed of the combat rules, 500 cm/s. It counts a point as reached within 20 cm while it stands on the ground, and rounds corners, so it walks a little less than the route is long. It climbs a step of up to 45 cm and stops in front of a higher one. Left to itself the engine's character hangs over an edge and slides down drops of about 70 cm, which it could never climb again; the probe therefore looks at the ground straight below the figure and ends the walk where that is missing or lies more than a step below the last ground it walked on. A figure in the air, sliding down a slope too steep to walk, ends the walk too. Where ground lies above ground, the walk starts on the upper one. It follows the listed ways only. The probe says nothing about camera, turning circle, oncoming traffic, a pack animal or walls, and nothing about how the ground looks.

## Walk a plan

Build the editor once as in [target combat](target-combat.md#reproduce-the-checks) and set `$engine` as described there. From the repository root in PowerShell, with the plan and the report in a folder without spaces:

```powershell
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
$editor = Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
& $editor $project '/Engine/Maps/Entry?game=/Script/RoadsOfJade.WalkProbeMode' -game -NullRHI -unattended -NoSound `
    -UseFixedTimeStep -FPS=60 '-RojWalkPlan=<plan.json>' '-RojWalkReport=<report.json>'
if ($LASTEXITCODE -ne 0) { throw 'No report: the log names the reason after "Walk probe:"' }
```

A run that wrote its report ends with exit code 0. Every other run ends with 1: no readable plan, a broken plan, the same file named for plan and report, a report of an earlier run that could not be removed, or a report that could not be written. A report of an earlier run is deleted at the start.

`-UseFixedTimeStep -FPS=60` makes every run take the same steps, faster than real time. The report lists the routes in the plan's order, with the walking speed, the capsule radius and the number of triangles.

## Reproduce the checks

```powershell
$report = Join-Path (Split-Path $project) "Saved/WalkProbe/$([guid]::NewGuid())"
New-Item -ItemType Directory -Path $report | Out-Null
& $editor $project '-ExecCmds=Automation RunTests RoadsOfJade.WalkProbe' `
    '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$report" `
    "-abslog=$(Join-Path $report 'Editor.log')" -unattended -NoP4 -NoSound -NullRHI `
    -NoWriteUserSettings -stdout -FullStdOutLogOutput
if ($LASTEXITCODE -ne 0) { throw 'Automation process failed' }

$results = Get-Content (Join-Path $report 'index.json') -Raw -ErrorAction Stop | ConvertFrom-Json
$expected = 'Gap', 'Kink', 'Plan', 'Step' | ForEach-Object { "RoadsOfJade.WalkProbe.$_" }
if ((Compare-Object $expected @($results.tests.fullTestPath)) -or
    ($results.tests | Where-Object state -ne 'Success')) {
    throw 'Expected all 4 walk probe tests to succeed'
}
```

`Plan` reads a plan and refuses ten broken ones, each with a reason. `Kink` walks a synthetic kink both ways: two arms that meet at a seam whose corner lies on the other arm's edge, the second arm rising 2 m. Both walks arrive, and their length and time match what `MeasureRoute` of the [region travel rules](region-travel.md) gives for the same points. `Gap` removes 2 m of ground between the arms and expects the place to be found at the edge of the first arm, refuses a start beside the ground without a step, and finds a route that leads over the edge. `Step` puts the second arm 30 cm lower, which is walked both ways, 44 cm lower, which is still a step, 48 cm lower, which leaves the ground at the upper edge, lets it fall away at 63 degrees, which leaves the ground at the top though no step there is higher than 17 cm, also for a route that ends 1.2 m down that slope, and 60 cm higher, which stops the figure in front of it.
