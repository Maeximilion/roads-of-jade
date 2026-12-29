# Player conflict outside the jobs

Status: design, 2026-12-29. Decisions 124, 147, 159–163 and 170–172 are recorded in [content research](../content-research.md). [#40](https://github.com/Maeximilion/roads-of-jade/issues/40) covers implementation of player conflict. [#52](https://github.com/Maeximilion/roads-of-jade/issues/52) covers progression simulations, including experience lost on death. The numbers are starting values for playtests.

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

Karma starts at zero. A monster of the character's level gives 30 karma before group sharing and credit scaling. Duels, cape fights and legitimate job fights leave karma alone. The first unlawful kill in a streak costs 30,000 karma. Each later kill in the streak costs 10,000 more than the previous one, with no price cap. The red timer has a separate cap. The proposal keeps the streak across characters on the same account and reduces it by one step for every 24 hours without an unlawful kill.

- Positive karma pays for the first kill. Immediately before charging the second kill, halve any remaining positive balance. Before charging the third or any later kill, remove any positive balance. Negative balances carry forward. The monster reward tapers above +1,000,000 karma without a hard cap. In a group, split the monster reward by contribution.
- Outlaw status begins at or below −1,000,000 and ends strictly above −700,000. Warn the attacker before a pending kill can cross the outlaw threshold or forfeit positive credit.
- At zero karma, the first kill costs as much as hunting 1,000 same-level monsters. Eleven uninterrupted kills at the base streak prices leave −880,000. The twelfth leaves −1,020,000 and triggers outlaw status. Recovering from that balance takes 10,667 same-level monsters to reach −699,990. A character already outlawed at −700,030 stays outlawed after one monster and clears the threshold after the second.
- A separate surcharge for killing a player more than ten levels lower is open for playtesting and owner choice. One proposal adds 30,000 to the applicable streak price. Its price rises by the same 10,000 per streak step.

## Towns, guards and bounties

Outlaws may enter towns and use ordinary merchants at the usual prices and terms. Existing city guards can respond to outlaws. At character level 60 or higher, existing NPC Hunters can respond from city posts and patrols or from caravans near the Jade Road. The character's presence does not spawn responders. Below level 60, ordinary town guards handle enforcement in towns.

Test sight loss, nearby-sector alerts, permanent core posts and bounded pursuit with the actual layouts. Test two simultaneous incidents and mobile distractions. Preserve the active-Thief rules in #40 for the marked city, gate and guard belt. A protected town raid by an active Thief does not cost the victim their own experience, coins, equipment or legal cargo. Existing recovery rights for previously stolen cargo persist.

The bounty is a proposal. Towns post regional bounties valid within their own regions. The town list can be filtered to players who are online. An accepted bounty shows an outline map and a hint drawn from guards' sightings, using the type of guard and no live location. The proposed reward is Hunter renown and coins taken from the outlaw's death loss, with a maximum of one reward per hunter and outlaw per day.

## Experience, coins and equipment lost on death

Experience percentages are shares of the experience needed for the current level. Loss stops at an empty bar. The character keeps their level and skills. Coin percentages apply only to coins carried.

| Death | Experience | Coins carried | Equipment |
| --- | --- | --- | --- |
| By a monster | 2% | None | None |
| In a raid | 1% | 5% | None |
| With an active job, by a player | None | 5%, plus cargo under the job rules | None |
| In a cape fight or duel | None | None | None |
| With a red name | 4% | 5% | Proposed rare loss of one worn item |
| As an outlaw | 6% | 10% | Proposed higher chance of losing one worn item |

Apply the governing protected town, job, duel or cape rules before settling a death. For an ordinary death outside those rules, apply the outlaw row before the red row, then the ordinary cause. The rows never stack. Settle the death once, including its experience, coins, equipment and cargo. A cargo item cannot also be debited as a lost equipment item. Exact chances, eligible worn items and remaining job-cargo edge cases must be tested before implementation.

## Leaving combat and server checks

A character cannot log out during combat. After a fight against enemies the character stays for 10 seconds, with an active job for one minute after the last hit, and after a raid or job fight for 10 minutes. A lost connection counts the same. While the character remains in the world, attacks and timers follow the applicable rules. The delay after a cape fight or duel is still open, with 10 seconds proposed.

The server resolves consent, targeting, flags, karma, visibility, job eligibility and death settlement. Playtests should cover a level-19 participant, cape or job changes in combat, lawful retaliation, an unaffiliated player attacking a pink protected victim, group changes and alternate finishers, delayed hits, threshold warnings, patrol response at levels 59 and 60, a remote outlaw, protected town raids, death at 0% experience, repeated settlement, and logging out just before a timer expires. The progression simulation in #52 should apply the experience loss to partial bars and test a replayed reward separately.
