# Readability test sheet

For the readability criteria of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27). A person who did not build the game plays the [combat test arena](combat-arena.md); a second one starts the runs and writes. What the computer counts and what the person says go into separate tables. Filled sheets stay outside this repository, with a letter instead of a name.

## What the arena counts

Add `'-RojArenaReadability=<folder>/<file>.csv'` with its full path and the quotes to the start command of the arena. The picture does not change and nothing tells the test person that it counts. Each row is written at once, so a closed window loses nothing; the last line is the summary. An existing file is continued; each start adds a line, with its first count, that names the run, resolution, HUD size, arrangement, auto attack, the switch for the damage numbers of others (on in every run), effect levels, quality and the number of other players; it comes again when one of them changes. A run of the scripted player is named there.

- **Heavy attacks:** one row per heavy attack on the player, `practice` or `heavy`, and `evaded` when the player stood outside the area at the impact, `hit` otherwise. The count shows where the player stood, not that the signal was seen: note it when someone circles all the time. A player who is defeated, hidden or gone at the impact is not counted. Three times in milliseconds follow, all from the moment the attack begins: to the impact, to the first step of the player, and to leaving the area; empty means never. Leaving is the last time for who got away and the first time for who was hit. A step the server takes for the player counts as one too. Each time is as exact as one picture; who got out in the very last one has the time of the impact.
- **Own hits** (only `Crowd`): ten times, right after a hit, the arena asks "Was this hit yours?"; Y is yes, N is no. Five times it was the player's own hit and five times that of one of the others, in mixed order and only when no own one came in the 0.35 s before it or in the same picture. It asks after the practice, never while a heavy attack winds up, and at most every 6 s. One row per question: `ownhit`, `own` or `other`, `right`, `wrong` or `none` after 4 s without an answer, and the time to the answer in milliseconds. Who always says yes gets five of ten.
- **Key to picture:** the time from the moment the game reads a key for a slot, Tab or an attack click until the picture that answers it goes to the graphics card. It leaves out the keyboard, the driver's queue and the monitor. For the whole way film the key and the screen with a phone at 240 pictures per second and count.

## The runs

One command per run. It starts with the same layout and settings for every person, sets HUD size, effect levels and graphics quality, and leaves the saved ones of this computer as they were. The first five heavy attacks are practice, the next ten count, and two seconds after the last one, in `Crowd` also after the last question, the arena closes itself. The summary at the end of the file says `trial passed` or `trial not passed`; a window closed too early says `trial not finished`. If the window closes at once, the file is open in another program or cannot be written: nothing was counted, and its last line belongs to an earlier run.

```powershell
$engine = '<engine folder>'
$folder = '<folder outside the repository>'
$person = 'A'
$run = 'Low'   # Low, Large, Grey, Quiet, Muted or Crowd
# The sounds and effects of this computer, if there are any:
# '-PLUGIN="<folder>/CombatEffects.uplugin"', '-RojArenaEffects=/CombatEffects/Effects.Effects'
$local = @()
$changes = @{ Low = '-ResX=1920', '-ResY=1080'; Large = '-ResX=2560', '-ResY=1440' }
$changes.Grey = $changes.Quiet = $changes.Large
$changes.Muted = $changes.Large + '-NoSound'
$changes.Crowd = $changes.Large + '-RojArenaOthers=9'
$project = (Resolve-Path 'game/RoadsOfJade.uproject').Path
Start-Process (Join-Path $engine 'Engine/Binaries/Win64/UnrealEditor.exe') -Wait -ArgumentList (@("`"$project`"",
    '/Engine/Maps/Entry?game=/Script/RoadsOfJade.CombatArenaMode', '-game', '-windowed', '-ForceRes', "-RojArenaTrial=$run",
    "-RojArenaReadability=`"$folder/$person-$run.csv`"") + $changes[$run] + $local)
```

| Run | What it shows | By hand |
| --- | --- | --- |
| `Low` | 1080p, lowest quality, HUD 100%, effects at Signals only | |
| `Large` | 1440p, high quality, HUD 130%, effects at Standard | |
| `Grey` | As `Large` without colour | Grey filter of Windows on (Settings, Accessibility, Colour filters), afterwards off |
| `Quiet` | As `Large`, hardly any sound | Windows volume at 10%, afterwards back |
| `Muted` | As `Large` without sound | |
| `Crowd` | As `Large` among nine other players who strike and unleash; own effects at Ultra, those of others at Signals only; asks for own hits | Say before that Y is yes and N is no |

`Quiet` and `Muted` only differ from `Large` with the [sounds and effects](combat-effects.md) of this computer; name them in `$local` for every run. The order changes from person to person, so that practice does not favour one run.

## One run

1. **Explain** (1 minute): walking and the slots, and that some attacks can be left before they land. Do not say what announces them, and not that anything is counted.
2. **Start** the command and let the person play until the window closes. The Ershu fights back only after the first hit and makes one attack in four a heavy one. A sign that ends because the Ershu dies does not count. After a defeat the fight starts again by itself and the count goes on. A run takes about four minutes.
3. **Ask** at once, before showing any number.
4. **Read the result** when the person no longer sees the screen: `Get-Content "$folder/$person-$run.csv" -Tail 1`

The road bandit's cleave cannot be tested yet: its movement and sound are missing.

## Can it be passed at all?

`-RojArenaTrialReaction=<ms>` lets a scripted player take the run: it attacks, that long after a heavy attack begins it walks to the side, and that long after a question it gives the right answer. **It replaces no test person:** it reads the fight and not the picture, so it says nothing about whether the sign can be seen or heard, only how much time there is.

Measured on 2026-12-23 with the Ershu, one run each, faster than real time (`-benchmark -fps=60`):

| Reaction | Walked out of | First step after | Out after | Result |
| ---: | ---: | ---: | ---: | --- |
| 300 ms | 10 of 10 | 333 ms | 550 ms | passed |
| 900 ms | 10 of 10 | 933 ms | 1150 ms | passed |
| 1200 ms | 10 of 10 | 1233 ms | 1450 ms | passed |
| 1450 ms | 0 of 10 | 1483 ms | never | not passed |

The attack takes 1500 ms and the way out about 220 ms, so a person has a little more than 1.2 s to notice the sign and set off.

## Measured

| Run | Heavy attacks | Evaded | Hit | Own hits told apart | Key to picture, median | 95% within | File |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| Low | | | | - | | | |
| Large | | | | - | | | |
| Grey | | | | - | | | |
| Quiet | | | | - | | | |
| Muted | | | | - | | | |
| Crowd | | | | | | | |

**Passed** when at least eight of ten heavy attacks were evaded in every run, also muted and on Low, and in `Crowd` at least eight of ten hits were told apart (start values of #27).

Computer, graphics card, monitor and its refresh rate, date and commit:

For each heavy attack that hit, the file tells where it went wrong:

| First step | Leaving | Likely reason |
| --- | --- | --- |
| Empty, or shortly before the impact | Empty | The sign was not noticed, or not understood |
| Early | Empty | The area or the way out was not clear |
| Early | A time | Out, then in again: the end of the danger was not clear |
| In the first few milliseconds | Any | The person was already walking, so the step tells nothing about the sign |

## Said

Write the person's own words, without helping. One line per run and question.

| Question | Low | Large | Grey | Quiet | Muted | Crowd |
| --- | --- | --- | --- | --- | --- | --- |
| What told you that a heavy attack was coming? | | | | | | |
| How did you know where it would hit? | | | | | | |
| How did you notice that you hit something, and that you were hit? | | | | | | |
| Did you ever press something and nothing happened? What did the game say? | | | | | | |
| Was the answer to a key at once, slightly late or late? | | | | | | |
| What was too much, too small or hard to see? | | | | | | |

## Not covered

- **Whether the own hit is recognised:** the count covers the heavy attacks only. In `Crowd` the question about hits stands for it.
- **Final signs:** the runs show what the effects of this computer show. A run counts for #27 only with the signs that stay.
- **A group:** its effects come with [#142](https://github.com/Maeximilion/roads-of-jade/issues/142); until then the others in `Crowd` are strangers.
