# Readability test sheet

For the readability criteria of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27). A person who did not build the game plays the [combat test arena](combat-arena.md); a second one starts the runs and writes. What the computer counts and what the person says go into separate tables. Filled sheets stay outside this repository, with a letter instead of a name.

## What the arena counts

Add `'-RojArenaReadability=<folder>/<file>.csv'` with its full path and the quotes to the start command of the arena. The picture does not change and nothing tells the test person that it counts. Each row is written at once, so a closed window loses nothing; the last line is the summary. An existing file is continued; each start adds a line, with its first count, that names resolution, HUD size, effect levels and quality.

- **Heavy attacks:** one row per heavy attack on the player, `evaded` when the player stood outside the area at the impact, `hit` otherwise. The count shows where the player stood, not that the signal was seen: note it when someone circles all the time. A player who is defeated, hidden or gone at the impact is not counted.
- **Key to picture:** the time from the moment the game reads a key for a slot, Tab or an attack click until the picture that answers it goes to the graphics card. It leaves out the keyboard, the driver's queue and the monitor. For the whole way film the key and the screen with a phone at 240 pictures per second and count.

## The four runs

Start command as in [the arena](combat-arena.md#start), with these changes; the resolution replaces the one in the command. The `#` line of the file names what was really used. The order changes from person to person, so that practice does not favour one run.

| Run | Changes |
| --- | --- |
| Low | `-ResX=1920 -ResY=1080` and `-ExecCmds="Scalability 0"`; HUD size 100% |
| Large | `-ResX=2560 -ResY=1440` and `-ExecCmds="Scalability 3"`; HUD size 130% |
| Without colour | As Large, with the grey filter of Windows (Settings, Accessibility, Colour filters) |
| Low volume | As Large, Windows volume at 10%; once more muted. Only useful with the [sounds and effects](combat-effects.md) of this computer |

Set the HUD size in the HUD settings before each run, and all effects to Standard, in the Low run to Signals only. Auto attack stays on. The arena keeps settings and slots: before each new person set its [saved file](combat-arena.md#start) aside.

## One run

1. **Explain** (1 minute): walking and the slots, and that some attacks can be left before they land. Do not say what announces them.
2. **Practise:** five heavy attacks. Close the arena, delete the file.
3. **Test:** play on a little past ten heavy attacks; the first ten `heavy` rows of the file count. A sign that ends because the Ershu dies has no row. The Ershu fights back only after the first hit and makes one attack in four a heavy one, so this takes two to three minutes. After a defeat the fight starts again by itself and the count goes on.
4. **Ask** at once, before showing any number.

The road bandit's cleave cannot be tested yet: its movement and sound are missing.

## Measured

| Run | Heavy attacks | Evaded | Hit | Key to picture, median | 95% within | File |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| Low | | | | | | |
| Large | | | | | | |
| Without colour | | | | | | |
| Low volume | | | | | | |
| Muted | | | | | | |

**Passed** when at least eight of ten heavy attacks were evaded in every run, also muted and on Low (start value of #27).

Computer, graphics card, monitor and its refresh rate, date and commit:

## Said

Write the person's own words, without helping. One line per run and question.

| Question | Low | Large | Without colour | Low volume | Muted |
| --- | --- | --- | --- | --- | --- |
| What told you that a heavy attack was coming? | | | | | |
| How did you know where it would hit? | | | | | |
| How did you notice that you hit something, and that you were hit? | | | | | |
| Did you ever press something and nothing happened? What did the game say? | | | | | |
| Was the answer to a key at once, slightly late or late? | | | | | |
| What was too much, too small or hard to see? | | | | | |

## Not covered

Competing effects of other players, the raid sample and ten unleashed players side by side need groups or stand-in players and the real effects.
