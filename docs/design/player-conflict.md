# Player conflict outside the jobs

Status: design, 2026-12-30. Decisions 124, 147, 159–163 and 170–178 are recorded in [content research](../content-research.md). [#40](https://github.com/Maeximilion/roads-of-jade/issues/40) covers implementation of player conflict. [#52](https://github.com/Maeximilion/roads-of-jade/issues/52) covers progression simulations, including experience lost on death. The numbers are starting values for playtests.

## Starting a fight

| Situation | Rule |
| --- | --- |
| Duel | Both players agree to fight. The defeated player may stand up on the spot after 10 seconds. |
| Cape fight | The trader sells five cape colours from level 20. Different colours can fight. Matching colours cannot. The defeated player may stand up on the spot after 10 seconds. |
| Raid | An attacker forces combat with Alt and a left click. Both players must be level 20 or higher, outside safe areas and outside a duel, cape fight or legitimate job fight. |
| Job fight | Job combat and protected town raids follow their own role, entry, targeting and cargo rules in #40. |

A raid flags the attacker pink for 20 seconds after their last forced attack. A hit against the attacker does not restart this timer. A victim or defender who legally fights back stays unflagged. When the target's pink flag expires, follow-up attacks stop unless an attacker uses Alt to act again. A projectile that arrives after expiry can make its shooter pink. Expiry alone does not turn a legally launched attack into an unlawful kill.

An unlawful kill turns the killer red. Red lasts five minutes at the first step of the killing streak, with five more minutes at each later step and a maximum of 45 minutes. The red timer expires independently of karma. Outlaw status has its own marker and persists after that timer. Outside safe areas, a valid attack against an unprotected pink target, a red target or an outlaw can be made without a karma penalty.

## Protection and responsibility

Retaliation stays legal. If an initial victim uses Alt to continue against the initial attacker after the attacker's pink flag expires, the victim's pink name does not cancel the protection of the original encounter. A third party who joins to kill the protected victim incurs the unlawful-kill penalty. The server decides from the participants' actions. Friendship, joining or leaving a group, and landing or delegating the last hit do not change who is responsible. An unrelated player attacked first by the original victim can defend themselves in that separate encounter.

The current proposal keeps this protection for five minutes after the attacking side's last forced attack in the encounter. It attributes an unlawful death to each player who contributed unlawfully in the preceding minute. Legal defense and legal assistance to the original victim are excluded. The same attribution should cover contributing damage or control followed by a death to the environment. The playtest must measure the outcome at the protection boundary, with delayed hits and when several people attack the same target. Advancing the red timer only while the character is signed in and outside town remains a proposal.

## Karma and outlaw status

Karma starts at zero. A monster of the character's level gives 3 karma before group sharing. Duels, cape fights and legitimate job fights leave karma alone. The first unlawful kill costs 3,000 karma. Each subsequent unlawful kill while the killer's name is still red adds 1,000 to the previous kill price, regardless of the victim's level. When red expires, the streak ends. A kill at or after expiry starts a fresh streak at 3,000, even if the killer is still an outlaw. Karma already lost carries forward. The red timer keeps its separate 45-minute cap.

- Positive karma has no hard cap. In a group, split the monster reward by contribution. For each unlawful kill, use the balance immediately before settlement to calculate half of the positive excess above +100,000. Subtract that surcharge and the ordinary streak price in the same settlement. A first unlawful kill at exactly +100,000 leaves +97,000. At +120,000 it leaves +107,000. How to round an odd excess and whether high balances slow gains from monsters remain open.
- Outlaw status begins at or below −100,000 and ends strictly above −70,000. Warn the attacker before a pending kill can reach the entry threshold.
- At zero karma, the first kill costs as much as hunting 1,000 same-level monsters. Eleven kills within the same red streak leave −88,000. The twelfth leaves −102,000 and triggers outlaw status. Recovering from that balance takes 10,667 same-level monsters to reach −69,999. A character already outlawed at −70,003 stays outlawed after one monster and clears the threshold after the second.

## Towns, guards and bounties

Outlaws may enter towns and use ordinary merchants at the usual prices and terms. Existing city guards can respond to outlaws. At character level 60 or higher, existing NPC Hunters can respond from city posts and patrols or from caravans near the Jade Road. Below level 60, ordinary town guards handle enforcement in towns.

When a bounty prompts a search, existing NPC Hunters ride out from the nearest staffed guard post or town. They follow actual routes and spread out in the reported area. They do not appear next to the target. Patrol duration and search area remain playtest parameters.

After each death, an outlaw can choose a protected point outside town or a usable regional outlaw hideout. The outdoor point remains available if the region has no usable hideout. Only characters who are currently outlawed can enter or respawn in an outlaw hideout. A red name alone does not grant access. Check current outlaw status when the server admits or respawns a character. Eligible sites and return timing remain for playtests. Thief job hideouts have their own rules in [#39](https://github.com/Maeximilion/roads-of-jade/issues/39), including how cargo can reach them. Returning after death does not move stolen cargo.

Test sight loss, nearby-sector alerts, permanent core posts and bounded pursuit with the actual layouts. Test two simultaneous incidents and mobile distractions. Preserve the active-Thief rules in #40 for the marked city, gate and guard belt. A protected town raid by an active Thief does not cost the victim their own experience, coins, equipment or legal cargo. Existing recovery rights for previously stolen cargo persist.

The bounty is a proposal. Towns post regional bounties valid within their own regions. The town list can be filtered to players who are online. An accepted bounty shows an outline map and a hint drawn from guards' sightings, using the type of guard and no live location. The proposed reward is Hunter renown and coins taken from the outlaw's death loss, with a maximum of one reward per hunter and outlaw per day.

## Experience, coins and equipment lost on death

Experience percentages are shares of the experience needed for the current level. Loss stops at an empty bar. The character keeps their level and skills. Coin percentages apply only to coins carried.

| Death | Experience | Coins carried | Equipment |
| --- | --- | --- | --- |
| By a monster | 2% | None | None |
| In a raid | 2% of the current level's full bar | 5% | None |
| With an active job, by a player | None | 5%, plus cargo under the job rules | None |
| In a cape fight or duel | None | None | None |
| With a red name | 4% | 5% | Proposed rare loss of one worn item |
| As an outlaw | 6% | 10% | Proposed higher chance of losing one worn item |

An ordinary raid death costs two percentage points of the current level's full experience bar. The bar spans the experience needed to advance from the current level to the next. At 20% progress the character keeps 18%, and at 99% they keep 97%. At 2% or less the bar empties. The character keeps their level and skills.

Apply the governing protected town, job, duel or cape rules before settling a death. Outside those rules, the outlaw row takes precedence over the red row, and both normally take precedence over the cause of death. The overlapping experience rate for a red victim in a raid remains open. The former proposal for a 5% minimum no longer applies. The rows never stack. Settle the death once, including its experience, coins, equipment and cargo. A cargo item cannot also be debited as a lost equipment item. Exact chances, eligible worn items and remaining job-cargo edge cases must be tested before implementation.

## Leaving combat and server checks

A character cannot log out during combat. After a fight against enemies the character stays for 10 seconds, with an active job for one minute after the last hit, and after a raid or job fight for 10 minutes. A lost connection counts the same. While the character remains in the world, attacks and timers follow the applicable rules. The delay after a cape fight or duel is still open, with 10 seconds proposed.

The server resolves consent, targeting, flags, karma, visibility, job eligibility and death settlement. Playtests for #40 should cover a level-19 participant, cape or job changes in combat, lawful retaliation, an unaffiliated player attacking a pink protected victim, group changes and alternate finishers, delayed hits, threshold warnings, patrol response at levels 59 and 60, a remote outlaw, protected town raids, repeated settlement, and logging out just before a timer expires. Test hideout entry with an outlaw, a red character without outlaw status and an unflagged character. Test declining the hideout or losing access before return, and verify that stolen cargo stays governed by the job rules. The progression simulation in #52 should test the 2% loss at 0%, 1%, 2%, 20% and 99% progress and test a replayed reward separately.
