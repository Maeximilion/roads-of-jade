# Player conflict outside the jobs

Status: design, 2026-12-25. The section "Decided" records owner decisions 124, 147 and 159 to 163 in [content research](../content-research.md); everything else is a proposal. Nothing here is built yet: it belongs to [#40](https://github.com/Maeximilion/roads-of-jade/issues/40). Fights between the jobs keep their own rules. Every number is a start value for playtests.

## Decided

- **By agreement.** From level 20 a trader sells capes in five colours. Wearers of different colours can fight, wearers of the same colour cannot. Two players can also agree on a duel. Nobody loses coins or experience, and the defeated player may stand up on the spot after 10 s.
- **Without agreement (raid).** Attacker and victim are at least level 20. The attacker selects the player with Alt and a left click. Safe places stay safe.
- **What a death costs.** In a raid experience and 5% of the coins carried, coins in storage are safe. With an active job and by a player, coins and cargo, no experience. By an enemy, experience.
- **Leaving the world.** Nobody can log out in combat. After a fight against enemies the character stays 10 s, with an active job one minute after the last hit, after a raid or a fight between the jobs 10 minutes. A lost connection counts the same. The character can be attacked during that time, and states run on.
- **Outlaws.** Whoever kills too often loses the towns and finds a dear trader in a hideout. Warnings come before that line. Hunting enemies brings karma back.

## Proposal: karma

One number from -1,000 to +300, starting at 0. The victim's consent decides, not the damage: capes, duels and job fights never touch karma.

| Karma | What applies |
| --- | --- |
| up to +300 | Credit. Every enemy near the own level gives 1. A full credit covers one kill. |
| attack | The name turns pink for 20 s. Everyone may fight back without losing karma. |
| bystander killed | -300, with more than ten levels between the two -600. |
| below 0 | The name is red, everyone may attack. Guards do nothing yet. |
| before -900 | The attack itself opens a warning as soon as the next kill would cross the line: it closes the towns and starts a bounty. Nobody becomes an outlaw without that warning. The karma bar shows the line at all times. |
| -900 | Outlaw: guards attack, towns are closed, the hideout is open. |
| back above -600 | The towns open again. |

- Thanks in chat never change karma, because friends would thank each other clean. Part 3 of content research proposes standing for that, a separate number with titles and looks as its reward.
- Measured help in combat may raise karma a little, as part 3 proposes.
- For a first version this replaces the recovery by time from part 3, because the owner wants hunting to bring karma back.

## Proposal: experience lost on death

A percentage always means the experience the current level needs. The loss stops at an empty bar and the level never falls, so a character that has just reached level 70 stays level 70 and keeps every skill.

| Death | Experience | Coins carried | Equipment |
| --- | --- | --- | --- |
| by an enemy | 2% | none | none |
| in a raid | 1% | 5% | none |
| with an active job, by a player | none | 5%, and the cargo | none |
| with a cape or in a duel | none | none | none |
| with a red name | 4% | 5% | rarely one worn piece |
| as an outlaw | 6% | 10% | often one worn piece |

## Proposal: bounty

- Each town posts a bounty only for deeds in its own region, and the bounty is valid only there.
- The list hangs in the town and can be filtered by players who are online.
- Whoever accepts gets a quest with an outline map without a marker and a sentence such as "last seen by a road guard". It names the kind of guard and never a name, so that no list of NPCs gives the place away. The hint comes from sightings of guards, not from the player's position.
- The reward is renown with the Hunters and the coins the outlaw loses on death. No coins are created, so friends cannot hunt each other for profit.
- The same hunter is paid for the same outlaw at most once a day.

## Server rules and tests

- The server decides consent, colours, levels, safe places, karma, losses and sightings. A client only asks to attack.
- One death is settled once: a second killing blow in the same moment, a reconnect or a zone change never charges twice.
- Cases to test: attacker or victim at level 19; a cape changed in combat; a kill that crosses -900, also from -300 against a much weaker player, and only after the warning; death at 0% experience; logout 1 s before the time runs out; an outlaw standing in a town when the line is crossed; a hint for a player who has left the region.

## Open for the owner

1. The karma lines above, or the rules of Silkroad Online, or closed towns after the first kill.
2. The percentages above, or those of Silkroad Online, or experience lost only to enemies.
3. How long a character stays in the world after a cape fight or a duel. Proposed are 10 s, as after a fight against enemies, because the 10 minutes were decided for raids and fights between the jobs.
