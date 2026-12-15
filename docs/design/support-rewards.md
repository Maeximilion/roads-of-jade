# Support rewards

Status: design, 2026-12-14. Owner decisions 26 to 31, 36 to 39 and 41 to 47 in [content research](../content-research.md) are settled; the rest is a proposal. Nothing here is built yet: it needs the support line, the group system ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)) and the power limits ([#50](https://github.com/Maeximilion/roads-of-jade/issues/50)). Every number is a balance proposal for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55).

## Why

Supporters and healers are the least played role. In Silkroad Online healing creates no hate, and supporters earn experience only through experience-sharing parties ([mechanics reference](sro-mechanics-reference.md)). The owner wants supporters rewarded for real help, in and after fights, without exploits, and only when they commit to support.

## Proposal

Three independent designs (a bonus pool, support as hate, a merit ledger) were each attacked for exploits; this merges the parts that held.

1. **Support line.** One new, fictional China line modelled on the ratios of Silkroad Online's Force line: a single-target heal, a shield, a revive, an intercept and four rings. The healing ring heals over time. The cleansing ring removes debuffs up to a rank tier. The ward ring reduces enemy damage inside it up to a capacity, never immunity. The calming ring lowers the aggro hate of the caster's group.
2. **Credit only for real harm.** Each enemy life keeps a wound pile per helped player, filled only by damage that enemy dealt and capped at the player's missing health, so regeneration, potions, overheal, self-help and player damage earn nothing. Healing and shields draw on the pile; a ward earns the damage it prevented; a cleanse the remaining harm of the removed debuff; a revive at most 25% of the enemy's maximum health, only when that enemy dealt the killing blow; an interrupt or intercept the damage it prevented. Every credit counts once per server key.
3. **Two hate ledgers.** Aggro hate picks the enemy's target: damage times 1.15, taunts, and credited support times 0.5, split across the enemies engaged with the helped player. Support enters the seats only through the hate comparison, never through the third-attacker distance rule, and never sets the first-attacker claim. Reward hate feeds the experience split (decision 25): own damage, own taunts and credited support times 0.5 times the commitment factor.
4. **Strangers** (decision 26). Toward a player outside the helper's group, the helper's reward share is at most 25% of the helped player's share and never takes the claim. Inside a group the group's sharing applies.
5. **Support pool** (decision 27). Each kill creates an extra 20% of its experience for committed supporters, split by credited points over at least 10% of the enemy's maximum health; at least 1% is needed for any share. Help up to 60 s after the kill (180 s for a revive) counts at the same rate. The pool is decided once, after the last window, with one idempotent grant per supporter.
6. **Commitment** (decision 28). The factor is 0 up to one third and full from two thirds of the possible support ranks, linear between, held at its lowest during each enemy life. Changing masteries is locked in combat and in the post-kill window; outside them a reset follows decision 38.
7. **Guards.** No pool share for an enemy more than 10 levels above the supporter; the pool base is capped at the same tier at the supporter's level plus 5. Ring credit needs a manual command from the caster in the last 10 s. Pool experience per supporter has an hourly cap. A 10 s lockout after player damage keeps healing in PvP out of the wound piles and the pool; it earns the separate capped reward of decision 36 instead. Caravan guards, escorts and carts fill no wound pile. Party spawn arming counts only damage.
8. **Recognition.** Lifetime credited support unlocks account-bound titles and later cosmetics; never combat power, never sold.

## Decided by the owner on 2026-12-15

- **Where the support line sits:** decisions 29 to 31. Each line is capped at the character level, lines combine freely, and the support line is a mastery line like the others; full commitment means two thirds of its own maximum.
- **PvP healing** (decisions 36 and 42 to 44): a separate capped reward, paid as experience for the healer's own active job, only in job PvP and only for healing a player of the healer's own side. The cap is 25% of the job experience the healed player earns from the same fight, for healing damage an opposing job player actually dealt. There is no automatic collusion lock: the server logs each job PvP fight, reports conspicuous patterns, and a human decides the sanction. The recommendation was no reward.
- **Revives after a wipe where the enemy survived** (decision 37): not paid.
- **Mastery changes outside combat** (decisions 38 and 39): as in Silkroad Online, only at a town NPC, level by level, for coins and a gathered item, with no cooldown; the shop sells a reset item. Decisions 45 to 47: every rank returns and the price is the hurdle; the gathered item drops from enemies near the player's own level and is bound to the character; the shop item resets a whole line at once without coins and without the gathered item.
- **Unique eligibility** (decision 41): credited help or damage of at least 1% of the Unique's maximum health, built with [#54](https://github.com/Maeximilion/roads-of-jade/issues/54). Today a single support report makes a player eligible for a Unique's full personal loot and experience.

## Open for the owner

- The price of the shop reset item ([MMO-G07-01](https://github.com/Maeximilion/roads-of-jade/issues/50)); the repository defines no shop currency yet.
- Balance values for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55): the 25% share of PvP healing, and the coins and gathered items per reset rank.
