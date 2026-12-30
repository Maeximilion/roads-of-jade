# Content and live-operations research

Status: research proposal from 2026-12-10, not an accepted design. The owner decides scope. The shop remains a later product decision. Any package change needs the governance procedure in docs/gates.md. All items below are options, not commitments. Part 1 covers events, progression, shop and live operations; part 2 lifeskills, estates, housing, fortresses, unstuck and sound design; part 3 the Yin and Yang apex roles and player standing.

Evidence: sources [1]-[19] and [34]-[64] were cross-checked; [20]-[33] and [65]-[84] were not. [85]-[87] and [89] come from review notes and partly rest on search excerpts only. [88] is unchecked. Sources are cited as [N]. GitHub issues are cited as "Issue #N (package ID)". Owner questions in section 13 are F1 to F27. "Information not found" marks facts absent from the repository and research.

## Owner decisions so far

Recorded from the owner's answers in chat on 2026-12-10. Everything else in this document is an option until the owner decides it.

1. **Lifeskills for every character, no fourth job.** Gathering and processing are lifeskills any character can practise. Trader, Hunter and Thief stay the only jobs, because the game revolves around the Jade Road; a smith or similar job is rejected.
2. **Lifeskills grant main character XP** as well as lifeskill XP.
3. **Lifeskills are job-neutral:** each one is useful to Trader, Hunter and Thief, for example papermaking and inkmaking for the Thief's intelligence scrolls.
4. **At most two masteries are active at a time;** every lifeskill can be learned.
5. **Lifeskill names** follow the crafts of the Silk Road era, as translated terms rather than Chinese names (for example Cartwright, Papermaker, Jade Carver). The era itself is still open (F4).
6. **Quality over the cheapest route** in every design choice.
7. **Quality bar:** the game is not and will not become generic generated content; bugs and map glitches are prevented; a stuck character can return to a nearby safe point; sound design is held to the highest bar (recorded as hard rule 7 in `CLAUDE.md`).
8. **Working mode:** one topic at a time. The next topics in order are estates, housing, fortresses, then quality and unstuck. No pop-up questions until the owner asks for them again. From the evening of 2026-12-10 the owner answers closed questions again.

Recorded from the owner's answers in chat on 2026-12-14, on the open questions of the [China encounter tiers](china-encounter-tiers.md):

9. **Level model (F26: A).** China levels regularly to 60, then much more slowly up to the absolute China cap of 80. Europe raises the cap to 100; 110 and 120 are planned for later content. The order of Africa and Rus stays open. `docs/game.md` and `docs/roadmap.md` follow Issue #50 (MMO-G07-01).
10. **Group size: up to five players** (Issue #142). Group encounters are tuned for four; a fifth member is allowed.
11. **Personal loot** (the split is replaced by decision 17; the release stays). Every eligible participant gets their own loot and experience. A drop that its owner does not pick up (for example coins) becomes free for any player after a short time, as in Silkroad Online.
12. **Enemy scaling follows Silkroad Online** as a mechanic reference: a Champion is larger than a Normal enemy and a Giant larger than a Champion, and health and damage scale by tier as there (target values in the [China encounter tiers](china-encounter-tiers.md)). These are targets: the combat kit is extended with player health by level and with healing potions and regeneration so that they are playable, and the paper fights are recomputed then. Names, art and areas of that game are not copied.
13. **Tier unlock levels as in Silkroad Online:** Champion from 10, Giant from 11, Party from 10, Party Champion from 20, Party Giant from 30, so new players meet only Normal enemies and the entry Unique. This also applies to raider groups.
14. **Raiders use the Normal and Champion tiers.** The higher a caravan's cargo value, the more raiders appear and the higher the chance of Party and Party Champion raiders, as Silkroad Online scaled its thieves with trade value, within the unlock levels of decision 13. Decision 91 replaces the Party raiders.
15. **Ershu:** respawn 3 to 6 hours after its defeat, as Silkroad Online's uniques. Keepsake: both a rare direct cosmetic drop and fragments as bad-luck protection (Issue #100).
16. **Event loot rows join MMO-G03-04 now** (route A of F18): loot rows with an event condition, a UTC window and an idempotency key, tested at the window edges, as an added acceptance criterion in Issue #25.

Recorded from the owner's answers in chat later on 2026-12-14, after the [Silkroad Online mechanics reference](design/sro-mechanics-reference.md). Each replaces the matching part of the MMO-G03-04 rules ([PvE encounters](pve-encounters.md)); the code follows in a package the owner assigns.

17. **Group loot as in Silkroad Online.** A kill rolls its loot once, not once per player, so a group gets no more loot than a solo player; only party enemies drop more. The group's founder chooses at formation, for the life of the group: items free for all or shared in turn among members nearby, and coins free for all or split equally among members nearby. A drop its owner leaves still becomes free for any player after a short time (decision 11; Silkroad Online uses 30 s). Party enemies need no group: a solo player may fight them. Their scaling stays as in decision 12 (health x10, x20 and x200).
18. **Party enemies arise in two ways.** A very small base chance on every ordinary spawn from level 10, for everyone, plus a much higher chance where groups hunt: a kill by a group arms the spawn point, which keeps the higher chance until a party enemy appears there. Party Champion from level 20, Party Giant from level 30. This replaces the fixed Party camps.
19. **Champion and Giant as in Silkroad Online.** Every ordinary spawn becomes a Champion with about 8.4% and, from level 11, a Giant with about 1.5%, anywhere. This replaces the 5% Champion chance and the fixed Giant places.
20. **Regeneration as in Silkroad Online, with sitting.** Every 4 s a character regains 0.8% of maximum health and mana while standing still and 8% while sitting; nothing while moving or attacking. Sitting down and standing up take 1.5 s each, and a hit stands a sitting character up.
21. **Potions as in Silkroad Online, with longer locks for the strong kinds.** Grade potions heal a fixed amount that grows with level and the matching attribute, over 4 s, with a 1.1 s lock per potion kind. Percentage potions heal at once with a 25 s lock. Vigor potions restore health and mana by percentage at once with their own 60 s lock, because they are strong. Silkroad Online used about 4 s for both; the longer locks keep open-world fights over caravans from turning into potion races and are balance proposals for #55. Percentage, vigor and regeneration potions (a timed buff on the regeneration rate) come only from play: crafting or an expensive merchant price, never the shop.
22. **Attributes as in Silkroad Online; focus becomes mana.** A character starts with 20 Strength and 20 Intellect, gains one of each per level and three free points per level for either. Maximum health is Strength x 10 x 1.02^(level - 1), maximum mana the same with Intellect. Strength also feeds physical attack and defence, Intellect spell attack and defence. The fixed focus pool becomes a mana pool that grows with Intellect; values follow in the power limits of #50.
23. **Loot claim on ordinary enemies.** For every tier except Uniques, world bosses and region bosses (which keep the contribution rules of #54), the first attacker holds the loot claim. The claim lapses when that player is dead, logged out or beyond the enemy's leash for longer than 60 s (a player killed in PvP usually respawns elsewhere and must not lose the claim to his killers), or holds less than 10% of the enemy's total hate at the kill, so a taunting tank keeps it without dealing much damage; it then passes to the player holding aggro at the kill. The claim holder has 60 s to pick up the drops, then the player holding aggro at the kill has 60 s, then the drops are free for all; when both are the same player, the drops are free after 60 s. This refines decisions 11 and 17 for the time before group sharing (#142). The 10% is a balance proposal. Open balance task: taunt skills must not let damage builds steal claims by levelling a taunt on the side; the safeguard is decided with the owner when taunt skills are designed. Decision 107 settles it.
24. **Aggro by hate as in Silkroad Online.** An enemy tracks its target and one challenger. Each hit adds hate of about the damage times 1.15; taunt skills that add or remove hate are planned. The challenger takes over with more hate, or when the target has not hit the enemy for two attack intervals; a third attacker takes over only from farther away than the target. This replaces first-hit aggro.
25. **Experience on ordinary enemies by hate share.** Until groups exist (#142), each player with hate on an ordinary enemy receives its experience in proportion to that hate, so a taunting tank earns experience too. Uniques keep #54. The taunt safeguard of decision 23 applies here as well.

Recorded from the owner's answers in chat later on 2026-12-14, on rewarding supporters and healers (the least played role). The design comparison behind them is summarized in [support rewards](design/support-rewards.md); the support line and its skills are not built yet.

26. **Support counts toward strangers, capped.** Effective help (healing, shields, cleanses, revives, interrupts and intercepts against damage an enemy actually dealt) earns a share of experience also when the helped player is not in the helper's group. Toward a player outside the helper's group that share is at most 25% of the helped player's share, and help never takes the loot claim. Within a group the group's sharing applies (#142). The 25% is a balance proposal.
27. **A support pool on top of each kill.** Every kill with experience creates an extra 20% of that experience for the committed supporters of the kill, never deducted from anyone else; help up to 60 s after the kill (180 s for revives) counts toward it. The 20% is a balance proposal.
28. **Rewards scale with commitment to support.** Players who learned a few support skills on the side earn almost nothing; the reward rises linearly with the support line's ranks and is full from two thirds of the possible ranks, measured at its lowest during each fight. Decisions 29 to 31 settle where the support line sits.

Recorded from the owner's answers in chat later on 2026-12-14, on the China mastery system:

29. **Each mastery line is capped at the character level,** as in Silkroad Online. With 3 ranks per level, three lines can be full. Decision 28's "two thirds of the possible ranks" is measured against the support line's own maximum. How the budget grows from level 60 to the China cap of 80 belongs to #50.
30. **Lines combine freely,** as in Silkroad Online: weapons, elements and the support line in any mix, two weapon lines included; only the budget and the cap per line limit a build. This replaces "one weapon line plus up to two elements" of the China combat rules probe.
31. **China gets a third weapon line,** a Tang-era polearm (for example the qiang spear or the ji halberd), as its own content topic with research and provenance in a later package. The support line is a mastery line like the others, modelled on Silkroad Online's Force line.

Recorded from the owner's answers in chat later on 2026-12-14, on travel in the caravan region ([region travel rules](region-travel.md)):

32. **The Jade Road's 10% speed bonus applies to players, mounts and caravans,** not to enemies, so pursuers gain nothing on the road.
33. **Return scroll as in Silkroad Online plus an automatic rescue.** A cheap scroll from a merchant returns a player to the recall town after 30 s standing still; only death stops it; not within 15 s of combat and not with a loaded caravan. A player who falls through the map or reports or logs in at an invalid position goes back to the last valid ground position at once, without cost, without gain and without ending combat. The 30 s and 15 s are balance proposals.
34. **Zone changes only out of combat, with the caravan.** No zone change within 15 s of combat. A trader's caravan within 30 m changes zone with its owner and both arrive at the defined entry point; without a loaded caravan the trader does not pass. An empty caravan left elsewhere, for example after a return scroll, does not hold its owner back, so nobody is locked in a zone. The numbers are balance proposals.
35. **Pack animals: build as in Silkroad Online, slowed by load, faster by tier.** A fast pack animal runs at 96% and a heavy one at 72% of a running character, and the heavy one carries more. Load slows it by up to 20% at full capacity, so an empty animal is faster than a loaded one, and each higher tier adds 4%; it never outruns a running character. Silkroad Online itself has no load slowdown and no tier speed; the numbers are balance proposals. Decision 93 removes the slowdown by load. Decision 126 removes the 4% per tier and adds health, protection and room.

Recorded from the owner's answers in chat on 2026-12-15, on the open points of [support rewards](design/support-rewards.md), mastery resets and the caravan leash:

36. **Healing in PvP earns a capped reward, paid as job experience.** It is a reward of its own, apart from the support pool of decision 27, which stays closed to PvP healing. The cap, whose job experience it is and the guard against two players farming each other are open and are decided with the owner before it is built.
37. **Revives after a wipe are not paid.** When the group wiped and the enemy survived, a revive earns no support reward, so dying on purpose pays nothing.
38. **Resets of combat mastery lines as in Silkroad Online.** This covers the combat lines of decisions 29 to 31; switching the two active lifeskill masteries stays open question 9 of part 2. There is no free switching. A player lowers a skill or a mastery only at a town NPC, level by level, each level for coins and a gathered item, and gets back only a part of the skill points (replaced by decision 45: every rank returns); a mastery level can be lowered only when no learned skill needs it; there is no cooldown. The owner's reason: nobody should level quickly as a supporter and then switch cheaply. Costs and the returned share are balance proposals for #55. Not built yet: the [China combat rules probe](china-combat-probe.md) still replaces a validated allocation freely. The Silkroad values (one potion from ten dropped items per skill level, 80% of the skill points returned, a coin cost that rises with the level) come from a single guide of 2017 and are not in the checked [mechanics reference](design/sro-mechanics-reference.md): [It Still Works: How to Reset the Skills for "Silkroad"](https://itstillworks.com/12498373/how-to-reset-the-skills-for-silkroad).
39. **The shop sells a reset item with a full refund, as in Silkroad Online.** It returns every skill point instead of the part of decision 38. Decision 47 sets what it does now that every rank returns, and decision 70 replaces the full refund: 80% of the skill points, the same as without the item. This is pay-to-skip, which is a power question in a game with open-world job PvP: this entry records the owner's decision for the item, and the item stays under the PvP power limits of G07. Its price, and whether it also replaces the coin cost and the gathered item, are open and belong to the monetization limit of [MMO-G07-01](https://github.com/Maeximilion/roads-of-jade/issues/50). Claude's note, not a decision: the item makes the shortcut that decision 38 closes cheap for paying players.
40. **A leash of 100 m between an owner and the transport they lead,** as in Silkroad Online: the owner cannot move farther away from it. The 100 m is a balance proposal for #55. Not built yet; how the leash meets the return scroll of decision 33, which leaves an empty caravan behind, is settled when it is built.
41. **A Unique's personal loot and experience need a minimum of help.** A player is eligible only with credited help or damage of at least 1% of the Unique's maximum health; today a single support report is enough. It is built with [#54](https://github.com/Maeximilion/roads-of-jade/issues/54). The 1% is a balance proposal.

Recorded from the owner's answers in chat later on 2026-12-15, on the details decisions 36, 38 and 39 left open:

42. **The healing reward of decision 36 applies only in job PvP.** Job PvP is a Thief against a Trader or a Hunter, and a Hunter against a Thief. The healer earns experience for their own active job, and only for healing a player of their own side. Without an active job, and in PvP outside the jobs, healing earns nothing.
43. **The cap is a share of the fight.** As toward strangers in PvE (decision 26), the healer earns at most 25% of the job experience the healed player earns from the same fight, and only for healing damage that an opposing job player actually dealt. A fight that pays the healed player nothing pays the healer nothing. The 25% is a balance proposal for #55.
44. **No automatic collusion lock on job PvP rewards.** Trophies, job experience and wages from job PvP are not withheld because of a shared guild, a friends list, a device or a payment method, and the yield does not decline per pair of players; this replaces that proposal in "Cross-cutting: rules for all seven topics". Instead the server logs every job PvP fight so that an admin can retrace it (who damaged, healed and revived whom, when and by how much) and reports conspicuous patterns for review, for example the same players meeting again and again. A human decides the sanction, up to a ban. The proposals elsewhere in this document that build on "unconnected" players are not rewritten here: the trophy texts follow this decision when trophies are built, and karma, renown and standing are not job PvP rewards and stay open. The owner's reasons: a lock by guild or friends list breaks the game while there are few players, and a supporter who hides, revives team mates and withdraws plays a valid tactic. In Silkroad Online healing earns no job experience; whether it guards job experience against collusion automatically: information not found.
45. **A mastery reset returns every rank; the price is the hurdle.** This replaces the partial return of decision 38: ranks come with the level here (three per level) and are not earned skill points as in Silkroad Online, so a partial return would lose ranks for good. Each lowered rank costs coins and the gathered item, and both rise with the rank. The amounts are balance proposals for #55. Decision 70 adds earned skill points for the skills themselves; of those a reset returns 80%.
46. **The gathered item drops from enemies near the player's own level and is bound to the character,** as in Silkroad Online. It cannot be traded, so a player who wants to switch plays at their own level; coins alone are not enough.
47. **The shop item of decision 39 resets a whole mastery line at once,** without coins and without the gathered item, and is used at the town NPC like any reset. The price is open: the repository defines no shop currency and no price level yet; it belongs to [MMO-G07-01](https://github.com/Maeximilion/roads-of-jade/issues/50). Claude's note, not a decision: of the options offered this is the largest advantage for real money; the item stays under the PvP power limits of G07.

Recorded from the owner's answers in chat on 2026-12-15, on the unleashing and enemy attacks of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) ([combat signals](combat-signals.md)):

48. **The unleashing works as Silkroad Online's berserk:** 60 s of double damage and double speed on foot, with full effect in job PvP and open-world PvP too. Once a character has chosen a path, its style changes: light for Yang, shadow for Yin. Larger quest lines can later extend its duration and bonuses. The owner also likes the weight of Silkroad's effects and sound there; ours are original work. Claude's note, not a decision: full effect makes a full bar a large advantage in raids on caravans, so #55 compares it.
49. **Only killed enemies fill the bar, by chance.** As in Silkroad Online an orb flies from the killed enemy to the player: 8% per kill, 40% from a Giant, all five from a Unique, less from enemies far below the player's level, none while unleashed. Different from there, everyone who took part rolls, not only the last hitter: at least 10% of the hate, or 1% of a Unique's health; healers and protectors join with groups (#142).
50. **A short channel before the transformation:** 1.5 s, movement allowed, no abilities; hits do not stop it, death does. The orbs are spent only when it succeeds.
51. **The shockwave of the transformation is show and signal only,** without damage or push.
52. **Enemy attacks as in Silkroad Online: announced, and they never miss.** Protection comes from skills, not from walking away. Stronger enemies have their own skills with their own wind-up times. Small, fast animals strike faster and weaker, heavy ones slower and harder, balanced so that neither feels too fast or too slow. The numbers are balance proposals. Decision 87 lets a player walk out of heavy attacks.

Recorded from the owner's answers in chat later on 2026-12-15, on the [combat HUD](design/combat-hud.md) of MMO-G03-06:

53. **Classic HUD layout as in Silkroad Online:** the player and the target at the top left, the main bar at the bottom centre with ten slots on four pages (F1 to F4). The alternative with everything close to the character was not chosen. The arrangement follows the genre; icons, frames and effects are original work.
54. **A bar of the player's own, as in Silkroad Online:** ten more slots that the player moves, turns, folds, locks and fills freely. It is used with Alt and a digit, because Space, the key Silkroad Online uses for it, is our jump key. Unlike there, its position is saved.
55. **The second HUD draft is the template for the game:** the cord of five orbs that becomes the clock of the unleashing, the ring and teeth signs for enemy attacks, outlined guard abilities instead of marked ground, and reasons in words for refused actions. The art itself is not part of the approval. Decision 87 shows a Unique's heavy attack on the ground.

Recorded from the owner's answers in chat on 2026-12-16 and 2026-12-19, after the first HUD in the test arena and two further drafts ([combat HUD](design/combat-hud.md), [reference](design/sro-mechanics-reference.md)):

56. **An enemy's announced skill comes at random, as in Silkroad Online,** not on every fourth attack. Two or more skills in a row are allowed; the owner declined a rule against that. How often a skill comes stays a balance value.
57. **The HUD keeps the structure of Silkroad Online, modernised in our own style, and looks like a mix of it and Black Desert Online:** floating bars and names instead of boxes, translucent windows, fine lines. The target moves to the top centre, which changes decision 53 in that point. The inventory and the merchant follow the same direction; only their structure is meant, their rules stay open. Every drawing, name and text is original work.
58. **Arrangement A is the default:** health and focus at the portrait in the top left. Arrangement B, with both bars above the main bar, is a choice in the settings.
59. **The default HUD is small, as in a classic MMO, and the player can change its size.** Group frames come later and need the room.
60. **The unleashing shows at the portrait, not as a title:** the beads glow when the bar is full, burn while it lasts and go out one after the other. No text appears in the middle of the screen; the player notices it anyway.
61. **The fourth HUD draft is the template for now** and replaces the second one of decision 55, whose cord, attack signs, outlined guard abilities and reasons in words stay. The art is not approved; a painted concept image is outstanding.

Recorded from the owner's answers in chat on 2026-12-19, on the basic attack and the HUD of MMO-G03-06 ([combat signals](combat-signals.md), [reference](design/sro-mechanics-reference.md), "Auto attack"):

62. **Auto attack as in Silkroad Online, and the player can switch it off.** One command starts the basic attack on an enemy and the server repeats it. How it behaves when it is off, the values and the fight against other players were not part of the answer.
63. **The running unleashing is not shown as a buff below the health bar.** The burning cord at the portrait is enough.

Recorded from the owner's answer in chat on 2026-12-20, after auto attack in the test arena:

64. **On auto attack the character follows its target by itself, as in Silkroad Online.** The server moves it; whether the attack resumes by itself after the player's own step stays open.
65. **Enemy attacks show no warning, as in Silkroad Online, neither light nor heavy ones; Uniques may keep it for their own attack patterns.** This changes decision 52 in the point "announced" (attacks still never miss and keep their wind-up time) and limits the attack signs and outlined guards of decision 55 to the skills of Uniques. The small ring for a basic strike is gone. Decision 87 adds the ground area for heavy attacks of Uniques.
66. **After the player's own step the auto attack does not resume by itself, as in Silkroad Online.** A move ends it, and a new command starts it again. This settles the point decision 64 left open; the game already behaves so.

Recorded from the owner's answers in chat on 2026-12-22, on the shop, upgrading, skills and graphics (details in the issues named):

67. **Pick-up pets: three earned stages and a faster one in the shop** ([#194](https://github.com/Maeximilion/roads-of-jade/issues/194)). Every player can earn a pick-up pet through a quest line; it moves at 100% of a running character, at 150% after a second quest line in the mid game and at 200% after a third in the end game. The quest lines start at levels 10, 40 and 70. The shop sells one at 240%. Claude's proposals, not a decision: it never picks up job cargo or PvP loot, rests while its owner leads cargo and for 15 s after PvP, and [#53](https://github.com/Maeximilion/roads-of-jade/issues/53) measures the extra yield per hour before the shop opens.
68. **Shop mounts have a bounded advantage** ([#133](https://github.com/Maeximilion/roads-of-jade/issues/133), [#194](https://github.com/Maeximilion/roads-of-jade/issues/194)). They grow with the character's level instead of being bought tier by tier, and run 25% faster than the matching horse: about 225, 238, 263 and 300% of a running character against 180, 190, 210 and 240%. With an active job and after PvP they run at the horse's speed. The owner's reason: the shop has to pay for the servers. The horse speeds and the time after PvP (15 s) are balance proposals. Decisions 67 and 68 are the recorded, bounded exceptions that hard rule 3 of `CLAUDE.md` asks for. Claude's note, not a decision: a character without an active job keeps the advantage until the first PvP hit, so it still helps in reaching or avoiding a fight.
69. **Upgrading equipment stays close to Silkroad Online** ([#192](https://github.com/Maeximilion/roads-of-jade/issues/192)). Elixirs raise an item step by step, in China up to +7. A failure sets it back to +0, and from +5 on it can also destroy the item. The gentler variant without breaking and crafting without chance were not chosen. Chances and costs are balance proposals. Claude's proposal, not a decision: elixirs, protection and better chances are never sold for real money; decision 75 settles it for protection and better chances.
70. **Skills cost skill points, ranks stay free** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). Each level gives three free ranks for the mastery lines, as before; learning and raising a skill costs earned skill points. Normal levelling covers about 80% of what three full lines need, the rest is earned on the side. Nobody gains skill points by keeping a line below the character level, unlike in Silkroad Online. A reset returns 80% of the skill points spent, as Silkroad Online's reset quest did according to old player guides, and the shop item of decisions 39 and 47 returns the same 80%; the ranks still all return (decision 45). Unlike here, Silkroad Online's shop also sold a potion with a full refund.
71. **Equipment counts in full everywhere, job PvP included** ([#50](https://github.com/Maeximilion/roads-of-jade/issues/50)). There is no common cap in job PvP. The 5% test value of [#55](https://github.com/Maeximilion/roads-of-jade/issues/55) still covers only the level advantage with equal equipment. Decision 112 drops it. Claude's note, not a decision: together with decision 69 this favours long-time players strongly in raids, so #55 measures how often a weaker escort still wins.
72. **Looks decide the triangle count; Ultra aims at 120 FPS on the owner's PC,** also in fights with many players and enemies, for example against a Unique or between guilds ([#106](https://github.com/Maeximilion/roads-of-jade/issues/106)). Old games are no yardstick for model detail. Resolution and the number of fighters in the test are proposals in #106. Not measured yet.

Recorded from the owner's answers in chat later on 2026-12-22, on looks, the unleashing, actions, companions, horses, mail, music and night (details in the issues named; everything not stated here is still a proposal there):

73. **Equipment looks familiar, but our own** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). Silhouette and sense of size give the same feeling as in Silkroad Online, and each grade looks more splendid than the last. Patterns, parts and details are new, after Tang-era models and with today's graphics; nothing is recreated one to one.
74. **The upgrade shows from +3 on and grows** ([#192](https://github.com/Maeximilion/roads-of-jade/issues/192)). +3 a fine shimmer, +5 a clear glow on the blade, +7 an effect of its own with a quiet sound. Up to +2 nothing shows, and armour stays more restrained than weapons. Claude's proposals, not a decision: the steps for armour, and that glow and sound never give away a player whom fog, night or a hiding place conceals.
75. **All four kinds of upgrade protection exist, but only earned** ([#192](https://github.com/Maeximilion/roads-of-jade/issues/192)): an item does not break, the plus falls to +4 instead of +0, a try gets a better chance (5 percentage points there), the maximum durability stays. They come rarely from enemies and from alchemy, never for real money. In Silkroad Online the first two were sold in the shop only, according to a fan database. Drop chances and the limit per item are balance proposals. That a failure which does not destroy the item lowers its maximum durability is a proposal in #192; without it the fourth kind has no use.
76. **The unleashed character is 10 to 15% larger** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)), with an aura, a stronger posture and a glowing weapon; hit area and reach stay the same. For the sound the owner currently prefers weight and a Chinese colour without a pulse, with the nostalgia of the reference; attacks sound deeper and more epic while it lasts. #27 holds the analysis of the reference the owner asked for. Claude's proposal, not a decision: references are measured, never copied, and the owner makes the final choice by ear. This adds to decisions 48 and 60.
77. **In the second stage of the unleashing, the one of Yin and Yang, the character is about 30% larger** ([#102](https://github.com/Maeximilion/roads-of-jade/issues/102)), as in Silkroad Online; hit area and reach stay the same. Whether it is a stage of its own or only the changed style of decision 48, and what else it does, stays open in #102.
78. **All emotes and actions of Silkroad Online come into the game** ([#146](https://github.com/Maeximilion/roads-of-jade/issues/146), [#199](https://github.com/Maeximilion/roads-of-jade/issues/199)), as movements, symbols and names of our own.
79. **Automatic potions everywhere, as in Silkroad Online** ([#199](https://github.com/Maeximilion/roads-of-jade/issues/199)). The player sets a threshold for health and one for mana, and it also works in fights against players. Claude's proposals, not a decision: free for everyone, with the same locks as by hand (decision 21), grade potions only, and #55 compares fights with and without it.
80. **A player can follow any other player, strangers included,** as in Silkroad Online ([#199](https://github.com/Maeximilion/roads-of-jade/issues/199)). Whether the followed player sees it or can block it is open.
81. **Combat and pick-up companions get hungry and die at 0%** ([#194](https://github.com/Maeximilion/roads-of-jade/issues/194)). Reviving one costs coins, so the animal is not lost. In Silkroad Online this held for the combat companion only; its pick-up pet was rented for a time. Only the wolf can be attacked, by enemies and by opponents in PvP; the pick-up companion is never a target. Claude's proposals, not a decision: the hunger times, and that food and revival are never sold for real money.
82. **Horses come from a summoning scroll first, as in Silkroad Online, and permanently through quest lines later** ([#133](https://github.com/Maeximilion/roads-of-jade/issues/133)). The scrolls start at levels 20, 40, 60 and 75, the quest lines for the matching permanent horse at levels 30, 50, 70 and 80. Whether each summon uses up a scroll, its price and what happens when a permanent horse falls are proposals in #133.
83. **Letters between players carry text only, as in Silkroad Online** ([#200](https://github.com/Maeximilion/roads-of-jade/issues/200)). Goods and coins change hands through trade and the market; rewards of the game may arrive as system mail. Claude's proposal, not a decision: only when the bag is full.
84. **Music plays with pauses** ([#201](https://github.com/Maeximilion/roads-of-jade/issues/201)). A theme plays on arrival and again later, with the sounds of the world in between. Every city and region has its own theme; Uniques and the fortress battle have their own pieces.
85. **Day and night change, and at night players see less far** ([#201](https://github.com/Maeximilion/roads-of-jade/issues/201), [#44](https://github.com/Maeximilion/roads-of-jade/issues/44), [#45](https://github.com/Maeximilion/roads-of-jade/issues/45)). Low and high graphics must stay equally fair. Claude's proposals, not a decision: the server sets the sight range with a fixed minimum; its size, the length of the night, the effect of lanterns and whether enemies also see less far are open.
86. **Spent attribute points can be reset, earned or with a shop item** ([#50](https://github.com/Maeximilion/roads-of-jade/issues/50)). Both ways return every free point of decision 22, so the shop item gives no extra points. It saves only the coins and the gathered item, as in decision 47. Claude's note, not a decision: like that item it stays under the PvP power limits of G07. Silkroad Online sold such a scroll in its shop. Prices and a waiting time are open.

Recorded from the owner's answers in chat later on 2026-12-22, on attacks, admin tools, caravans, thieves and escorts (details in the issues named; everything not stated here is still a proposal there):

87. **Light attacks always hit, heavy ones can be walked out of** ([#188](https://github.com/Maeximilion/roads-of-jade/issues/188), [#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). A heavy attack hits an area, and whoever leaves it before the impact takes no damage. Movement and sound announce it for every enemy; only Uniques also show the area on the ground. As in Silkroad Online only the species decides which attacks an enemy has, so Champion, Giant and Party have no extra attack of their own. This changes decisions 52, 55 and 65. The server rule and the area on the ground are built for the three families of MMO-G03-06 ([combat signals](combat-signals.md)); movement and sound follow.
88. **Enemies get full movement and carry weapons** ([#205](https://github.com/Maeximilion/roads-of-jade/issues/205)). They get animations for resting, walking, jogging and running, and suitable ones carry a weapon and attack with it. Human enemies such as bandits and NPC thieves have their own weapons, armour and skills that grow with the level. The player character also gets resting and further movements as in Silkroad Online.
89. **Admins can spawn items and enemies and take over any enemy, a Unique included** ([#204](https://github.com/Maeximilion/roads-of-jade/issues/204), [#54](https://github.com/Maeximilion/roads-of-jade/issues/54)). The enemy keeps its values and attacks, and nothing marks it for players. The admin steers it or lets the normal control run. It may leave its area; its loot then rises in steps up to 50%, rare items less, also for a Unique placed elsewhere for an event. A Unique the admin steers gives more loot. Spawned items are marked and bound; a replacement for an item lost to a bug is neither. Admin characters have the maximum level, gain no experience, use a free camera and choose a look of Yin or Yang.
90. **Penalties are stepped, and nobody is banned without evidence** ([#203](https://github.com/Maeximilion/roads-of-jade/issues/203)). After warnings, severe cases are punished hard at once. The server logs automatically and keeps the logs only briefly; only conspicuous events are stored for good and are handled quickly. The periods are proposals in #203.
91. **NPC thieves come in waves as in Silkroad Online, every 60 to 240 s** ([#41](https://github.com/Maeximilion/roads-of-jade/issues/41)). They appear out of sight and run in. Targets follow hate: first the trader and the pack animal, then it changes, and several thieves have different targets. More stars bring more and stronger thieves. Ordinary thieves and Champions only, as in Silkroad Online, where 2% of them are Champions; no Giant, Party or elite thieves. This replaces the Party raiders of decision 14. Numbers and levels per star are starting values in #41.
92. **The Trader job level sets how many stars a trader may load** ([#37](https://github.com/Maeximilion/roads-of-jade/issues/37), [#193](https://github.com/Maeximilion/roads-of-jade/issues/193)). It is an upper limit only: a single piece of goods already counts as one star, so trading always starts at one star.
93. **Load does not slow a pack animal, as in Silkroad Online** ([#37](https://github.com/Maeximilion/roads-of-jade/issues/37), [#26](https://github.com/Maeximilion/roads-of-jade/issues/26)). This replaces the slowdown of up to 20% in decision 35; the 96% and 72% stay, and so did the 4% per tier until decision 126. Load decides the stars, the pack animal the capacity. The rule is in `RegionTravel.cpp`.
94. **The pack animal follows its trader, in combat too, and the planned route stays private** ([#206](https://github.com/Maeximilion/roads-of-jade/issues/206), [#37](https://github.com/Maeximilion/roads-of-jade/issues/37), [#141](https://github.com/Maeximilion/roads-of-jade/issues/141)). The trader sets a route on the map that only they and their escort see. The animal never walks on alone. The trader can set a formation; NPC hunters and following players walk to their places and never snap to them.
95. **Traders and hunters find each other through an escort board, a call for help and a request in town** ([#206](https://github.com/Maeximilion/roads-of-jade/issues/206), [#38](https://github.com/Maeximilion/roads-of-jade/issues/38), [#142](https://github.com/Maeximilion/roads-of-jade/issues/142)). A trader can wait in town for an escort; when they accept a hunter's request, the group forms by itself. The town pays hunters a reward on top of the trader's wage. A trader who accompanies another one gets no job experience for it. Claude's proposal, not a decision: the town pays from a fund that a duty on sold goods fills.
96. **Groups can join into alliances of at most 8 groups and 40 players** ([#206](https://github.com/Maeximilion/roads-of-jade/issues/206), [#142](https://github.com/Maeximilion/roads-of-jade/issues/142)). The limit is the same for traders with hunters and for thieves. Claude's proposal, not a decision: it holds only once a load test with 80 players in one place has passed ([#66](https://github.com/Maeximilion/roads-of-jade/issues/66)).
97. **Thieves keep the scroll and also see fresh tracks of caravans near them** ([#39](https://github.com/Maeximilion/roads-of-jade/issues/39), [#206](https://github.com/Maeximilion/roads-of-jade/issues/206)). How long tracks last and how far they show are proposals in #206.
98. **NPC caravans always travel between neighbouring towns, in both directions with cargo** ([#207](https://github.com/Maeximilion/roads-of-jade/issues/207), [#37](https://github.com/Maeximilion/roads-of-jade/issues/37), [#26](https://github.com/Maeximilion/roads-of-jade/issues/26)). They pause at the destination, keep right on the Jade Road and must not bunch up. The more valuable the cargo, the more guards. Up to 5 levels above the caravan a thief gets full loot and job experience, then less, and nothing from 15 levels above; a daily limit applies to full loot. The number of caravans and the timetable are proposals in #207.
99. **Traders can call NPC hunters with scrolls, for earned coins only and only up to level 60** ([#208](https://github.com/Maeximilion/roads-of-jade/issues/208)). At most three at once, until the caravan arrives. The price is fixed per ten levels at about 70% of the profit of a full one-star cargo. Only the scroll of the trader's own level range works, and the hunter has the trader's level. The class can be chosen: tank, healer, ranged or melee. Prices are calculated, not tested in play.
100. **The Jade Road is the fastest way everywhere, and another way without it always exists** ([#26](https://github.com/Maeximilion/roads-of-jade/issues/26), [#41](https://github.com/Maeximilion/roads-of-jade/issues/41)). Long ways are fine. On the Jade Road NPC thieves are somewhat harder than on the side ways. Whether they are stronger, come more often or both is decided by the owner after a measurement, so that it does not become too hard for single players and small groups.

Recorded from the owner's answers in chat later on 2026-12-22, on equipping and skins (everything not stated here is still a proposal):

101. **Equipment and skins are put on and taken off as items, and a skin shows even with no equipment in its slot** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). Clothing, armour and skins are separate pieces on a complete body, never parts of one model that are shown and hidden. Each slot has a place for the equipped item and a place for a skin, and the skin decides the look whether or not an item is equipped beneath it. The owner chose this "as in Silkroad Online", which keeps avatar clothing in slots of its own according to a player forum; that it shows there without armour is not confirmed by a source. Claude's proposals, not a decision: values come from the equipped item only, as the wardrobe rule in section 5 separates stats and looks, and the cosmetic safety rules of section 5 hold for a skin worn without an item.
102. **Underwear cannot be taken off in the finished game.** It is the lowest layer under every piece of equipment and every skin. The skin beneath it stays complete in the model, so that the neckline and the shape under clothing are kept. Taking it off exists only as a test tool during development.

Recorded from the owner's answers in chat on the evening of 2026-12-22 and the night to 2026-12-23, on skills, states, equipment and combat sound (everything not stated here is still a proposal in the [skill catalogue](design/china-skill-catalogue.md), [combat states](design/combat-states.md) or [equipment](design/equipment.md)):

103. **When in doubt, a mechanic works as in Silkroad Online, and nobody is tied to a ready-made build** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#190](https://github.com/Maeximilion/roads-of-jade/issues/190), [#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). The owner answered most questions of this round with "as in Silkroad Online". Players think and skill for themselves: every weapon goes with every element or support line, for example a sword and shield with fire and ice spells. Names, looks, texts and sounds stay our own (decision 73). On 2026-12-23 the owner extended the principle to numbers: the values of the reference are the starting point for the whole balance, its resistances count for every state, and each question to the owner names the Silkroad Online version as one option.
104. **A player's area skill always hits the chosen target; others are hit when they stand close by at the release** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). The chosen target cannot walk out of it; that works only for the heavy attacks of enemies (decision 87). Others can leave before the release. Decision 148 makes one exception.
105. **Burst spells are wanted and may kill** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#55](https://github.com/Maeximilion/roads-of-jade/issues/55)): great damage in a short time, a long cooldown, and a lightly armoured player can fall at once.
106. **Stronger versions of the same skill share one cooldown; a version with another effect has its own** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)), as the owner remembers it from Silkroad Online. The [reference](design/sro-mechanics-reference.md) shows it differently for attacks, so decision 125 replaces this one.
107. **Taunts come from the hengdao's parry and from ice spells, and they draw NPC enemies only** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). They also draw enemies that attack the escorted caravan, never players. A taunt never counts as the first attack, and whoever is targeted only because of it inherits no loot. For loot, experience and orbs it counts at most as much as the damage that enemy deals to the taunting player afterwards, and toward strangers it brings at most 25% of their share. This settles the open balance task of decision 23. The key layout follows Silkroad Online (decision 53).
108. **Every state works on pack animals, freezing included** ([#190](https://github.com/Maeximilion/roads-of-jade/issues/190), [#41](https://github.com/Maeximilion/roads-of-jade/issues/41)): with the same duration and protection as on players, so freezing and other hard control last at most 3 s at a time, then 12 s of protection follow. The owner's remedies against states also help the animal, with the same lock. Healing and shields of players do not work on it. Decision 126 gives the elemental states a duration of their own on them.
109. **Hits can break a stun, and chances are evened out against bad luck** ([#190](https://github.com/Maeximilion/roads-of-jade/issues/190)). Every hit frees a stunned target with a chance of 25%. A knocked-down target stays down for its full time, so several players can strike it. The bow's pinning arrow holds players too, but briefly, followed by protection.
110. **Healing, buffs and revival go by side** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)): Traders and Hunters help each other, Thieves each other, and players without an active job each other. Healing works in full in PvP and from high to low levels; only defence from buffs is limited to what the receiver has. Revival works in PvP without a limit; the fallen player agrees within 30 s and gets part of the lost experience back. A player can refuse help from strangers in the settings.
111. **One buff of each family at a time, and a weaker one is refused** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). An equal or stronger one replaces it, but a stranger replaces no buff from the player or the group, and an elemental weapon always replaces that of another line. A helper's buff lasts 20 min at any distance. The two protective walls stand until they break, cost mana every 5 s and end with the same skill. The ice armour is a long, light buff. The bow's hunting bird stays for 10 min and strikes rarely but hard. A speed buff rests for 8 s after damage in PvP. One support skill keeps ordinary enemies from attacking its caster on their own for up to 3 min.
112. **The level counts in full in job PvP** ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55)), by the formulas of decision 22. The 5% test value of decision 71 is dropped.
113. **Equipment follows the same principle** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). The answers are listed in [equipment](design/equipment.md#decided-by-the-owner). The largest ones: spear and halberd share one line, casters get two-handed weapons of their own, every grade has its own design, good finds are very rare, and weapons can be changed in combat without a lock. Cloth is worn only alone; medium and heavy pieces may be mixed.
114. **A skill used out of range makes the character walk into range and then use it** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)), as the basic attack already does.
115. **Combat sound and effects aim at the level of the best current games** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). Swings and hits start from real recordings free of conditions (CC0); after hearing them the owner decides whether a bought library is worth it. Effects on the blade come closer to Silkroad Online, studied from public footage and built new. For the hit while unleashed the owner chose the version with the long bass.

Recorded from the owner's answers in chat on 2026-12-22, on enemies, hunting and the pointer (everything not stated here is still a proposal in the issues named):

116. **Rising Slash and Pinning Arrow interrupt an enemy's attack at the right moment** ([#213](https://github.com/Maeximilion/roads-of-jade/issues/213)). The enemy staggers for a moment and its attack is lost. How this goes together with being knocked down or rooted, and that Uniques are immune, stands in [combat states](design/combat-states.md).
117. **The first five hunting animals have light attacks only; heavy ones come much later, as in Silkroad Online** ([#213](https://github.com/Maeximilion/roads-of-jade/issues/213), [#188](https://github.com/Maeximilion/roads-of-jade/issues/188)): field mouse, millet mouse, grain hamster, field hare and ridge boar.
118. **An enemy that gives up can be attacked on its way home, and it heals** ([#213](https://github.com/Maeximilion/roads-of-jade/issues/213)). A small one is full again on arrival. Giants and all party enemies heal slowly, about 10% a minute and also at home, so that a group that is away for a moment does not lose a long fight.
119. **Nobody attacks animals out of a safe area** ([#213](https://github.com/Maeximilion/roads-of-jade/issues/213)). Animals cannot enter it, so the player has to come out to fight.
120. **A wall does not save from a light attack that was already aimed** ([#213](https://github.com/Maeximilion/roads-of-jade/issues/213)). This keeps the rule that light attacks always hit (decision 87).
121. **Quest progress for an enemy that several players defeat goes to the one with the most hate** ([#213](https://github.com/Maeximilion/roads-of-jade/issues/213)).
122. **The field hare strikes with its ears as claws** ([#212](https://github.com/Maeximilion/roads-of-jade/issues/212)): they turn forward and strike one after the other.
123. **The pointer has a black outline, and a ring marks the target as in Silkroad Online, in the colours of our pointer** ([#214](https://github.com/Maeximilion/roads-of-jade/issues/214)).
124. **Players without job clothing are attacked through a mode of its own, as in Silkroad Online** ([#214](https://github.com/Maeximilion/roads-of-jade/issues/214)): the attacker selects the player with Alt and a left click and then uses skills as on enemies, and the sword of the pointer turns red. Only the control is decided here; decisions 160 to 163 add levels, capes, outlaws and penalties, and group protection is open.

Recorded from the owner's answers in chat on 2026-12-23, on cooldowns, pack animals, weapons, effects, small animals, the combat package, the HUD and rare equipment (everything not stated here is still a proposal in the issues named):

125. **Cooldowns are shared as in Silkroad Online** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). Attacks and control skills of one family share a cooldown only three steps apart, the first with the fourth and the second with the fifth; every other step has its own. That is one rule for all families, while a few series there share closer or further apart. Each step of a healing spell for one target has its own cooldown. Everything else shares one in the whole family, guards, buffs, movement, detection and other help, and bursts only among themselves; that is a limit of our own, because there only shields, the mana shield, the group heal and a few others do so. A weapon fighter then has 16 to 19 attacks side by side at level 80, against 14 to 20 in the reference, and can leave out the attacks of the element lines, which are spells there as here. Buffs go on another page of the main bar (decision 53).
126. **Pack animals have the health, protection, resistances, speed and room of Silkroad Online, by kind and tier** ([#37](https://github.com/Maeximilion/roads-of-jade/issues/37), [#190](https://github.com/Maeximilion/roads-of-jade/issues/190)). Horse and donkey have four times, camel and ox eight times the health of a character of the animal's level with evenly spent attributes. Weapon and spell damage is divided by 1 plus the animal's level in percent, so at level 75 57% of it gets through. The elemental states last as long as there, shortened by the animal's resistance of 40% at level 20, 60% at 30, 80% at 45, 84% at 60 and 87% at 75; for freezing this replaces the 3 s of decision 108, while its 12 s of protection stay. All animals of a kind run equally fast, so the 4% per tier of decision 35 is dropped. On paper, over 400 m and with every thief on the animal, a trader with two escorts loses a horse to three thieves almost every time, and four escorts bring it through; the owner knows this and keeps the values.
127. **Shape and size of weapons and shields change with every grade as in Silkroad Online** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#205](https://github.com/Maeximilion/roads-of-jade/issues/205)). The steps from grade to grade are derived from the reference, the outlines themselves are our own. The owner chooses among three drafts for every grade of every kind and confirmed the sizes of the reference for all nine kinds: measured against the figure, a single-edged blade grows from 45% of its height at grade 1 to 87% at grade 8. [Equipment](design/equipment.md) follows after the owner's approval.
128. **The double-edged sword joins the hengdao as a second one-handed weapon** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). In Silkroad Online the single-edged blade does about 7% more weapon damage; the sword does about 7% more spell damage and lands critical hits more often. Both share one skill line, as spear and glaive do (decision 137), and both go with a shield. That makes nine weapon kinds and 72 designs. Decision 144 drops the bronze mirror, which leaves eight kinds and 64 designs.
129. **An elemental weapon also wraps the right hand, on a bow the one that draws the string, and each step burns stronger and in another colour** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). Colours and strength are derived from Silkroad Online, where the element sits at the hand and the grip; here the blade burns too. The owner sees the four steps before they are built for ice and lightning. Decision 143 makes it five steps.
130. **Three effect levels: signals only, standard and ultra** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). In the comparison with ten burning blades, reduced, standard and ultra looked almost the same. Ultra shows more of other players' effects than the 24 at once of that test.
131. **Damage numbers of other players are visible at first, as in Silkroad Online, and a switch hides them** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)).
132. **The strike with the fire blade and the hit enemy's reaction are approved** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27), [#212](https://github.com/Maeximilion/roads-of-jade/issues/212)), as shown in the third film. The reaction is the pattern for other enemies; the fire itself still changes (decision 129).
133. **The three smallest hunting animals are 1.5 times as large** ([#214](https://github.com/Maeximilion/roads-of-jade/issues/214)), so that players find them in the tall wheat: field mouse 42 cm, millet mouse and grain hamster 60 cm high. Field hare (50 cm) and ridge boar (115 cm) stay. Only the size changes, and nothing is decided for other small animals.
134. **The scope of the combat package is settled** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). The unleashing gets sounds of its own for the hengdao first, for swing, hit and critical hit as in Silkroad Online, three to five takes each; other weapons follow with their models. Four parts move to the packages they depend on: effect levels for the own group and group protection and healing ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)), the regional boss ([#54](https://github.com/Maeximilion/roads-of-jade/issues/54)) and fortress fights ([#68](https://github.com/Maeximilion/roads-of-jade/issues/68)), and the chat in the combat view ([#197](https://github.com/Maeximilion/roads-of-jade/issues/197)). The minimap comes into this package with its frame and signs; the terrain follows with the map of [#26](https://github.com/Maeximilion/roads-of-jade/issues/26). Critical hits, the rule and their sound, wait for G07 (owner, later that day).
135. **Portrait and minimap work as in Silkroad Online** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27), [#141](https://github.com/Maeximilion/roads-of-jade/issues/141)). The portrait shows the own character as it looks at the moment, so a character disguised as a Thief appears there as a Thief. The minimap is more detailed and shows NPCs, enemies and other players with signs as there ([reference](design/sro-mechanics-reference.md)). The server sends only what the player may see. The owner chose the minimap as an aerial picture with dots and north always up, and the portrait close to the face; while unleashed, the figure in it shows the aura and the light, inside fine rings that glow softly. Under a job disguise the own frame shows the alias chosen with the job, the job's sign and the job level. Other players see alias and sign above the head, never the name or the job level.
136. **The three rare steps of equipment are seals: Seal of Yin, Seal of Yang, and Seal of Yin and Yang** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#192](https://github.com/Maeximilion/roads-of-jade/issues/192)). They are a ladder like the seals of Star, Moon and Sun in Silkroad Online and exist for weapons, shields, armour and jewellery. A sealed piece looks like the normal one and adds an effect of shadow, of light, or of both circling each other. The three normal variants of a grade differ only in their values. About one in a thousand pieces of equipment that drop is sealed, as there. How the finds split among the three is open. Decision 164 says which variant becomes which seal.
137. **The glaive replaces the halberd** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#205](https://github.com/Maeximilion/roads-of-jade/issues/205)), as in Silkroad Online, where spear and glaive are the two polearms: a wide blade on a shaft that cuts, beside the spear that thrusts. Both keep sharing the polearm line. The other documents still say halberd until they are written anew.
138. **The Chinese lines follow Silkroad Online completely, in values and in skills** ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55), [#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#190](https://github.com/Maeximilion/roads-of-jade/issues/190), [#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). The owner compared four versions on an interactive page and chose everything from there. Decision 139 replaces the part on values.
    - *Values:* damage with the factor that grows with the mastery, times, reach and number of targets, equipment, states with resistances and pills, potions, buffs, walls and healing. No balance of our own is added. This replaces the longer potion locks of decision 21 and, in decisions 108 and 126, the limit of 3 s and the 12 s of protection. The owner knows what it means on paper at level 80: two equal hengdao fighters with potions do not finish within five minutes, the bow beats the caster, and two escorts lose their pack animal to two thieves. Better equipment decides a fight, and a long one costs potions and money. The values stay starting values for playtests.
    - *Skills:* the skill trees there are the model for ours, also for movement, effect and detail. Names, drawings, sounds and the execution stay our own and aim higher (decision 73). Of our additions Pillar of Flame, Sky Strike and Arc Chain stay, with values on the level of the reference, and lightning keeps its passive Short Path, because it has none there. Pinning Arrow, Steady Aim, Silk Shield, Ward Ring, Grounding and Calming Ring go. The passives of bow, fire and ice become those of the reference: hit chance, weapon damage and defence against weapons, each step bought with skill points. The support line gains a resting circle on the ground, a blessing of the group against states, and the revival of all fallen group members nearby.
    - *Interrupting:* with the bow only the knockback of the arrow series stops a heavy attack, at high ranks and by chance, as there. Until then archers step out of the way. This replaces decision 116 for Pinning Arrow; Rising Slash still interrupts. The prototype in the game keeps its nine abilities until G07. Decision 147 adds the stun.

Recorded from the owner's answers in chat later on 2026-12-23, on rights, values, names and languages:

139. **The values of the Chinese lines come from our own balancing** ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55), [#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#267](https://github.com/Maeximilion/roads-of-jade/issues/267)). This replaces the part *Values* of decision 138: the values of the reference are only a point of comparison and are replaced before the lines are built in G07. Small changes can be enough for the feel of the game; how far each value moves is decided in balancing. A value of the reference is compared only after a source from the official game confirms it; data of private servers does not count as one ([check](design/sro-mechanics-reference.md)). The part *Skills* stays: the structure of the skill trees is the model, the execution is our own.
140. **Skill icons are our own modern designs** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#267](https://github.com/Maeximilion/roads-of-jade/issues/267)), not redrawn from Silkroad Online.
141. **Skills are named in English first and then translated** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#57](https://github.com/Maeximilion/roads-of-jade/issues/57)). The English names should sound strong. The owner made the German names depend on World of Warcraft and Black Desert: both translate their skill names (checked on 2026-12-23), so ours are translated too. Whether single names of Silkroad Online may be used is open; until the owner decides, hard rule 4 of `CLAUDE.md` holds and none is used.
142. **The game is developed in English, and players choose their language in the settings** ([#57](https://github.com/Maeximilion/roads-of-jade/issues/57), [#199](https://github.com/Maeximilion/roads-of-jade/issues/199)). A server for Europe offers only European languages. English, German and Polish remain the plan for the first European playtest; further languages are open.

Recorded from the owner's answers in chat and on review pages from the evening of 2026-12-23 to 2026-12-24, on skills, weapons, seals, states and fights (everything not stated here is still a proposal in the issues named):

143. **Fire, ice and lightning on the weapon have five steps each** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). They open at ranks 5, 25, 45, 65 and 80 of their line and replace the four steps of decision 129. The names are Weak, Strong, Golden, Venom and Peony Fire; Weak, Strong, Clear, Glacier and Moon Ice; and Weak, Strong, Azure, Royal and Star Lightning. Steps 1 to 4 only burn stronger, and step 5 adds a special effect. Decision 154 changes the colours of lightning and two names. When the skill is used the element bursts at the weapon hand, then its aura circles the hand quickly.
144. **The bronze mirror is dropped, and casters choose between disc staff and ring staff** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#205](https://github.com/Maeximilion/roads-of-jade/issues/205)). The disc staff is made for damage and the ring staff for healing: healing skills cost less mana with it. Decision 168 puts the disc staff on hold. [Equipment](design/equipment.md) still describes the mirror until it is written anew.
145. **The three seals have their looks** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#192](https://github.com/Maeximilion/roads-of-jade/issues/192)). On a weapon the Seal of Yin is dark smoke that drifts over it, the Seal of Yang light that runs up its edges, and the Seal of Yin and Yang a dark and a bright trail that circle it, with thin smoke on the metal and a halo. A sealed piece of armour shows only a short glint or shadow over one hem every 8 to 12 seconds, also when several pieces are sealed. The owner still picks the final version of each from moving sketches and judges it again in the engine. Decision 165 changes the looks, on armour completely.
146. **Unleashing transforms the whole figure** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). Light runs over the ground into the body and gathers there, one impulse throws it outward, and there it fades instead of flying back. The figure grows, glows from within and burns in an aura on all sides. Hits without an element flash jade. The owner sees a film of it before it enters the game.
147. **Four rules for states and remedies** ([#190](https://github.com/Maeximilion/roads-of-jade/issues/190)). A stun also interrupts a heavy attack, so the strongest shot of the bow can stop one too. Logging out ends no state, and nobody can log out in combat; decision 159 says how long a character stays in the world after a lost connection. A remedy that fails is used up. Of two slows the stronger one applies, and the weaker one applies again when it ends.
148. **Pillar of Flame splits its damage and can be left** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). Everyone in the circle shares the damage, so a lone target takes all of it. Whoever leaves the circle in time takes none, the chosen target too; this is the only exception to decision 104. Decision 156 sets the cooldown.
149. **Every step of every skill gets a name of its own** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)), about 185 in all and none too close to Silkroad Online. The owner goes through them on a review page and changes names or asks for proposals there; effect and text then follow the name.
150. **Enemies with strengths and weaknesses are planned as a proposal** ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55), [#188](https://github.com/Maeximilion/roads-of-jade/issues/188)). It is an idea of the owner and not a rule yet: some kinds would stand weapons better, others spells, and a kind that is weak against one state would resist another better. The owner judges it together with the descriptions of the kinds.
151. **An attack with the hengdao is two strikes with a wind-up** ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). The owner approved the first of four attacks as a film. The time between two attacks follows Silkroad Online, because a slower rhythm lowers the damage over time.
152. **Balancing aims at a circle between melee, bow and casters** ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55)): each beats one of the others and loses to the other, like rock, paper and scissors. Simulated fights come before the values. Long fights cost potions and money on purpose, and better equipment may decide them. Decision 158 sets where the values start.
153. **Raids on caravans may be unequal** ([#37](https://github.com/Maeximilion/roads-of-jade/issues/37)): stronger Thieves robbing weaker players belongs to the game. Pack animals may get more health, but only after tests have shown how long a caravan holds.

Recorded from the owner's answers on a review page on 2026-12-25, on effects, skills, fights outside the jobs, equipment and the repository (everything not stated here is still a proposal in the issues named):

154. **Fire and ice on the weapon are approved, and lightning gets new colours** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#27](https://github.com/Maeximilion/roads-of-jade/issues/27)). From step 1 to 5 lightning is yellow, yellow and green, royal blue, violet and white; step 3 takes over the name Royal Lightning, and step 4 gets a new one (proposal: Violet Lightning). Step 5 of fire is called Sakura Fire instead of Peony Fire: small white flames flash up and circle the hand, the blade sheds burning cherry petals, and a hit opens into blossoms of fire. Moon Ice becomes silver or ivory, once the owner has seen both with a matching ground.
155. **Lightning jumps from enemy to enemy** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#55](https://github.com/Maeximilion/roads-of-jade/issues/55)). In Silkroad Online a weapon charged with lightning reaches one more enemy. Ours goes on from each enemy to the next, at step 5 up to six more, so that lightning becomes the element against groups. This is an exception to decision 138. The damage of each jump is calculated first, and other lines may get wider areas and enemies denser groups later ([#188](https://github.com/Maeximilion/roads-of-jade/issues/188)).
156. **Pillar of Flame can be used every five minutes** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189)). It is tested against several targets before it is built, for example training dummies that do not die.
157. **Only one guard that shares damage lies on a character at a time** ([#189](https://github.com/Maeximilion/roads-of-jade/issues/189), [#190](https://github.com/Maeximilion/roads-of-jade/issues/190)). Hengdao, bow, polearm and support each have one that spreads a hit over the group; a new one replaces the old one.
158. **Balancing starts exactly as in Silkroad Online** ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55)). The owner declined small corrections of our own: in the end equipment decides, and with better equipment every class can beat every other. On paper the circle of decision 152 then holds at level 80 and not at low levels, which he accepts. Decision 139 stays: these are private starting values, and playtests decide whether they move.
159. **A character stays in the world after its player leaves** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), [#190](https://github.com/Maeximilion/roads-of-jade/issues/190)): 10 s after a fight against enemies, one minute after the last hit with an active job, 10 minutes after a fight against players, in a raid as well as in job PvP. A lost connection counts the same.
160. **PvP by agreement: capes and duels** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), [#214](https://github.com/Maeximilion/roads-of-jade/issues/214)). From level 20 a trader sells capes in five colours; the same colour cannot attack each other. Two players can also agree on a duel. Nobody loses coins or experience, and the defeated player may stand up on the spot after 10 s.
161. **Raids outside the jobs from level 20** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40)), for attacker and victim, never in safe places. The attack works as in decision 124.
162. **Outlaws can enter guarded towns** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), updated by decision 171). Hunting monsters restores karma. Warnings come before outlaw status, and ordinary merchants keep their usual goods, prices and services.
163. **What a death costs** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), [#52](https://github.com/Maeximilion/roads-of-jade/issues/52), refined by decision 172). A raid costs experience and 5% of the coins carried. With an active job, a death by a player costs coins and cargo and no experience, subject to protected town rules. Enemies cost experience. The loss stops at an empty experience bar.
164. **Every shop variant of a grade has a sealed twin, as in Silkroad Online** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#192](https://github.com/Maeximilion/roads-of-jade/issues/192)). The first becomes the Seal of Yin, the second the Seal of Yang, the third the Seal of Yin and Yang, and all three can be worn from the level of the first. Not only the attack grows: spell attack, both amplifiers, hit rating, critical rate and durability grow too, reach does not.
165. **The looks of the seals, second round** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#205](https://github.com/Maeximilion/roads-of-jade/issues/205)). On a weapon the Seal of Yin is steady smoke mixed with drifting shadow, subtle, with a faint trail in motion. The Seal of Yang stays light along the edges. For both together the circling trails are the favourite, and two more versions with the new smoke and the edge light are drawn. On armour the glint over one hem is dropped, because every piece would need its own work: the Seal of Yin lies over the whole armour as a faint cloak of shadow that trails like smoke, the Seal of Yang runs as a bright core along slits, hems and symbols, and both together are stronger. The paths are computed from the model. The seals get moving icons. A fourth seal, as Silkroad Online has from its eleventh degree on, belongs to a later region.
166. **The cut of armour for men and women** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191), [#205](https://github.com/Maeximilion/roads-of-jade/issues/205)). Heavy and light armour is cut as in Silkroad Online, with motifs of our own; cloth for women may show more skin and freer cuts. The owner chooses among three drafts for each kind and grade.
167. **Upgrading, stones and consumables follow Silkroad Online** ([#192](https://github.com/Maeximilion/roads-of-jade/issues/192)): how often elixirs drop, how strong a plus is, free trade in everything, rerolling of values, crafting of stones only, arrows, and potions and scrolls with an active job. The topic comes later. Ideas of the owner that stay open: changing the look of equipment, a smith who forges a piece and grade of the player's choice from the remains of very many enemies, a forged seal that is nearly out of reach, and more or denser enemies so that a strong player can defeat far more of them in an hour.
168. **Staffs and monks wait** ([#191](https://github.com/Maeximilion/roads-of-jade/issues/191)). The disc staff of decision 144 rests until the owner has decided about it, the ring staff for healing probably stays, and neither gets a skill tree of its own. Whether a class with a staff, such as a monk, comes at all is undecided. Topics with more data come first.
169. **The repository stays public without models.** Code and texts are public; figures, effects, sounds and maps stay on the owner's computer.
170. **Karma, retaliation and the red timer** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), karma amounts superseded by decision 173). A red name ends by timer, independently of negative karma or outlaw status. The original victim retains protection in the encounter even if a continued Alt attack makes their name pink. An outside attacker cannot bypass that protection by joining or leaving a group or dealing the last hit.
171. **Existing Hunters enforce outlaw status near towns and caravans** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), updates 162). From level 60, existing NPC Hunters in towns and at caravans near the Jade Road can respond to an outlaw. Entry or proximity spawns no extra Hunters. Town access and ordinary merchant terms remain available to outlaws.
172. **Tiered death losses are the playtest baseline** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), [#52](https://github.com/Maeximilion/roads-of-jade/issues/52), refines 163). The [player conflict design](design/player-conflict.md) records the starting values and examples. A raid is a forced player attack outside duels, cape fights and legitimate job combat. Protected town losses and job cargo rules still apply. Apply one death settlement, with no duplicate charge. Exact equipment odds and eligible items remain open.
173. **Smaller karma amounts and streaks that end with the red name** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), updates 170). A same-level monster restores 3 karma. The first unlawful kill costs 3,000, and each kill while still red raises the price by 1,000 regardless of the victim's level. Outlaw status begins at −100,000 or below and ends above −70,000. Positive karma is uncapped; decision 176 defines the deduction from large positive balances.
174. **Existing Hunters ride out to search a bounty area** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), extends 171). They follow actual routes from the nearest staffed guard post or town and spread out in the reported area. Search duration and area remain playtest parameters. Decision 177 records the outlaw's choices for returning after death.
175. **Raid experience loss uses the current level's experience bar** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), [#52](https://github.com/Maeximilion/roads-of-jade/issues/52), refines 163 and 172). The loss stops at an empty bar. The existing 5% loss of coins carried and the protected town and job-cargo rules still apply. Decision 178 supersedes the former 5% experience rate.
176. **An unlawful kill costs half the karma above +100,000 in addition to the streak price** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40)). Take the excess from the balance before charging the kill. Handle both deductions in the same settlement. Rounding an odd excess remains open.
177. **An outlaw chooses where to return after each death** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40)). The choices are a protected point outside town and a usable regional outlaw hideout. If there is no usable hideout, the outdoor point remains available. Only characters who are currently outlawed can enter or respawn at an outlaw hideout. A red name by itself does not grant access. Eligible sites and return timing remain playtest parameters. This choice does not change Thief hideout and cargo rules.
178. **An ordinary raid death costs 1% of the full current-level experience bar** ([#40](https://github.com/Maeximilion/roads-of-jade/issues/40), [#52](https://github.com/Maeximilion/roads-of-jade/issues/52)). The loss stops at an empty bar and keeps the character's level and skills intact. The existing 5% loss of coins carried and the protected town and job-cargo rules still apply. Settle the death once. The experience-rate interaction for a red victim in a raid remains for verification under #40 and #52.

## 0. Summary

Players stay when they collect, show off, play together and have small fixed rituals. For Roads of Jade, content must grow out of the core loop (pack train, escort, robbery, weather, three cities) and must never sell combat power. In this game a merchant pays with real cargo for every advantage a thief buys. Law and age ratings point the same way: since June 2026, newly submitted games with paid random items get PEGI 16 or higher [50][51], and the Digital Fairness Act proposal of 2026-11-11 would mandate odds disclosure, real-money prices and child protection [48][49].

Top recommendations:

1. Monetization charter no later than MMO-G07-01 (Issue #50): sell only cosmetics and convenience with no effect in PvP areas. Drop the repo phrase "bounded combat advantage" from the shop.
2. One data-driven, server-side event toolkit instead of one-off events. Event currency and tickets come only from play. Skins are purchasable at fixed prices. Draws use earned currency only, with a pity counter. Nothing purchasable leads into event currency, festival marks or tickets.
3. Weekly job boards in Huayin, Huazhou and Chang'an, one track per job, plus tracks for explorers and for characters without a job. Add NPC substitutes and a login calendar that never expires.
4. Three separate skin tiers (shop, event, achievement) and a cosmetic safety spec: silhouette, job readability, no camouflage. Pack-animal cosmetics reveal neither species nor load size.
5. Write foundations into existing packages now: appearance separate from equipment (MMO-G03-02), account ledger (MMO-G04-01/02), conditional event loot rows (MMO-G03-04), job boards and event framework in G07, a micro-event in the G08 playtest. The minimum core (PROPOSED-G03-a, G04-a, G07-a, G07-c, G08-a) costs about 92 to 182 h. Four owner questions are open before G03.

## 1. First principles

### (a) Why players stay

1. Progress without level pressure: reputation with the Grain Office Huayin, Market Guild Huazhou and Court Merchants Chang'an; titles, trade licenses; a bestiary of seven encounter types including the named unique Ershu of Millet Slope (Issue #24 (MMO-G03-03)).
2. Identity and display: skins, pennants on the lead animal, titles.
3. Collecting: sets, bestiary, and a route book covering the six directed runs between the three cities (main road, detours, weather variants).
4. Social play: escorts, group caravans, community goals, later guild fortresses (Issue #68 (MMO-G09-05)).
5. Rituals: short, plannable tasks. A study of 178 players found daily rewards motivate, cause fear of missing out and feel like obligation at once [20].
6. Novelty: events and patches on a clear rhythm.
7. Fairness and autonomy: pausing costs nothing, paying wins nothing.

### (b) Fixed constraints

- Mini team: 490 to 882 h to G08 (612.5 to 1,102.5 h with 25 % buffer). G09 to G11 are funded separately. Events must be mostly data and art, not new code.
- F2P, explicitly no pay-to-win, pay-to-skip allowed (chat of 2026-12-10). The repo says instead "convenience pets and a bounded combat advantage" and "The shop belongs to a later product decision".
- Open-world PvP with thieves: cargo, karma and possible item loss depend on player encounters. Paid time, speed, vision or durability is direct power here.
- Server authority over vision, combat and cargo ownership; events, rewards and cosmetic ownership must be server-side too.
- Pack train without carriages: "The train travels the map with pack animals, no carriages." Horse is faster, camel carries more, larger loads need visibly more baggage (Issue #37 (MMO-G05-02)).
- EU audience (EN, DE, PL); every event package needs localization.
- Law: gambling, youth protection (USK/PEGI), EU consumer law (section 7).
- Provenance: assets must be original or have documented rights (docs/provenance).
- Tech: game/RoadsOfJade.uproject sets "DisableEnginePluginsByDefault": true and enables only OnlineSubsystemUtils. docs/zone-network-probe.md fixes UE 5.8.4.
- Open facts, all "information not found": setting epoch (Issue #68 (MMO-G09-05) names a Tang-leaning draft); target age rating; operator company and platform; live-ops capacity in hours per year; the level model is answered (F26, owner decision 9: China 80, Europe 100, then 110/120, matching the "2,080 h to 80" target in Issue #52 (MMO-G07-03)).

### (c) Design principles

1. Core loop first: every task is a by-product of transport, escort, robbery or exploration.
2. No purchase changes who wins: no stats, speed, discovery, durability, load capacity, loss rules or level in PvP areas.
3. No real-money bridge into randomness: random things are never sold; sold things have fixed content and price. Nothing purchasable leads into event currency, festival marks, tickets or draws.
4. Week over day: the weekly board carries. Daily tasks are optional and short (under 10 min each, 15 to 20 min total).
5. No streak loss: the login calendar never expires. Daily and weekly tasks are banked (3 days / 2 weeks), beyond that not made up. PEGI treatment is open (section 7).
6. Everything returns: event cosmetics get a later route via recurrence or archive.
7. Everyone participates: merchant, hunter, thief, explorer and jobless characters (levels 1-29) each have a route in every event, plus an NPC variant for small server populations.
8. PvP never forced: event goals never push jobless characters into PK-capable situations (Issue #40 (MMO-G05-05)). Merchant event cargo carries normal job risk; others get an equivalent variant in the guard belt or with NPC escort.
9. One big event at a time, at most two time-limited activities, with quiet gaps for patches.
10. Configuration over code: calendar, prices and drops are server data, with a kill switch per reward source.
11. Transparency: caps, odds and real-money prices are visible in the UI.
12. Respectful culture:
    - Memorial days are not parties.
    - Decide the epoch before activating MMO-G03-05 (Issue #26).
    - The Smithsonian calls the reading of Nowruz in Sogdian art speculative [31]. No Zoroastrian rites in casual gameplay.
    - The Dragon Boat Festival commemorates Qu Yuan; keep the tone respectful.
    - The "Year Beast" (Nian motif) origin is unverified; check its age against the epoch before any lore.
    - Polish customs such as Wigilia only after native-speaker review.
    - Chrysanthemum wine is alcohol: item flavor only, mind the age rating.
    - Culture and native-speaker review before each lore text (PROPOSED-G09-a).

## 2. Topic map

| Category | What | Fits RoJ because | Effort | Package / hours | Earliest gate |
|---|---|---|---|---|---|
| Event toolkit | Event currency, cap, vendor, quest template, decor layer, boss reskin, calendar | Turns each festival into data plus art | L | PROPOSED-G07-c, 32-64 h | G07; mini-test G08 (PROPOSED-G08-a, 16-30 h) |
| Seasonal festivals | Year 1: 3-4 events; full build from year 2-3: 3 flagships and 4-6 small | Silk Road festivals fit the setting | small M, flagship L | Calendar PROPOSED-G09-a (8-16 h); each event own estimate (year 1: 240-840 h) | first real event after G08 |
| Login calendar | 28 cells per round, one per login day, no month end, no expiry | Black Desert style without penalty | S | within PROPOSED-G07-a | G07, testable in G08 |
| Job boards | Daily/weekly tasks, ledger goal; tracks per job, explorer, jobless | Uses cargo, escort, robbery from G05 | M | PROPOSED-G07-a, 24-48 h | G07 |
| Reputation and factions | Grain Office, Market Guild, Court Merchants, Hunter Lodge, Underworld | Horizontal endgame without power | M | Rep values in PROPOSED-G07-a; rank system unpackaged | Values G07; ranks after G08 |
| Codex, collections, titles | Silk Road compendium, bestiary, route book | Cheap content from existing assets | M | PROPOSED-G07-b, 16-32 h | G07 |
| Season pass | 8-12 weeks, free track complete, paid track cosmetic only, no expiry | Regular rhythm | L | unpackaged | from G10 |
| Skins | Clothing, weapon looks, mounts, pack-animal cosmetics, pennants, pets, emotes | Pack train is visible on every route | XL (ongoing) | Rules PROPOSED-G03-a (8-16 h), parity test in MMO-G06-03; pipeline PROPOSED-G09-b (24-48 h) | Rules G03/G06, production after G08 |
| Dye system | 2-3 mask channels, curated palettes | Variety from few meshes | M | in PROPOSED-G09-b | G09 |
| Character editor | Face, hair, colors, later barber | Base for every skin | M-L | Data fields PROPOSED-G03-a; editor unpackaged | Fields G03, editor after G08 |
| UI foundation and polish | Style guide, HUD, later wardrobe, board, event panel | Owner wants perfect UI | M | PROPOSED-G03-b (16-32 h), PROPOSED-G08-b (20-40 h) | G03, G08 |
| Account ledger and wardrobe | Account entitlements, wardrobe, multi-currency ledger | Base for events, collections, shop | M | PROPOSED-G04-a, 12-24 h | G04 |
| Shop | Cosmetics and convenience, visible real-money prices | F2P funding | L | PROPOSED-G10-a/b, 136-272 h | G10 |
| Supporter pack | Cosmetics only, founder title, pennant | Would bridge G08-G09 funding, not sellable before legal review | S | decision in PROPOSED-G10-a | after MMO-G10-04 (Issue #74) |
| Living cities | Daily routines, crowds, animals, barks, soundscape, roadside wildlife | Owner wants a living world | L | PROPOSED-G06-a, 48-96 h | G06 |
| Villages and waystations | Farm hamlet near Huayin, post station, ferry or ford, teahouse on the Huayin-Huazhou road | Owner wish; not in the brief | M-L | unpackaged | after owner decision (F27); build after G08 |
| Dynamic road events | Festival convoys, bandit camps, storm and flood closures | NPC caravans and raiders exist | M | unpackaged (timetables as data in MMO-G05-02) | after G08 |
| Life skills | Farming, cooking, gathering, crafting | Produce stealable cargo | L | unpackaged | after G08 |
| Bosses and dungeons | Regional unique boss, event reskins, event zone vs dungeon | Encounter tiers already defined | L | Boss in MMO-G07-05; comparison PROPOSED-G09-c (60-120 h) | G07; dungeon G09 at earliest |
| PvP formats | Caravan war (opt-in), power-capped arenas | Natural form for merchant-hunter-thief | XL | unpackaged | after G08, full from G09 |
| Guild fortress and siege, Issue #68 (MMO-G09-05) | Three fort tiers, siege windows, raidable supply caravans, guild chest | Already drafted in repo | XL | content limits in MMO-G09-05; build unpackaged | after G08, needs a guild system |
| Main camp assault, Issue #68 | Hunters trigger an attack on the thieves' regional camp after two independent proofs | Gives hunter-thief conflict a goal | L | unpackaged | after first fort test |
| King election, Issue #68, idea store | One king per playable origin, elected from top 10 or 25 | Social endgame | L | unpackaged | idea store, no mandate |
| Minigames | Dragon boat, lantern riddles, board games, tea, music | Social goals in town | M | unpackaged | after G08 |
| Story chapters | Short chapters per city, thread to Jade Gate | Reasons to visit NPCs | L | unpackaged; no quest/narrative package | after G08 |
| Challenge mode | Weekly "Silk Road Run" with modifiers, leaderboard per Issue #53 (MMO-G07-04) | Recombines existing systems | M | unpackaged | after G08 |
| Reset seasons | Leagues on time-limited servers | Veteran appeal | L | unpackaged | after G11 |
| Photo mode, mentors | Camera, poses; mentor-apprentice pairs | Marketing and onboarding | M | unpackaged | after G08 |

Packages up to G08 in this table total 192 to 382 h (section 12). "Unpackaged" items are in no total and need their own estimate.

## 3. Events

### Event toolkit (PROPOSED-G07-c)

1. Calendar row: ID, UTC start/end, rule (lunar, solar, computed Easter), region, feature flag, kill switch. Lunar dates come from a library or table.
2. One event currency per event: earn-only, account-bound, non-tradable. At event end it converts 1:1 into festival marks, never into coins or premium currency. Precedents:
   - ESO formerly gave 1-3 tickets per day, max 12 held [1].
   - Since 2026-03-09 [86] tickets are replaced by uncapped Trade Bars [2], at 1 ticket = 100 bars [85].
   - LOTRO uses festival tokens for cosmetics, housing items, pets and mounts [4].
3. Quest template: 3-5 goal types (deliver, escort, intercept, collect, visit). One quest per job, one for explorers, one "No job (level 1-29)" track. ESO's 2025 Jester's Festival had 7 daily quests at 3 tickets per day [3].
4. Exchange vendor in each city with stock from a data table.
5. Decor layer: lanterns and banners as runtime-switchable data layers [74].
6. Event encounter: a reskin of an existing rig within encounter tiers. LOTRO also awards festival tokens in seasonal instances [5]. Albion's 2026 Keeper Uprising (4 Jul to 31 Aug) added missions, enemies and cosmetic rewards [15].
7. Cosmetic set of 2-4 pieces.
8. Road modifier: weather or cargo variant, symmetric for all jobs.
9. Text keys for EN, DE, PL and a telemetry tag.

Minimum level: decor, login calendar and city activities from level 1, event quests from level 10, job tracks from level 30. Level 10 is a proposal that depends on the onboarding curve in MMO-G07-02/03 (information not found).

Budget rule: each event brings at most one new mesh set and one new boss behavior; everything else is recolor, decor or data.

### Year 1 calendar (proposal)

Three fixed events plus one optional; no overlaps, none in February. Hours assume a finished toolkit (PROPOSED-G07-c) and cosmetics pipeline (PROPOSED-G09-b). L is roughly 160-480 h (1-3 months at 40 h per week).

| Period | Event | Size / effort | Western occasion | Skin set (2-4 pieces) |
|---|---|---|---|---|
| Mar/Apr, 1-2 weeks around Easter (2027: 28 Mar, 2028: 16 Apr [30]) | Spring Outing | small, M (40-120 h) | Easter, Smigus-dyngus | painted eggs as saddle ornament, peach-blossom robe, water-bowl emote |
| Sep/Oct, 2-3 weeks around Mid-Autumn (2027: 15 Sep [28]; 2028: 3 Oct, provisional per source [29]) | Harvest Moon (flagship, builds on G08 micro-event) | L (about 160-480 h) | Thanksgiving, Dozynki | harvest straw hat, mooncake saddlebags, rabbit lantern backpiece, grain-ear bells for lead animal |
| Dec, 6 Dec to 1 Jan (Dongzhi 2027: 22 Dec [28]; 2028: 21 Dec, provisional [29]) | Midwinter Market (small, no guild caravan) | M (40-120 h) | Mikolajki, Christmas, Wigilia, New Year's Eve | fur-trimmed coat, star lantern backpiece, snow saddle cloth, fireworks emote (epoch caveat) |
| optional: late Oct, 1 week to 31 Oct | Lantern Night | M (40-120 h) | Halloween (avoid All Saints/Zaduszki, 1-2 Nov) | paper masks, ghost lantern, ghost-fox pet |

Year 1 hours: 2 x M + 1 x L = 240-720 h; with Lantern Night 280-840 h; operations and bug fixing come on top (section 10). The whole plan to G08 is 490-882 h. Live-ops capacity is unknown (information not found), so realistically the flagship at the low end plus two small events.

Valentine's Day and Spring Festival come from year 2; their sets are prepared in the idea store.

Naming under option F5-A: Christmas becomes Midwinter Market, Halloween Lantern Night, Easter Spring Outing, Valentine's Day "Letters and Silk" or Weaver Girl Night. Under F5-B the same sets carry their original names as out-of-world events.

### Idea store (full build from year 2-3)

| Month | Event | Western occasion | In-world theme | Core mechanic | Skin set |
|---|---|---|---|---|---|
| Jan/Feb | Spring Festival with Lantern Festival finale (flagship 1). 2027: 6-20 Feb [28]; 2028: 26 Jan-9 Feb, provisional [29] | New Year, New Year's Eve aftermath | Year change in the three cities | Gift cargo to all cities, lantern riddle trail | lantern saddle cloth, red saddlebags, fireworks backpiece (epoch caveat) |
| Feb | "Letters and Silk" (small) | Valentine's 14 Feb (2027 overlaps Spring Festival) | Custom of foreign merchants | Timed delivery of sealed letters | pair silk ribbon for any two players, seal emote (shares set with Qixi) |
| Feb (optional) | Mask Market | Carnival, Tlusty czwartek (2027: 4 Feb, computed, unchecked) | Jugglers in Huazhou | Masks only in the town square, pastry delivery run | juggler mask (square only), bell harness |
| Mar/Apr | Spring Outing (Shangsi/Easter). Easter 2027: 28 Mar, 2028: 16 Apr [30] | Easter, Smigus-dyngus | River purification, spring outing [33] | Egg hunt on safe roads, water-splash day without PvP | painted eggs, peach-blossom robe, splash emote |
| Apr | Qingming, quiet. 2027: 5 Apr [28]; 2028: 4 Apr, provisional [29] | - | Ancestor remembrance | Short ritual quest, no monetization | none (memorial day) |
| Mar (later) | Fair in the Foreigners' Quarter (Nowruz, 21 Mar) [32] | - | Sogdian merchants at Jade Gate [31]; Nowruz reading speculative per source | Rare imports, thief interest, escort bonus | Sogdian merchant cap, carpet saddle cloth, glass lantern |
| May/Jun | River Regatta (Dragon Boat). 2027: 9 Jun [28]; 2028: 28 May, provisional [29] | Midsummer, Sobotki (unchecked) | Rice dumplings, amulets, respectful remembrance of Qu Yuan | Zongzi express in heat and flood, team regatta without PvP | dragon-head pennant, herb amulet pouch, reed hat |
| Aug | Weaver Girl Night (Qixi). 2027: 8 Aug [28]; 2028: 26 Aug, provisional [29] | Reuses Valentine set | Love festival | Cooperative crafting for two players | pair silk ribbon, magpie-bridge pennant |
| Aug/Sep | Ghost Festival, quiet. 2027: 16 Aug [28]; 2028: 3 Sep, provisional [29] | - | Remembrance | Lanterns on the river, no humor about the dead | none (memorial day) |
| Sep/Oct | Harvest Moon (flagship 2). Mid-Autumn 2027: 15 Sep [28]; 2028: 3 Oct, provisional [29] | Thanksgiving, Dozynki | Granary of Huayin | Grain and mooncake caravan to Chang'an, community progress bar | straw hat, mooncake saddlebags, rabbit lantern, grain-ear bells |
| Oct | Summit Run (Double Ninth). 2027: 8 Oct [28]; 2028: 26 Oct, provisional [29] | - | Honoring elders | Lookout quest, bonus for mentor pairs | chrysanthemum pin, hiking staff backpiece (wine as item flavor only) |
| Late Oct | Autumn Ghost Season, "Lantern Night" | Halloween 31 Oct (avoid 1-2 Nov) | Night fog | Night caravan in fog, ghost encounter | paper masks, ghost lantern, ghost-fox pet |
| Dec | Midwinter Market (flagship 3). Dongzhi 2027: 22 Dec [28]; 2028: 21 Dec, provisional [29] | Mikolajki 6 Dec, Christmas, Wigilia 24 Dec, New Year's Eve | Hospitality of the Silk Road | "A place for the traveler", gift caravan as group variant (guild variant needs a guild system, Issue #68 (MMO-G09-05), later), year-end fireworks | fur coat, star lantern, snow saddle cloth, fireworks emote (epoch caveat) |
| various | Other occasions (optional, unchecked) | Walpurgis 30 Apr; Orthodox Easter 2 May 2027 and 16 Apr 2028 [30]; Midsummer/Sobotki 21-24 Jun; St. Martin 11 Nov; Andrzejki 29 Nov | Spring fire on a hill near Huayin; lantern procession in Huazhou; wax-pouring riddle at Chang'an fountain; Orthodox Easter only with the Rus region | one small ritual or delivery quest each | at most 1-2 pieces, mostly recolors |

February rule: at most two of three events (Spring Festival, "Letters and Silk", Mask Market) per year. In 2027 "Letters and Silk" could be part of Spring Festival.

Epoch (per research, details unchecked): Lantern Festival prominent in Sui and Tang; Mid-Autumn grows large in Tang to Song; fireworks in the modern sense are more Tang to Song. The epoch is undecided (information not found); Issue #68 names a Tang-leaning draft. Which props fit can only be said after F4 (before MMO-G03-05).

### Event concepts (short)

Event cargo rule: event cargo is normal job cargo with normal risk, only for characters with the Trader job. Everyone else gets a guard-belt variant (Issue #40 (MMO-G05-05)) or an NPC-escort variant for equal event points.

| Event | Concept | PvP context | No-job track (level 1-29) |
|---|---|---|---|
| Spring Festival | Merchants deliver gift cargo (sweets, paper, cloth) to every city before New Year. Hunters escort. Thieves play a "festival bandit" mode against NPC targets without item loss. Finale: lantern-riddle trail through all three cities. Red envelopes have fixed content, no pay-for-chance. Boss: a "Year Beast" unique near Huayin (origin unchecked). | Gift cargo is normal job cargo for merchants. Bandit mode is NPC-only. Riddle trail is in cities. | Hang lanterns in the guard belt; gift variant with NPC escort |
| Harvest Moon | Granary of Huayin, grain and mooncake caravan to Chang'an. Full-moon weather modifier with equal vision for all, plus a server-wide progress bar unlocking city decor. Community goals reward all players, as in Maykoko Fest [17]. Threshold scales with active players. | Caravan is normal job cargo and can be intercepted. Modifier symmetric. Guard-belt deliveries count equally. | Harvest the fields near Huayin, deliver in the guard belt |
| Midwinter | Rest at waystations; hosts and visitors share rewards. Player gifts only as free cosmetic cloth. No Santa, no reindeer. Gift caravan as group variant; guild variant needs a guild system. | Protection window on 24 Dec (below). Otherwise event cargo rule. | Host a waystation in the guard belt |
| Lantern Night | Fog and night as mechanic, using G06 fairness work (decision 85 gives every night an effect). Hunters carry lanterns as escort. Ghost encounters at all tiers. Later a small haunted-inn dungeon (after PROPOSED-G09-c). | Fog/night modifier symmetric; parity test of Issue #45 (MMO-G06-03) applies. Night caravan is normal job cargo. | Collect ghost lanterns in the guard belt |
| River Regatta | Rowing can wait; start with the Zongzi express with weather modifier and NPC ambushes. Respectful tone for Qu Yuan. | Zongzi express is normal job cargo. Team regatta has no PvP. | Collect herb amulets, hand in in town |
| Spring Outing | Egg hunt on safe roads, water-splash day in cities. | Safe roads and guard belt only, no PvP. | The egg hunt itself |
| Small events ("Letters and Silk", Mask Market, Summit Run) | Each M (40-120 h), cosmetics only plus a delivery chain on Huayin-Huazhou. Masks apply only in Huazhou's town square and never hide names outside. Summit Run gives a mentor-pair bonus. | Sealed letters are normal job cargo for merchants; otherwise guard-belt variant. | Errands in the guard belt, lookout near Huayin |

Protection window on 24 Dec (proposal):
- Server-wide from 24 Dec 15:00 UTC to 25 Dec 03:00 UTC; nobody can receive a PK flag.
- Thieves get NPC targets (festival bandit mode) with equal scoring for tasks and event currency, so income does not vanish.
- Recovery periods for already stolen goods (Issue #39 (MMO-G05-04)) keep running.
- Under F16-A the same rules apply on Qingming and at the Ghost Festival.

### Currency, caps, tickets and draws

1. Daily cap and reachability: a daily cap on event currency; the whole catalog is reachable with about 60-70 % of event days (design proposal, not from the repo). No holding cap that expires earned currency. Leftovers convert 1:1 into festival marks at the end.
2. Tickets only by play: bought at a fixed price with event currency. Never purchasable, never from premium currency, a paid skip, trade or gift.
3. Draws:
   - No casino look: no wheels, reels or "jackpot". Name such as "collection draw" or "lantern ticket".
   - Odds published, pity counter shown, duplicates become festival marks.
   - Every draw skin is also directly available for event currency or festival marks.
   - Lost Ark's 2026 Korean service fed a capsule machine with tokens from in-game missions [16].
4. Event drops are exempt from PvP item loss (event currency in inventory). Event cargo on a pack animal follows the event cargo rule.
5. Recurrence: each festival returns yearly with 2-4 new skins. Older skins are in the festival archive at a higher festival-mark price or as a new color variant.
6. Precedents: FFXIV rotates rewards yearly and sells old ones in its online store [8]; GW2 brought exactly one prior-year item to the festival vendor in 2019, other returns appeared in the Gem Store [9]; OSRS re-offers earlier rewards [10][11].
7. Achievement skins never return and are never purchasable.

### Currencies at a glance

| Name | How earned | Purchasable? | Spent on | Lifecycle |
|---|---|---|---|---|
| Coins (name open, proposal "Wu Zhu", Issue #36 (MMO-G05-01)) | Trade, tasks, loot | no (no gold swap before G09 data, F14) | Goods, animals, repair, scrolls, services | permanent |
| Event currency (own name per event, e.g. lantern token) | Event tasks, event drops, daily cap | no | Event vendor (skins at fixed price), tickets | 1:1 into festival marks at event end, never coins or premium |
| Festival marks (replace marks, cosmetic and skin fragments) | Login milestones (day 7, 14, 28), ledger goal, draw duplicates, conversion of event currency and tickets | no | Festival archive vendor, cosmetic collections | permanent, no holding cap |
| Tickets (draw entries) | Exchange of event currency at fixed price | no | Collection draw with odds and pity counter | unused tickets convert at purchase price into festival marks at event end |
| Reputation (progress value) | Tasks, events | no | Unlocks ranks (cosmetics, titles, task variety) | permanent, no decay |
| Pass points (progress value) | Tasks during a season | no; paid track unlocks only a cosmetic row, no points | Season pass tiers | pass stays reachable |
| Premium currency (only under F12-A) | - | yes, real money | Shop cosmetics and convenience only | permanent; never converted into another currency |

## 4. Recurring tasks

### Login calendar

Counts login days, no month end, never expires. A round has 28 cells, each login day fills the next, then a new round starts. Nothing is missed or made up. Milestones at login day 7, 14 and 28 give festival marks.

Why:
- Black Desert wrote in December 2026 "Unclaimed rewards due to missed logins during the event cannot be recovered" [12]; its Easter 2025 login event rewarded up to 21 days [13]. This loss is what the owner wants to avoid.
- Since June 2026 PEGI rates rewards for regular return as PEGI 7; if missing costs rewards or status, PEGI 12 [50][51].
- GW2 replaced login rewards with the optional Wizard's Vault on 2023-08-22 [21][22].

### Daily, weekly and ledger rhythm

| Level | Offer | Active at once | Time | Fully rewarded (cap) | Bank | Cap applies to |
|---|---|---|---|---|---|---|
| Daily | 3 tasks from your track pool (job, explorer or jobless), done in passing | 3 | under 10 min each, 15-20 min total | 3 per day | 3 days | Account, shared across jobs and characters |
| Weekly (backbone) | 6 goals to choose from | 3 | about 20-60 min each (estimate) | 6 per week | 2 weeks | Account, shared |
| Ledger | 1 goal derived from weekly progress (e.g. a festival-mark bundle per 24 fully rewarded weekly completions); progress-based, not calendar month | 1 | no own time | 1 per threshold | none, never expires | Account |
| Login | 1 cell per login day | - | seconds | 1 per login day | none, never expires | Account |

- Expiry: daily tasks beyond the bank are not made up. Whether that counts as loss under PEGI is settled in the PEGI/USK questionnaire (section 7).
- Reset: once daily in UTC or rolling cooldown (F23). Exact hour: information not found.
- Thieves: rewards for stealing from real players are also capped per victim per week, otherwise griefing pays.

### Tracks and task pools

Precedent for reputation with ranks and a cosmetic-only shop: Sea of Thieves Trading Companies [25]. Caps are shared per account.

| Track | Daily pool (examples) | Weekly pool (examples) | Reward |
|---|---|---|---|
| Merchant | short run, e.g. grain Huayin to Huazhou with pack horse or camel (Issue #37 (MMO-G05-02)) | long route, multi-city chain, distance goal | Reputation, license ranks (pack-train cosmetics, titles), coins |
| Hunter | bounty | escorts (incl. NPC caravans on timetable, Issue #37), a named unique (e.g. Ershu of Millet Slope, Issue #24 (MMO-G03-03)), "road cleared" | Reputation with Hunter Lodge, trophy cosmetics, titles |
| Thief | scouting task (safe) | interceptions (NPC allowed), fence delivery, escape via return scroll to hideout (Issue #39 (MMO-G05-04)) | Underworld reputation, disguise cosmetics within silhouette frame; scroll discount (earned economic advantage, evaluated in MMO-G07-06 (Issue #55), never sold) |
| Explorer/PvE | wandering task | landmarks, remove a hazard, repair a bridge, fill a granary | Codex pages, map fragments, compass and lantern skins |
| No job (level 1-29) | errand in guard belt (Issue #40 (MMO-G05-05)), harvest near Huayin | fill granary, accompany NPC caravan with NPC escort, bestiary entry | Grain Office Huayin reputation, starter cosmetics, festival marks |

Thief tasks have a karma-sparing variant (NPC targets only), worth the same. XP comes only from the active actions inside a task, not as a completion bonus (per Issue #51 (MMO-G07-02)).

### Season pass ("Seasonal Ledger", from G10, own estimate)

- 8-12 weeks. Free track complete and doable in about 4-6 h per week (proposal). Paid track is cosmetics only and grants no event currency, festival marks or tickets.
- Progress from tasks, not playtime. Expired passes stay reachable, as Helldivers 2 Warbonds never expire [23].
- Points per task rise near season end so late joiners catch up.
- USK counts season passes under "pressure to play a lot" [52] (section 7).
- Paid tier skips are open. For children, DFA proposal Art. 16 would ban pay-to-progress [48].

### Achievements, titles, collections

- Festival book: per festival 8-12 checkmarks and a title such as "Lantern Keeper". GW2 distributes Wintersday cosmetics via achievements [14]; WoW Winter Veil items feed a series of achievements [7].
- Silk Road compendium: goods, routes, creatures, weather, NPC stories.
- Route book and bestiary: route book covers six directed runs, main road and detours; bestiary covers seven encounter types (Normal, Champion, Giant, Unique, Party, Party Champion, Party Giant) (Issue #24 (MMO-G03-03)).
- Scope: account-wide where sensible; only level and job skills stay per character.
- Rested bonus "Rest by the Road": applies only to task and pass points, never combat XP. Precedent for capping: WoW's maximum of 150 % of a level [26].
- Returning players after over 14 days get 7 days of double reputation. USK lists comeback gifts under "pressure to play a lot" [52]. Alternative: a welcome package with no deadline.

## 5. Skins and cosmetics

### Types (by value and fit)

1. Clothing and headwear: merchant robes, hunter leather, thief wraps.
2. Weapon looks (visual only).
3. Mounts for the standalone riding role (Issue #37): bridles, saddle cloths.
4. Pack-animal and pack-train cosmetics for pack horse and camel: pack saddle, saddlebags, cargo covers or tarps over the pack saddle, saddle cloths, bridles, bells, pennant or banner pole on the lead animal. This is the signature product, because the pack train is visible on every route. No carriages: "The train travels the map with pack animals, no carriages" (Issue #37).
5. Pets without function.
6. Emotes: negotiation bow, tea, toast.
7. Titles and name frames.
8. Decor for hideout (Issue #39) and shop.
9. Effects: lantern colors, banners, dust or blossom trail.

### Sources

| Tier | Source | Rule |
|---|---|---|
| Shop | Real money or premium currency | Recognizable by a detail such as a seal glyph. Share is limited so "equivalent cosmetic choice" stays earnable (Issue #53 (MMO-G07-04)). |
| Event (current) | Event currency at fixed price | Returns. Not for real money in year 1. |
| Event (archive) | Festival marks at archive vendor | Higher price or new color variant. |
| Achievement | Performance only | Never purchasable, never reissued. |

### Fairness rules (cosmetic safety spec, tied to G06)

1. Independent of skin: hit zone, collision and animation timing.
2. Silhouettes per job: a skin stays in its silhouette family (heavy stays heavy, bow stays bow). The job identifier stays readable at 30-50 m (design proposal, not from repo).
3. No camouflage and no skin less visible in fog, rain or dust than the base version. The parity test of Issue #45 (MMO-G06-03) runs with darkest and lightest skin at minimum, standard and ultra.
4. Server markers remain: PK flag, karma, name and job alias come from the server and cannot be hidden or recolored.
5. Pack-train skins reveal nothing: they change neither animal species (horse/camel, Issue #37), visible load size nor any server-side cargo display. Whether cargo class is visible without a scroll is decided by G05/G06 (Issue #37; Issue #39 (MMO-G05-04): cheap scrolls show player and NPC caravans equally).
6. Reserved looks: hunter emblems and NPC raider looks are locked.
7. Change lock: no appearance change in combat or with a PK flag.
8. Cosmetic effects belong to the lowest effect tier, are never louder than combat warnings and never cover telegraphs (Issue #27 (MMO-G03-06)).

### Character editor and appearance change

- Foundation for all skins: face, hair, hair and skin colors from curated palettes, body build within the silhouette family.
- Body type presets (owner decision, 2026-12-11): the two base models become the body types Adam and Eve; presets derived from them come later, five female shapes and a matching male set. Details in `docs/design/character-body-types.md`.
- Repo state: CharacterProfile.h knows only Origin, Job, Weapon, Armor and Progress. docs/character-model-probe.md separates origin, job, progress and equipment, but not appearance.
- Hook-in: appearance fields go into the record from MMO-G03-02 (Issue #23) or PROPOSED-G03-a. The editor has no package (own estimate, after G08).
- Later changes: a barber in each city for coins. A shop variant would be convenience only. Never in combat or with PK flag (fairness rule 7).
- Origins: further origins (Issue #68) bring matching styles.
- Tech: mesh merge loses morph targets [69], so faces stay near via leader pose, far without morphs.

### Technical pipeline in UE5

- Modular characters: shared skeleton with slot meshes. Near via leader pose, mid and far via mesh merge. Per Epic, leader pose is costliest on the render thread and merge cheapest at render but loses morph targets [69]. Measure on target hardware.
- Dyeing: one master material with mask channels; identical combinations share a material instance (cache).
- Replication: only a compact struct of cosmetic IDs and color indices, distributed by relevance. Server validates against the entitlement ledger at creation. Assets load async with a default outfit as placeholder.
- Wardrobe: account-wide; unlocked once for all characters, colors too (as in GW2 [75]). Stats and looks separate; outfit templates as in FFXIV [76].
- Budgets per visible character (triangles, draw calls, max 4 materials at LOD0), measured in a full Chang'an test scene.
- Provenance entry per cosmetic set.

## 6. Shop and monetization

### Models

| Model | Pro | Con |
|---|---|---|
| Pure cosmetic shop (Path of Exile [34]) | Trust, fits "no P2W" | Needs lots of art. PoE also sells non-cosmetic stash tabs. |
| Convenience membership (ESO Plus: 1,650 Crowns stipend, craft bag, double bank, +10 % XP and gold [87]) | Predictable revenue | XP and gold boosts would be PvP power here. If at all: cosmetics, storage and a premium-currency stipend that grants no event currency, festival marks or tickets. |
| Season pass with free track | Rhythm, fair | FOMO; USK lists season passes under "pressure to play a lot" [52]. Throne and Liberty dropped premium quests and allowed payment with Lucent [37]. |
| Premium currency with gold swap (GW2 [42], PLEX [43], WoW Token [44]) | Legal channel against real-money trading | Ties real money to the economy. Thieves can launder loot into skins. Albion introduced a fee on gold purchases with silver in 2023 and set it to 0 % later that year [45]. If at all: gold to premium only, with fee, cap and lock for new accounts. |
| Supporter or founder pack (PoE league and early-access packs never return per official announcement [35]; whether annual Core packs [89] follow the same rule is unchecked) | Simple, little tech | Promises must be kept. Legally only after MMO-G10-04 (Issue #74). A never-returning pack is a time-limited real-money offer (PEGI 12, USK "increased purchase incentives"). No sale during closed test. |
| Paid random boxes (gacha) | High revenue per whale | PEGI 16/18 [50], Belgium, Poland, DFA proposal Art. 15. Not recommended. |

### Supporter pack: conditions

The pack would close the funding gap between G08 and G09 but is not sellable before the legal review in MMO-G10-04 (Issue #74), which requires before any real-money feature: operator, transparent prices, product effect, and a complaint and refund path. Operator company and platform are unknown (information not found). Recommendation: only after MMO-G10-04.

Pre-funding would need an earlier legal review (own estimate; lawyer costs: information not found). Open risks:
- Presale of rewards in a paused project whose G09-G11 are funded separately.
- What happens on project stop: delivery promise and refund.
- VAT and the OSS procedure.
- Expiry of the right of withdrawal (section 7, item 11).
- Game access as a sale item (PoE 2 early-access packs granted access, per review note).

Preconditions: operator, imprint, VAT/OSS, withdrawal process, delivery promise and refund on project stop legally reviewed; no game access as a sale item without review.

### Pay-to-skip in a game with thieves and merchants

1. Zero-sum: a robbery has a winner and a loser. Every bought advantage costs another player real playtime.
2. Time is the currency: a bought level skip for the thief makes every honest merchant trip riskier. A bought speed advantage for the merchant devalues thieves' scouting.
3. Information edge: paid discovery or camouflage is power.
4. Loss rules: whoever can buy less item or karma loss makes the wallet the judge.
5. Level is combat value: over-level gives a capped advantage, so a level skip sells combat power.

Safe skips: catching up cosmetic collections (direct purchase at fixed price, no event currency, festival marks or tickets), character and wardrobe slots, city storage, name change.

Decided separately: the shop's reset items for skills (decisions 47 and 70) and attribute points (decision 86), under the PvP power limits of G07.

Gray zone: teleport, load capacity, repair discount, revival, boosters, crafting queues. Crafting queues only for purely cosmetic recipes, since pack saddle and harness parts, repair kits and scroll paper are tradable, stealable cargo or material for thief scrolls. Anything in the gray zone is allowed only if it never acts in PvP areas. Teleport never with cargo.

Throne and Liberty states "Combat and power upgrades must be accessible to all players" [37]; critics still accused it of pay-to-win via premium currency and auction house, especially around launch [38].

### Red lines

Decisions 67 and 68 set two bounded exceptions to the first and fifth line: the speed of shop mounts and of the shop's pick-up pet.

- Nothing purchasable changes stats, speed, discovery, durability, item or karma loss, load capacity or level in PvP areas.
- No real-money bridge into chance. Nothing purchasable (pass, membership, bundles, catch-up purchases) grants event currency, festival marks, tickets or draws.
- Real-money offers are never tied to an event window or countdown.
- No premium currency to gold.
- No paid bonuses on loot or success chance. Damage shown by:
  - Black Desert: Pearl items in the marketplace, August 2016 [39], and Kamasylve with +20 % loot [40].
  - ArcheAge: labor potions [41].
  - Lost Ark: Yoz's Jar with 1-2 % attack, removed after player feedback [36].
- No later tightening of monetization; players read it as betrayal.

Recommendation:
- Cosmetic shop plus capped convenience without PvP effect.
- Supporter pack at earliest after MMO-G10-04.
- Season pass from G10.
- No gold swap before real economy data (after G09 at earliest).
- No paid draws.

### The contradiction, stated openly

docs/game.md says "The eventual free-to-play design can include convenience pets and a bounded combat advantage". The owner says no pay-to-win. Both hold only if the combat advantage is not purchasable.

- Proposal A (combat): the capped advantage arises only from earned over-levels.
- Proposal B (companions): await the companion trials of Issue #53 (MMO-G07-04), which test a purchasable pickup helper and a purchasable combat companion each against a freely earnable variant. Then the owner decides. The boundary proposed in Issue #53: no extra combat stats, rank points or job cargo. Picking up loot or cargo would be a PvP effect. Answered in part: decision 67 settles the pick-up pet, the combat companion stays open.

Decision point is MMO-G07-01 (Issue #50), which already separates "play comfort, combat contribution and possibly purchasable advantage".

Naming risk: the proposal "Jade" for a premium currency (Issue #36 (MMO-G05-01)) sits next to raw jade, the most valuable cargo; players would confuse them.

## 7. Law (DE, PL, EU, UK)

This is research, not legal advice.

1. DE, gambling: gambling under section 3(1) GlueStV 2021 exists if a fee is charged for a chance of winning and chance predominates [54]. Minors may not take part (section 4(3) sentence 2). No German rulings declaring loot boxes gambling were found. Literature is split; a Beck author considers many models already unlawful [55]. Conclusion: no stake, no gambling. Earned tickets only is the safe path.
2. DE, youth protection: section 10b JuSchG lists purchase functions, gambling-like mechanics and excessive-use mechanics as risks for age rating [53]. USK uses notes such as "In-game purchases + random items" and descriptors "Increased purchase incentives" (confusing shops, pay-to-win, expiry timers) and "Pressure to play a lot" (push, season passes, comeback gifts, penalties for not playing) [52].
3. PEGI since June 2026 (new submissions only):
   - Paid random items: PEGI 16 or 18.
   - Time- or quantity-limited purchase offers: PEGI 12.
   - Rewards for returning: PEGI 7; with loss for missing, PEGI 12.
   - Parental controls with spending locked by default can lower to PEGI 7 [50][51].
   - Mapping to this document's proposals: see table below.
4. EU, CPC principles of 2025-03-21 (non-binding):
   - Content: prices in real money, no obscuring through multiple currencies, no forced surplus purchases, pre-contract information, withdrawal notice, clear terms, child protection.
   - Only currencies bought with real money are covered; purely earned currencies are not [46]. So event currency and festival marks stay outside as long as nothing purchasable leads into them (red line, section 6).
   - Already applied: the Star Stable case concerned direct purchase appeals to children and time-limited offers [47].
5. EU, Digital Fairness Act (proposal of 2026-11-11, not law):
   - Art. 14: monetary value beside premium prices; premium currency purchase off by default for children.
   - Art. 15: for paid random systems, disclose odds and offer an opt-out for all players; off by default for children.
   - Art. 16: no pay-to-win and no pay-to-progress for children [48][49].
   - Recital 62: any rating below 18 suggests a game for minors [49]. Consequence: at PEGI/USK 12 or 16 (F20) the child rules of Art. 14-16 apply if adopted as proposed. Pay-to-skip variants F2-B and F2-C would then be blocked for minors.
   - Applies 12 months after entry into force.
   - Fines up to 6 % of worldwide turnover, only with direct Commission enforcement [49].
   - A 2028/2029 adoption date is unchecked.
6. Austria: the OGH ruled on 2025-12-18 (6 Ob 228/24h) that FIFA packs are not gambling: the game is assessed as a whole, skill predominates, and conversion to cash is prohibited. Expressly not for all loot boxes [56].
7. Netherlands: the Raad van State (2022-03-09) annulled EA's penalty; loot boxes are assessed within the whole game [57].
8. Belgium:
   - In 2018 the gaming commission classed paid loot boxes in FIFA 18, Overwatch and CS:GO as gambling. Battlefront II was spared only because EA rebuilt the boxes [58]. FIFA 18 items are officially not cashable; so "no cash-out" gave no protection there. This is an inference from the fact check, not stated in [58].
   - In 2025 an Antwerp court declared the loot boxes in Top War illegal gambling, in proceedings against Apple only. Apple settled and the CJEU referral was withdrawn [59].
9. Poland:
   - The NSA (II GSK 1341/26, 2026-11-05) made final a ruling treating a paid wheel of fortune for in-game items as online gambling; virtual items can be prizes [60]. The written reasoning is not yet published; the basis is a single law-firm note.
   - A bill is to regulate "games for virtual goods". Who drafted it is disputed in sources [61].
   - UOKiK measures on loot boxes: unchecked.
   - Conclusion: no wheel look, earned tickets only.
10. UK: no statute. Ukie published eleven principles in July 2023, including no loot boxes for under-18s without parental consent; independent research was commissioned [62][63]. Progress reports on a new Ukie plan expected end of January 2027 are announced [62].
11. Withdrawal right: for digital content it lapses only if the player expressly consents, acknowledges the loss and the provider confirms (section 356(5) BGB). A blanket store notice was not enough before LG Koeln (31 O 372/17) [64].
12. Telemetry: pseudonymized data stays personal [84]. The Spanish AEPD and Belgian data authority published a games guide [83]. Already in G08 you need a legal basis, a privacy notice and an opt-out for non-essential analytics, since the 4-8 invited testers are EU persons. The full consent flow follows before G10.

### Proposal to USK/PEGI effect

| Proposal in this document | USK/PEGI effect | Consequence |
|---|---|---|
| Login calendar by login days, no expiry | PEGI 7 (reward for returning) [50][51] | acceptable |
| Daily and weekly tasks expiring beyond the bank | possibly PEGI 12 (loss for missing) [50][51] | clarify in questionnaire; alternative: nothing expires |
| Season pass (even without expiry) and returner bonus "7 days double reputation" | USK "Pressure to play a lot" [52] | plan the descriptor or make the bonus open-ended |
| Time-limited real-money offers (featured with expiry, never-returning founder pack, countdown) | PEGI 12 [50][51], USK "Increased purchase incentives" [52], Star Stable case [47] | excluded by the rule "never tied to event window or countdown" |
| Multiple currencies, confusing shop | USK "Increased purchase incentives" [52], CPC principle 2 [46] | currency inventory (section 3), at most one premium currency |
| Paid random items | PEGI 16 or 18 [50][51] | not planned (F3-A) |
| Pay-to-win | USK "Increased purchase incentives" [52], DFA Art. 16 [48] | excluded |
| Parental control with spending locked by default | can lower to PEGI 7 [50] | plan it (F20) |
| Push notifications outside the game | USK "Pressure to play a lot" [52] | not planned |

Before any real-money feature, at the latest before public beta (MMO-G10-04, Issue #74), a lawyer must review:
1. Whether any draw under the planned currency flows involves a "stake" under DE and PL law, including via pay-to-skip.
2. Pay-to-skip against DFA Art. 16 and USK criteria.
3. Age verification, parental consent and GDPR.
4. The withdrawal consent flow.
5. Price display in euro, zloty and pound, and VAT.
6. Answers in the USK/PEGI questionnaire, including whether expiring daily tasks are a loss.
7. A ban on real-money trading in the terms.
8. Permits for promotional prize draws.
9. The Belgian and Dutch markets.
10. Duties for a UK launch.
11. Supporter pack: operator, imprint, VAT/OSS, withdrawal process, delivery promise and refund on project stop reviewed; no game access as a sale item without review.

## 8. Living world

- Content:
  - Huayin: farmers at dawn in fields and granaries.
  - Huazhou: market stalls from late morning. Crowd density rises on fixed market days and with announced NPC caravans on timetable (Issue #37), never in reaction to player caravans.
  - Chang'an: officials and foreign merchants.
  - Everywhere: lighting lanterns at dusk, night watch, animals (chickens, donkeys, camels, dogs, birds, fish in canals), barks about weather, caravans, karma and festivals, umbrellas and shutters in rain.
  - Start with 3-5 behaviors per city.
- Villages and waystations: farm hamlet near Huayin, a post station, a ferry or ford and a teahouse on the Huayin-Huazhou road. Villages are not in the brief: owner decision (F27). The repo mentions "village and city development" only in the king-election idea store of Issue #68.
- Geography: Huayin lies at the north foot of Hua Shan in the Wei valley. This is common knowledge but not in the research evidence, so no source number. The Summit Run could use Hua Shan, the Regatta the Wei. Whether the map depicts real geography: information not found.
- Sound:
  - A soundscape per time of day: market, fields, night watch, weather.
  - Event music only original or with rights in the provenance register.
  - Sound reveals nothing about players or caravans; hearing ranges from Issue #45 (MMO-G06-03) stay equal.
- Roadside wildlife: birds, hares, foxes, herons at the river. Pure scenery (tier 0), not targetable and never flee from players, so they do not betray hidden thieves.
- Three tiers:
  - Tier 0 (scenery): crowds, animals, background caravans in town, wildlife, sound. Client-only, deterministic from time and city state, no replication. Not targetable, not lootable.
  - Tier 1 (interaction): quest givers, vendors, guards. Few, server-owned.
  - Tier 2 (gameplay-relevant): NPC caravans, raiders, bosses. Fully server-driven.
- Fairness: scenery must never reveal or hide information about players, caravans or cargo. Ambient travelers look clearly different from job caravans and never appear in thief scrolls.
- Tech:
  - Building blocks: MassEntity/MassCrowd with ZoneGraph lanes, StateTree for behavior, Smart Objects for stalls, benches, wells and fields, Mass LOD and the Animation Budget Allocator [65][66][67].
  - Plugins: the project disables engine plugins by default and docs/zone-network-probe.md fixes UE 5.8.4. Enable each plugin individually and check in client and server build against UE 5.8.4; spike with abort criterion.
  - Replication: an Epic developer wrote MassReplication was not yet public and in development [68] (older forum post, check against 5.8.4). So no plan depends on Mass replication.
  - Approach: a 1-2 week spike first. Fallback: simple spline walkers with animation sharing.
- Server cost: tier 0 costs zero server CPU and bandwidth. Measure against the G02 targets (P95 22.2 ms route, 33.3 ms encounter at 1080p Low) and server tick.
- Proposal: package PROPOSED-G06-a with 20-40 NPCs in Huayin and on the road to Huazhou, a soundscape per time of day with placeholders and provenance entry, and 3-5 wildlife species. Cost 48-96 h. Target NPC density and budget share: information not found.

## 9. Other content pillars beyond leveling and grinding

1. Life skills as cargo source: farming (grain, millet, mulberry/silk, tea), cooking (travel rations), gathering (herbs, ore, jade, wood), crafting (pack saddle and harness parts, repair kits, scroll paper).
   - Products are tradable, stealable cargo or material for thief scrolls, hence no paid acceleration except purely cosmetic recipes (section 6).
   - In Black Desert packed goods sell to NPC delivery points at 250 % of market price with a daily limit [77].
   - Start with farming, cooking and one gathering skill, after G08 (own estimate).
2. Dynamic road events: imperial grain delivery, bandit camps on busy routes, storm or flood closures, recovering lost cargo, caravan races. Duration 10-20 min, voluntary, filled with NPC caravans on timetable (Issue #37).
3. Exploration: ruins, shrines, rest stops and the detours of Huayin-Huazhou-Chang'an feeding the route book. Exploration knowledge reveals nothing the server hides and never replaces a thief scroll (Issue #39).
4. Mounts and pack animals: load capacity is earnable only: horse faster, camel carries more (Issue #37). Looks are sellable as long as they obscure neither species nor load size. Decision 68 adds a bounded speed advantage for shop mounts.
5. Guild fortress and siege, Issue #68 (MMO-G09-05):
   - Three site tiers: entry fort near Huayin, mid fort toward Huazhou, higher fort toward Chang'an. Conquest happens in a siege window.
   - Supply caravans with pack animals feed the fort; player and NPC thieves can raid them. The guild defends itself or pays an escort (Issue #38 (MMO-G05-03)).
   - Guild chest and raidable fort store have their own access rules.
   - Requires a guild system. Scope and date of the siege are decided before implementation.
   - Main camp assault (Issue #68): a hunter triggers it after two independent proofs, at most once per rolling seven days, with announcement and defense. Thieves already have hideout and return scroll (Issue #39). If hunters win, the camp moves elsewhere in the same region; small safe hideouts remain.
   - King election (Issue #68, idea store, no mandate): one king per playable origin, elected from the top 10 or 25. Conceivable: limited influence on imports/exports and funds for village and city development. The vote is realm-wide.
6. Bosses: one regional boss (G07, MMO-G07-05), one conditional world boss (sandstorm, river spirit) and 2-3 small dungeons from kits. Caution: the roadmap "keeps jobs, exploration and PvE on the same world map"; instancing is not planned. Event dungeons therefore need a comparison (PROPOSED-G09-c).
7. PvP formats: the caravan war is a planned voluntary contest under its own rules. Power-capped arenas serve those who do not want open-world PvP. Guild PvP over locations runs via the fortress (item 5). Albion introduced instanced Crystal Realm guild battles with the 2018 Nimue update; territories give guilds daily participation chances there [88].
8. Minigames: lantern riddles in Huazhou's square, board games and tea in the teahouse on the Huayin-Huazhou road, camel races against pack horses (Issue #37), music. Music only original. No real-money bets.
9. Story chapters per city and a thread to Jade Gate, Europe, Africa and Rus. No quest and narrative system package exists: information not found.
10. Challenge mode: weekly "Silk Road Run" with random modifiers. Leaderboards follow the ranking draft in Issue #53 (MMO-G07-04): realm-wide lists per level and job, voluntary wealth list, seasonal earnings list. Prefer cooperative metrics, not kills or thefts.
11. Leagues and reset seasons: OSRS leagues are time-limited servers with tiered tasks [27]. With a small population, only after G11.
12. Photo mode: locked or limited in contested zones, free in the guard belt (Issue #40) and cities. Player-run markets and tournaments award only cosmetics.
13. Mentor system: a merchant mentoring a new hunter fits escort. Mentor pairs get the Summit Run bonus. Plus a "What's new" log.

## 10. Content rhythm

- Benchmarks:
  - Path of Exile: leagues every four months, staggered starts about every two months [78].
  - GW2: episodes 2-4 months apart [79]. ArenaNet wrote in 2023 that Living World tied up "nearly the entire team" [80].
  - FFXIV: major patches about every 133-138 days [81].
  - Festival length: WoW Winter Veil 2023 16 Dec to 2 Jan [6], FFXIV Starlight 2025 17-31 Dec [19], OSRS Christmas 10 Dec 2025 to 7 Jan 2026 [18].
- Proposal:
  - 12-week seasons (or 3 x 16 weeks), each with one content patch and one quiet month.
  - Year 1: 3-4 events per the year-1 calendar (section 3), 240-720 h or 280-840 h with Lantern Night.
  - Full build from year 2-3: 3 flagships and 4-6 small events, never two big ones at once.
  - Reserve at least 30 % of the year for bugs, operations and other work.
  - Live-ops hour capacity: information not found.
- Effort per content type (estimate, not from sources; calibrate on the first two events):

  | Content | Effort |
  |---|---|
  | Small event from toolkit | M (40-120 h) |
  | Flagship event | L (about 160-480 h) |
  | Quest pool refresh | S |
  | Login calendar | S |
  | Skin reskin set | S to M |
  | New boss | M to L |
  | Event dungeon | L |
  | New city | XL |

  Localization costs about 15-20 % extra.
- 12-week schedule:

  | Weeks | Content |
  |---|---|
  | 1-2 | Design and data |
  | 3-6 | Build |
  | 7-8 | Test, including with the community |
  | 9 | Polish, localization freeze, patch notes |
  | 10 | Launch with checklist (backup, rollback, kill switch) |
  | 11-12 | Stabilization and design of next season |

  If late, cut scope, do not move the date.
- Do not overload:
  - At most one new system per season and at most two time-limited activities at once.
  - Total daily effort about 15-20 minutes (table in section 4).
  - Permanent content (routes, bounty boards) always stays.
  - A "What's new" panel.
  - FFXIV Island Sanctuary shows how a relaxing daily system becomes a duty once players optimize it [24].
  - OSRS polls permanent content (70 % threshold) but not temporary events [82].
- Tooling:
  - Event definitions as UPrimaryDataAsset and data tables.
  - Server scheduler in UTC with feature flags, kill switches and an admin time-jump command.
  - Larger seasons as Game Feature plugins [71].
  - Three patch tiers: server hotfix for data, download chunks, client patch per season.
  - ChunkDownloader is pak-based; community reports say IoStore does not work reliably, so spike first [72][73].
  - Game Features and ChunkDownloader are plugins and the project does not auto-enable engine plugins. Enable each individually and check in client and server build against UE 5.8.4; spike with abort criterion.
- Telemetry:
  - Metrics: D1/D7/D30 retention, daily actives per job, participation rate, funnel per event quest, ratio of earned to spent currency.
  - Collected server-side, pseudonymous, short raw-data retention.
  - Debug data is never covertly used for monetization [83][84].
  - Already in G08: legal basis, privacy notice and opt-out for non-essential analytics. Full consent flow before G10.

## 11. UI/UX for events, shop and wardrobe

- Event hub (one window, hotkey):
  - Tabs: Today (day and week), Events (active and upcoming as a calendar strip), Login, Collections.
  - Each card shows remaining time relative and as local time, a three-line summary, the reward track and a "guide me" button that sets a waypoint (e.g. lantern vendor in Chang'an).
- Tracker: collapsible on the right. "Done for this week" state clearly visible, reset time too. Auto-completion if the action was already done.
- Notifications:
  - Critical (attack) always.
  - Personal progress as a small toast, max 2 at once.
  - Live-ops and shop only as a passive badge, never in combat, on the road or during an escort. Shop pop-ups default to 0.
  - Login splash at most one panel, skippable.
- Shop:
  - Opens only on the player's request. Featured area has at most 3 slots and shows only permanently available items; rotation changes placement, not availability.
  - Categories: outfits, weapon looks, pack train/mount/pet, dyes, convenience, bundles.
  - Real-money price beside premium price, at most one premium currency, currency packs without remainders.
  - Real-money offers never tied to an event window or countdown.
  - Bundles with ownership deduction. Confirmation with item list and withdrawal notice, spending limits.
  - Convenience clearly marked.
- Fitting stage (one widget everywhere):
  - Own character, day and night light, city light, walk loop and emotes, color sliders, pack-animal and mount view.
  - A switch "how a stranger sees you at distance" shows the LOD. It is also the QA tool for silhouette and load checks (fairness rule 5).
  - Preview shows the real in-game result, not a promo image.
- Wardrobe: filters for owned, event, shop and achievement. "Never purchasable" badge. Collection progress such as "12/40 Huayin Harvest".
- Rarity: 5 tiers with frame shape, corner glyph, color and text, never color alone. Red for danger always with a second cue.
- Localization: string tables with ICU plural rules (Polish has several plural forms), 40 % text reserve, test build with pseudo-localization (accented Polish letters, sharp s, umlauts). Font strategy for Chinese place names: information not found.
- Tech:
  - CommonUI with layer stacks for HUD, menu, modal and toast so only the top widget gets input [70].
  - CommonUI is a plugin and not active in the project. Enable individually and check in client and server build against UE 5.8.4; spike with abort criterion.
  - Shared widget library: tracker row, reward card, price tag, rarity frame, preview stage.
  - Virtualized lists for shop and wardrobe.
  - Content comes from the server so offers change without a client patch.

## 12. Placement in gates

The project is paused after G02, the next target is G03, and eligible_issues is empty. The tables below are proposals; the owner decides.

### Existing packages that need requirements now

| Package (Issue) | Gate | Added acceptance | Why now |
|---|---|---|---|
| MMO-G03-02 (Issue #23) | G03 | Appearance record separate from equipment, fields for face, hair and colors reserved, silhouette families, server validates against entitlements. CharacterProfile.h has only Origin, Job, Weapon, Armor, Progress. | Later every skin would rebuild combat assets |
| MMO-G03-04 (Issue #25) | G03 | Loot rows with event condition, UTC window and idempotency key, tests at window edges | Reward model is born here |
| MMO-G03-05 (Issue #26) | G03 | Own seasonal decor layer, walk lanes and work spots for NPCs, space for notice board and event vendor; space for villages and waystations only on owner yes (F27); decide epoch first (F4) | Retrofitting means redoing layout tests |
| MMO-G03-06 (Issue #27) | G03 | Cosmetic effects as a decorative tier that drops first | Effect tiers are named here |
| MMO-G04-01 (Issue #29) | G04 | Account entitlements, wardrobe, ledger for coins, event currency, festival marks and reserved premium currency (currency inventory, section 3), lifecycles | Retrofitting the account level is a migration of all tables |
| MMO-G04-02 (Issue #30) | G04 | Atomic exchange of event currency or festival marks for skin, login and daily claims, later store grants, reversal instead of deletion | Duplicate protection designed once |
| MMO-G04-04 (Issue #32), MMO-G04-06 (Issue #34) | G04 | Restore and diagnostics cover ledger and grants | "Reward missing" support cases |
| MMO-G05-01 (Issue #36) | G05 | Name all currency types; event currency never convertible to coins or premium, only 1:1 to festival marks; time-limited demand modifier per city | Makes festivals caravan content |
| MMO-G05-02 (Issue #37), MMO-G05-05 (Issue #40) | G05 | NPC caravan timetables as data; skins change neither species (horse/camel) nor visible load; PvP context of each event activity and event cargo rule (section 3); flags cannot be covered | Thief scrolls and fairness |
| MMO-G06-01 (Issue #43), MMO-G06-03 (Issue #45) | G06 | Event weather as data, parity test with lightest and darkest skin | Becomes the test reference for every later skin |
| MMO-G07-01 (Issue #50) | G07 | Record monetization limit, resolve contradiction, define pay-to-skip, update docs/game.md and docs/roadmap.md including level model (F26) | Only planned decision point |
| MMO-G07-02/03/06 (Issues #51, #52, #55) | G07 | No XP from login or events, simulation with tasks and events, power comparison including all sellable items and the earned scroll discount | Targets (Issue #52: 2,080 h to 80) remain valid |
| MMO-G07-04 (Issue #53), MMO-G07-05 (Issue #54) | G07 | Collections, titles, skin recurrence rule, limited shop share; companion trials decide option B (section 6). The souvenir rule from Issue #100 (decision log for MMO-G07-05) is precedent for draws. | Already parked as "noted for later" |
| MMO-G08-01/02/06 (Issues #57, #58, #62) | G08 | Feature flags and event file in the build, one-week micro-event without money, privacy notice and analytics opt-out, live-ops costs feed the decision | Only evidence from real players |
| MMO-G09-02/04/05, MMO-G10-02/04/05, MMO-G11-03/05 (Issues #65, #67, #68, #72, #74, #75, #80, #82) | G09-G11 | Operating costs, bot abuse, live-ops calendar with cap, event patch with rollback, EU/DE checklist with item 11 (supporter pack), incident drills, load spike at event start, refund support | Operations and law |

### Proposed new packages

| Proposal | Gate | Content | Hours |
|---|---|---|---|
| PROPOSED-G03-a | G03 | Appearance slots, reserved fields for the character editor, readability rules | 8-16 |
| PROPOSED-G03-b | G03 | UI foundation and HUD style guide (EN/DE/PL) | 16-32 |
| PROPOSED-G04-a | G04 | Account entitlements, wardrobe, multi-currency ledger | 12-24 |
| PROPOSED-G06-a | G06 | Living city and road probe, with soundscape per time of day and wildlife | 48-96 |
| PROPOSED-G07-a | G07 | Job boards (day, week, ledger) with tracks per job, explorer and jobless, reputation values as rewards, loss-free login track | 24-48 |
| PROPOSED-G07-b | G07 | Collections, titles, achievement journal | 16-32 |
| PROPOSED-G07-c | G07 | Event framework (quest series builds on PROPOSED-G07-a) | 32-64 |
| PROPOSED-G08-a | G08 | Micro-event in closed playtest (uses a daily task from PROPOSED-G07-a) | 16-30 |
| PROPOSED-G08-b | G08 | UI polish and usability test | 20-40 |
| PROPOSED-G09-a/b/c | G09 | (a) Calendar and festival catalog with culture and native-speaker review (CN festivals, PL/DE customs) before every lore text; external costs: information not found (8-16 h). (b) Cosmetics pipeline with dye system and provenance entries, also for event music (24-48 h). (c) Event zone vs event dungeon (60-120 h). | 92-184 |
| PROPOSED-G10-a/b | G10 | Business model decision with legal review including supporter pack (16-32 h, excluding lawyer costs); shop and payment integration (120-240 h) | 136-272 |
| PROPOSED-G11-a | G11 | Live-ops runbook | 16-32 |

Totals:
- Up to G08, 192-382 h are added to the 490-882 h. PROPOSED-G06-a is extended by sound and wildlife (48-96 instead of 40-80 h).
- That is about +39 to 43 % and more than the whole 25 % buffer (122.5-220.5 h). docs/roadmap.md requires: "Scope changes and public operation require separate estimates."
- The minimum core costs 92-182 h, about +19 to 21 %. It consists of PROPOSED-G03-a, G04-a, G07-a, G07-c and G08-a (G07-c and G08-a depend on G07-a). It fits arithmetically into the buffer but consumes 75-83 % of it.

### Governance steps

1. Decide on this document in chat: open questions go into an unregistered issue as a decision log, following issues #100 to #102. New packages stay proposals until registered by the owner.
2. Choose a route (F18):
   - Route A (cheapest): the owner adds acceptance criteria to the issue texts of the existing packages above. Per the roadmap, scope changes need a new estimate.
   - Route B: new packages. automation/gate.py accepts only MMO-Gxx-0[1-7] and all slots from G03 to G11 are taken, so this needs a tooling change, which itself needs a registered package or recorded exception.
3. Resume G03: an owner governance PR changing only gates.json, issues.json and decision.json, plus the owner comment `Activate G03 <base SHA> <head SHA>`. Registry changes can come in the same PR.
4. Afterwards: exactly one `Closes #N` per PR. Gate acceptance runs via Gxx-07; acceptance and activation are separate decisions.
5. Drafting role: assistant sessions write drafts only; owner decisions and Activate comments come from the owner.

## 13. Owner questions

F1 to F27 are fixed identifiers referenced throughout. Sorted by deadline; [E] marks the recommendation.

1. **F4 - Epoch of the setting?** A: Tang-leaning; nearly all festivals and Sogdian content fit, and Issue #68 already names a Tang-leaning draft [E]. B: Han. C: epoch-neutral fantasy-historical. Deadline: before activating MMO-G03-05 (Issue #26).
2. **F27 - Villages and waystations?** A: reserve space for a farm hamlet near Huayin and a waystation on the road to Huazhou in MMO-G03-05, build after G08 [E]. B: decide after G08. C: no villages. Deadline: before activating MMO-G03-05.
3. **F18 - Route for gates?** A: add acceptance criteria to existing packages [E]. B: extend gate.py. C: both. Deadline: before G03 (with the resume PR).
4. **F24 - Who makes the skin art?** A: owner. B: freelancer with rights contracts. C: mixed. No recommendation; budget: information not found. Deadline: before G03.
5. **F12 - Premium currency?** A: a single one, real-money price beside it [E]. B: direct purchase without currency. C: several. Deadline: before G04 (ledger in MMO-G04-01).
6. **F17 - Tradability of cosmetics?** A: account-bound [E]. B: event drops tradable. C: everything tradable. Deadline: before G04.
7. **F23 - Reset time?** A: once daily in UTC at a quiet EU hour [E]. B: rolling per player. Deadline: before G04 (reconnect across reset, Issue #31 (MMO-G04-03)).
8. **F22 - Scenery NPCs?** A: purely cosmetic and client-side [E]. B: partly as pickpocket targets with server logic. Deadline: before G06 (PROPOSED-G06-a).
9. **F1 - Paid combat advantage?** A: strike entirely, advantage only through earned over-levels [E]. B: companion: await trial results of Issue #53 (MMO-G07-04) (combinable with A [E]). C: purchasable but capped and also earnable. Deadline: before G07.
10. **F2 - What may pay-to-skip do?** A: only non-PvP time: catch up collections, storage, slots; crafting queues only for cosmetic recipes [E]. B: additionally XP boosters in safe areas. C: also level skips. B and C would be blocked for minors if DFA Art. 16 passes and the rating is under 18 (F20). Deadline: before G07.
11. **F3 - Paid random items?** A: never [E]. B: only draws from earned currency with odds and pity counter (allowed in addition to A [E]). C: paid gacha after lawyer review. Deadline: before G07.
12. **F14 - Gold swap?** A: none before G09 data [E]. B: gold to premium only, with fee and cap. C: both directions. Deadline: before G07.
13. **F15 - Thief tasks against real players?** A: same value as NPC targets and capped per victim [E]. B: NPC targets only. C: uncapped. Deadline: before G07.
14. **F26 - Which level model applies?** A: align documents to Issue #50 (MMO-G07-01) and Issue #68 (MMO-G09-05) (China 80, Europe 100, then 110/120); per Issue #50 the public documents are outdated [E]. B: docs/game.md holds (60/80/100/120). C: another model. Deadline: before G07 (reward tuning). **Answered 2026-12-14: A** (owner decision 9).
15. **F19 - Micro-event in G08 playtest?** A: yes, a one-week harvest market in Huayin without money [E]. B: framework test only. C: no. Deadline: before G08.
16. **F5 - Western holidays?** A: only as in-world counterparts and customs of foreign merchants; Christmas is called Midwinter Market in game [E]. B: with original names as events outside the game world. C: omit. Deadline: after G08.
17. **F6 - Which three flagships?** A: Spring Festival, Harvest Moon, Midwinter in full build; year 1 only Harvest Moon [E]. B: other selection (please name). C: only one at first. Deadline: after G08.
18. **F7 - Events in year 1?** A: 3-4 per the year-1 calendar [E]. B: 6. C: 8 or more. Deadline: after G08.
19. **F8 - Return of event skins?** A: recurrence next year and archive vendor for festival marks [E]. B: recurrence in event only. C: exclusive forever. Deadline: after G08.
20. **F9 - Event skins for real money?** A: never. B: earliest after one year, as a new color variant, permanently in shop and never with a countdown [E]. C: immediately. Deadline: after G08.
21. **F10 - Login calendar?** A: free, by login days, no month end, never expires [E]. B: additionally a paid track granting no festival marks, event currency or tickets. C: classic streak. Deadline: after G08.
22. **F11 - Season pass?** A: free track plus cosmetic paid track, no expiry; plan USK descriptor "pressure to play a lot" [E]. B: free only. C: no pass. Deadline: after G08.
23. **F13 - Name of premium currency?** A: not "Jade", to avoid confusion with raw jade [E]. B: "Jade". C: other suggestion. Deadline: after G08.
24. **F16 - PvP during festivals?** A: unchanged, plus a server-wide protection window on memorial days and 24 Dec in which thieves get NPC targets with equal scoring [E]. B: festival market as truce zone. C: unchanged without exceptions. Deadline: after G08.
25. **F20 - Target age rating?** A: 16 [E, unchecked against game content]; the DFA child rules apply if adopted (recital 62 [49]) and pay-to-skip variants F2-B and F2-C are then blocked for minors. B: 12, same consequence. C: 18. Deadline: after G08, at the latest before MMO-G10-04.
26. **F21 - Event dungeons?** A: open event zones on the world map first, instance after measurement [E]. B: plan instances. C: none. Deadline: after G08.
27. **F25 - Markets at public beta?** A: DE, PL and EU without paid chance [E]. B: plus UK. C: DE and PL only. Deadline: after G08.

Open idea fields for the owner (any time; the earlier, the more it feeds PROPOSED-G07-c and G09-a):
- Own festival ideas with favorite mechanic.
- Skin wishlist (pack saddles, saddle cloths, camels, pennants, robes).
- Event bosses and legends.
- Minigames.
- Guild activities.
- Rewards for veterans.
- What "pay-to-skip" concretely means to the owner.

## 14. Sources

1. [UESP: Online:Event Tickets](https://en.uesp.net/wiki/Online:Event_Tickets)
2. [Bethesda: Introducing Seasons to ESO](https://bethesda.net/en-AU/news/introducing-seasons-to-the-elder-scrolls-online)
3. [HighGround Gaming: ESO Jester's Festival guide](https://www.highgroundgaming.com/eso-jesters-festival-event-guide/)
4. [LOTRO Yuletide Festival guide](https://www.lotro.com/guides/lotro-yuletide-festival-guide-en)
5. [LOTRO Spring Festival guide](https://www.lotro.com/guides/lotro-guide-spring-festival-en)
6. [Blizzard: Feast of Winter Veil 2023](https://worldofwarcraft.blizzard.com/en-gb/news/23237901/don-your-holiday-apparel-the-feast-of-winter-veil-has-begun)
7. [Blizzard: Festive Feast of Winter Veil](https://worldofwarcraft.blizzard.com/news/24249604)
8. [Icy Veins: Moonfire Faire 2026](https://www.icy-veins.com/ffxiv/news/ffxiv-players-can-earn-a-new-mount-from-moonfire-faire-2026/)
9. [GW2 Wiki: Game updates 2019-12-17](https://wiki.guildwars2.com/wiki/Game_updates/2019-12-17)
10. [OSRS Wiki: Holiday items](https://oldschool.runescape.wiki/w/Holiday_items)
11. [OSRS Wiki: 25th Anniversary Event](https://oldschool.runescape.wiki/w/Update:25th_Anniversary_Event:_25_Years,_25_Mementos!)
12. [Black Desert NA/EU: December Daily Login Rewards](https://www.naeu.playblackdesert.com/News/Detail?groupContentNo=10862)
13. [Bleeding Cool: Black Desert Easter 2025](https://bleedingcool.com/games/black-desert-brings-back-duskwing-for-2025-easter-event)
14. [Guild Wars 2: Wintersday 2022 is live](https://guildwars2.com/news/wintersday-2022-is-live)
15. [Xbox Wire: Albion Online Keeper Uprising](https://news.xbox.com/en-us/2026/07/07/in-albion-online/)
16. [Gamemeca: Lost Ark Spooky Arkland](https://www.gamemeca.com/en/view.php?gid=1782950)
17. [Lost Ark: Maykoko Fest explainer](https://www.playlostark.com/en-gb/news/articles/maykoko-fest-explainer)
18. [OSRS Wiki: 2025 Christmas event](https://oldschool.runescape.wiki/w/2025_Christmas_event)
19. [Siliconera: FFXIV 2025 Starlight Celebration](https://www.siliconera.com/ffxiv-2025-starlight-celebration-starts-ahead-of-christmas/)
20. [Utrecht University: Daily Quests or Daily Pests?](https://research-portal.uu.nl/en/publications/daily-quests-or-daily-pests-the-benefits-and-pitfalls-of-engagement-rewards-in-games/)
21. [GW2 Wiki: Login reward](https://wiki.guildwars2.com/wiki/Login_reward)
22. [Guild Wars 2: Wizard's Vault](https://www.guildwars2.com/en-gb/news/discover-the-wonders-within-the-wizards-vault-in-guild-wars-2-secrets-of-the-obscure/)
23. [Prima Games: Helldivers 2 Warbonds](https://primagames.com/tips/do-helldivers-2s-warbonds-go-away-answered)
24. [PC Gamer: Island Sanctuary](https://pcgamer.com/how-to-maximize-your-island-sanctuary-in-final-fantasy-14-without-being-too-sweaty)
25. [Sea of Thieves Wiki: Trading Company](https://seaofthieves.wiki.gg/wiki/Trading_Company)
26. [Warcraft Wiki: Rested](https://warcraft.wiki.gg/wiki/Rested)
27. [OSRS Wiki: League](https://oldschool.runescape.wiki/w/League)
28. [studycli: Chinese holidays 2027](https://studycli.org/chinese-holidays/2027/)
29. [studycli: Chinese holidays 2028](https://studycli.org/chinese-holidays/2028/) (2028 dates provisional per source, "pending official State Council schedule")
30. [leancrew: Aligned Easters](https://leancrew.com/all-this/2025/03/aligned-easters/)
31. [Smithsonian: The Sogdians Abroad](https://sogdians.si.edu/the-sogdians-abroad/)
32. [UN: International Day of Nowruz](https://www.un.org/en/observances/international-nowruz-day)
33. [Wikipedia: Double Third Festival](https://en.wikipedia.org/wiki/Double_Third_Festival)
34. [Steam: Path of Exile](https://store.steampowered.com/app/238960/Path_of_Exile/)
35. [GGG: Ultimatum Supporter Packs End Soon](https://www.pathofexile.com/forum/view-thread/3184588/filter-account-type/staff)
36. [Lost Ark: Team Update Yoz's Jar](https://www.playlostark.com/en-gb/news/articles/team-update-yozsjar)
37. [Throne and Liberty: Business Model](https://www.playthroneandliberty.com/news/articles/tl-business-model)
38. [PCGamesN: Throne and Liberty pay-to-win response](https://www.pcgamesn.com/throne-and-liberty/pay-to-win-response)
39. [Kotaku: Pay-to-win protests in Black Desert](https://kotaku.com/pay-to-win-protests-hit-the-streets-of-black-desert-o-1784949509)
40. [MMOs.com: Blessing of Kamasylve](https://mmos.com/news/black-desert-online-sparks-p2w-controversy-addition-blessing-kamasylve)
41. [MMOBomb: ArcheAge Labor Points](https://mmobomb.com/labor-points-good-idea-implementation)
42. [GW2 Wiki: Currency exchange](https://wiki.guildwars2.com/wiki/Currency_exchange)
43. [EVE Online: The Way of the PLEX](https://www.eveonline.com/article/the-way-of-the-plex)
44. [Blizzard: Introducing the WoW Token](https://worldofwarcraft.blizzard.com/en-us/news/18141101/introducing-the-wow-token)
45. [Albion Devtracker: Gold market purchase fee set to 0%](https://devtrackers.gg/albion/p/5596ca00-gold-market-purchase-fee-set-to-0)
46. [Reed Smith: Q&As on the CPC guidance](https://www.reedsmith.com/articles/qas-on-the-eu-consumer-protection-authorities-joint-guidance-paper/)
47. [Lewis Silkin: CPC action against Star Stable](https://www.lewissilkin.com/insights/2025/03/26/eu-bodies-act-against-gaming-companies-to-protect-children-from-in-game-purchase-102k658?page=254)
48. [Pinsent Masons: Digital Fairness Act proposal](https://www.pinsentmasons.com/out-law/analysis/digital-fairness-act-proposal-puts-video-game-monetisation-models-in-focus)
49. [Liaise Advocaten: Digital Fairness Act and video games](https://www.liaiseadvocaten.nl/en/digital-fairness-act-video-games/)
50. [PEGI: What do the labels mean](https://pegi.info/what-do-the-labels-mean)
51. [Game Developer: PEGI revises its age ratings](https://www.gamedeveloper.com/business/pegi-revises-its-age-ratings-system-with-considerations-for-loot-boxes-daily-quests)
52. [USK: Age ratings and descriptors](https://usk.de/en/?p=63389896)
53. [JuSchG section 10b](https://www.gesetze-im-internet.de/juschg/__10b.html)
54. [BzKJ: Rechtliche Ueberlegungen (GlueStV 2021)](https://www.bzkj.de/resource/blob/221578/b00f7715d1fa2cabffc0f53f3a8d22f7/20231-rechtliche-ueberlegungen-data.pdf)
55. [beck-aktuell: Lootboxen und Gluecksspiel](https://www.beck-aktuell.de/heute-im-recht/rechtspolitik-gesetzgebung/lootboxen-videospiele-gluecksspiel-verbraucherschutz-zufall-gewinnmoeglichkeit-2025-04-03)
56. [DLA Piper: Austrian Supreme Court on loot boxes](https://www.dlapiper.com/insights/publications/2026/01/supreme-court-shifts-the-playing-field-lootboxes-fall-outside-the-austrian-gambling-act)
57. [CMS: Dutch court on FIFA loot boxes](https://cms.law/en/nld/legal-updates/Dutch-court-rules-FIFA-loot-boxes-not-a-game-of-chance-revokes-EA-penalty)
58. [Game Developer: Belgian Gaming Commission declares loot boxes illegal](https://gamedeveloper.com/business/belgian-gaming-commission-declares-loot-boxes-illegal)
59. [MLex: Apple loot box case Belgium](https://www.mlex.com/mlex/articles/2347861)
60. [CMS Poland: Loot boxes may constitute gambling](https://cms.law/en/pol/legal-updates/loot-boxes-may-constitute-gambling-and-virtual-items-can-be-gambling-prizes)
61. [theigaming.eu: Poland Gambling Act amendment](https://theigaming.eu/2025/12/09/poland-tables-gambling-act-amendment-to-regulate-paid-lootboxes-as-games-of-chance/)
62. [GOV.UK: Loot boxes independent research](https://www.gov.uk/guidance/loot-boxes-independent-research-into-industry-led-principles)
63. [Game Developer: UK loot box principles](https://gamedeveloper.com/business/uk-games-industry-issues-new-loot-box-principles-to-help-companies-self-regulate)
64. [IT-Recht Kanzlei: LG Koeln Widerrufsrecht digitale Inhalte](https://www.it-recht-kanzlei.de/lg-koeln-widerrufsrecht-verzicht-digitale-inhalte.html)
65. [Epic: Overview of Mass Entity](https://dev.epicgames.com/documentation/unreal-engine/overview-of-mass-entity-in-unreal-engine)
66. [Epic: Smart Objects overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/smart-objects-in-unreal-engine---overview)
67. [Epic: Animation Budget Allocator](https://dev.epicgames.com/documentation/unreal-engine/animation-budget-allocator-in-unreal-engine)
68. [Unreal Forum: UE5 Mass Replication](https://forums.unrealengine.com/t/ue5-mass-replication/649737) (older forum post, check against 5.8.4)
69. [Epic: Working with Modular Characters](https://dev.epicgames.com/documentation/unreal-engine/working-with-modular-characters-in-unreal-engine)
70. [Epic: CommonUI Input Technical Guide](https://dev.epicgames.com/documentation/unreal-engine/commonui-input-technical-guide-for-unreal-engine)
71. [Epic: Game Features and Modular Gameplay](https://dev.epicgames.com/documentation/unreal-engine/game-features-and-modular-gameplay-in-unreal-engine)
72. [Epic: Implementing ChunkDownloader](https://dev.epicgames.com/documentation/unreal-engine/implementing-chunkdownloader-in-your-gameplay-in-unreal-engine)
73. [Unreal Forum: ChunkDownloader and IoStore](https://forums.unrealengine.com/t/chunk-downloader-does-not-account-for-iostore-files-it-fails-to-mount-utoc-files/2705358)
74. [Epic: World Partition Data Layers](https://dev.epicgames.com/documentation/unreal-engine/world-partition-data-layers-in-unreal-engine)
75. [GW2 Help: FAQ Account Wardrobe](https://help.guildwars2.com/hc/en-us/articles/230633328-FAQ-Account-Wardrobe)
76. [FFXIV UI Guide: Glamour Dresser](https://na.finalfantasyxiv.com/uiguide/fashion/equipment-glamours/fashion_dresser_how_to.html)
77. [Black Desert Wiki: Imperial Delivery](https://www.naeu.playblackdesert.com/en-US/Wiki?wikiNo=85)
78. [PCGamesN: PoE league cadence](https://www.pcgamesn.com/path-of-exile/3-26-different-poe2)
79. [GW2 Wiki: Release](https://wiki.guildwars2.com/wiki/Release)
80. [Guild Wars 2: Studio Update 2023](https://www.guildwars2.com/news/studio-update-guild-wars-2-in-2023/)
81. [Icy Veins: FFXIV major drops](https://www.icy-veins.com/ffxiv/news/ffxiv-players-heres-every-major-drop-before-evercold-hits/)
82. [OSRS Wiki: Polling](https://oldschool.runescape.wiki/w/Polling)
83. [AEPD: Videogames recommendations for industry](https://www.aepd.es/en/guides/videogames-recommendations-industry.pdf)
84. [EDPB: Pseudonymisation guidelines](https://www.edpb.europa.eu/news/edpb-adopts-pseudonymisation-guidelines-and-paves-the-way-to-improve-cooperation-with_en)
85. [ZOS Forum: Trade Bar Conversion FAQ](https://forums.elderscrollsonline.com/en/discussion/comment/8440026) (exchange rate per search excerpt)
86. [UESP: Online:Update 49](https://en.uesp.net/wiki/Online:Update_49) (date per search excerpt)
87. [Xbox Store: ESO Plus](https://www.xbox.com/en-GB/games/store/eso-plus/CFQ7TTC0K5DG)
88. [MassivelyOP: Albion Online Crystal Realm PvP](https://massivelyop.com/2018/11/19/albion-online-delves-into-crystal-realm-pvp-battles-ahead-of-nimue-updates-release/)
89. [Maxroll: PoE Core Supporter Packs 2024](https://maxroll.gg/poe/news/core-supporter-packs-2024)

---

# Part 2: lifeskills, estates, housing, fortresses, unstuck and sound design

Worked out with the owner on 2026-12-10 from the owner's own ideas, fact-checked and attacked by a red team. Sources in this part are numbered separately from part 1.

## Lifeskills, estates, housing, fortresses, unstuck and sound design

Status: 10.12.2026, revised after the red-team review and the owner's decisions of the same day. Only what the decision status lists as decided is decided. Everything else is a proposal to go through together. Six of the seven topics are in no registered package (`governance/issues.json`). Each would need a new package, and only the owner's governance decision creates one (`docs/gates.md`). The exception is fortresses: issue #68 (MMO-G09-05) already holds the owner's draft with a first fortress trial (topic 5). In passing, #68 also touches topics 1 and 2 (the lumber service and the workshop of the fortress) and notes a shared guild chest and an inventory draft for later. The basic versions of the other topics do not fit existing packages either: MMO-G04-03 is 9-15 h, MMO-G03-05 is 12-21 h. The project is paused; the next goal is G03.

**Effort:** rough estimate in the owner's hours, excluding art and sound recording. S up to ca. 20 h, M ca. 20-60 h, L ca. 60-150 h, XL over 150 h. For comparison: a whole gate between G03 and G08 is budgeted at 40-140 h, G03 to G08 together at 380-660 h (`docs/roadmap.md`). Where art is the largest block, the section at least gives the asset count. The total is in the overview. Per decision 4, effort is planning information only: no recommendation here relies on a variant being cheaper.
**Evidence:** [n] points to the source list before the open questions. "(unverified)" means the research could not confirm the point.
**What "no AI slop" means here:** every system needs a derivation, a sink, a test, and a source for every claim. Every "Original or genre-standard?" box names the closest predecessor and the distinguishing feature in one checkable sentence. Nothing is adopted just because another game has it.
**Open questions:** numbered at the very end ("Open questions (no pop-ups)"). The owner answers whenever they like.

### Decision status of 10.12.2026

**Decided** (the owner's chat answers):
1. **Lifeskills for every character**, explicitly not a fourth job like a blacksmith. The three jobs Trader, Hunter and Thief stay, because the game revolves around the Jade Road.
2. **Character XP:** practicing lifeskills also grants experience on the character's main XP bar, not only lifeskill XP.
3. **Job-neutral:** lifeskills must be useful to Trader, Hunter and Thief. The owner's objection: a Thief does not start caravans, so gathering must not be useless for him.
4. **Quality before the cheapest path.** "Cheapest" is not a criterion.
5. **Masteries:** all lifeskills are learnable, but at most 2 masteries are active at once.
6. **Names:** lifeskills follow the crafts of the Silk Road era in China, but with translated or vernacular occupation names, as the craft would be called in German or English, not Chinese names. The era is not fixed in the repository. Start small: about three gathering and three processing skills, more with content patches. The principle is decided; the concrete name list is still a proposal.

Procedure: no more pop-up questions until the owner says so. Open questions stay as a list in the document.

**Proposals under the owner's review** (not decided):
- **Job-neutral assignment** (topic 1): the principle "whoever produces need not transport", a table of each lifeskill's use for Trader, Hunter and Thief, paper and ink for the Thief scrolls, the silk chain as signature chain (topic 2), mastery examples and the XP rule.
- **Name list** with starting scope (topic 1).

**What changes in the text:**
- Topics 1 and 2: options and questions answered by the decisions are marked done or removed: fourth job, blacksmith as job, no player gathering, character XP yes or no, crafting as its own skill yes or no.
- Topic 5 builds on the owner's draft in issue #68. Where the first version proposes something different from #68, it says "proposal for #101".
- The other topics stay the same in substance. Where decision 4 touches a recommendation, a note says so.

### The owner's ideas (recorded)

- Quality: the game is not AI slop and should not become one. No bugs or map glitches. (-> decision 4)
- If a character does glitch, it can be reset to a nearby save point.
- Sound design should be perfect. Model: Amazon's New World, where mining stone or ore sounds as if the pickaxe really echoes in the mountains. Wanted for woodcutting, stone and resource gathering.
- What the resources are used for is still open. (-> proposal: job-neutral assignment in topic 1)
- Housing might interest players. Or, like Black Desert, a farm that gathers resources passively in the background.
- Perhaps blacksmithing or a blacksmith next to the main jobs. The owner is unsure whether that is unnecessary or too much, especially since the game will be grind-heavy. Might be interesting for character development or min-maxing. (-> decided: no fourth job, decision 1. Metalwork exists as a lifeskill, in the name proposal as Iron Founder; that is a proposal, the name list is not decided.)
- Players should also grind XP by mining or woodcutting, not only by combat. (-> decided, decision 2)
- Fortresses: how does Black Desert do "every guild can build one"? The owner wants a real fight over a fortress. For weak guilds not yet in the endgame, the Main Fortress would be too dull. (-> owner's draft in issue #68, answer in topic 5)
- Idea: build small fortifications on the map. Open: limiting spam and keeping the map from being blown up. Not near the Silk Road / Jade Road, possibly only in designated building areas. (-> topic 5: fixed sites as in #68 instead of freely buildable structures)
- A separate layer only for guild fights where fortresses load is not liked. The fortress idea may also be dropped.
- Everything must be original, no copy-paste from other games. The job system (Trader, Hunter, Thief) is the distinguishing feature.
- Procedure: go through the ideas together first, then record them. (-> open questions are at the end, without pop-ups)

### Up front: what are the raw materials for? (the owner's open point, now with a proposal)

Derivation: a raw material without consumption drives inflation and becomes a bot product. Roads of Jade already has the main sink: cargo that can be lost on the road. This gives the chain: **gather -> raw cargo (price depends on the city, G05) -> workshop (more value per weight) -> cargo -> consumption.** For the sink to work, every trade good is cargo, raw or processed, however light (topic 1). Per decision 3 a second axis is added: each job has its own uses for the goods (table in topic 1). That creates a market between the jobs, also for a Thief who starts no caravan.

Possible uses, sorted by effort:
1. Sell as cargo in another city. Uses the G05 regional prices, almost no extra work.
2. Caravan consumables: provisions, torches, feed, wagon repair kits. They wear out, so demand is permanent. They change neither detection range nor combat stats.
3. Wagon parts as side-grades (capacity vs. speed vs. durability), within fixed bands and never above base speed on the main road.
4. Cosmetics: dyes, fabrics, lacquer work for clothing, wagons and the trading office (Kontor).
5. City orders: a city orders a quantity with a delivery destination, paid only on arrival. A reason for Trader trips.
6. Building projects: supply and expansion of guild fortresses per #68 (topic 5) and material for estates (topic 3).
7. Job tools: wagon parts and freight bills for Traders; traps, bandages and danger reports for Hunters; lockpicks, caltrops and Thief scrolls for Thieves (table in topic 1).

Excluded: combat stats beyond the G07 limits, detection advantages, speed above the main road's base speed, and anything buyable for money (CLAUDE.md, rule 3). This also applies to masteries and job tools.

### Cross-cutting: rules for all seven topics

These rules come from the red-team review and apply to every topic that creates goods, rewards or logs.

- **Collusion with second accounts and friends:** trophies, job XP and wages from PvP are only given against unconnected opponents. Connected means: shared guild, friends list, shared device or payment method in the last 30 days. The fight must also have a real karma consequence. Yields decline per player pair per week. Captured order goods give the thief only the raw value, not the order's premium. Matching device and payment method processes personal data; the data protection point applies. Owner decision 44 replaces the lock on connected opponents and the declining yield for job PvP rewards: logs, a report of conspicuous patterns and a human decision.
- **Duplication:** origin, quality, spoilage and maker's mark make stacks unequal, and every new transfer path is an attack surface. New World disabled all currency transfers on 1.11.2021 because of duplicated gold: sending, guild bank, player trade and trading posts [79]. On 15.11.2021 a second shutdown followed because of an item duplication bug [80]. Consequences:
  - Origin only as a region enum, no mixed stacks.
  - Maker's mark only on goods that do not stack.
  - Every transfer path (lease storage -> cargo, fortress storage, Kontor) runs through the idempotent crediting path of MMO-G04-02 ("Prevent transaction duplication") and gets a test with a command sent twice.
  - Every transfer path has its own kill switch, so trade as a whole need not be shut down.
- **Data protection** (not legal advice; the legal decision is the owner's):
  - The unstuck log with recent positions and the crediting log are personal data. Data minimisation and storage limitation apply (GDPR Art. 5(1)(c) and (e)) [81]. Hence: fix the purpose, deletion period e.g. 30 days for raw data, analyses only aggregated without account ID, plus a privacy notice.
  - Art. 22(1) gives the right not to be subject to a solely automated decision with legal or similarly significant effect. Para. 3 names human intervention, expressing a view and contesting [82]. Bot bans therefore only after human review and with an appeal path (fits MMO-G11-05).
  - The number of reports never triggers a sanction automatically. In New World in 2021, per Mein-MMO, the strongest players of the opposing side were mass-reported shortly before wars and provisionally banned for 24 h [84]. I know the PC Gamer report only from search excerpts (unverified) [83].
- **Pay-to-skip:** per CLAUDE.md rule 3 the owner considers pay-to-skip defensible; the tension with "No power for money" is an open decision. For workshop timers, lease renewal and spoilage this would become pay-to-win: skipped crafting time means more cargo and more wagon parts. Recommendation: no shop item shortens a timer whose result is tradable or PvP-relevant. Simplest are flows without such timers (open question 14).
- **Predecessors and law:** under US case law, game rules and mechanics are not protected, their expression and look-and-feel are (Tetris Holding v. Xio, D.N.J. 2012) [76]. I could not load the full text; the content comes from summaries (unverified). Legal risk is low as long as names, visuals and texts are original. The real risk is the "no copy-paste" requirement: a false claim of uniqueness leads to wrong decisions. Genuinely original are the job contracts, i.e. the Hunters' escort contracts and the Thief scrolls with value bands. The topics are aligned to this. With decision 3 come the job-neutral uses of lifeskills (topic 1).
- **Bot defence is permanent work:** detection, ban waves and appeals run continuously. From G09 they belong in the budget as monthly hours. The amount can only be estimated with alpha telemetry. With character XP from lifeskills (decision 2) it matters even more.

---

### 1. Lifeskills and gathering (wood, ore and stone, herbs, later mulberries)

**Term:** "Lifeskill" translates BDO's "Life Skill"; the German BDO wiki says "Arbeitstalente" [75]. It stays the working term in this document. The game still needs its own umbrella term. Per decision 6, individual skills carry the names of the crafts (list below).

**Decided (1, 2, 3, 5):** every character can learn all lifeskills, regardless of job. There is no fourth job. Lifeskills grant lifeskill XP and character XP, must be useful to all three jobs, and at most two masteries are active at once. This is option A of the first version ("lifeskill for all"), a genre-proven pattern: BDO life levels [3], trade skills in New World [13][14], gathering fame in Albion separate from combat [23][24], OSRS skills [42]. Rejected: option B, a fourth job "Gatherer" (none of the games studied makes gathering an alternative to a combat class), and option C, no player gathering, only NPC raw goods.

**Derivation**
1. Player motive: progress without combat (the owner's wish, now decision 2), calm routine, mastery, feeling needed. Gatherers want to see it pay off: in level, money or demand. This holds for every job, including a Thief who starts no caravan (decision 3).
2. Source: gathering creates goods from nothing. Without a sink prices fall, and bots profit first. OSRS names Woodcutting, Fishing and Mining as typical bot targets [43]. New World has long had complaints about gathering bots and the price pressure they cause; these are player reports, so anecdotal [15][16][17].
3. Sinks: loss of cargo to thieves and NPC bandits, processing and consumption (topic 2), plus the job tools in the table below.
4. Fixed limits: the server decides node state, position, rhythm and crediting (rule 2). XP only for active play (G07, MMO-G07-02). The main road stays the fastest path. Free-to-play makes second accounts and bots cheap, so every per-account limit is weak.
5. Character XP from gathering is not a documented standard pattern in the research. BDO separates life levels from combat. An older guide calls character XP from lifeskills too low for levelling; the newer official wiki mentions some combat-skill XP [3][5]. For New World it is unverified [13]. OSRS makes gathering a full path with levels up to 99 [42]. The owner chose character XP (decision 2), so the brakes against bots must sit all the firmer.
6. Conclusion: gathering must be active. Yields must enter the cargo cycle instead of travelling invisibly. Each job needs its own use. Gathering XP must be included in the G07 simulation (MMO-G07-03). And anything a bot does more easily than a human must not bring extra yield.

**Names and starting scope (proposal for decision 6)**

Basis: the crafts of the Silk Road era in China, with translated occupation names. The era is not fixed in the repository (open question 3).

| Area | Lifeskill | At start? |
|---|---|---|
| Gathering | Woodcutter | yes |
| Gathering | Ore Cutter | yes |
| Gathering | Herb Gatherer | yes (open question 2) |
| Gathering | Mulberry Farmer | later, with estates (topic 3) |
| Processing | Cartwright | yes |
| Processing | Iron Founder | yes |
| Processing | Papermaker and Inkmaker | yes |
| Processing | Silk Weaver and Dyer | later (silk chain, topic 2) |
| Processing | Lacquer Master | later |
| Processing | Potter | later |
| Processing | Apothecary | later |
| Processing | Jade Carver | later; per the owner's naming proposal raw jade comes from the west and is carved in Chang'an (historically unverified) |

So at start three gathering and three processing skills, as decision 6 requires. The three processing skills together cover all three jobs (table below). Simple herbal goods such as provisions, feed, bandages and smoke and sleep powder are made at start in the city workshop as an NPC service from gathered herbs (topic 2), so the Herb Gatherer counts for the Thief too. Smoke and sleep powder are checked against the G07 power limit. The Apothecary comes with a content patch.

**Job-neutral: whoever produces need not transport (proposal for decision 3)**

- **Principle:** everyone can sell raw goods in the nearest city at the local price without market risk. The assignment the owner read says "without risk"; whether the way there is also protected is open question 6. More profit only via caravan to a distant market, and that is the Traders' game. How "without risk" fits "every trade good is cargo" is under the cargo point below.
- **Market between the jobs:** each job has its own uses for the products. A Hunter buys traps from the Iron Founder, a Trader paper for freight bills, a Thief caltrops from the Cartwright, or each makes them himself.

| Lifeskill | Trader | Hunter | Thief |
|---|---|---|---|
| Woodcutter -> Cartwright | wagon parts, weatherproof crates | barricades, torches for night escorts | caltrops and roadblocks against carts, decoy crates |
| Ore Cutter -> Iron Founder | fittings, axles | traps against NPC bandits | lockpicks, crowbars |
| Herb Gatherer (later Apothecary) | provisions, feed | bandages, medicine | smoke and sleep powder, ropes |
| Papermaker and Inkmaker | contracts, freight bills | danger reports | Thief scrolls (reconnaissance) |
| Silk Weaver and Dyer | valuable goods | guild banners | disguise as merchant |

For all jobs: repairs, provisions, dyes for own cosmetics, material for estates (topic 3) and guild buildings (topic 5).

- **Paper and ink for the Thief:** per `docs/game.md`, Thieves activate job-rank-dependent reconnaissance scrolls in their hideout, with cooldown. Better tiers narrow the area, identify the caravan type and finally show a value band. Hunters have their own danger reports. If scrolls and danger reports are made from paper and ink, the lifeskill is tied directly to the Thief's play. Paper is a Chinese invention and fits the world (unverified). Guardrail: which tier a Thief can activate stays bound to his job rank. Paper does not replace a job rank, and the client still receives only what the role shows (`docs/game.md`). Details in open question 10.
- **Guardrails for job tools (proposal):**
  - Everything that acts in PvP (caltrops, roadblocks, barricades, smoke and sleep powder, bandages) is checked against the G07 power limit.
  - Caltrops, roadblocks and barricades are time-limited, do not stack and count as part of a raid or a defence. Karma and PK flag apply. So nobody blocks a route permanently.
  - Traps against NPC bandits do not affect players.
  - Torches make the carrier more visible, not more perceptive (topic 2).
  - The merchant disguise touches the visibility rules (G06) and is open question 11.
- **Signature chain:** silk from mulberry to bale, details in topic 2.

**Masteries (decision 5; the examples are proposals)**

Everyone can learn all lifeskills; at most two masteries are active at once. Masteries give utility, never combat power, player detection, or speed above the main road's base speed. The limit of two ensures nobody has all mastery benefits at once and players with other masteries are needed. Base recipes stay open to all. How to switch a mastery is open question 9. Examples:
- **Cartwright:** repairs a broken wheel on the road and so saves a caravan. A Thief can also make a captured cart drivable again.
- **Ore Cutter, "Prospecting":** shows rich veins nearby. Only nodes are shown, never players or cargo.
- **Herb Gatherer:** recognises plants and brews stronger mixtures, within the G07 bands.
- **Woodcutter:** builds a roadside camp with fire as rest and weather shelter. The camp is no PvP safe zone and no rest point for unstuck (topic 6), heals and buffs nothing beyond base values, and disappears after use so no build spam arises.
- **Papermaker:** makes higher-grade scrolls, bound to the job rank of whoever activates them.

**Details (from the first version, still proposal)**
- **Every trade good is cargo.** The server marks every trade good, raw or processed, as cargo regardless of weight. Otherwise the most valuable and lightest goods (lacquer, dye, fine parts) would travel invisibly in hand luggage, and several second accounts with full bags would replace a cart.
  - The smallest form is the back basket (Kiepe). It is visible to Thief scrolls, slows the carrier and has a value limit, not only a weight limit. Beyond that only with pack animal or cart.
  - The scrolls' value bands apply to all cargo. A crate of lacquer appears in the same band as a cart of ore of equal value.
  - The personal bag only holds tools, own provisions and quest items.
  - Sale, handover, storage and city orders accept trade goods only from cargo.
  - Test: the server rejects trade goods in the bag.
  - On "whoever produces need not transport": the short way from the find to the nearest city stays cargo in the basket. "Without risk" in the proposal means: safe purchase at the local price, without market risk. The basket's value limit keeps a possible loss small. Whether this way should be fully protected is open question 6.
- **Risk instead of quantity.** Better qualities at side routes and remote slopes. Higher-value resources in riskier zones are known from Albion [26][27]. Loud mining attracts NPC bandits. Something similar exists in Valheim, supported only by community sources, officially unverified [74]. So that noise does not become a spawn button:
  - Bandits drawn by noise attack only the causer and their group. A griefer cannot pull them onto a foreign caravan.
  - They vanish when that group leaves the node and drop no loot or only capped loot.
  - They count against the region's existing encounter budget. Per `docs/game.md` this budget accounts for job experience and cargo risk.
  - This yields the contract type "Mining escort" (Schürfgeleit) for Hunters. Pay depends on the secured gathered quantity, not on bandits killed. So a second account ordering bandits does not pay off.
- **Rhythm as comfort, not yield.** Each strike has a good moment that is heard (the vein rings brighter) and also seen. The second signal is for accessibility, as with the Thief scrolls. Because the client must show the signal, a bot can read it and hit every time. So "good" and "perfect" give equal yield and XP. The rhythm only provides tempo and sound variety. The window is generous, the server only checks plausibility (position, node state, strike sequence), and the rhythm can be switched off without yield loss. This protects players with high latency or motor impairment, and a forged client timestamp gains nothing.
- **Node ownership.** A node belongs to the active gatherer until N s after their last strike. Nobody can steal the last strike with bonus. In groups the yield is split in proportion to strikes.
- **XP (decision 2; details are proposal).** Lifeskill XP without limit, plus character XP on the main bar.
  - Rate: character XP per hour of active work is comparable to combat, with a surcharge in risk areas. Values come from the G07 simulation (MMO-G07-03).
  - Brakes against bots: diminishing yield and XP at the same spot, wandering deposits (rich veins and stands change place, so fixed bot routes go stale) and the regional depletion below. Gathering happens in the open world, not in instances.
  - The first version instead had a rate below combat XP and a weekly quota per account, with the same total as seven daily quotas: full rate until then, strongly reduced afterwards. Whether the weekly quota stays as an extra brake is open question 7.
  - Switch: character XP from lifeskills stays server-side switchable. In closed tests it is on so the simulation measures it. Publicly it is on from the start (decision 2). Bot detection and trust level are therefore a precondition for the public launch of lifeskills as a whole, otherwise bots level accounts to the job choice at 30 and sell them. The switch is only an emergency brake for an incident (open question 8).
- **Limits and bot protection.**
  - The limit applies to extraction of raw materials, never to trade. Trade is the Traders' job.
  - Extraction is limited through node depletion per region, not per account. Per account every limit would multiply with free second accounts. Bots then compete with players for the same quantity, so detection remains mandatory.
  - An account may trade raw materials and cargo only from a trust level, e.g. job choice at 30 plus playtime. Models: OSRS restricts new free accounts in trade until they have over 20 h playtime, 10 quest points and total level 100 [69]. Jagex limited transfers from new free accounts to 25,000 coins per 24 h in 2011 [70].
  - Every credit is logged server-side, with purpose and deletion period (cross-cutting: data protection). OSRS resets skills and bank value of bots [43]. The press figures for 2026 (6.2 million bans) are unverified [44][45].

**Recommendation:** lifeskill for all, character XP and two active masteries are decided. For the details: every trade good as cargo, job-neutral uses per the table, masteries with pure utility, character XP with the brakes above. At start three gathering skills (Woodcutter, Ore Cutter, Herb Gatherer) and three processing skills (topic 2). The first version started with field crops and grain (Huayin), wood and ore/stone, herbs later (open question 2).

**Original or genre-standard?**
- Genre-standard: own gathering levels (BDO, New World, Albion, OSRS), tool tiers, better resources in risk zones (Albion). Specialisations as a system exist in Albion [24]. Whether any game allows exactly two active masteries was not researched.
- Closest predecessor: ArcheAge trade packs. They are made from region-typical materials and slow the carrier. "The longer and the more dangerous the route, the higher the pay." Enemies take the goods, and whoever delivers a foreign pack gets 80 %, the maker 20 % [72][73]. Noise that attracts enemies exists similarly in Valheim (community source) [74].
- Difference, checkable: every gathered cargo can be secured by a Hunter contract (escort or mining escort), and a thief finds it only via a scroll that shows its value band. Each lifeskill has its own use for Trader, Hunter and Thief, and Thief scrolls are made from paper and ink. Price follows the G05 regional prices, and character XP from lifeskills has an emergency switch and is braked by diminishing yield at the same spot. Terms and systems of other games are not adopted.

**Effort:** M for the core (three raw materials, server validation, cargo connection, node ownership). L at full scope with mining escort, noise bandits and trust level. New and not yet estimated: masteries, diminishing yield at the same spot, wandering deposits. The job tools from the table count under topic 2. Gathering sounds count in topic 7, bot detection from G09 as running cost.
**Art (not in the hours, estimate):** 3 tool models (pickaxe, axe, sickle), one gathering animation per tool with wind-up and abort, 3-4 node types (ore vein, boulder, tree, herb stand or grain field depending on the starting choice) with about 3 extraction stages each, 3-4 effects (sparks, splinters, shavings, leaves or chaff). This is the largest block of the topic.
**Earliest gate:** G07, because of the XP rule and the simulation. Precondition is G05 (cargo and regional prices).

**Open questions for this topic:** nos. 1-11 at the end.

---

### 2. Processing and crafting

**Decided (1, 5, 6):** processing is a lifeskill like gathering, with levels and at most two active masteries. A blacksmith as its own job is rejected. This matched the owner's gut feeling ("maybe too much") and the research result. So option B of the first version applies ("second lifeskill crafting" with levels and specialisation), with occupation names per decision 6 instead of "blacksmith, carpenter, cook, dyer". Option C (blacksmith as own job) is dropped.

Metalwork exists as a lifeskill, in the name proposal as Iron Founder (proposal, the name list is not decided).

**Derivation**
1. Player motive: mastery, min-maxing (the owner's point), expression (colours, lacquer) and the feeling that others need my goods.
2. Source: the workshop turns raw goods into goods with more value per weight. That makes a trip more worthwhile and makes cargo more attractive to thieves. Because the goods get lighter, they must still remain cargo (topic 1).
3. Sink: the sinks that work in the genre are consumption and loss. Examples are worker feed in BDO [2] and inventory loss on death in Albion zones [25]. For us that is provisions, repair, feed and wagon parts with durability.
4. Fixed limits: the G07 PvP power limit and "no power for money" (rule 3; the tension with "limited combat strength" in `docs/game.md` and with pay-to-skip is an open owner decision). In cargo PvP, speed is escape power. Per `docs/game.md` the main road is "the shortest and fastest path under comparable conditions"; wagon parts must not tip that. In a small team every recipe is balancing work.
5. Conclusion: processing yes, but as a tool of the cargo and caravan economy and of the three jobs, not as a second source of combat gear, speed or detection.

**Implementation (proposal)**
- **Workbenches without timers.** Work happens at workbenches in the cities. From the earlier option A ("city workshops as a service") remains: no timer, so no lever for shortcuts in the shop. Transport costs the time. The lifeskill level decides what you can make and in what quality. Simple goods such as provisions, feed, bandages and smoke and sleep powder can still be made by an NPC for material and fee.
- **XP (decision 2; details proposal).** Processing grants character XP. The brakes from topic 1 are location-bound and do not apply at the workbench in the safe city, and the risk-area surcharge does not apply. Proposal: diminishing XP for the same recipe in a row and a rate below gathering in risk areas, values from the G07 simulation (MMO-G07-03). Since material is tradable, bought material, also bot-gathered, would otherwise become character XP (open question 15).
- **Start:** Cartwright, Iron Founder, Papermaker and Inkmaker. Each of these skills has recipes for all three jobs (table in topic 1).
- **Guild form from #68.** Per #68 a fortress workshop needs a building tier, real stock and an imported component for special goods. Proposal: this component can come from player crafting, e.g. fittings from the Iron Founder. This gives crafters orders from guilds (topic 5).
- **Silk chain as signature chain.** Mulberries on an estate near Huayin, silkworms, reeling, weaving: silk bales as the most valuable cargo in the game, going west (design goal). The chain needs estates (topic 3) and therefore comes with them. It gives all three jobs work: the Trader hauls the bales, the Hunter secures the trip, and a Thief sees the high value band on his scroll.
- **Jade Carver (later).** Per the owner's naming proposal raw jade comes from the west and is carved in Chang'an (historically unverified). This is the opposite direction to silk, so the road east also carries valuable cargo.

**Additions from the first version (remain)**
- **City orders** with delivery destination. The goods are paid only at the destination, a Trader takes the trip, and a Thief can intercept it. Captured order goods give the thief only the raw value, not the order's premium. Otherwise one's own Thief second account would intercept one's own order.
- **Wagon parts as real side-grades** in fixed bands:
  - No part raises speed above the base speed on the main road. More capacity costs speed. Parts for side routes only reduce the terrain penalty. Example: a light cart loses less speed on side routes and carries less, but stays below the main road's base speed there too. So the main road remains the fastest path at comparable load.
  - Mobility explicitly becomes part of the G07 power limit. Every part is checked against G05 and G07.
  - Parts are tradable but bound on attachment.
  - Min-maxing lives here, without raising PvP combat power or escape power.
- **Consumables** change neither detection range nor combat stats. A torch makes the carrier more visible, not more perceptive, also in fog (G06). Provisions prevent penalties on long trips but give no bonus above base values.
- **No craftable weapons or armour with higher stats than loot.** Only repair and cosmetic variants are allowed. This also applies to the Iron Founder: fittings, axles, traps, lockpicks and crowbars yes, better weapons no.
- A maker's mark on the goods (the crafter's name) would be good for reputation, but only on goods that do not stack (cross-cutting: duplication). The pattern is known in the genre but not documented in the research.

**Recommendation:** crafting as a lifeskill at workbenches without timers, starting with three crafts, the silk chain together with the estates. Blacksmith as job is rejected.

**Original or genre-standard?**
- Genre-standard: crafting as its own strand (BDO [3], New World [14], OSRS with production skills including Smithing [42]) and workshops with NPC workers (BDO [2]).
- Closest predecessor: ArcheAge, where trade packs are made from region-typical materials and moved as slow, removable goods [72].
- Difference, checkable: finished goods are paid in full only at the destination, a captured order gives the thief only the raw value, and no crafted part raises combat stats, detection or speed above the main road's base speed. Paper and ink are material for Thief scrolls and Hunter danger reports.

**Effort:** workbenches without timers (formerly A): M. Crafting as lifeskill with masteries (formerly B): L. Blacksmith as job (formerly C): dropped, was XL. The silk chain is not estimated, it comes with topic 3.
**Earliest gate:** G09 (extended alpha scope, MMO-G09-05), after G07 has fixed the power limits.

**Open questions for this topic:** nos. 12-15 at the end.

---

### 3. Estates (passive production)

**Derivation**
1. Player motive: ownership, a long-term goal and the feeling that the world keeps working while you are offline.
2. Source: offline yields are goods without playtime and thus the biggest lever for inflation and multi-accounting. In a free-to-play game second accounts are free. A per-account limit therefore mainly slows honest players.
3. Sink: wages and feed. BDO limits workers via stamina refilled with food and via storage logistics [2]. Transport risk adds to this.
4. Fixed limits:
   - No XP offline (G07). Offline yields also must have no PvP effect; G07 so far only regulates XP.
   - Larger quotas must not be available for money. ArcheAge tied land and offline labour points to the paid Patron subscription; the press called it a severe restriction for free-to-play players [30][31].
   - Scarce land creates land rush and hoarding (ArcheAge [29], the lottery in FFXIV [35][36][37]).
   - The map is handbuilt, the team small.
5. Conclusion: no new land, no hoarding, low yields, no mandatory logins and pickup only when active.

**Options**
- **A - Lease shares in existing farms, pits and brickworks around the cities.** The places are already handbuilt, so no new map area.
  - Lease slots are unlocked through job rank from active play, not per account.
  - Costs depend on the player's own number of leases and a fixed capacity per farm, not on the total number of lessees in the region. Otherwise second accounts lease cheaply and drive up the price for others. Rising upkeep with the number of own buildings is a genre pattern; Albion does it for hideouts [21].
  - A lease expires (e.g. after two weeks, to be tuned in playtest) and can only be renewed actively. This prevents hoarding.
  - Yield accumulates in the farm's storage. A full storage stops production instead of spoiling. So there is no pressure to collect at a given time.
  - Lease yields are only trade goods and cosmetics, no wagon parts and no consumables.
  - Pickup is cargo and can be intercepted. Farms have several exits and brief protection on leaving, so thieves cannot simply wait at the only gate.
  - Pickup can be assigned as an order to a Trader. That is new content for the job and fits the principle "whoever produces need not transport" (topic 1).
  - The silk chain starts here (proposal, topic 2): mulberries on a lease farm near Huayin, tended with the Mulberry Farmer lifeskill. Active tending gives XP per topic 1, the passive yield does not.
  - Pro: no spam, no map change, uses the cargo cycle.
  - Con: less feeling of "own plot".
- **B - Own plots (first proposal 3):**
  Pro: strong sense of ownership.
  Con: scarcity, lottery and hoarding. Then demolition rules are needed as in FFXIV, where an estate is demolished after 45 days without entering, with warnings at 30, 35 and 42 days and 80 % refund of the base price [38][39]. Plus map work. XL.
- **C - Workers via menu, goods appear in the city storage** (the BDO worker principle [2]; BDO ties nodes and houses to a family-wide currency, per a community guide [4]):
  Pro: cheap (per decision 4 no deciding reason).
  Con: goods teleport and bypass the core game. Too close to BDO.

**Assessment of first proposal 3: improve.** Plots become lease shares in existing places. Plus: storage at the farm, production stop when storage is full, a weekly cap, no XP for passive yield (G07: no XP offline), no PvP-relevant yields and nothing of this in the shop. Whoever works actively on the farm as Mulberry Farmer gets lifeskill and character XP as with any lifeskill (decision 2). The core of the first proposal remains and is the real unique feature: the yield must be driven to the city, and thieves can intercept it. Yield per hour is clearly below active gathering. **The storage is safe, the trip is not.** Nobody is robbed offline.

**Recommendation:** A, but only after launch, when cargo and prices are stable.

**Original or genre-standard?**
- Genre-standard: passive workers (BDO [2]), labour points (ArcheAge [30]), land and plots (ArcheAge [28], FFXIV [35]).
- Closest predecessor: the BDO workers who extract raw materials at nodes [2].
- Difference, checkable: the lease yield exists only as cargo at the farm in the open world and reaches a city only via a trip that a thief can intercept and a Trader can take over on order.

**Effort:** A: L · B: XL · C: M.
**Earliest gate:** G09, realistically only after G11 as a live update.

**Open questions for this topic:** nos. 16-18 at the end.

---

### 4. Housing

**Derivation**
1. Player motive: expression, collecting and showing off, a meeting place and storage.
2. Economy: housing is mainly a sink (furniture, rent). It becomes a source only with bonuses. Storage space is economic power in a cargo game.
3. Fixed limits: scarce plots in the world cause years of trouble. FFXIV has a lottery with 5 days of registration and 4 days of results, and per the press there are still too few plots [35][36][37]. Free decoration is expensive: placement, collision, storage and abuse must be solved. Own interiors as instances are also expensive: per an answer in the Unreal forum one starts several server processes for this, one per instance [65]. That is a forum source, not Epic documentation. Cosmetic furniture in the shop is compatible with rule 3. More storage for money would be an economic advantage in a cargo game.
4. Conclusion: first without own instance, available to all without scarcity, start small.

**Options**
- **A - Instanced courtyard house in a city (first proposal 4):**
  Pro: no scarcity.
  Con: instances (one server process per instance plus orchestration [65]) and free decoration together are L-XL.
- **B - Kontor in stages:**
  - B1, Kontor counter: a counter in the trading house of the real city with surfaces for storage, cargo ledger and trophies, no own room. S-M.
  - B2, Kontor room: later a rented room with fixed layout, fixed trophy places and storage. It needs the same instance technology as A, hence L. It can later be extended to the courtyard house.
  - Pro: B1 is quickly deliverable.
  - Con: little freedom of design.
- **C - Plots in the open world:**
  Con: scarcity, map spam, XL. Reject.

**Assessment of first proposal 4: keep, with B as first stage.**
- Trophies arise from the player's real trips in the server log, for all three jobs. Examples: the first delivery to Chang'an, a trip with three repelled raids, the most valuable intercepted cargo. PvP trophies count only against unconnected opponents (cross-cutting: collusion), otherwise friends stage the raids.
- The choice of city is a logistics decision because the storage lies there.
- Storage space comes only from playing, not for money.
- On decision 4: the staging follows not price but the quality goal. Instances and free decoration bring errors in placement, collision and storage that must first run stably. B1 delivers a small, fully tested core on which B2 and A build. If the owner wants to start directly with more design, that is in open question 19.

**Recommendation:** B1 first, B2 and A later, reject C.

**Original or genre-standard?**
- Genre-standard: housing itself (FFXIV [35], OSRS Construction, where one's own house costs 1,000 coins [42]).
- Closest predecessor: housing with storage and trophies as FFXIV offers [35].
- Difference, checkable: every trophy is generated from the server log of a real trip against unconnected opponents, and the storage lies only in the chosen city, so every storing requires a trip there.

**Effort:** B1: S-M · B2: L · A: L-XL · C: XL.
**Earliest gate:** G09 for the Kontor counter, room and courtyard house after launch.

**Open questions for this topic:** nos. 19-20 at the end.

---

### 5. Guild fortresses

**Starting point: the owner's draft in issue #68.** Fortresses are not a new idea. The repository already has the owner's draft in issue #68 (MMO-G09-05, "Bound expanded alpha content"). The parts that matter here (summary, not re-read on GitHub for this version):
- **Conquest:** a guild can conquer a fort in a siege window and must then supply storage, repairs and expansions itself.
- **Supply:** a visible pack-animal caravan brings supplies. Nearby deliveries cover basic needs, longer supply routes require special raw materials. Player and NPC thieves can raid the caravan. The guild defends itself or pays for an escort by players or NPCs (#38).
- **Three site tiers (draft):** entry fort at Huayin, middle fort toward Huazhou, higher fort toward Chang'an.
- **Defence:** watchtowers cost raw materials and are manned by NPC archers. Melee defenders hold the expandable main building. A manned inner tower can reveal invisible players locally (#44).
- **Storage:** raidable storage slots with assigned goods and capacities, key raw materials in the core chamber. From the first alarm the storage can be neither repurposed nor emptied.
- **Own production:** a lumber service produces local basic materials. The workshop needs a building tier, real stock and an imported component for special goods.
- **Public trade point:** independent players and guild members can accept caravan orders. NPC Traders run one-time or limited named standing orders. Tested are 1, 2 and 3 order slots per site tier, with one open trip per order.
- **Later:** after two independent proofs a Hunter can trigger a regional attack on the Thieves' main hideout, at most once per rolling seven days.
- **First fortress trial:** one fort and one supply chain. Re-estimate before higher tiers.
- **Noted for later:** guild founding, invitations, member list, shared chest with separate rights and log, an inventory draft and an idea store "king election" without implementation order.
- **Decision log #101:** holds the open product decisions (raid, recall time, hideouts). On "fort raid and own production": first fortress test with one wood production, one import and capped goods loss per raid. To decide: how much a small guild should risk in absence and what tiers 2 and 3 really need.

This section only supplements #68. Where the first version proposes something different from #68 or regulates something #68 leaves open, it says **proposal for #101**.

**The owner's concern: what do weak guilds get out of it?**
- **#68 contains a starting point: the entry fort at Huayin (site tiers as draft).** My reading, not explicitly in the #68 summary: a weak guild starts at the entry fort, where nearby deliveries cover basic needs; the longer supply routes with special raw materials belong to the forts toward Huazhou and Chang'an. How much a small guild should risk is still open per #101.
- **Clamps so the entry fort stays with weak guilds (proposal for #101):**
  - Eligibility by holdings: eligibility for a tier depends on all places the members held in the last 30 days. Whoever held a higher fort in that time may not attack the entry fort. So a large guild cannot occupy the entry fort with its best 20 as a second guild.
  - Participation once per week per character and account, across all tiers. Whoever wants to take part must have belonged to the guild for at least 7 days.
  - Headcount is limited per tier. 5, 10 and 20 are placeholders, the real numbers come from load measurement. Since G07 limits power differences anyway, tiering goes first by headcount. Level barriers only if the simulation requires them.
  - A lost challenge costs no holding already held.
- **Risk in absence, the question from #101 (proposal for #101, deviates from #68):** attacks on supply count for the fortress only in an announced siege phase, e.g. 48 h before the combat window. Outside it a raid is normal cargo theft with no effect on the fortress. This prevents a guild from another time zone from wrecking the supply at night. Together with the capped goods loss per raid from #101 and the storage lock from the first alarm from #68, the damage to a small guild stays limited. The #68 summary names no phase for raids; that is the deviation. Not covered are the raidable storage slots from #68. Proposal for #101: either storage raids always count only with the capped goods loss per raid (#101) and the alarm lock (#68), or they too count only in the siege phase (then a second deviation from #68). Also to clarify: whether unregistered thieves have access in the combat window.

**The owner's question: how does Black Desert do it?** In short, there not every guild builds a permanent fortress in the world. Per the official wiki [1]:
- **Three area tiers with hard participant counts:**
  - Tier 1: 25-30 players, gear limit 550, AP limit 395. A footnote on the page gives 720 instead; older pages give other numbers.
  - Tier 2: 40-50 players, 720/680.
  - Tier 3: 55-75 players without limits.
  - The limits vary by weekday.
- **Fixed time windows:** node war daily except Saturday, conquest war on Saturday. Occupation mode lasts 1 h, build mode 2 h.
- **Two modes:** in occupation mode nothing is built, and whoever holds the existing fort at the end wins. In build mode each guild buys and places a fort for that war and must destroy the others' forts. Siege add-ons cost 10-50 million silver and are destroyed after the war. That the fort also disappears afterwards is not in the research (unverified). So "every guild builds a fortress" there means: a build site for a time, not permanent ownership.
- **Limits:** each guild may take part once per week. Personal rewards only from 100 guild kills/deaths. Taxes for holders are 4-12 billion silver depending on tier, for castles 30-70 billion [1].
- **Conquest war:** only whoever holds a tier 2 or 3 node may take part, with at most 100 members. The union system came because small guilds otherwise had to merge. The tiers are meant to ease entry for small guilds, and a lost challenge costs no node already held [7]. Source is the Korean server, undated.
- **Criticism:** lag and disconnects in large battles. In 2021 there was compensation after an error in node and conquest war [8].

**For comparison**
- New World: 50 vs 50 by schedule on a protected battlefield without bystanders [9]. Since March 2022 it is 40 vs 40, because defenders won in about 80 % of cases (target ca. 60 %). Justified also by performance [11]. Whether that is still the cap today is unverified.
- Before a war in New World the territory must be weakened, and the attacker is drawn by lot [10]. A 24 h cooldown appears only in a secondary source (unverified). The criticism that this excludes small groups is unverified [12].
- New World, collusion: guilds handed territories to friendly guilds without a fight, per Mein-MMO of 19.10.2021 [78]. Lag in wars from area damage was confirmed as a problem in 2021; as a deliberate tactic it is unverified [77].
- Albion: one HQ hideout per guild that stays invulnerable only with enough power cores. Attackers can cut the core supply (altchar, 11.09.2021). Upkeep of other hideouts rises with their number in the region [21]. An attack window of 20 min is unverified [22].
- ArcheAge: the siege right is auctioned [28]. There were worries about a land rush [29].
- GW2 WvW: planned alliance limit of 500 players and matchmaking. Time zones are there only a possible later factor [32].

**Derivation**
1. Player motive: guilds want a shared goal, fame and territory. Weak guilds need reachable goals (the owner's point).
2. Source and sink: a fortress brings income, and wealth gathers with the strongest. Sinks are construction and upkeep, in #68 the supply of storage, repairs and expansions.
3. Fixed limits:
   - Server: in G02 an encounter with eight players was measured. We fix public capacity only after load measurements (`docs/roadmap.md`, `docs/game.md`). 25 vs 25 is not documented for us today, and the same holds for the road battle over supply.
   - Map: the map is handbuilt. Freely placed structures lead to spam and land rush.
   - The Jade Road must stay neutral.
   - Time zones are unsolved in the genre as well.
   - Large guilds bypass limits via shadow guilds, guild hopping and collusion.
   - The owner rejects a separate layer.
4. Conclusion: fixed sites, small groups, time windows and tiers, limits per character and account rather than per guild. The fortress is part of the road economy. This matches #68: fixed sites, supply as the core, three tiers.

**Options**
- **A - Fortress trial from #68 with additions (recommended).** The core of #68 (fixed sites, three site tiers as draft, supply by pack-animal caravan, conquest in the siege window) largely matches the improved first proposal 5 of the first version. On a separate layer the #68 summary says nothing; "no separate layer" is the owner's wish and a proposal for #101. The first version's stages (waystation without PvP, watchtower, pass fortress later at Jade Gate) are dropped in favour of the three site tiers from #68. With the waystation also goes the rule to cap supply contributions per head and rate them by quota, because per the summary #68 provides no building race between guilds. The additions below go as proposals into #101.
  Pro: no spam, the map stays intact, and all three jobs have a role.
  Con: high load risk and difficult balancing. Full scope is XL.
- **B - Freely buildable small fortifications outside a protected zone around the Jade Road:**
  Pro: the owner's original idea.
  Con: spam, collision with the handbuilt map, structures for harassment, permanent server-side storage and the land-rush pattern from ArcheAge [29]. Hardly testable for a small team. Reject. #68 also relies on fixed sites, so the owner's spam problem is solved.
- **C - Drop entirely:**
  Pro: saves XL (per decision 4 no deciding reason).
  Con: the owner's wish for a real fight over a fortress is lost, and the trial from #68 would lapse.

**Additions to #68 from the first version**
- **Placement (proposal for #101):** a few handbuilt sites, only at forks of side routes, never on the main road. This matches the owner's wish "not near the Silk Road / Jade Road". #68 names only the direction (at Huayin, toward Huazhou, toward Chang'an).
- **Clamps for weak guilds (proposal for #101):** see above under the owner's concern.
- **Supply effective only in the siege phase (proposal for #101, deviation):** see above. Also: decay depends on weekly demand, and unused fortresses fall back by themselves. Such fallback is not in the #68 summary.
- **Combat time (proposal for #101):** the siege window from #68 should lie in fixed weekly windows. Both sides alternately strike time slots from a short menu of regional times, instead of the defender choosing the one worst for the attacker.
- **Population (proposal for #101):** the population cap with queue at the loading screen also applies to the side-route regions around the fortress, not only in the combat window.
- **Rewards (proposal for #101):** only with a minimum participation of the other side and not between guilds that had common members in the last 30 days. So a cartel cannot rotate the fortresses (cf. New World [78]).
- **Services for all (proposal for #101):** the public trade point from #68 fits. Additionally rest and repair are open to all for a fee. The holder gets only the fee, and rest heals and buffs nothing. No mandatory toll, the roads stay free. Storage stays guild storage as in #68.
- **Access control instead of a separate layer (proposal for #101):** no extra layer. The map already has regional loading screens and compact zones (`docs/game.md`). A fortress can therefore be a small own region at a fork of the side route: same map, same place. During the combat window the server admits only registered participants up to the cap. Bystanders already inside land at the entrance they came through, and the cargo rules continue to apply. An exclusion is thus no escape teleport. On entry there are a few seconds of protection during which one cannot act, so nobody camps at the crossings. This is access control, not a parallel world, and the route itself stays open.
- **Lifeskills and jobs at the fort (proposal):** the lumber service from #68 covers local basic materials. The special raw materials for longer supply routes and the workshop's imported component can come from players with lifeskills (topics 1 and 2). A Trader accepts caravan orders at the trade point, a Hunter secures supply via an escort contract (#38), a Thief finds it via a scroll and raids it as in #68. Caltrops and roadblocks in the table are meant against carts; whether they also slow a pack-animal caravan is a proposal for #101. The Cartwright mastery (wheel repair) helps only once supply may also travel by cart (proposal for #101, deviates from the pack-animal caravan in #68). The inner tower from #68 that reveals invisible players (#44) is the counterweight for Thieves at the fort.

**Recommendation:** A: the fortress trial from #68 as planned, i.e. one fort and one supply chain, per #101 with one wood production, one import and capped goods loss per raid. Proposal: the trial takes place at the entry fort at Huayin, because the question of weak guilds is tested there too. The additions above go as proposals into #101. Reject B.

**Original or genre-standard?**
- Genre-standard: tiers with participant limits (BDO [1]), fights by schedule (BDO [1], New World [9][10]), protection of small guilds (BDO [7], Albion [21]), alliance limits (BDO [7], GW2 [32]). The tiers, the weekly limit and the rule "loss costs no holding" come from BDO.
- Closest predecessor: Albion's HQ hideouts that stay invulnerable only with delivered power cores and whose supply attackers can cut [21]. "The fortress lives on supply" is therefore not new.
- Difference, checkable: supply is normal cargo on the same roads as trade. A Trader delivers it via the trade point from #68, a Hunter secures it via an escort contract, a Thief finds it via a scroll, and its effect on the fortress counts under the proposal only in the announced siege phase. The main road stays neutral.

**Effort:** A at full scope with three tiers: XL (several hundred hours for level design, combat rules, load tests and balancing) · B: XL and more · C: none. First fortress trial from #68 (one fort, one supply chain): even the test of a single waystation without PvP was estimated alone at L in the first version because it needs persistent, buildable and decaying structures. The trial with raids, storage and workshop lies above that. #68 itself requires the re-estimate before higher tiers.
**Earliest gate:** per #68 the first fortress trial belongs to MMO-G09-05 (G09). Per the first version it depends on the load model (MMO-G09-03). Tiers 2 and 3 only after the re-estimate. The first version expected the full build-out after G11 as a live update.

**Open questions for this topic:** nos. 21-26 at the end.

---

### 6. Unstuck (reset character)

**Derivation**
1. Player motive: whoever is stuck loses time and trust. Nobody can honestly rule it out entirely. But we can make it measurable and fix it fast.
2. Economy: unstuck is a teleport, and any teleport can be an escape from thieves, a free fast travel or a shortcut for cargo.
3. Fixed limits:
   - The server decides position and cargo. Karma and PK flag apply.
   - CLAUDE.md rule 7: a stuck character returns to a nearby safe point without gaining position, escaping combat or advancing cargo. Map work comes with automatic traversal and collision checks.
   - A small team cannot run round-the-clock ticket support, so self-help must work alone.
   - Unreal tests do not run in the Linux CI but on the owner's Windows machine (CLAUDE.md section 3).
4. Conclusion: self-help only on confirmed stuck, with locks against abuse, plus automatic detection, a log and tests before release.

**Options**
- **A - Self-help command with channel time and cooldown (first proposal 6).** Genre-standard:
  - WoW "Character Stuck!" [46], cooldown per forum ca. 4 h (unverified) [47][48].
  - GW2 /stuck: in the open world the command, per search excerpt, does not move but reports the place to the developers and points to the nearest waypoint. It moves only in instances. The figures for channel (ca. 30 s) and cooldown (2 or 10 min) contradict each other (unverified) [33][34][64].
  - ESO /stuck, not usable in combat (unverified) [50].
- **B - Only automatic detection plus ticket:**
  Pro: no abuse.
  Con: without a support team the player stays stuck.
- **C - Teleport home to the city** (hearthstone principle [49]; FFXIV Return, unverified [40][41]; BDO Escape, unverified [51]; ArcheAge pattern [52]):
  Con: that is fast travel and an escape option for cargo.

**Assessment of first proposal 6: keep, with improvements**
- **Rest points:** handplaced points (milestones, rest houses) as a graph along every route, in the cities and at gathering places off the routes. Rest points are not PvP safe zones. Map rule: every walkable spot has a rest point within a fixed maximum distance, and the movement bot checks it. A case "without valid rest point", and with it a free teleport to the city, does not exist.
- **When the command works:** only when the server confirms the stuck state, on the pattern "report first, then move" (GW2, unverified [64]). Confirmed means:
  - no position progress despite input for N s, or
  - a position outside the walkable area, or
  - a position without path connection to the rest-point graph, e.g. in a hollow where one can walk but not get out.
  Otherwise the server refuses, logs the attempt and adds the spot to the list.
- **Destination:** always the nearest rest point by path distance. A city is a destination only if it is that nearest point. With cargo only a rest point qualifies that is on the route not closer to the destination and stays in the same interception area of the Thief scrolls. The cart is salvaged along. Cargo without delivery destination (captured cargo, gathered cargo) goes to the nearest rest point toward its origin.
- **Locks:** the channel lasts ca. 15-20 s and aborts on movement or damage. The command is locked in combat, with PK flag, while an enemy player is within interception radius and while an interception interaction is running, so not only after the first hit. Cooldown 10-15 min. All figures are placeholders for the playtest.
- **Automatic:** on a fall below the map, on a login at an invalid position (reconnect, G04) and when the server detects that a character has no ground or is stuck in geometry. The same destination rules apply. Enemies in the radius do not lock the automatic, otherwise an opponent could hold a trapped player. Every trigger is logged, from the second per hour the case is flagged for review. Whoever logs out at a known clip spot or in a fortress region lands only at the nearest rest point or at the entrance (topic 5) and gains nothing.
- **Logout with cargo:** character and cargo stay N s in the world (G04/G05). Logging out is no escape.
- **Log:** every use and every refused attempt is stored with position, build, map version, region and the last positions, with purpose and deletion period (cross-cutting: data protection). Until G09 a raw list suffices, checked before every build. A heatmap is statistically meaningless with 4-8 testers and comes from G09, aggregated without account ID.
- **Tests:** a movement bot with real player movement (CharacterMovement, random walk with jumps over edges), plus the server's stuck telemetry. The navmesh only controls which areas the bot covers. A pure navmesh bot is not enough: it walks only where navmesh lies, but players get stuck where they jump, slide or climb. The bot runs as Unreal automation on the owner's Windows machine until a Windows runner is paid for. Gauntlet provides the framework but no ready stuck detector [58]. Corners in the navmesh are a known trap for AI pawns [59]; that concerns not player movement. Navmesh builds with World Partition were partly non-deterministic in forum reports [60]. Mandatory cases:
  - refused command without being stuck
  - command with a thief in the radius
  - automatic twice in one hour (flag)
  - logout with cargo
  - command with captured cargo and with gathered cargo
  - main road, cities, side routes and gathering places, later fortresses
- **Honest quality goal** with deadlines by severity: "No known stuck spots on the main road and in the cities. A confirmed spot there is fixed in the next build, all other confirmed spots within two builds." Duplicate reports are merged, false ones discarded. This is the gate evidence instead of "no bugs".

**Recommendation:** A with all improvements. B is built in as the automatic, C rejected.

**Original or genre-standard?**
- Genre-standard: the self-help command and the lock in combat (WoW, GW2, ESO).
- Closest predecessor: GW2 /stuck, which in the open world reports the place instead of moving (unverified) [64].
- Difference, checkable: the command works only on server-confirmed stuck, knows the cargo and never moves closer to the delivery destination, never out of the interception area and never into a safe zone. The movement bot is a fixed part of the gate evidence.

**Effort:** command, stuck check, locks and log M · cargo rules M · movement bot with server telemetry L.
**Earliest gate:** G04 for the basic version, as its own package next to MMO-G04-03 (sessions and reconnect, 9-15 h). The cargo rules come with G05. The movement bot makes sense from the prototype region of G03 and is needed at the latest in G08, also as its own package; MMO-G03-05 (12-21 h) and MMO-G08-04 (9-15 h) do not carry it.

**Open questions for this topic:** nos. 27-29 at the end.

---

### 7. Sound design for gathering

**Derivation**
1. Player motive: gathering is repetition, a thousand strikes in an evening. Sound decides whether it satisfies or annoys. It also tells whether the vein is nearly empty and where you are: in the valley, the forest or the city.
2. Information in PvP: whoever mines loudly is audible. That is gameplay, but only fair if the server sends the event only to clients allowed to receive it under the relevance rules (G06). If hearing range exceeds sight range and the server sends the exact position, a manipulated client reads it out (rule 2). Even a visible accessibility signal becomes a radar if it is more precise than stereo hearing. Fortnite has such a setting ("Visualize Sound Effects"); the Epic help page and the debate about a competitive advantage are unverified [71].
3. Fixed limits:
   - Every recording and every plugin must have documented provenance (rule 4, `docs/provenance/README.md`, source register `governance/source-policy.json`).
   - The team has no audio director.
   - G02 performance targets: P95 22.2 ms or 33.3 ms at 1080p Low (`docs/roadmap.md`).
   - Accessibility: every sound signal also exists visibly, but not more precisely than hearing.
4. On New World: the research found no developer source describing the pickaxe echo or reverb when gathering. Amazon's official sound design article covers soundscape, music and mood [18]. The team introduction and the audio diary also name no gathering technique [19][20]. The owner's impression is thus inspiration, not a documented technique (unverified). We must build it ourselves anyway.

**Options**
- **A - UE5-native tools:**
  - MetaSounds as sound sources, per Epic more performant than Sound Cues, with audio modulation buses [56].
  - Concurrency limits. A sound can belong to several groups via a concurrency set and must then satisfy all rules. There are rules like "Stop Farthest Then Oldest" [57].
  - Reverb per region via Audio Gameplay Volumes. In the UE 5.9 docs they are still beta, Epic advises caution when shipping [53][54]. Fallback: classic Audio Volumes.
  - Convolution reverb with impulse responses from real rooms. It needs the plugin "Synthesis and DSP Effects" and is per Epic "usually more expensive than traditional algorithmic reverbs" [55]. So only in the High profile; the Low profile gets algorithmic reverb.
  - Pro: no licence, a single pipeline. Con: risk from beta status.
- **B - Middleware (Wwise or FMOD):**
  Pro: proven material switches and random containers [61].
  Con: licence and cost question (not researched, unverified), a second pipeline, and SDK provenance must be documented.
- **C - Only library sounds:**
  Pro: fast.
  Con: generic, exactly the "slop" sound the owner does not want. Plus licence documentation.

**Assessment of first proposal 7: keep and extend**
- **Layers per strike:** tool impact x material body x environment reverb. Per cell 4-8 variants, no direct repetition, slight variation in pitch and volume [61][62].
  - Start: 3 material bodies matching the three start raw materials (ore/stone, wood and plants, i.e. herbs or grain depending on the starting choice, open question 2). 3 x 2 tools x 3 environments x 4-8 variants = 72-144 individual sounds.
  - Full: 6 material bodies (ore, granite, sandstone, softwood, hardwood, grain or herbs), so 144-288 individual sounds.
- **Echo from geometry:** a valley echoes, the forest dampens, the city reflects briefly. Reverb alone is not enough, the space must be built [63]. Two ways:
  - Own ray: in the client a ray measures every few seconds the distance to the nearest rock wall. This gives delay and volume of the echo. M.
  - Steam Audio: under Apache-2.0, supports Unreal from 4.27 and models how sound reflects off solid objects [66][67]. In a forum thread reflections and reverb were missing outside the editor (standalone, UE 5.4.4). A later user got around it under UE 5.5.4 only by a change in the plugin's source [68]. That is a forum source. Steam Audio enters the project only after an entry in the source register and is accepted in the packaged build. Integrating and testing S-M.
- **Own impulse responses:** recorded in a quarry, a valley and a forest, with provenance. This creates an own sound instead of library goods. Legal:
  - Inform companions beforehand and cut conversations from the raw recordings. § 201 StGB punishes unauthorised recording of the non-publicly spoken word [85].
  - Obtain written permission from the landowner or quarry operator.
  - If someone else records, he holds as sound recording producer the exclusive right to the recording (§ 85 UrhG) [86]. The rights are transferred in writing and noted in the provenance record.
- **Quality risk:** field recordings and impulse responses without audio experience endanger exactly the owner's goal "perfect". With budget, a sound designer who builds the gathering matrix is probably cheaper per quality hour. The impulse responses are then recorded together (open question 31). Per decision 4 the sound designer is the preferred variant if budget exists.
- **Sound as feedback:** the vein sounds brighter and hollower with each strike, the last strike has its own break. The good rhythm is audible (topic 1), always with a visible second signal. The rhythm does not change yield, and the last strike belongs to the active gatherer (topic 1).
- **Mix:** PvP-critical sounds (steps, drawing a weapon, carts) get their own concurrency group with reserved budget. Gathering sounds have their own limit at full nodes and displace only within their group [57]. So no thief can mask his approach with deliberate chopping. Modulation buses lower the ambience in combat [56].
- **Gathering sounds of other players** only within the relevance range (G06). Beyond sight range only events with gridded origin go out, e.g. as a 25 m cell without entity ID and throttled. The visible second signal shows only a direction sector, i.e. the same information as stereo. Test: network packet capture in MMO-G06-02 (server relevance) and MMO-G06-06 (visibility edge cases).
- **Acceptance:** listening test in the packaged build because of the beta status and Steam Audio, plus a 10-minute fatigue test.

**Recommendation:** A. For recordings per decision 4 preferably a commissioned sound designer for the gathering matrix, with jointly recorded impulse responses; without budget own recordings (open question 31). Libraries only as supplement and with licence proof.

**Original or genre-standard?**
- Genre-standard: material switches with variants [61] and reverb zones. Reflections from geometry exist as middleware (Steam Audio [67]).
- Closest predecessor: reverb zones with material switches, as Audiokinetic describes for footsteps [61].
- Difference, checkable: no client receives an exact position or entity ID from a sound beyond sight range, PvP-critical sounds are never displaced by gathering sounds, and the impulse responses are self-recorded and documented in the provenance record.

**Effort:** pipeline (MetaSound template, concurrency groups, reverb per region, variant logic) M. Geometry echo S-M with Steam Audio or M as own ray. Recordings and matrix at start (72-144 sounds) M-L, full (144-288 sounds) L, each plus recording time.
**Earliest gate:** G03 for pipeline and provenance of the recordings, because the combat encounter there needs sound. Reverb per region and relevance rules for sounds in G06 (regional atmosphere, visibility). Gathering sounds come together with topic 1 (G07).

**Open questions for this topic:** nos. 30-32 at the end.

---

### Overview and order

| Topic | Recommendation | Effort | Earliest gate |
|---|---|---|---|
| 1 Lifeskills and gathering | Lifeskill for all with character XP and at most two active masteries (decided); job-neutral uses, every trade good as cargo, XP brakes and emergency switch (proposal) | M (core) / L (full), masteries not yet estimated, bot defence running from G09 | G07 |
| 2 Processing and crafting | Crafting as lifeskill, no blacksmith as job (decided); workbenches without timers, start with Cartwright, Iron Founder, Papermaker and Inkmaker (proposal) | M (workbenches) / L (crafting with masteries) | G09 |
| 3 Estates | Lease shares via job rank, pickup as cargo, start of the silk chain | L | G09, realistically after G11 |
| 4 Housing | Kontor counter, later Kontor room and courtyard house | S-M (counter) / L (room) | G09 |
| 5 Fortresses | Fortress trial from #68 (one fort, one supply chain), additions as proposals for #101 | trial more than L (even a waystation test was L), full scope XL | trial in G09 (MMO-G09-05), tiers 2 and 3 after re-estimate |
| 6 Unstuck | Self-help on confirmed stuck, automatic, log, movement bot | M + M (cargo) + L (bot) | G04 (bot from the G03 region) |
| 7 Sound design | UE5-native, geometry echo, sound designer or own recordings and impulse responses | M + S-M/M (echo) + M-L/L (matrix) | G03 (pipeline), G06 (reverb) |

**Total before G08:** topics 1, 6 and 7 are meant to come before G08. By the figures above they cost together about 170 h (cores only, each lower bound) to about 690 h (full scope, upper bound), excluding art and recording time. G03 to G08 together are budgeted at 380-660 h (`docs/roadmap.md`). The remaining plan would grow by almost half up to about double. Per the roadmap, scope changes need their own estimate. From G09 the running costs of bot defence add to this. The masteries, the diminishing yield at the same spot and the wandering deposits from topic 1 are not yet included and raise the total.

Proposed order: first 6 and 7, because they fit existing gates (G03, G04, G06, G08) and directly support the quality goal. Before G08 only the cores, finished and tested rather than broad and half-done. This follows the quality goal, decision 4 and the "start small" of decision 6, not the price: unstuck complete (rule 7 demands traversal checks and safe return), sound pipeline with echo and start matrix, lifeskills with G07 as the core. The full scope of 1 and 7, then 2 and 4 with G09. The first fortress trial from #68 belongs to G09 (MMO-G09-05). Topic 3 and the silk chain come after launch. Fortress tiers 2 and 3 follow after the re-estimate that #68 requires. The first version expected the full build-out after G11 (proposal for #101).

### Red-team changes not adopted or adopted in modified form

- Point 1, cooldown of the automatic from the second trigger per hour: not adopted, because a player would otherwise stay under the map (rule 7); since the destination is always the nearest rest point, frequent triggering no longer gives an advantage, log and review flag suffice.
- Point 1, stuck only via "no position progress": extended by "no path connection to the rest-point graph", because a player in a closed hollow can walk without getting out.
- Point 3, total 100-630 h: replaced by the recalculated total (about 170-690 h), because the adopted changes (movement bot L, geometry echo, larger matrix) raise the estimate itself.
- Point 3, "144-288 instead of 72-144 sounds": adopted as the full stage, the start stays at 3 material bodies because that matches the three start raw materials.
- Point 3, Steam Audio: corrected, the error was reported under UE 5.4.4 in standalone, under UE 5.5.4 there is only a workaround by source change [68].
- Point 3, "by forum consensus": weakened to "per a forum answer", because the thread contains only one relevant answer [65].
- Point 4, F2 first as C until telemetry from G08/G09 shows the bot rate: not adopted, because G08 with 4-8 invited testers cannot measure a bot rate and C removes the owner's wish for XP without combat; instead a server-side switch, public only with bot detection and trust level.
- Point 4, limits via regional depletion: adopted, with the addition that bots then compete for the same quantity and detection remains mandatory.
- Point 5, binding wagon parts to the account: not adopted, because with speed cap and fixed bands a bought part gives no advantage over a self-made one and account binding would abolish the crafting market from topic 2; instead bound on attachment.
- Point 5, pay-to-skip "fix now": adopted as recommendation and question F21 (now open question 14), because per rule 3 that is the owner's open decision and cannot be decided in the document.
- Point 2, "limits by value instead of weight": adopted as value limit of the basket and value bands for all cargo; cart capacity stays by weight because it determines speed.
- Point 17, weekly quota per account: adopted; it does not help against second accounts, for that trust level, regional depletion and the XP switch from point 4 apply.
- Addendum after the owner's decisions of 10.12.2026: points 4 and 17 are partly obsolete. Character XP from lifeskills is decided (decision 2, F2 thus answered in principle). In the new proposal diminishing yield at the same spot, wandering deposits and regional depletion brake. The weekly quota is only an extra option (open question 7). The switch is only an emergency brake, publicly character XP is on from the start (decision 2, open question 8).

### Sources

1. https://www.naeu.playblackdesert.com/en-us/Wiki?wikiNo=56
2. https://www.naeu.playblackdesert.com/en-US/Wiki?wikiNo=40
3. https://www.naeu.playblackdesert.com/en-US/Wiki?wikiNo=85
4. https://www.blackdesertfoundry.com/contribution-points-guide/
5. https://www.gamepressure.com/blackdesert/character-development/z58715
6. https://www.sportskeeda.com/mmo/news-latest-black-desert-online-update-adds-family-based-life-skills-integration
7. https://www.invenglobal.com/blackdesertonline/articles/4851/pearl-abyss-official-explanation-for-warfare-changes-union-and-character-balance-revealed
8. https://massivelyop.com/2021/05/20/black-desert-pc-issues-apologies-and-recompense-for-recent-node-war-issues-offers-gifts-to-new-and-returning-players-on-console/
9. https://www.newworld.com/en-us/news/articles/the-evolution-of-new-worlds-pvp
10. https://www.newworld.com/en-us/news/articles/fight-the-world-war
11. https://www.mmobomb.com/news/new-world-explains-reasoning-behind-reducing-number-of-players-wars
12. https://www.pcgamer.com/new-worlds-huge-pvp-wars-risk-alienating-anyone-not-in-a-big-company (unverified, only headline and excerpt read)
13. https://newworld.wiki.fextralife.com/Gathering
14. https://www.icy-veins.com/new-world/trade-skill-guides
15. https://www.dexerto.com/new-world/new-world-players-catch-farming-bot-red-handed-amid-exploits-drama-1682583/
16. https://forums.newworld.com/t/how-many-times-do-we-need-to-report-the-same-gathering-bots-with-video-evidence-for-them-to-get-banned/656958
17. https://forums.newworld.com/t/bots-and-nothing-being-done/768912
18. https://newworld.com/en-us/news/articles/forged-in-aeternum-sound-design
19. https://aboutamazon.com/news/entertainment/meet-the-developers-behind-the-amazon-games-hit-new-world
20. https://www.newworld.com/news/articles/audio-diaries-arenas-edition
21. https://www.altchar.com/game-news/hq-hideouts-are-albions-newest-feature-to-help-smaller-player-groups-aqSpk0U5XZei
22. https://www.mmos.com/news/albion-online-shakes-up-guild-warfare-with-the-start-of-guild-season-14
23. https://wiki.albiononline.com/wiki/Fame
24. https://wiki.albiononline.com/wiki/Specializations
25. https://wiki.albiononline.com/wiki/Highstone_Loch
26. https://www.keengamer.com/articles/guides/albion-online-everything-you-need-to-know/section/17-albion-online-gathering-guide-tools-gear-and-zone-tips/
27. https://albionfreemarket.com/articles/view/albion-online-guide-to-zones-and-flagging
28. https://www.firesofheaven.org/threads/archeage.767/page-332
29. https://massivelyop.com/2015/06/02/archeage-server-merges-will-involve-another-land-rush/
30. https://www.gameskinny.com/wwr0n/new-archeage-players-learn-to-manage-your-labor-and-time-to-make-gold
31. https://mein-mmo.de/en/archeage-payment-model-severely-restricts-free2play-players,12643
32. https://www.guildwars2.com/news/studio-update-world-restructuring-and-the-future-of-world-vs-world
33. https://en-forum.guildwars2.com/topic/2084-stuck-command-not-working-in-pvp
34. https://en-forum.guildwars2.com/discussion/65182/is-there-no-stuck-command-yet
35. https://na.finalfantasyxiv.com/lodestone/playguide/contentsguide/housing_land/
36. https://www.inverse.com/gaming/final-fantasy-14-housing-updates-lottery-empyreum-patch-6-1
37. https://www.gamesradar.com/its-been-nine-years-and-everyone-still-hates-final-fantasy-14s-housing-lottery
38. https://na.finalfantasyxiv.com/lodestone/topics/detail/424658bcd52a5737194a4088eb3e7ccabefa9954
39. https://na.finalfantasyxiv.com/lodestone/topics/detail/1a87ee5d214eefc90727103fd265106a6642f64e
40. https://ffxiv.gamerescape.com/wiki/Return
41. https://consolegameswiki.com/wiki/Return
42. https://oldschool.runescape.wiki/w/Skills
43. https://oldschool.runescape.wiki/w/Botting
44. https://www.notebookcheck.net/Old-School-RuneScape-finally-feels-fair-again-as-Jagex-bans-6-2-Million-bots.1313053.0.html
45. https://secure.runescape.com/m=news/the-war-against-bots-continues
46. https://support.blizzard.com/en/article/32275
47. https://us.forums.blizzard.com/en/wow/t/character-stuck-in-combat/1103880
48. https://www.engadget.com/tag/autounstuck
49. https://warcraft.wiki.gg/wiki/hearthstone
50. https://forums.elderscrollsonline.com/en/discussion/comment/7241003
51. https://steamcommunity.com/app/582660/discussions/0/3486374957061867196
52. https://kakaogames.oqupie.com/portals/2565/articles/62647
53. https://dev.epicgames.com/documentation/en-us/unreal-engine/audio-gameplay-volumes-overview
54. https://dev.epicgames.com/documentation/en-us/unreal-engine/audio-gameplay-volumes-quick-start
55. https://dev.epicgames.com/documentation/unreal-engine/convolution-reverb-in-unreal-engine
56. https://dev.epicgames.com/documentation/unreal-engine/metasounds-the-next-generation-sound-sources-in-unreal-engine
57. https://dev.epicgames.com/documentation/unreal-engine/sound-concurrency-reference-guide
58. https://dev.epicgames.com/documentation/en-us/unreal-engine/gauntlet-automation-framework-overview-in-unreal-engine
59. https://forums.unrealengine.com/t/pawn-getting-stuck-on-corner-of-nav-mesh-despite-accurate-agent-radius/437303
60. https://forums.unrealengine.com/t/non-deterministic-navigation-build-on-world-partition-map-with-dynamicmodifiersonly/2686692
61. https://www.audiokinetic.com/en/footsteps-material-management-using-wwise-unreal-engine-4-unity-3d
62. https://bugnet.io/blog/footstep-sounds-matter-more-than-you-think
63. https://gamedeveloper.com/audio/creating-ambient-audio-for-la-noire-the-banner-saga
64. https://wiki.guildwars2.com/wiki/Stuck (unverified, page not loadable, only search excerpt)
65. https://forums.unrealengine.com/t/server-instances-like-in-gta5-for-buildings/509646 (forum)
66. https://github.com/ValveSoftware/steam-audio
67. https://valvesoftware.github.io/steam-audio/doc/unreal/index.html
68. https://forums.unrealengine.com/t/steam-audio-reflections-not-working-in-standalone/2174343 (forum)
69. https://oldschool.runescape.wiki/w/Account
70. https://rs.runescape.com/news/4930-anti-gold-farming-measures
71. https://www.epicgames.com/help/en-US/fortnite-battle-royale-c-202300000001636/gameplay-c-202300000001721/are-there-any-accessibility-settings-for-fortnite-a202300000015585 (unverified, page not loadable)
72. https://www.gamepressure.com/archeage/6-trade/z669eb
73. https://www.engadget.com/2014-08-11-archeage-highlights-its-trade-mission-mechanics.html
74. https://thunderstore.io/c/valheim/p/Dampfschlaghammer/moreNoise (community source, officially unverified)
75. https://www.naeu.playblackdesert.com/de-DE/Wiki?wikiNo=85
76. https://docs.justia.com/cases/federal/district-courts/new-jersey/njdce/3:2009cv06115/235418/61 (full text not loadable, content from summaries, unverified)
77. https://piunikaweb.com/2021/11/20/new-world-war-lag-issue-acknowledged-fix-underway-but-no-eta/ (unverified, only search excerpt)
78. https://mein-mmo.de/en/players-in-new-world-are-now-pushing-territories-onto-each-other-instead-of-waging-war,737491
79. https://mein-mmo.de/en/new-world-disables-coin-transfer-because-players-escalate-with-gold-dupes,743155
80. https://mein-mmo.de/en/new-world-disables-player-to-player-trading-again-item-duplication-is-to-blame,749114
81. https://gdpr-info.eu/art-5-gdpr/
82. https://gdpr-info.eu/art-22-gdpr/
83. https://pcgamer.com/looks-like-new-world-players-are-getting-each-other-banned-to-win-wars (unverified, only search excerpt)
84. https://mein-mmo.de/en/in-new-world-players-are-currently-being-banned-to-prevent-them-from-participating-in-wars,732850
85. https://dejure.org/gesetze/StGB/201.html
86. https://dejure.org/gesetze/UrhG/85.html

Project documents read (no file changed): `docs/game.md`, `docs/roadmap.md`, `docs/gates.md`, `docs/provenance/README.md`, `governance/gates.json`, `governance/issues.json`, `CLAUDE.md`, `.claude/commands/content.md`. For this version additionally: the owner's decisions of 2026-12-10 from the chat, the proposed job-neutral assignment and a summary of issues #68 and #101. Checked in `docs/game.md`: the passage on reconnaissance scrolls and danger reports.

### Open questions (no pop-ups)

None of these questions comes as a pop-up. The owner answers whenever they like, most simply by number and letter. What the owner's decisions 1 to 6 already answer is no longer listed here: formerly F1 (role of gathering), F4 (form of processing) and the principle from F2 (character XP yes or no).

**Topic 1 - Lifeskills and gathering**
1. **Name list and starting scope** (new): A) start with Woodcutter, Ore Cutter and Herb Gatherer plus Cartwright, Iron Founder and Papermaker and Inkmaker, all other names on the list in content patches **(recommendation)** · B) other selection from the list · C) change or extend the list
2. **Third gathering skill at start** (new): A) Herb Gatherer, because it is on the owner's list and supplies Hunter and Thief **(recommendation)** · B) a gathering skill for field crops and grain in Huayin as in the first version, with its own occupation name per decision 6 (e.g. Farmer, proposal), herbs later
3. **Era** (new): which period of the Silk Road applies to names and crafts? The repository fixes none, the list so far fits the Silk Road in general (unverified). Free answer.
4. **Job-neutral assignment** (new): A) as in the table, with the guardrails for job tools **(recommendation)** · B) with changes the owner enters · C) job tools staged after the core, but each job keeps at least one own use already in the core (Thief: Thief scrolls from paper and ink; Hunter: traps; Trader: wagon parts), so that decision 3 holds
5. **Transport** (formerly F3): A) every trade good is cargo, the smallest form is the basket, in the bag only tools, provisions and quest items **(recommendation)** · B) everything in inventory · C) sale to an NPC directly at the find
6. **Way to the nearest city** (new): A) the basket stays cargo on the short way too; "without risk" means safe purchase at the local price, and the basket's value limit keeps a loss small **(recommendation)** · B) gathered cargo in the basket is protected from raids on the way to the nearest city · C) purchase without transport directly at the find (like 5 C, not recommended)
7. **Character XP: rate and brake** (remainder of F2; that character XP exists is decided): A) per hour of active work comparable to combat, surcharge in risk areas, braked by diminishing yield at the same spot, wandering deposits and regional depletion **(recommendation)** · B) as A, plus the weekly quota per account from the first version (does not force daily logins and does not reward switching characters) · C) rate below combat XP with weekly quota as in the first version
8. **XP switch** (remainder of F2): A) character XP public on from start; lifeskills launch publicly only when bot detection and trust level run; the switch serves only as emergency brake in an incident **(recommendation)** · B) no switch
9. **Switching masteries** (new; the limit of two active is decided): A) switching only in a city, not with cargo on the road and with a cooldown, value from playtest **(recommendation)** · B) freely any time (then the limit loses its effect) · C) switching for in-game currency, never via the shop
10. **Thief scrolls from paper and ink** (new): A) all scrolls need paper and ink; simple paper can be made by anyone without mastery, the Papermaker mastery gives higher tiers, and which tier a Thief can activate stays bound to his job rank **(recommendation)** · B) only higher tiers need paper and ink · C) paper and ink only for contracts, freight bills and danger reports
11. **Disguise as merchant** (new): A) affects only the look from a distance; what the server outputs on karma and PK flag stays the same, checked with the visibility tests **(recommendation)** · B) purely cosmetic without gameplay effect · C) full disguise as Trader (not recommended, touches the visibility rules from G06)

**Topic 2 - Processing and crafting**
12. **Crafting combat gear** (formerly F5): A) no, only repair and cosmetics **(recommendation)** · B) yes, as side-grades within the G07 bands · C) yes, equal to loot
13. **Wagon parts** (formerly F6): A) side-grades in fixed bands, never above the main road's base speed, checked against G05/G07 **(recommendation)** · B) pure upgrades · C) no wagon parts
14. **Shop and timers** (formerly F21): A) no shop item shortens a timer whose result is tradable or PvP-relevant, and workbenches work without timers **(recommendation)** · B) pay-to-skip there too · C) pay-to-skip only for cosmetic timers
15. **Character XP from processing** (new; that processing as lifeskill gives character XP is decided): A) diminishing XP for the same recipe in a row and a rate below gathering in risk areas, values from the G07 simulation (MMO-G07-03) **(recommendation)** · B) as A, plus the weekly quota per account from open question 7 B · C) XP limited only by the material used, no further brake (not recommended: bought material, also bot-gathered, would become character XP)

**Topic 3 - Estates**
16. **Passive production** (formerly F7): A) lease shares in existing farms, pickup as cargo **(recommendation)** · B) own plots · C) not at all, drop the idea
17. **Protection of the storage** (formerly F8): A) the storage is safe, only the trip is attackable **(recommendation)** · B) attackable with protection window · C) always attackable
18. **Limits** (formerly F9): A) lease slots via job rank, costs by own lease count and fixed farm capacity, no renewal via the shop **(recommendation)** · B) only a fixed limit per account · C) unlimited for a fee

**Topic 4 - Housing**
19. **Form** (formerly F10): A) first the Kontor counter, later Kontor room and courtyard house **(recommendation, for quality reasons, not price)** · B) courtyard house with free decoration at once · C) no housing
20. **Shop** (formerly F11): A) only cosmetic furniture, storage only through play **(recommendation)** · B) storage expansion also for money (not recommended: storage space is economic power in a cargo game, touches rule 3) · C) nothing from housing in the shop

**Topic 5 - Fortresses** (answers go as proposals into decision log #101)
21. **Scope** (formerly F12): A) fortress trial from #68 with one fort and one supply chain, at the entry fort at Huayin, tiers 2 and 3 only after re-estimate **(recommendation; scope and re-estimate as in #68, the Huayin location is a proposal for #101)** · B) drop fortresses entirely · C) freely buildable fortifications (not recommended)
22. **Placement** (new): A) all sites off the main road at forks of side routes, Jade Road neutral, no mandatory toll **(recommendation)** · B) sites also directly on the main road
23. **Clamps for weak guilds** (new): A) entry fort only for guilds whose members held no higher fort in the last 30 days; participation once per week per character and account; 7 days of guild membership; headcount per tier; loss costs no holding **(recommendation)** · B) only the site tiers from #68 without further clamps · C) first observe in the fortress trial, then decide
24. **Risk in absence** (new, on the question in #101): A) raids on supply count for the fort only in an announced siege phase (e.g. 48 h before the combat window), plus the capped goods loss per raid from #101 and the storage alarm lock from #68 **(recommendation)** · B) supply attackable at any time with full effect, limited only by goods loss per raid · C) as A, and raids on storage slots too count only in the siege phase (deviation from #68)
25. **Place of combat** (formerly F13): A) own small region at the fork with access control in the combat window **(recommendation)** · B) open in the world without boundary · C) own instance or layer
26. **Combat time** (formerly F14): A) fixed weekly windows per tier, both sides alternately strike time slots **(recommendation)** · B) attackable any time · C) the attacker decides

**Topic 6 - Unstuck**
27. **Unstuck** (formerly F15): A) self-help only on server-confirmed stuck, with channel, cooldown and cargo rule, plus automatic and log **(recommendation)** · B) only automatic plus ticket · C) teleport to the city
28. **Cooldown** (formerly F16): A) 10-15 min, tuned in playtest **(recommendation)** · B) a few minutes · C) several hours
29. **Quality evidence** (formerly F17): A) measurable goal in the gate with deadlines by severity (main road and cities in the next build, everything else within two builds) **(recommendation)** · B) "zero bugs" as goal · C) no fixed requirement

**Topic 7 - Sound design**
30. **Tool** (formerly F18): A) UE5-native with MetaSounds and volumes, convolution reverb only in the High profile, geometry echo as own ray or Steam Audio after register entry **(recommendation)** · B) Wwise or FMOD after licence check · C) decide only after the G03 measurement
31. **Recordings** (formerly F19): A) own field recordings and impulse responses, libraries with licence proof only as supplement **(fallback without budget)** · B) libraries only · C) commission a sound designer for the gathering matrix, record impulse responses together **(recommendation per decision 4, if budget exists)**
32. **Sounds of other players** (formerly F20): A) audible within the server's relevance range, beyond sight range only gridded **(recommendation)** · B) only own sounds · C) audible far, independent of visibility

### Addendum to point 2 (gathering and lifeskills), second round of 2026-12-10

The owner works through one point at a time. Estates, housing, fortresses, and quality and unstuck follow later, each on its own.

#### Owner ideas (recorded)

- **Bots:** acceptable as long as they do not get out of hand, but protection is welcome.
  - Ores deplete.
  - No fixed spawn points: deposits appear in defined areas at varying positions.
  - Respawn times are random.
  - The rarer the ore, the rarer the spawn and the longer the respawn; rarer ores have a lower chance at a given point.
- **Craftsmanship is welcome,** for example cart parts or fortress parts.
  - Crafters should be able to research something of their own.
- **Blueprints:**
  - Limited unique blueprints ("1 of 10") that only a limited number of players own.
  - Other blueprints also drop, very rarely.
  - Blueprints can be sold.
  - Unique drops come from mobs, with a chance so low that only a handful of players obtain one per year. "Only an idea."
- **Objection:** who grinds raw goods that only sell at a low local price?
- **Potions:**
  - Herbalism makes healing and mana potions, plus Thief-only potions such as speed or invisibility.
  - Healing and mana potions must also be buyable in towns: every MMO player needs them for levelling, farming and dungeons.
  - Supply must not depend on players practising a lifeskill.
- **Solo players** must not be disadvantaged. Assume players may not practise a given lifeskill. A solo Trader without a Woodcutter's camp must still manage.
- **Rarities before implementation:** quality tiers in crafting, rare ores and herbs, and herbs so rare and strong that they sell at high prices (min-maxing).
- **Confirmed:**
  - The lifeskill mapping table is the right base idea.
  - Papermaker and scrolls are welcome.
  - XP from gathering is welcome.

#### Responses and proposals

1. **Spawns:** the owner's model is adopted, server-side and data-driven.
   - Spawn zones with several candidate positions.
   - Randomised respawn windows.
   - Rarity lowers the spawn chance and lengthens the respawn.
   - Deposits deplete.
2. **Local price:** the NPC buy price is only a floor. Income comes from:
   - own use
   - the player market
   - town orders with a delivery premium
   - regional scarcity
   - character XP from gathering
3. **Principle "NPCs supply the baseline, players supply the peak":**
   - **Town NPCs** always sell healing and mana potions, provisions and basic repairs at fixed prices.
   - **Fixed NPC rest stops** on the road (post station, tea house; see F27) are the baseline for rest.
   - **Player crafters** offer better goods: stronger or faster potions, special potions, on-the-road repairs, the Woodcutter's camp away from stations, and goods with a maker's mark.
   - **Every character can learn the base tier of every lifeskill;** the two masteries add extras.
   - **Result for solo players:** they never hit a dead end.
4. **Thief potions (speed, invisibility)** are PvP-relevant.
   - Capped, with cooldowns and a Hunter counter.
   - Aligned with invisibility reveal (#44) and the Yin and Yang draft (#102).
   - Within the G07 PvP limits.
5. **Rarities:**
   - Quality tiers for raw goods and products.
   - Rare herbs tied to the setting, such as the snow lotus of the Tianshan mountains and wild ginseng.
   - Raw jade from Khotan as the rarest raw material.
   - Strong effects are allowed because they are earned, within the G07 PvP caps.
6. **Research:** crafters experiment with materials to discover recipes. The first discoverer is named server-wide in an "Inventors' Book".
7. **Limited blueprints:**
   - **World quota:** at most N copies per server instead of a raw drop chance. A copy can drop only while copies remain, so "a handful per year" holds regardless of population.
   - **Source:** named unique encounters, following the keepsake rule of #100.
   - **Trading and learning:** tradeable through the logged player market only. Learning consumes the blueprint, so the number of makers stays bounded.
   - **Maker's mark** on products.
   - **Against real-money trading:** no gold-to-premium-currency exchange (F14). Otherwise an earned random drop becomes paid randomness indirectly.

#### Open for point 2

- Which three gathering and three processing lifeskills come first?
- How many quality tiers are there, and what are their names?
- How large are the blueprint world quotas, and do blueprints return or expire when their owners are inactive?
- What values do Thief potions get, and what is the Hunter's counter?

### Addendum to points 1 and 2, third round of 2026-12-10

Owner input recorded; recommendations follow each item. Nothing here is decided unless marked "owner".

#### Gathering, dungeons and spawns

- **Owner idea:** endgame resource dungeons, one theme per resource (cave for ore, jungle for herbs and wood), each with easy, medium and hard tiers. Resources can be gathered in the final room, and higher tiers give better chances at rarer materials.
  - Owner leaning: ultra-rare materials spawn only in the open world.
  - Recommendation: agree. Instances are safe from Thieves, so ultra-rare drops there would bypass the core loop of risk and transport. Dungeon yields stay heavy goods that must be carried from the dungeon entrance in the open world to a town. Instanced dungeons are an endgame package after G08 and follow the measurement rule of F21.
- **Owner idea:** gathering levels.
  - Rarer nodes and tree species need a higher gathering level, and endgame zones need higher levels.
  - Low-level nodes still appear in high zones, but less often.
  - Recommendation: adopt.
- **Owner idea: logging areas.** Trees are felled only in designated logging areas on the map. Recommendation: adopt; it keeps landscapes intact and simplifies tree respawn.
- **Owner idea: tree-fall sound.** Splintering wood, breaking fibres, the fall, branches cracking on the ground, and a deep but not loud bass impact that the player feels. Recommendation: layered sound, consisting of:
  - tool-and-species impacts
  - a rising creak as warning before the fall
  - fibre snaps and the air rush of the fall
  - a low-frequency impact capped in loudness
  - debris

  It is attenuated by distance, so nearby players hear a tree fall.
- **Owner idea: activity-scaled respawn.**
  - Respawn time falls, down to a floor, as more players gather in a spawn zone.
  - Only players gathering that resource with the matching lifeskill count.
  - Players idle for more than 10 minutes stop counting, silently.
  - Recommendation: count activity, not presence. A player counts while they performed a gathering action on that resource in the zone within the last N minutes. This covers the lifeskill rule and the idle rule in one server-side check, cannot be triggered by guild members standing around, and needs no notification.

#### Potions

- **Owner idea: NPC potions are the PvE baseline.** HP and MP potions come in a tier every 10 character levels, from town NPCs and as quest rewards. A percentage-restoring potion type has a longer cooldown.
  - Recommendation: adopt the mechanism with this game's own values, names and visuals, not another game's.
  - Player-made potions are better on one axis: higher percentage, faster effect, combined HP and MP, or special effects such as antidotes or cold resistance.
  - The rarest potions restore 50 to 75 percent, need ultra-rare open-world herbs and carry long shared cooldowns.

#### Requests, orders and the market

- **Owner (agreed):** player market, town orders where the first deliverer earns the premium, and towns that create orders when stocks run low.
- **Owner idea: a demand board.**
  - Players post requests with a price.
  - Others can accept or counter-offer.
  - One claimant at a time, with a claim fee.
  - A deadline scaled to the task; a missed deadline pays a penalty to the requester.
  - No spam.
- **Recommendation:**
  - Two kinds:
    - **Buy orders** for standard goods: the price is held in escrow and the order fills on delivery to the town store, without counter-offers.
    - **Requests** for crafted, rare or blueprint goods: escrowed price, optional counter-offer, exclusive claim with a forfeitable deposit, and a deadline.
  - Listing fees and a cap on open requests per character limit spam and act as a gold sink.
  - Requests for blueprint goods are shown only to holders of that blueprint (owner idea; adopt).
- **Owner stance:** gold is never purchasable with real money. This matches F14 A.
- **Recommendation against real-money trading through fake orders:**
  - Price bands around a reference price, from the rolling median of recent trades, for every order and listing.
  - Wider bands for rare and unique goods, but never "1 gold".
  - Direct player-to-player trade must obey the same bands, or it bypasses every market rule; letters carry text only (decision 83).
- **Owner idea: announcements and price limits.**
  - Watchers get a notice one hour before a super-rare listing goes live.
  - Price floors and ceilings apply.
  - Undercutting is allowed only in steps (for example 1, 5 or 10 percent), never 99 percent at once.
  - Unique items get a seller-set price with a recommendation and an underpricing warning.
  - Recommendation: adopt.

#### Regional prices and town economies

- **Owner (agreed):**
  - Regional scarcity, for example mountain towns with more ore and lower demand.
  - Raw-resource price spreads stay moderate; caravans remain the main source of large income, with risk.
- **Owner idea:** towns keep their own resource stock, supplied by NPC trader supply chains and restocked by player deliveries. Owner question: should town prices be fixed?
  - Recommendation: not fixed but banded. The price follows the town's stock inside a fixed floor and ceiling. Players can plan, and the price differences that caravans live on still exist (G05-01). Fully fixed prices would remove the reason to haul.
- **Owner idea:** rare setting herbs sell high between players; towns do not buy them at a premium.
  - Recommendation: adopt; a town buys them only at a low floor price.

#### Rest stops, logout and camping

- **Owner (agreed):** a lifeskill camp, post station or tea house is optional and never essential for a Trader.
- **Owner concern:** abuse.
  - A Trader logs out at a safe spot while a Thief waits outside, or a Trader cannot leave because a Thief waits at the door.
  - Players camp exits, or sit out fog or night at a safe spot.
- **Recommendations** (first principles: the core loop needs cargo exposure in transit, and waiting must cost something rather than be free):
  - Logging out with cargo is safe only in towns. Elsewhere the pack train stays in the world for a short vulnerable period before the character leaves; the cargo is not teleported to safety.
  - Rest stops protect characters inside a guarded perimeter, with several exits. Cargo protection there has a maximum stay; afterwards the protection ends for that caravan.
  - NPC guards act inside the perimeter, so campers must wait at a distance and cannot block a single door.
  - Waiting out weather is a valid tactic only at a price: perishable cargo, contract deadlines and stop fees.
  - Hunters waiting near stops for Thieves are the intended job play, not abuse.
  - These rules join the recall-time and hideout tests of decision log #101.

#### Thief potions, stealth and hit-and-run

- **Owner leaning:**
  - No invisibility potions for every Thief.
  - Stealth comes from the Yin and Yang shadow walk (#102).
  - Invisible players move slower and regain speed when revealed.
  - Hit-and-run with speed buffs must not work.
  - Invisibility potions might fit opt-in fortress ambushes.
- **Recommendation:**
  - Adopt.
  - Speed effects cannot be used for a few seconds after dealing or taking damage, which stops hit-and-run.
  - Stealth reveal comes from towers (#44) and Hunter skills.

#### PvP power limits (G07)

- **Owner leaning:** lift or reduce the G07 PvP caps for power earned by hard grinding, such as the rarest potions.
- **Recommendation:**
  - Earned power is rewarded, and nothing purchasable adds power (hard rule 3).
  - The caps exist for the non-consenting side of job PvP: a Trader who cannot win stops hauling, and then Thieves lose their prey too.
  - Use context-dependent limits: loose or none in opt-in PvP (fortresses, arenas, duels), and a meaningful but bounded advantage with diminishing returns in caravan PvP.
  - The owner decides this in MMO-G07-01 (Issue #50).

#### Blueprints, research and unique drops

- **Owner (preferred):**
  - A limited world quota per blueprint.
  - A blueprint is revoked after inactivity and returns to the pool.
  - The holder is warned at the drop.
  - Requests for blueprint goods are visible only to holders.
- **Owner idea:** unique drops can also come from ordinary mobs at any level, not only named uniques, so players without time for spawn camping have a chance.
  - Recommendation: adopt with the world quota.
  - The chance per kill scales with the mob's level relative to the player's, so high-level characters or bots farming trivial mobs get nothing.
- **Owner (preferred):**
  - Only unique crafts need blueprints; ordinary potions and scrolls are always craftable.
  - Each lifeskill has its own unique pool, and activation needs that lifeskill.
  - Uniques demand large amounts of materials.
- **Recommendation on inactivity:**
  - Measure use of the blueprint, not total playtime: no crafting from it and no login for 30 days triggers a warning, and 14 more days return it to the pool.
- **Owner idea:** the holder's name leaves the Inventors' Book when a blueprint is revoked.
  - Recommendation: keep the first discoverer in the Inventors' Book as history, and show current holders in a separate Masters' List that changes with the pool.

# Part 3: Yin and Yang apex roles and player standing

Worked out on 2026-12-10 from the owner's own ideas, checked against the repository drafts and attacked by a red team. Everything in this part is a proposal for the owner to decide; it activates no package.

## Shadow Sovereign and Light Bearer: the Yin and Yang apex roles

Status 2026-12-10, revised after the red-team review. This is the owner's idea from chat, recorded as a proposal and not as a decision. It activates no package. No package in `governance/issues.json` names Yin, Yang or an apex role. "Shadow Sovereign" is the owner's title. "Light Bearer" is a working name for the Yang side; names and numbers stay open until the naming round per #102. Numbers marked "test value" are starting points for a playtest, not commitments; all of them live in a data asset. Whether a single-holder title like this already exists in other games has not been checked (unverified); the distinction here lies in the coupling to jobs, caravans, hideouts and cities anyway.

**The title is never vacant.** The breather after a fall and the 24-hour acceptance chain are removed. When the title becomes vacant, it goes immediately to the best-ranked registered candidate (rule 1). Locks such as the Shadow Rest affect only persons, never the world.

### The owner's idea (recorded)

**Target group and core**
- For solo players who do not like playing in guilds.
- A player who chooses the shadow path (Yin) in Yin and Yang and is a Thief can enter the ultimate Thief mode.
- Instead of the name, or above the name, a self-chosen alias or the title "Shadow Sovereign" appears. This makes him recognizable as a solo player.
- At most one Thief owns the OP mode: the one with the lowest karma.

**Prerequisites**
- No guild. He may not belong to a guild; on joining one he is warned.
- Job Thief.
- Shadow path (Yin) chosen.
- Maximum player level.
- Malevolent playstyle: PvP whenever possible, malevolent quests, kills NPCs, Traders and players.
- PvP-flagged.
- Very negative karma.

**Karma**
- Negative karma makes a player PvP-flagged and attackable by everyone.
- At the lowest karma tier a warning appears.

**Without an active job (normal player)**
- Can enter cities without being attacked by guards or players.
- Can play normal PvE.

**With an active Thief job (OP mode): powers**
- Can attack and kill normal players, Traders, Hunters and other Thieves.
- Can attack cities and fortresses.
- Strong skills, for example an ultra-fast shadow run; mounts as shadow forms.
- More health, more mana, bonus damage on all skills, higher base speed.

**Limits in the mode**
- No experience from PvE and no drops; the mode is meant for PvP only.
- Fully visible on the map, cannot hide, his position is always known.
- A server announcement declares that the Shadow Sovereign has risen.
- Cities that suffer under him post a bounty.
- He can no longer rob caravans, only kill.

**City attack**
- As a solo player he can attack cities, destroy walls and rob cities.
- He cannot purge all cities: one week of advance notice, only one city at a time.
- If the city has a player mayor, the mayor builds up the defense and hires Hunters, Traders or normal players.

**Stamina and duration**
- Stamina system: the higher the kill streak, the worse his stats and the longer his cooldowns.
- He can stay in the mode for a week or permanently.
- After the OP mode starts, a one-hour cooldown before he can leave it again.

**Hideouts and black market**
- In the Thieves' hideout, Thieves cannot attack each other, the Shadow Sovereign included.
- The black market and hideouts are always safe.
- Hunters can raid them if the position is detected; Thieves themselves should not know where the hideouts are.
- Entry only by scroll or Thief skill; the teleport takes 1 to 2 minutes.
- After robberies one can retreat to certain areas and teleport from there.

**Counterpart Yang (light)**
- The Trader or Hunter on the Yang path with the highest karma gets an OP mode that can only do good.
- It is weaker than the OP Thief.
- Without an active job they may not fall below a certain karma, or they lose the title quickly.
- When Hunters or Traders enter their mode, they are marked.
- Yang should be able to hunt Yin with the help of other players.

**Problem and ideas (open)**
- If 100 players with Yang defend a city, it is almost impossible for Yin.
- Idea: Yang has an aura field that protects players from Yin (no one-hit) or boosts their stats for city fights.
- Idea: within a radius around Yang, Yin's boosts such as movement speed stop working, so that Yin cannot flee.
- Idea: different aura effects during city attacks.
- Open: how to implement a 100-meter aura.
- Idea: areas around cities where Yin has no shadow run and no shadow jumps ("like a Dementor", the owner's image).

**The owner's stance on balancing**
- The owner knowingly accepts poor balancing, because only one player can reach this.
- The owner considers it a unique mechanic.
- It must still be bounded; a lot of balancing is needed.

### Derivation from first principles

**Step 1: What the role gives the game**
1. *A server-wide story.* A single, publicly known villain generates talking points for everyone: announcements, bounties, an announced attack on a city. This is content the server produces from player actions, not from new map work.
2. *A goal for solo players.* The existing late goals are communal: fortresses and sieges need a guild (#68), the king election is an election (#68). #53 asks for at least two meaningful endgame goals without unbounded power growth. A solo title is such a goal if the power stays bounded.
3. *Villain and hero.* Yin and Yang (#102) get a visible apex. The light side has someone to rally around; Hunters get their biggest bounty; Traders and normal players are needed for city defense. All three jobs get something out of it.

**Step 2: What the role can break**
1. *Victims who have not consented.* The brief (`docs/game.md`) wants a PvE player to be able to see a caravan and keep playing independently; attack eligibility is checked separately from visibility. A nearly unbeatable figure who may kill anyone anywhere makes the world hostile for PvE players, returning players and casual players. The PvP limits research (`docs/content-research.md`, "PvP power limits (G07)") says: the limits exist for the non-consenting side; a Trader who can never win stops hauling, and then the Thieves lack loot as well.
2. *The caravan loop.* If Trader deaths caused by the Shadow Sovereign cost cargo or expose the cargo to other Thieves, he becomes a door-opening machine for friends. The same holds if he kills only the escort and leaves the living Trader to a gang. If his attacks cost nothing, he is only a waste of time for Traders. That is the difference between tension and churn.
3. *Newcomers.* Every character starts in Huayin; there is no job until level 30 (`docs/game.md`). A sovereign in the starting area or right behind its border ruins the first hours.
4. *Karma farming with alts or friends.* "Lowest karma wins" is a race. Whoever lets friends or second accounts kill them sinks fastest. On the Yang side the same holds in reverse: staged raids by friends that the Light Bearer "repels". "Unconnected" is cheap to satisfy with a second device, and in free-to-play accounts cost nothing. Also: if karma has a lowest tier (the owner's warning presupposes this), many players stand on the floor at the same time. Then "lowest karma" decides nothing.
5. *One player holds the title forever.* With exactly one holder, permanent ownership prevents the goal for everyone else. The first one to farm for a year would be the last sovereign.
6. *The level threshold.* Per #50 the absolute China cap is 80, roughly 2,080 active hours from character start (40 hours per week). `docs/game.md` still describes the older model (60 regular, 80 with Europe); #50 notes this itself. "Maximum player level" therefore means: in the first year after launch there are hardly any candidates.
7. *Server load of a 100-player fight.* So far one encounter with eight players has been measured (G02, `docs/roadmap.md`); the public player capacity is chosen from load measurements according to the roadmap. #66 (MMO-G09-03) plans tiers with 32 and 64 players for dense encounters. Information not found: a measured or planned target for 100 players in one place.
8. *Channel switch, logout and disconnect as escape.* #68 mentions "possible channels", #80 (MMO-G11-03) plans one active channel per EU realm at launch. A realm-wide visible sovereign who switches channel, logs out or cuts the connection escapes the hunt. The same applies to Unstuck as a teleport.
9. *The hideout gives itself away.* If his position is always known and he teleports into the hideout, his map dot reveals the location. That would bypass the rule from #68 that a main-hideout attack needs two independent Hunter proofs, and the owner's rule that Thieves do not know the hideouts.
10. *Death as a way out.* If only a death by unconnected players costs something, he dies to friends, guards or fall damage and keeps the title. The Hunters' hunt becomes worthless.
11. *Rotation and placeholders.* Two friends or two characters of one account hold the title in turns; a guild lets a placeholder accept who never switches the mode on. Both exclude everyone else and produce exactly the pause the owner does not want.
12. *The role as a guild weapon.* He can end the standing contracts of rival forts (#68: "If the contract merchant dies in the process, his contract ends") and distort the attack on the main hideout, for which #101 wants to test fairness for small groups.
13. *Coins without backing.* Paid preparation orders for an attack that never happens, and a bounty for a staged death, are inflation.
14. *Scope for a very small team.* Destructible walls change collision; every state needs traversal and collision checks (`CLAUDE.md`, rule 7). A 1-versus-100 fight cannot be tested with the first test group of four to eight participants (`docs/roadmap.md`).

**Step 3: What the drafts in the repository already fix**

| Source | Provision | Consequence for the role |
|---|---|---|
| #40 (MMO-G05-05) | Active Thieves have no entry right and no spawn protection in city, gate and guard belt, but can attack there under guard fire. Whoever dies there to a Thief loses no EXP, equipment, coins or legal cargo. Unstolen cargo stays at the protected local recovery point on animal or connection loss. Civilian newcomers get a safe return. | If he took over the guard-belt rule, it would undermine the week of advance notice. Therefore, in the mode, outside an announced window he is forbidden to attack targets in city, gate and guard belt; #40 remains for normal Thieves. The victim rule can be extended to all deaths caused by him. #40 names the protected recovery point only in its section on city, gate and guard belt. |
| #40 | No friendly fire between two active Thieves. Role switch locked in combat or with loot. Private inventory of normal and inactive characters cannot be stolen. Voluntary courier package from level 45 as a test proposal. Stable job alias visible in trade and raids; display and internal ownership attribution are independent. Strongly negative karma has a threshold and permitted item losses; cargo and item loss are settled once for the same death. | The owner's "can kill other Thieves" is an exception to #40. Switch lock and alias fit directly. Courier packages need the same protection as cargo. The item-loss threshold affects him but weighs little with a fixed profile; Shadow Mark, bounty and item loss belong in one booking per death. |
| #39 (MMO-G05-04) | Scrolls only in the secret hideout. Active Thieves can pick up cargo in the world. Hot cargo: 60-minute recovery period, teleport locked until the period ends, then an interruptible 10-second scroll. Small safe hideouts accept hot cargo only at the attackable outer handover. | Since he does not rob, he carries no hot cargo. The owner's 1 to 2 minutes of teleport deviate from the 10 seconds. Cargo that only the owner may pick up after his attacks is a new rule. |
| #101 | Recall time and main-hideout attack (one start per seven days, public announcement, safe micro-hideouts) are test values; fairness for small groups is being tested. #101 is a decision log. | "Hideouts are always safe" fits the safe micro-hideouts; the Hunter raid on the main hideout remains. In its event zone his profile is off. What is tested in #101 I can only propose. |
| #68 (MMO-G09-05) | Fortresses in a siege window; scope and date of the siege are decided before implementation. Standing contracts are attackable only by player Thieves; if the contract merchant dies, his contract ends, no replacement goods. Main-camp attack only after two independent Hunter proofs; location knowledge of a second character produces nothing. Guild and king election are noted, not commissioned; the king election requires protection of the public treasury. An election is realm-wide across all channels. #68 bounds the alpha scope (24 to 48 hours). | NPC contracts of forts and cities are taboo for him, fortresses too until the siege decision. Looting never touches a treasury funded by players; king and sovereign exclude each other. The role is not part of the alpha scope of #68 but a separate package. There is no player mayor: Information not found, a mayor or city treasury system is not in the repository; only the king election mentions taxes and a public treasury. |
| #44 (MMO-G06-02) | Hints grant no live tracking; an alarm delivers no permanent map dot. Low and High receive identical gameplay information. | The owner's permanent map dot is a deliberate exception for exactly one character and must come from the server. Aura and zone effects must be legible on Low. |
| #102 | Shadow movement, possible renunciation of personal travel mounts, light-wrapped weapon; assess the intensified combat state, antidote and legibility together; path progress by staged deeds compared with deception or protection; progress must be reachable without raiding uninvolved players; name repetition by second characters; optional permanent oath (restart at level 0) with explicitly decided retained possessions, without doubling rewards or leaderboard claims; elements with full unleashing. | The normal Yin path stays reachable without griefing; candidacy requires a Yin path tier, and deception counts toward Shadow Renown. The profile is an upper bound over combat state and unleashing. Hunters get an antidote. Locks apply per account. Whether the shadow mount is a form of shadow movement stays open. An oath as a requirement would collide with "maximum level"; throne trophies belong in the oath decision. |
| #50, #55 (G07) | Limit the PvP power gap; test hypothesis of at most a 5% combined level advantage between 60 and 80 in normalized job combat. Decision 112 drops it. | The OP values deliberately blow through this hypothesis. That is possible only as a bounded, context-bound exception for one player, which the owner decides in #50: profile only against consenting fighters, upper bound, damage cap. |
| #53 (G07) | Endgame goals without unbounded power growth; leaderboards with job alias. | A title as a prestige goal fits; the power must be capped in time and quantity. |
| #66 (MMO-G09-03), #80 (MMO-G11-03) | Load model first with 4 to 8, then 32 and 64 players for dense encounters. One active channel per EU realm at launch; full channels accept no new assignments; no freely selectable empty fallback channel for loot, escape or trade; realm-wide rules apply on every channel. | Participant count and per-region cap come from these measurements. A switch into his channel works only while there is room there. |
| `docs/content-research.md` | Cross-cutting rule against collusion (yield only against unconnected opponents, connected = shared guild, friends list, shared device or payment method within 30 days; diminishing yield per pair and week; data protection point). Player reports never trigger a sanction automatically. Speed effects locked for a few seconds after damage. Server markers cannot be hidden. PvP limits for the non-consenting side. Siege date by alternating strikes from time windows. | I adopt these rules for karma, renown, bounty, profile and date. Because being unconnected is cheap with a second device, Shadow Renown and Light Renown additionally count distinct opponent accounts with minimum values. |
| `CLAUDE.md` rules 2, 3, 4, 7 | Server decides; no power for money; recreate nothing from other games; map work with traversal and collision checks, Unstuck without position gain, without combat escape and without cargo advantage. | Everything runs server-side; nothing of it is purchasable; the "Dementor" image stays an image, name and nature are not adopted. No destruction of geometry; Unstuck in the mode only on confirmed stuck state. |

**Step 4: Conclusion**

The owner's intent holds (a single villain, clearly stronger than all others, deliberately unfair, but bounded) if five limits hold:
1. *Whoever dies loses only time, and he hits uninvolved players in a throttled way.* Against non-consenting players he fights with his normal stats, at most three times per hour, and every victim has protection from him afterwards.
2. *The title moves without a pause.* Qualification through a renown rating from distinct opponent accounts instead of infinitely sinking karma, every death costs a Shadow Mark, succession follows immediately, locks apply per account.
3. *Numbers alone do not decide.* A damage cap applies everywhere in the mode; city attacks are announced events with objectives and a voluntary core.
4. *He opens the door for no one.* Solo in both directions, Shadow Truce for caravans, no NPC contracts of forts and cities, no fortresses, no profile during the main-hideout attack.
5. *Everything is a cheap, transactional server check.* One holder, one position, one distance per hit, one booking per death, one emergency stop as server data. No client decides anything.

### Proposal: a buildable rule set

**1. Winning the title**
- A *candidate* is someone who simultaneously:
  - is a Thief and has chosen the Yin path, with a Yin path tier from #102 (tier open) that is reachable without raiding uninvolved players;
  - has reached the level threshold (open question 2);
  - has been in no guild for at least 30 days, the same length as the research's connection window;
  - has reached the lowest karma tier (where the owner's warning appears, with a note on the item-loss threshold from #40);
  - has registered the throne claim; the registration is at the same time the acceptance and the consent to becoming a target;
  - has none of their connected accounts in the Shadow Rest and is neither king (if the election comes from #68) nor a GM character.
- *Account instead of character:* candidacy, term and Shadow Rest apply per account and to all accounts connected via device or payment method. A second character is therefore not a new candidate (#102: repetition by second characters). The matching processes personal data; the legal question is the owner's decision (open question 28).
- *Shadow Renown* ranks the candidates. It accumulates in a rolling 14-day window (test value), independent of whether someone is already a candidate, from:
  - PvP wins against distinct, unconnected opponent accounts that can defend themselves (Hunters, active Thieves, flagged players, Light Bearers). Opponent accounts are counted, not wins: each account counts at most once per window. Only opponents at the level threshold minus 10 whose account has at least 100 active hours count, and only with real resistance: at least 5% of his maximum health in damage dealt or 20 seconds survived (test values).
  - the staged evil deeds and the deeds of deception of the Yin path (#102 names both). Each deed counts once per window; at most 40% of the renown may come from deeds (test value).
  - Deaths of uninvolved players and of newcomers (rule 5) give zero renown. This keeps the path malevolent without rewarding griefing.
- *Succession without a pause:* when the title becomes vacant (fall, end of term, own step), the server awards it immediately to the registered candidate with the highest Shadow Renown. There is no wait for a weekly election, no offer with a 24-hour deadline and no refusal chain.
- *Unregistering:* whoever unregisters while in first place on the candidate list goes into the same Shadow Rest as after a full term. This way the first cannot pass the title to a friendly second.
- *Exactly one per realm,* across any channels (like the election in #68 and the realm-wide rules in #80). The award is a transactional booking with a booking key in persistence (G04: #29, #30): two simultaneous claims yield one holder, never two.
- *Display:* in the mode the server shows only the title and the stable job alias from #40, not the character name, also in all announcements. This is the owner's "instead of the name" variant; it keeps alias and character from being linked for others (open question 21).
- *Guild warning:* whoever wants to accept a guild invitation first gets the warning that candidacy or title will lapse and the Shadow Rest begins.

**2. Losing the title**
- *Fall through Yang:* he dies in the mode, the Light Bearer caused at least 20% of the damage himself in the last 60 seconds (test values), and the sovereign was standing in the Light Bearer's Light Circle. Healing from within a crowd is not enough. A Light Bearer connected to him does not count (rule 12).
- *Three Shadow Marks:* he has three per term. Every other death in the mode costs one, regardless of cause: connected or unconnected players, NPC, guard, environment, or a death during the logout period. At the third he falls. Only a server crash within a city attack window does not count (rule 14).
- *Term over:* after at most 14 days (test value). If another registered candidate exists, the title goes to that candidate immediately. If there is none, the previous holder may chain another term. This keeps the owner's "permanent" possible as long as nobody competes.
- *Own steps:* joining a guild, switching path, resignation, or 72 hours without mode time outside hideouts. The former reason "karma rises above the lowest tier" is dropped, because his karma is frozen during the term (rule 12).
- *Shadow Rest:* every loss of the title, whether by fall, expiry with a successor or own step, sends the account and its connected accounts into the Shadow Rest without candidacy for 28 days (two terms, test value). Otherwise a fallen holder with the highest renown would get the title straight back, and two friends could hold it in turns.
- Every fall produces a realm-wide announcement together with the successor's title and alias. The title is never vacant as long as a registered candidate exists.
- Suspicion of collusion leads to human review, never to automatic removal (Art. 22 note in `docs/content-research.md`). Player reports never trigger a measure automatically. The fixed rules (account, distinct opponent accounts, every death counts once) are meant to make such reviews rare, because a very small team cannot do them often.

**3. Mode on and off**
- *Switching on:* only outside city, gate, guard belt and the starting region, outside combat. The first switch-on of a term is announced by the server realm-wide ("The Shadow Sovereign has risen"), every further one only in the region.
- *Switching off:* at the earliest 60 minutes after switching on (the owner's hour; it runs only while he is online), plus the locks from #40 (not in combat, test value 30 seconds without PvP damage), not in the guard belt, not in a city attack window, 30-second interruptible channel.
- *Locked in the mode:* channel switch, group, trading with players. Healing and buffs from other players do not work on him, and his healing and buffs do not work on others. This keeps him solo in both directions and prevents a gang around him.
- *Channels:* if several channels exist, any player can switch to his channel without cooldown as long as he is in the mode and there is room there (#80: full channels accept no new assignments). The per-region cap applies (rule 14).
- *Logout and disconnect* are treated identically by the server: the character stays in the world until 2 minutes after the last PvP damage, but at least 2 minutes (test values). The mode survives logout. A death in this time costs a Shadow Mark.
- *Unstuck:* in the mode only on server-confirmed stuck state. As everywhere it leads to a nearby safe point without position gain (`CLAUDE.md`, rule 7) and ends neither combat nor ban nor map dot.
- *Death and return:* after a death in the mode he appears in a small hideout of the region (map dot "hidden", rule 8), not at a public respawn point, and exits again at one of the exit points. His attrition stacks persist across death and logout.
- *Without an active job:* normal player per #40. Protected in cities like anyone, normal PvE. Outside, the karma flag still applies: he remains attackable by everyone.

**4. Powers as a fixed stat profile**
- In the mode a fixed *Sovereign profile* of fixed final values applies. It does not depend on equipment, overlevels, potions or buffs and is an upper bound: the intensified combat state and unleashing from #102, equipment, potions and buffs do not add on top.
- Starting point (test values), relative to a reference character at the level threshold: twice their health, 1.5 times their mana, their damage +25%, their base speed +15%. These are fixed numbers in the data asset, not multipliers on his own stats. His skills keep function and selection; only the numbers come from the profile.
- Reason: a fixed value can be tuned in a playtest. Multipliers on the rarest equipment would not be balanceable.
- *Only against consenting players:* the server applies his profile damage only against Hunters (including contract escorts), flagged players, active Thieves and the Light Bearer. Against Traders, couriers, players without a job and newcomers (rule 5) he hits with his normal stats, that is with equipment and level as without the mode. Health and speed are states and always apply. This is the context-dependent limit that the research recommends for #50. If the owner wants the profile also against non-consenting players: then a single hit takes at most 25% of their maximum health (open question 11, B).
- *Damage cap instead of head count:* the player damage he receives per 10 seconds is capped at the reference damage of 12 defenders at the level threshold (test value in the data asset). This applies everywhere in the mode, not only in the city attack. Second accounts that poke with 1 damage thus dilute nothing, and a zerg does not kill him outside faster than twelve hunters. Only someone who dealt at least 1% of his maximum health within 30 seconds enters the kill credit.
- *Shadow run:* ultra-fast sprint with a cooldown. As proposed in the research, it is locked for a few seconds after damage dealt or taken (no hit-and-run).
- *Shadow mount:* speed in the normal mount band, dismount on hit. The silhouette stays legible as a mount even on Low. Whether the shadow mount is a form of the shadow movement from #102 that survives a possible renunciation of personal travel mounts is open question 26.
- *No stealth:* the Yin shadow movement from #102 is off in the mode. He cannot hide.

**5. Whom he may attack**

| Target | Attack | Consequence for the victim | Renown and attrition |
|---|---|---|---|
| Characters below level 30 (no job) | never | - | - |
| Everything in the starting region Huayin and in a 300 m strip behind its border (test value) | never, the server rejects every attack (open question 7) | - | - |
| Targets in city, gate and guard belt outside an announced window | never, the server rejects every attack | - | - |
| Players from 30 without a job and without a flag | yes (the owner's idea), with normal stats, hourly limit | loses nothing but time; then 30 minutes of protection from him (test value) | 0 renown, 2 stacks |
| Traders on a job run and couriers (#40, from 45) | kill yes, rob no; normal stats, hourly limit | loses nothing but time; cargo see 6; 30 minutes of protection | 0 renown, 2 stacks |
| Newcomers: below level threshold minus 10 or in their first 10 active job hours (test values) | treated as non-consenting: normal stats, hourly limit | loses nothing but time; 30 minutes of protection | 0 renown, 2 stacks |
| Hunters, escorts, flagged players | yes, with profile | loses nothing but time; 10 minutes of protection | renown per rule 1, 1 stack |
| Active Thieves outside hideouts | yes, with profile, exception to #40; they may also attack him | loses nothing but time; 10 minutes of protection | renown per rule 1, 1 stack |
| Light Bearer | yes, with profile | see 10 | renown per rule 1, 1 stack |
| NPCs | yes, except NPC Traders and NPC escorts on fort and city contracts (the server rejects) | - | no XP, no drops (the owner's idea), 0 renown |
| Cities | only in the announced window and only in the event core against registered defenders (see 9) | - | - |
| Fortresses | taboo until scope and date of the siege in #68 are decided (open question 22) | - | - |
| Zone of an announced attack on the main hideout (#101) | yes, but without profile | normal rules | as outside |

- "Loses nothing but time" extends the victim rule from #40 (death by a Thief in the city) to every death caused by the sovereign: no EXP, no equipment, no coins, no legal cargo. Private inventory stays untouchable anyway (#40).
- *Protection after death:* every victim has protection from him after their death by him: 30 minutes for non-consenting players, 10 minutes for Hunters, Thieves and flagged players (test values). The protection ends as soon as the victim attacks him or heals or buffs a player who is in combat with him.
- *Hourly limit:* at most 3 kills of non-consenting targets (players without a job, Traders, couriers, newcomers) per rolling hour (test value). After that the server rejects his attacks on such targets until there is room in the hour again.
- *Respawn points:* within 50 meters (test value) of every respawn point he cannot attack. This replaces the earlier 15-second spawn protection.
- *Guards* hit him with a fixed 5% of his maximum health per hit (test value), independent of the profile. For normal Thieves #40 stays unchanged.
- *Item loss:* the threshold from #40 for strongly negative karma applies to him like to anyone (open question 9). Items he loses in the mode are destroyed (sink) and do not drop to the ground; this keeps his death from becoming a trade route for friends despite the trade lock. The server books the Shadow Mark, bounty and item loss of one death in a single booking with one key (#40: single settlement per death). Because the profile against consenting players does not depend on equipment, item loss weighs little for him; his real penalty is the Shadow Mark.

**6. Caravans**
- He may kill Traders and pack animals, never take cargo (the owner's idea). The server treats courier packages from #40 like cargo.
- *Shadow Truce:* a caravan (Trader, pack animals and the members of its escort contract) or a courier that he damaged in the last 30 minutes (test value) cannot be attacked or looted by any other Thief. The truce ends earlier only with delivery. It does not arise for caravans and couriers of players connected to him; otherwise he could grant friends protection from other Thieves. This way he does not become a door-opener for a gang, neither via the Trader nor via the escort.
- *Fast return:* Traders and contract escorts he kills respawn after a fixed 30 seconds (test value) at the pack animal, or if the pack animal is dead, at the recovery point of their cargo.
- *Cargo:* it stays at the pack animal, or if the pack animal is dead, at the recovery point. After a death caused by him, only the owner and the recoverers of his guild can pick it up, without a deadline (terms from #39). This is a new rule and not an adoption from #40 (deviation 3).
- *Deadlines:* for every death caused by him, all deadlines of the cargo rest for a fixed amount (respawn plus 5 minutes, test value): contract, spoilage and onward supply (#68). The server does not measure lost time; whoever deliberately stands around gains nothing.
- Trader deaths cost him double attrition and count toward the hourly limit. He can hunt caravans, but it wears him out quickly. The loop Trader, Hunter, Thief stays intact.

**7. Fatigue: Shadow Attrition**
- Every player death caused by him in the mode gives stacks (table in 5). NPCs do not count.
- Each stack lowers the sovereign bonus by 10% and lengthens all skill cooldowns by 10% (test values). The bonus never falls below the character's normal values.
- At 10 stacks the bonus is gone: he is then a fully visible, flagged Thief with long cooldowns and must withdraw. Attrition slows his strength; the killing of uninvolved players itself is slowed by the hourly limit and the protection after death (rule 5).
- Decay: 1 stack per 15 minutes without a player death caused by him (test value), not faster in the hideout than outside. The stacks persist across death and logout.
- The stack count is shown at his map dot. Hunters see when he is weak. This creates the window in which others can corner him.
- "A week or permanently in the mode" remains possible; attrition, term and succession limit it by themselves.

**8. Visibility, announcements and bounty**
- *Map dot:* in the mode every player in the realm sees his dot, updated every 5 seconds (test value). This is the deliberate exception from #44 for exactly one character; the server sends only this position, the client computes nothing.
- *Hideout:* during the teleport the dot stays at the channel's start location. In the hideout, also after a death, it shows "hidden" without a location. He exits at one of several exit points of the region, never at the hideout itself. This keeps the location secret and leaves #68 (two Hunter proofs) untouched.
- *Announcements:* realm-wide at the first switch-on of a term, at the announcement of a city attack and at the fall with the successor; regional at every further switch-on and when entering a region. The announcements name title and alias, never the character name. The server sends event IDs; the client translates (English, German, Polish).
- *Bounty:* a city collects "suffering" through deaths in its region and attacks on it; above a threshold it posts a bounty. For Hunters it appears as a bounty contract. It is paid out once per term and city on a death of the sovereign, to unconnected participants who caused at least 5% of the damage in the last 30 seconds (test values). If there are none, it stays for the next death.
  - It is paid as Hunter renown and as an earned, non-tradable trophy, not in coins. Coins only once a city treasury exists, then from that treasury and at most once per account and month; that is the owner's money decision (open question 15).
  - Booking key from term and city (idempotent, MMO-G04-02, #30), in the same booking as Shadow Mark and item loss.

**9. City attack as an announced event** (build stage 3, only after the load test)
- *Announcement:* once per term, seven days ahead (the owner's week), only one city at a time. The same city at most once in 28 days (test value). Huayin is excluded (open question 7).
- *Date:* window of 60 minutes (test value). The date is determined by alternating strikes from a fixed menu of evening times of the realm, as the research proposes for the siege window. For the defenders, as long as there is no mayor, the server strikes, each time the time with the lowest measured activity in the realm. This way nobody picks the date alone to the other's disadvantage.
- *Preparation week:* the mayor or, as long as there is none, an NPC city steward posts orders: Hunter defense contracts (contract system from #38), delivery and repair orders for Traders (wood, stone, arrows, lamp oil from the lifeskills) and a free militia sign-up for normal players. These deliveries are normal job cargo that other Thieves can raid normally. The week therefore produces content for all three jobs.
- *Payment:*
  - Defense contracts pay only if the player is present and active in the window. If the attack is cancelled, there is a fixed small cancellation amount.
  - Delivery orders pay only for goods actually delivered, which go into the city store and are consumed there (sink).
  - All payouts of an attack come from a fixed budget; the amount is the owner's decision (money).
- *If he falls before the date,* the attack is void; the cancellation amounts apply.
- *Event core:* the core around gate, seal and treasury chamber is voluntary. Whoever enters it with a slot is registered as a defender and consents; unregistered players cannot enter and are not attackable by him. In the window he attacks only in the core. Bank, storage, cargo handover and respawn lie outside the core and stay reachable. All deadlines for this city rest during the window.
- *Slots:* the number comes from the load test. They are assigned by contribution in the preparation week, with a fixed share for the Light Bearer and contract Hunters. Minimum level 45 (test value). Whoever does nothing for 3 minutes loses their slot to the next. Whoever has no slot helps outside with deliveries and repairs.
- *Objectives instead of annihilation:* he must break the gate, then destroy two of three city seals (test proposal: gate, market, treasury chamber) and finally stand at the treasury chamber for 60 seconds. If he succeeds in the window, the city is looted. If time runs out or he falls, the defenders win.
- *No destruction of geometry:* the gate knows only the states open and closed; both get traversal and collision checks (`CLAUDE.md`, rule 7). Walls and seals show devastation only as decoration without a collision change, so without navmesh variants. The devastation remains until repair deliveries arrive, at most 72 hours; then the server restores it itself. Merchant NPCs in the core withdraw and do not die. Nobody loses property.
- *Death in the attack:* costs a Shadow Mark (with a fulfilled fall through Yang, the title). Otherwise re-entry after 3 minutes at a distant exit point as long as the window runs.
- *Defenders* he kills respawn after 60 seconds (test value) outside the core, not at the seal.
- *Looting:* the city loses a capped amount from an NPC city stock that disappears from the game (sink). A treasury funded by players, such as taxes after a king election (#68), is never touched by the looting. He gets renown and an earned, non-tradable trophy or title ("Looter of Huazhou" as an example), no coins (open question 13).
- *Numbers alone do not decide:*
  - *Damage cap:* as in rule 4. 100 defenders do not kill him faster than about 12.
  - *Seal cap:* at the seal at most 5 defenders within 15 meters count (test values) against his progress. More people no longer block.
  - *Slots from the load test:* as above.
  - *Protection instead of amplification:* the Light Bearer aura protects defenders, it does not raise their damage. A damage boost for everyone would amplify exactly the "100 against one" problem the owner wants to solve.
- *Crash:* if the server crashes in the window, the event is void: no looting, no Shadow Mark from the window (rule 14).
- *Tests:* bot clients test 1-versus-12 fights, because the first test group has only four to eight participants.

**10. Light Bearer (Yang)**
- *Candidates:* Trader or Hunter, Yang path, the same level threshold as the sovereign, karma in the top tier, claim registered.
- *Light Renown* follows the same counting rules as Shadow Renown (rule 1: distinct opponent accounts, minimum level and minimum hours, real resistance, at most 40% from deeds). It accumulates from protective acts for unconnected players (repelled raids, completed escorts, wins over flagged players) and the staged good deeds and protective deeds from #102. A repelled raid counts only if the Thief found the caravan via a scroll (#39) and his account meets the same minimum values.
- *Succession and account:* as for the sovereign (rules 1 and 2): immediate succession, account rules, 28 days of rest after every loss, 72 hours of inactivity. One holder per realm (open question 16).
- *Karma limit:* even without an active job he may not fall below a karma threshold; below it he loses the title immediately (the owner's idea: quickly).
- *Only good:* the server lets him attack only: the sovereign, players with a negative karma flag and active Thieves attacking a caravan near him (legitimate job opponents per #40). The server rejects every other target.
- *Weaker:* own fixed profile with about half the sovereign bonus (test value), also as an upper bound. It applies only against the permitted targets. His healing and his buffs for others run with normal values. In fortresses his profile is off.
- *Marked:* in the mode visible realm-wide on the map, so that others can rally around him.
- *Light Circle (aura), radius 35 meters (test value):*
  - *Ban:* if the sovereign stands in the circle and the Light Bearer is dismounted, speed bonus, shadow run, shadow jumps and shadow mount are off, and his hideout channel breaks. After 30 seconds of continuous ban follow 30 seconds of immunity against the ban (test values). This way the Light Bearer can corner him but cannot chain him to himself endlessly.
  - *Protection:* a single hit by the sovereign takes players in the circle at most 50% of their maximum health (test value). No one-hit.
  - In city attacks the same two effects apply; no damage amplification (reasoning in 9).
- *A cheap implementation:* the ban needs a single distance (Light Bearer to sovereign) and the Light Bearer's mount state, twice per second. The protection is checked only when the sovereign hits: is the victim in the circle? One distance per hit. The server therefore never scans 100 players continuously. For the computing cost the radius hardly matters. That I still propose 35 instead of 100 meters is a gameplay question: at 100 meters the circle covers almost everything in compact city zones, and the mere presence of the Light Bearer decides the fight. At 35 meters he has to stand in the fight, and the sovereign has a chance to separate him from the crowd. The client shows a ground ring and an HUD symbol, equally legible on Low (#44).
- *Light zones around cities (the owner's Dementor image):* the guard belt from #40, which is marked anyway, becomes a zone without shadow run and shadow jumps for the sovereign. This is a volume check that exists for the guard belt anyway; no new map work.
- *Death of the Light Bearer:* does not cost him the title; the Light Circle then has a 10-minute cooldown (test value).
- *Reward:* Light Renown, a share of the bounty as renown and trophy if he took part unconnected, earned titles without combat stats.
- *Antidote without a Light Bearer:* #102 names antidotes. So that the hunt does not hang on a single player, for example a friendly Light Bearer who never hunts, Hunters get an ability with a 5-second ban and a 60-second cooldown (test values). The owner decides this (open question 27).

**11. Hideouts and teleport**
- Small hideouts and the black market are safe: Thieves do not attack each other there, the sovereign included (the owner's idea, fits #40 and #101).
- The regional main hideout stays attackable by Hunters per #68 and #101: two independent proofs, at most one start per seven days, announcement. In the zone of an announced attack his profile is off; if he is inside, he is attackable there like any Thief. This way he does not distort the fairness for small groups that #101 wants to test.
- Access only by scroll or Thief skill (the owner's idea). The interior is a room without a displayed world position; Thieves never see the location. The outer handovers from #39 remain known, attackable world locations and are not the hideout itself.
- *Retreat areas:* the teleport channel starts only in designated retreat areas away from the main road. These are known, so one can hunt there.
- *Channel duration:* sovereign 90 seconds (test value, within the owner's range of 1 to 2 minutes), interrupted by any damage and by the Light Circle; not in the guard belt, not in an event zone.
- *Time in the hideout* does not count as mode time for the 72-hour rule, and attrition does not decay faster there than outside. The hideout is a retreat, not a place to stay for the whole term.
- *Normal Thieves:* for hot cargo #39 still applies (teleport locked until the period ends, then a 10-second scroll). I propose the owner's 1 to 2 minutes for Thieves without cargo as a test variant for the recall test in #101; the owner decides there.

**12. Karma against collusion**
- Karma change, Shadow Renown, Light Renown and bounty count only against unconnected players (cross-cutting rule of the research: shared guild, friends list, shared device or payment method within the last 30 days). Matching device and payment method processes personal data; the legal question is the owner's decision.
- Being unconnected is cheap to satisfy with a second device, and in free-to-play accounts cost nothing. Therefore Shadow Renown and Light Renown count distinct opponent accounts with minimum level, minimum hours and real resistance (rule 1), not wins. 20 fresh second accounts thus bring nothing.
- For karma per player pair and week: first win full, then halved, from the fourth zero.
- NPC kills lower karma only up to a daily cap and give no renown.
- *No compulsion to grief (#102):* the staged evil deeds of the Yin path must be able to lead to the lowest karma tier alone, and candidacy requires a Yin path tier. Because Shadow Renown grows independently of candidacy and griefing gives zero renown, a faster route to the karma floor yields no head start in the succession. The karma penalty from #40 for killing uninvolved players stays uncapped.
- Karma is bounded below and above. Selection runs via renown in the time window, not via an endless scale. During the term his karma is frozen at the lowest tier; this way he does not have to kill uninvolved players to keep the title.
- Kill credit from connected players does not count toward the fall through Yang or toward the bounty: a friendly Light Bearer cannot "topple" the sovereign to pass the title on. The holder cannot appoint a successor. The Shadow Rest applies per account and connected accounts.
- *King and sovereign* exclude each other if the king election comes from #68 (protection of the public treasury).

**13. What the role never gives**
- No power for money (rule 3): nothing purchasable touches candidacy, karma, renown, profile, attrition, bounty or channel time. No purchasable karma cleansing. Cosmetics hide neither title nor map dot nor flag.
- No permanent world damage and no destruction of geometry: devastation is decoration, the gate knows only open and closed, everything is restored after 72 hours at the latest, NPCs return, city services stay.
- No XP and no drops in the mode, no cargo robbery, no theft from private inventory, no loss for victims except time.
- No hideout location, no group or guild assistance in the mode, no healing or buffs for others, no ownership of a city or fortress.
- No coins without backing: bounty as renown and trophy, cancellation amounts and delivery pay from a fixed budget, never money from a treasury funded by players.
- No item that passes to friends through his death, and no title for GM characters.
- Nothing of this is decided by the client: title, objectives, aura, zones, map dot and bounty are server state.

**14. Operation, load and emergency stop**
- *Per-region cap:* in the mode a per-region cap from the load test (#66) always applies, not only in the city attack. Whoever is over it sees the dot but cannot enter the region. Players with registered job cargo or an open contract have priority for entry, so that a crowd around him does not block a trade route.
- *State:* title, candidate list, Shadow Marks, attrition stacks and event state are held transactionally with a booking key in persistence (G04: ownership #29, duplicate protection #30, reconnection #31, crash and booking diagnostics #34). Awarding across regions and channels needs a realm-wide state; #80 requires realm-wide rules on every channel. Information not found: how this realm-wide state is technically maintained.
- *Crash:* a crash in a city attack window makes the event void: no looting, no Shadow Mark from the window. This way a rollback cannot book anything twice.
- *Maintenance:* maintenance windows never lie over an announced attack. If a succession falls into maintenance, the server completes it on restart.
- *Announcements:* realm-wide only at the first switch-on of a term, at the attack announcement and at the fall (rule 8), otherwise regional. This keeps the announcement from becoming spam.
- *Player reports* against him never trigger a measure automatically (research: mass reports against the strongest players).
- *Emergency stop as server data,* switchable without a patch: the mode rests, the title stays, the 72-hour rule does not count during this time. Only for malfunctions, every use is logged.
- *GM characters* cannot hold a title.

**Deviations from existing drafts (deliberate, for decision)**
1. #40: No friendly fire between active Thieves. Exception: the sovereign may attack Thieves outside hideouts, and they him (the owner's idea).
2. #40: The rule "death by a Thief in the city costs nothing" is extended for the sovereign to every place (my proposal).
3. #40 and #39: #40 names the protected recovery point in its section on city, gate and guard belt, and per #39 active Thieves may pick up cargo in the world. That cargo after his attacks stays pick-up-able everywhere only for the owner and his guild recoverers and that the Shadow Truce applies is a new rule (my proposal).
4. #40: Active Thieves may attack in the guard belt under guard fire. For the sovereign in the mode a complete attack ban applies there outside the announced window; for all other Thieves #40 remains (my proposal).
5. #44: No permanent map dot, no live tracking. Exception for exactly one character (the owner's idea), with a hidden hideout location (my proposal).
6. #39: 10-second scroll after the deadline ends. For the sovereign 90 seconds; for other Thieves as a proposal for the recall test in #101.
7. #50 and #55: The 5% hypothesis does not apply to the Sovereign profile. This is a bounded, context-bound exception for one player (only against consenting players, upper bound, damage cap) and needs the owner's decision in #50.
8. #68: Standing-contract runs are attackable there by player Thieves. For him, NPC Traders and NPC escorts on fort and city contracts are taboo, and fortresses stay taboo until the siege decision (my proposal).
9. #101: In the zone of an announced attack on the main hideout his profile is off (my proposal).
10. #102: A possible renunciation of personal travel mounts stands against the owner's shadow mount (open question 26).
11. #80: A switch into his channel without cooldown is a new path between channels. It is not the freely selectable empty fallback channel that #80 excludes, and it applies only while the channel is not full (my proposal).
12. `docs/game.md` and #50 contradict each other on the level model; "maximum level" is therefore open (open question 2).

### Dependencies, earliest gate, effort

| Building block | Source | Gate |
|---|---|---|
| Persistence, transactional and idempotent booking, reconnection, crash diagnostics | #29, #30, #31, #34 (MMO-G04-01 to -06) | G04 |
| Karma, flags, guard belt, role switch, victim rules, courier package | #40 (MMO-G05-05) | G05 |
| Hideouts, scrolls, recovery period | #39 (MMO-G05-04), #101 | G05 |
| Orders for defense and bounty | #38 (MMO-G05-03) | G05 |
| Visibility: map dot, aura and zone state | #44 (MMO-G06-02) | G06 |
| PvP power budget, exception for the profile | #50 (MMO-G07-01), #55 (MMO-G07-06) | G07 |
| Endgame goals, renown and leaderboards | #53 (MMO-G07-04) | G07 |
| Load model for dense encounters, channels and capacity | #66 (MMO-G09-03), #80 (MMO-G11-03) | G09, G11 |
| Yin and Yang paths, antidote, oath | #102 (decision log, still without package and gate) | open |
| Siege, fortresses, guild system, king election | #68 (MMO-G09-05); the role is not part of its alpha scope | G09 |
| Mayor, city treasury | Information not found; nearest anchor is the king election (#68) | open |

**Earliest gate:** endgame after G08, at the earliest in G09 as a separate package, not in the alpha scope of #68 (24 to 48 hours). The city attack comes only after the alpha and after the load test from #66. A new package arises only through the owner's governance decision (`docs/gates.md`). Before that, #102 must be decided and G05 to G07 accepted.

**Effort** (classes as in `docs/content-research.md`: S up to about 20 h, M about 20-60 h, L about 60-150 h, XL over 150 h; without art and sound), built in three stages:
- Stage 1, core: title, immediate succession, account rules, mode, fixed profile with damage cap, map dot, announcements, attrition, hourly limit, victim protection, Shadow Marks, term, Shadow Truce, bounty as renown and trophy, emergency stop, tests with rejected client commands: **L**
- Stage 2: Light Bearer, Light Circle, light zones, Hunter antidote: **M**
- Stage 3: city attack with event core, slots, seals, decorative devastation, gate open and closed with traversal and collision checks, repair orders, date striking, bot clients for 1-versus-12 tests: **XL**, re-estimate after the load test
- Total: **XL**. Plus art and sound with provenance (rules 4 and 7): shadow run, shadow mount, Light Circle, seals, devastation decoration, announcement sounds. Unreal automation tests run on the owner's Windows machine.

### Open questions (without pop-ups)

1. **Adoption:** A) record as a late endgame goal in `docs/content-research.md`, separate package after G08, built in three stages, city attack only after alpha and load test **(recommendation)** · B) idea store in #102 only · C) discard
2. **Level threshold:** A) long-term knee at 60; the fixed profile evens out level differences anyway, and the account rules make cheap second candidates worthless **(recommendation)** · B) active maximum of the released region (China 80 per #50, roughly 2,080 active hours) · C) 70
3. **Selection of the One:** A) lowest karma tier and Yin path tier as threshold, registered claim as acceptance, then highest Shadow Renown from distinct opponent accounts in the 14-day window, immediate succession without a weekly election **(recommendation)** · B) literally the lowest karma (tie at the floor unresolved) · C) whoever kills the holder takes over
4. **Term:** A) at most 14 days; with a competitor immediate handover and 28 days of Shadow Rest per account, without a competitor another term **(recommendation)** · B) until defeat, also permanent · C) 7 days
5. **Defeat:** A) fall through Yang (Light Bearer's own damage share, sovereign in his Light Circle) or third Shadow Mark; every death in the mode costs one mark regardless of cause **(recommendation)** · B) every death in the mode ends the title · C) only by the Light Bearer
6. **Victims:** A) everyone from 30 outside Huayin and the border strip; a death by him costs only time; against non-consenting players normal stats, at most 3 kills per hour, 30 minutes of protection; newcomers count as non-consenting **(recommendation)** · B) everyone from 30 with normal death consequences · C) only players with an active job or flag
7. **Huayin:** A) starting region and a 300 m strip behind its border taboo for attacks in the mode and for the city attack **(recommendation)** · B) only the city attack on Huayin is excluded · C) no exception
8. **Caravans:** A) kill yes; Shadow Truce 30 minutes, return at the pack animal after 30 seconds, cargo only for the owner, fixed deadline rest, double attrition **(recommendation)** · B) cargo is destroyed · C) caravans are taboo
9. **Item loss of the sovereign:** A) the threshold from #40 applies to him like to anyone with strongly negative karma; lost items are destroyed; one booking with Shadow Mark and bounty **(recommendation)** · B) suspended in the mode, Shadow Marks only
10. **Other Thieves:** A) exception to #40, mutually attackable outside hideouts **(recommendation, the owner's idea)** · B) #40 stays, Thieves are taboo
11. **Values:** A) fixed Sovereign profile as an upper bound from a data asset, only against consenting fighters, with damage cap **(recommendation)** · B) profile also against non-consenting players, then a single hit takes at most 25% of maximum health · C) percentage bonus on his own stats
12. **Fatigue:** A) Shadow Attrition with stacks, visible at the map dot, plus at most 3 kills of non-consenting players per hour **(recommendation)** · B) attrition only or longer cooldowns only · C) fixed hourly kill limit only
13. **Looting:** A) loss from an NPC city stock as a sink, never from a treasury funded by players; for him renown and an earned trophy without coins **(recommendation)** · B) capped coin share for him · C) renown only
14. **Superior numbers:** A) damage cap per 10 seconds (reference 12 defenders) everywhere in the mode, seal cap (5), slots from the load test **(recommendation)** · B) head count only in the city attack · C) aura effects only
15. **Defense and bounty without a mayor:** A) NPC city steward with an order board and a fixed budget per attack; bounty as Hunter renown and trophy, coins only from a later city treasury, at most once per account and month; design a player mayor later together with the king election (#68) **(recommendation, money decision)** · B) bounty in coins from a capped NPC source · C) city attacks only once player mayors exist
16. **Number of Light Bearers:** A) one per realm **(recommendation)** · B) one each for Traders and Hunters
17. **Light Bearer and guild:** A) guild allowed, he should rally others; his profile applies only against permitted targets, healing and buffs for others with normal values, no profile in fortresses **(recommendation)** · B) like Yin without a guild
18. **Aura:** A) 35 meters; ban only while the Light Bearer is dismounted, after 30 seconds of ban 30 seconds of immunity; protection; no damage amplification **(recommendation)** · B) 100 meters as imagined · C) additionally a stat boost for defenders
19. **Light zones:** A) guard belt from #40 without shadow run and shadow jumps **(recommendation)** · B) own, larger zones around every city · C) no zones
20. **Teleport:** A) sovereign 90 seconds from retreat areas, interruptible; other Thieves keep #39, 1 to 2 minutes as a proposal for the recall test in #101 **(recommendation)** · B) 1 to 2 minutes for all Thieves · C) 10 seconds like #39
21. **Alias:** A) in the mode title and stable job alias from #40 instead of the name, also in announcements **(recommendation)** · B) title above the name plus job alias · C) additionally a freely chosen alias with a name check
22. **Fortresses:** A) taboo in the mode until scope and date of the siege in #68 are decided **(recommendation)** · B) only in the siege window from #68 as a third party without conquest right · C) at any time
23. **Solo in the mode:** A) no group, no trade, no healing or buffs from or to players **(recommendation)** · B) group allowed
24. **Oath from #102:** A) no requirement for the title, because the oath restarts at level 0; throne trophies go on the list of possessions whose retention the owner decides in the oath decision, without doubling leaderboard claims **(recommendation)** · B) oath is mandatory
25. **Names:** A) "Shadow Sovereign" and "Light Bearer" stay working names until the naming round from #102 **(recommendation)** · B) fix now
26. **Shadow mount and #102:** A) the shadow mount counts as a form of shadow movement and stays allowed even under a renunciation of personal travel mounts **(recommendation, the owner's idea)** · B) no mount in the mode if #102 decides the renunciation · C) decide only after the playtest in #102
27. **Antidote without a Light Bearer:** A) Hunter ability with a 5-second ban and a 60-second cooldown **(recommendation)** · B) only the Light Bearer can ban
28. **Account rules:** A) candidacy, term and rest per account and for accounts connected via device or payment method; the owner decides data protection as a legal question **(recommendation)** · B) per account only, without device and payment matching · C) per character

### Red-team points that were resolved differently

- A11, shared daily cap for the karma reduction from all sources: not adopted, because it would weaken the karma penalty from #40 for all players; instead Yin path tier as a requirement, karma floor reachable solely through staged Yin deeds, and Shadow Renown independent of candidacy, so that griefing yields no head start.
- A4, Shadow Truce: adopted, but not for caravans and couriers of players connected to him, because otherwise he could grant friends protection from other Thieves.
- A8, profile only against consenting players: adopted for damage; health and speed are states that cannot be switched per target and therefore keep applying.
- A7, protection ends "as soon as the victim heals him": healing from others does not work on him in the mode; instead the protection ends when the victim heals or buffs a player who is in combat with him.
- A15, Light Bearer "in his own circle": the Light Bearer always stands in his own circle; read as the condition that the sovereign was standing in the Light Circle, so the Light Bearer fought at close range.
- A6, "unregistering after placement": clarified as unregistering in first place; additionally every loss of the title, the fall included, triggers the Shadow Rest, otherwise a fallen holder with the highest renown would get the title straight back.
- A3, channel switch without cooldown: adopted, but only while his channel is not full, because per #80 full channels accept no new assignments.
- A14, alternating strikes for the date: without a mayor a party for the defenders is missing; therefore the server strikes for them, each time the time with the lowest measured activity in the realm.
- A16, per-region cap: adopted with priority for players with job cargo or a contract, so that a crowd around him does not block a trade route.
- A16, maintenance never over a throne election: with immediate succession there is no fixed election date anymore; maintenance avoids announced attacks, and a succession during maintenance follows on restart.

## Standing and civil courage: karma for help, conduct and rescue

Status 10 December 2026. This is the owner's idea from chat, recorded as a proposal and not as a decision. It activates no package: no package in `governance/issues.json` mentions standing, thanks, a help channel or mentors. "Standing", "signal fire", "Wayfinder" and all tier and title names are working names until a naming round of their own, just as #102 keeps the names of the Yin and Yang paths open until discussion. Numbers marked "test value" are starting points for a playtest and live in a data asset. Mechanics from other games appear here only as observed precedents, never as a template. They come from the external research of this run, which names its sources; the author of this draft did not cross-read them. Whatever was already uncertain there, or is only the author's own estimate, is marked "(unverified)". Two red-team reviews are worked in (abuse; players, law and cost); what was resolved differently is listed at the end.

### The owner's idea (recorded)

**Help in chat**
- Someone asks a question in chat, another player answers it well. For that the answerer gets "an honor point or so", which could flow into the karma system.
- Trigger: the asker writes "bla bla bla, thanks" in chat. Or a simple "thanks" suffices, and everyone gets an honor point.
- The owner's own objection: that everyone gets an honor point would be "maybe silly".
- Instead of a separate honor value: how one behaves in chat could directly influence karma.

**Where it flows**
- Into the karma system. Or into a separate, external system that concerns the mayor election or the "player of the light": the Shadow Sovereign (Yin) and the ruler of light (Yang). In the previous section the Yang role has the working name "Light Bearer".
- The statistics should be listed.

**Conduct and help in the world**
- A player who is quite friendly to other players or helps them gets positive karma.
- A player who only watches others die gets minus points.
- No negative karma as long as the bystander is himself fighting mobs in PvE mob grinding or is in combat in PvP.
- No negative karma as long as a player nearby is only fighting mobs.
- Negative karma only, or a lot of negative karma, when that player dies and the other one watched.

**Rescue**
- If someone has mob aggro, is being attacked and is fighting, the helper gets few karma points.
- If he rescues the player shortly before death, he gets more karma points.
- The owner's own objection: this is hard to balance, because players could wait until others almost die. That would be abused.

**Level gap**
- A certain level difference should steer this: someone who has the end level or a high level and a certain gap to the player who was helped gets correspondingly fewer positive or negative karma points. Or no negative ones at all.

**The owner's position**
- How the karma system should be built is still unclear to the owner. The owner asks for ideas that we can implement.

### The owner's karma idea from a second message (recorded as an idea, not decided)

Later the same evening the owner described karma in more detail and, asked how to record it, chose to keep it as an idea rather than a decision.
- A PvP crime is an attack on a player outside the jobs. Job PvP (a Thief against a Trader on a run, a Hunter against a Thief) costs no karma, because the job is the consent; a player doing their job need not worry about karma.
- Forced PvP, for example against a player who levels in the same area and annoys someone, works only with a modifier key and a click (Alt or Ctrl and mouse click).
- The attacker is flagged only from the first damage the victim takes. The flag expires after a set time as long as the attacker attacks no further players.
- If the attacker kills the victim, the flag stays active longer.
- From a certain karma the flag becomes permanent, perhaps for everything below 0.

Suggested additions: self-defence and attacks on flagged players set no flag and cost no karma, otherwise baiting pays. Characters under level 30 cannot be force-attacked, or only at a very high karma cost. Killing much lower levels costs more karma. The way back from negative karma leads through time, PvE and quests, never through standing. Open: the threshold for the permanent flag, 0 as in the owner's idea or a small buffer below it.

How it fits the rule set below: rule 1 lowers deed karma only through deeds against non-consenting players, so job PvP is already free, and the karma table flags every value below 0. New would be the modifier-key attack, the flag from the first damage with its expiry, and the extension after a kill; they belong in the decision matrix of #40.

### Derivation from first principles

**Step 1: What karma is for in this game**
- `docs/game.md`: PK flag, EXP loss and possible item loss below a karma threshold are design goals; rules and values need playtests.
- #40 (MMO-G05-05) demands a decision matrix of attacker, victim and legitimate job opponent with verifiable safe areas, flag changes and EXP consequences for both sides, a threshold with permissible item losses for strongly negative karma, and a single settlement of cargo and item loss per death.
- In the Shadow Sovereign section karma additionally decides who is attackable by everyone (negative means flagged, the owner's idea), who can become Shadow Sovereign (lowest tier) and who can become Light Bearer (highest tier, plus a karma floor without an active job).
- So karma has teeth. Whoever moves it co-decides who may be attacked, who loses items and who gets an apex role. It is a server-side consequence axis for PvP deeds against players who have not consented.
- Information not found: a formula for karma gain, decay and recovery. #40 (estimate 12 to 21 hours) needs from this only the matrix, flag rules, threshold and item loss. Recovery, tiers above 0, the Light claim and the bridge belong in a package of their own after the decision on #102 (Rule 1).

**Step 2: What social standing is for**
1. *Reward cooperation,* above all among strangers. A newcomer who is helped is more likely to stay (estimate, unverified).
2. *A living world:* titles show who someone is, and NPCs recognize helpful players.
3. *A threshold for the Light Bearer:* whoever wants the Yang apex role should demonstrably have helped strangers in combat, not just fought. Whether standing also counts for mayor or king is decided by the design round on #68 (Rule 11).

- Standing needs no teeth; its reward is recognition. The external research supports this: according to a meta-analysis of 128 experiments, expected tangible rewards reduce voluntary engagement with a task (d -0.28 to -0.40), praise increases it (d +0.33). Paying for help with coins or power turns helpfulness into a job.
- Observed precedent: Overwatch introduced post-match endorsements. The publisher cites 40% fewer matches with disruptive behavior, measured as reports per match; group finding arrived at the same time, so the effect is not cleanly separated.
- Standing is not the faction reputation from `docs/content-research.md` (Grain Office, Market Guild, Court Merchants, Hunters' Lodge, Underworld). That comes from tasks; standing comes from other players.

**Step 3: What the server sees reliably and what it does not**

Reliably observable:
- Combat actions with encounter, source, target and actual effect: damage, effective healing, consumed shields, buff effect, cleanse, resurrection, interrupt, intercept. #25 (MMO-G03-04) demands exactly these events for the world boss in #54.
- Enemy aggro and threat lists (#25: the server controls spawn, aggro, attack, death and return). With this it also sees who pulled an enemy first.
- Health over time, deaths and their cause, level, job, flag, karma.
- Positions, distances and areas (city, gate and guard belt per #40), plus inputs. Inputs prove presence, not attention.
- Party, guild, friend list, contracts, cargo.
- Explicit UI actions such as a click on "Thank", "Accept answer" or "Signal fire".
- Metadata of chat messages: sender, channel, time, reply-to message.

Not observable:
- Whether a bystander saw the fight: camera, another window, open chat, pause.
- Whether he could have helped: cooldowns, potions, equipment, skill, own cargo.
- Intent: whether someone deliberately does not help or deliberately dies.
- Whether a chat answer was good, correct or friendly. "Thanks for nothing" contains "thanks".
- Whether a thanks between friends or alt accounts is sincere.

Consequence: rules may attach only to what is observable. Where a judgment is needed (was the answer good, was that friendly), a human judges: the asker with a click, or moderation after a report.

**Step 4: Why help and chat must not simply flow into PvP karma**
1. *Laundering.* A Thief kills uninvolved players, his karma falls, and twenty thanks from friends or alt accounts lift it again. The penalty from #40 would become a price paid with clicks. Observed precedents: in Lineage II karma from player kills is worked off by killing monsters. In EVE Online negative security status can be repaired with tradable tags; that the tags can be financed with real money is only claimed by players (unverified). Both make guilt payable.
   - Time can launder too: if a Thief sits out the recovery from the negative with a macro in a safe place, he pays the penalty in macro time. Observed precedent: in Ultima Online players sat out murder counts online (unverified). That is why recovery counts only while attackable (Rule 1).
2. *Prepayment.* If help raises karma above zero, positive karma becomes a cushion. Whoever helps his way to 500 points can kill several times without turning negative and thereby flagged. Help would prefinance deeds.
3. *Race for the Light Bearer.* The Light Bearer needs the top karma tier. If karma comes from thanks, thanks rings decide the claim.
4. *Shortcut to Shadow Sovereign.* If bad chat behavior lowers karma, insulting becomes a step on the Yin path to the karma floor. That rewards exactly the behavior the owner wants to prevent.
5. *Vigilantism by text.* Negative karma makes a player attackable by everyone. If chat behavior lowers karma, an insult releases the player for PvP. That would be an automatic sanction from a text evaluation (Step 8).
6. *Treadmill on the Yin path.* If all karma recovers over time, a Shadow Sovereign candidate drops out of the lowest tier after about 30 active hours (from -1,000 at +10 per hour, Rule 1). He would have to keep topping up, with repeated path deeds or by killing uninvolved players. The second contradicts #102 ("progress must also be achievable without raids on uninvolved players") and the Shadow Sovereign section (Rule 12, no compulsion to grief). That is why only deed karma recovers, not path karma (Rule 1).

Three designs:

| Design | How | Strength | Weakness |
|---|---|---|---|
| A) One axis with caps | Help and chat move karma, capped per week | one number, easy to explain | laundering and cushion remain, only slower; chat behavior moves flags |
| B) Two separate axes | Karma only from PvP deeds and the deeds of #102; standing only from help and thanks | clean, no cross-abuse | the owner's idea "help gives positive karma" is dropped |
| C) Two axes with a narrow bridge | like B; in addition measured combat help (never thanks, never chat) raises karma as a separate bridge share: only from 0, only for help to experienced accounts, with weekly cap and probation period; every deed against non-consenting players erases the share first | help also counts for karma, without laundering and without a cushion | one more rule; comes only after the first version |

Recommendation: C, but not in the first version, rather in the karma package after #40 and #102. Two things work together against the cushion: the bridge share never pays for a deed, and a proposal for #40 flags every deed against non-consenting players immediately, regardless of karma standing (Rule 8).

**Step 5: Why a penalty for watching is risky**

The owner's exceptions (the bystander is fighting himself; the other is only fighting) are right but not enough. The server would additionally have to distinguish:
1. *Absent or distracted:* it does not see this (Step 3).
2. *Level too low:* a level 12 player does not turn a level 50 fight and dies with him.
3. *Duty:* a Trader with cargo or a Hunter in an escort contract should not stop. A stop can cost cargo (#37 to #41).
4. *Enmity:* a Thief next to a dying Hunter, a flagged player who dies.
5. *Weapon:* players can deliberately die next to someone to give him minus points. Observed precedent: in Black Desert victims are deliberately killed again and again to push the opponent into negative karma ("karma bombing").
6. *Brief:* `docs/game.md` wants a PvE player to see a caravan and keep playing independently. A duty to help contradicts that.
7. *Appeals:* a very small team cannot review appeals against such deductions often.
8. *Surveillance:* a minus would have to record inputs and positions of bystanders just to punish them. That contradicts data minimization, and PvE players feel watched.

What replaces the penalty: a *signal fire* that the player in distress lights himself and that only players nearby see who may see him anyway (Rule 4). Helping earns standing, ignoring costs nothing. Added to that are the thanks of the rescued and the life-saver statistic. Social pressure arises because help becomes visible, not because non-help is punished. If the owner wants some feedback anyway, Rule 4 names a private counter without point loss (open question 5, B). The owner's karma minus remains as option C for decision.

**Step 6: Why a rescue bonus rewards waiting and how to prevent it**

Worked example with a naive rule: help below 25% health gives 5 points, other help gives 1 point.
- You help early at 80% health, the other never falls below 25%: 1 point.
- You wait until 20% and then help: 5 points, if it works.

Waiting yields five times as much. Every rule that hangs on the health level at entry has this flaw, wherever the threshold lies. The same holds for a window that begins only with the first helper: whoever comes last has the largest share in it. Observed precedent for a reward loop: Warzone 2.0 gave XP for reviving; players knocked enemies down, revived them and shot them again (December 2022).

The way out has four parts:
1. *Danger measures the encounter, not the health level.* The danger window begins with the start of the distressed player's combat, not with the first helper. The server rates the enemies of the first 10 seconds: enemy type from the seven encounter types of #24 and level gap. If the encounter is threatening and he survives, there is a fixed rescue pot. Waiting does not change the pot but raises the risk that he dies, and then there is no pot.
2. *The pot is divided by contribution over the whole window,* not by last hit or last heal. Because the window begins with the start of combat, every second waited is missed contribution. This is the principle of the contribution meter for the world boss (#54, #100): effective help counts, overheal and the last hit establish no claim.
3. *Watching despite free hands costs.* The server remembers from when an unconnected player was nearby, not in combat and with inputs. Whoever watches like this for longer than 10 seconds gets only half the pot share. Whoever watches for longer than 20 seconds and intervenes only below 25% health gets only assistance.
4. *The rescue shortly before death stays visible but without an automatic bonus.* The server detects a heal, a shield or an intercept without which the next hit would have been lethal, and reports it as a life save separately, just as #100 wants to report "real life save" separately. The bonus is awarded by the rescued: he receives a one-click prompt "Thank?". This applies only to those who rushed to help; whoever stood idly by for a long time gets neither life save nor prompt.

With these rules the example looks like this: whoever helps early alone gets assistance and the whole pot, so 5 SP. Whoever watches for longer than 20 seconds and intervenes at 20% gets 1 SP and no thank prompt. Waiting is strictly worse. That is the owner's "more for rescuing": whoever rushes over and rescues keeps getting more.

In addition: whoever pulled the enemies onto the distressed player himself gets nothing for this window. Whoever pulls them onto a stranger so that another rescues him makes the pot worthless and is logged (foreign pull, Rule 2). The threat lists show both.

**Step 7: How to stop farming**

Every brake closes a different gap; none suffices alone.

| Brake | Closes |
|---|---|
| Level gap (the owner's idea); beyond 10 levels only after a signal fire | high-level players who effortlessly "rescue" newcomers |
| Connectedness from the game: guild, alliance and friend list in 90 days, party in 24 hours, Companion pair, running escort contract, shared presence | friends, shadow guilds, escorts with double pay, poorly disguised alt accounts |
| "Persons" are connectedness clusters, not accounts | many alt accounts of one player |
| Provisional hold until a new account is 30 days old, has 20 active hours and level 20; combat help to accounts under 50 hours only in the newcomer track | fresh alt accounts |
| Diminishing return per pair, reciprocity, dense network | two strangers who collude; thanks rings |
| Daily and weekly caps per helper, giver and recipient | mass thanks, bots, constant collecting |
| At most half of a tier from thanks and answers | pure thanks rings |
| Reversal after a ban | bought "standing boosting", bot accounts |
| Decay over the last 90 play days | farmed once, on top forever |
| Only PvE and conversation contexts, no PvP rescues; world boss and fortress excluded | staged raids by friendly Thieves; mere presence at the boss |

- Example without device matching (test values): a ring for the highest standing tier (200 SP from 40 persons) needs at least 20 persons from combat help, each an own, inconspicuous account with 50 active hours, and up to 20 persons from thanks, each at least 30 days old, with 20 active hours and level 20. That is about 1,400 played alt-account hours. The weekly caps (30 SP from combat help, 15 SP from thanks, 45 SP together) stretch it to at least 5 weeks. If an account is exposed as an alt account after human review, the server books everything back. The gain is a title and a cosmetic, no power and no coins.
- Observed precedents: Final Fantasy XIV lets only players outside one's own fixed group be commended after a dungeon. Stack Overflow reverses serial votes with a daily script; voting rings exist there anyway, and the best detection in one study reaches F1 0.80.
- Public leaderboards make this worse: according to a study from 2013 users change their behavior shortly before a badge threshold; a later study finds that only 5 to 30% react at all. Hence tiers and random selection instead of rank (Rule 10).

**Step 8: Chat: no text evaluation, but protection and moderation**
1. *Text evaluation is unreliable, especially in our three languages.* According to the external research the Perspective API systematically rates German texts as more toxic, independent of content. In the Polish competition PolEval 2019 the best F1 for harmful tweets was 58.6. Player jargon needs its own training data. Irony such as "thanks for nothing" is not recognized by a keyword filter (estimate, unverified).
2. *Legally difficult.*
   - GDPR Art. 22 prohibits exclusively automated decisions with legal or similarly significant effect; after the CJEU ruling C-634/21 even an automatic score on which the later decision decisively rests counts. Whether a karma deduction that triggers PvP release and item loss is "similarly significant" is unverified.
   - DSA: Art. 19(1) exempts online platforms that are small or micro enterprises from the whole of Section 3, except Art. 24(3) (verified). Section 3 contains, among others, the complaint route of Art. 20 and the protection against misuse of Art. 23; that it extends to Art. 28 is unverified. Art. 16 (notice route for any person or entity, including non-players) and Art. 17 (statement of reasons including whether automated means were involved) apply, by contrast, to every hosting service regardless of size (unverified).
   - Whether a game chat makes the service a hosting service or an online platform is disputed. Art. 3(i) exempts only "minor and purely ancillary features" from platform status; that decides whether it is a platform, not whether it is a hosting service (classification unverified). Information not found: the operating company and its size. The owner decides this as a legal question (open question 23).
3. *Data-minimizing.* Standing needs only events, no text. Text is stored only by a short moderation buffer as evidence for reports, never for standing (Rule 13).
4. *Contact with minors.* `docs/content-research.md` recommends USK/PEGI 16 as the target rating (F20); minors are therefore to be expected. Section 10b(3) JuSchG expressly counts "risks from communication and contact functions" among the criteria of age rating (verified). The legal overview in `docs/content-research.md` (Section 7, point 2) so far names only purchase, gambling and excess mechanics; this should be added on adoption. The current version of Section 24a JuSchG (since 14 May 2024) implements Art. 28(1) DSA and names as precaution, for example, defaults that limit communication to a self-chosen circle (para. 2 no. 6, verified). That is why the help channel, whispers from strangers and the public display are off by default here (Rules 6 and 10).

What carries instead:
- an explicit thank action to exactly one person, like accepting an answer on Stack Overflow;
- a help channel with "Question" and "Accept answer";
- a voluntary Wayfinder role for experienced players, approved by humans.
- A typed "thanks" may at most offer a one-click prompt in the own client. The server learns only the click.
- Observed precedent: in 2024 Riot found that players honored good play rather than good behavior in Honor. That is why our thanks carries a tag: "helped" or "friendly".

**Step 9: Conclusion**

The owner's intent holds (help and good conduct should count, watching should not be indifferent) if six boundaries hold:
1. *Two axes.* Karma stays the PvP consequence axis; standing is the social axis without combat effect. Only measured combat help may raise karma, only in a narrow band, and this band never pays for a deed.
2. *Only the observable counts.* Combat events and clicks, never chat text, never presumed intent.
3. *Reward instead of punish.* Signal fire and thanks instead of a bystander penalty; sanctions for chat behavior are imposed only by humans.
4. *Contribution instead of timing.* A rescue is measured by the encounter from the start of combat and by contribution over the whole window.
5. *Recognition instead of goods.* Titles, tiers, cosmetics and NPC reactions; never coins, XP or combat values.
6. *Protected by default.* Help channel, whispers from strangers to new accounts and the public display are off until one switches them on oneself.

### Proposal: buildable rule set

Which rules belong in the first version and which come later is stated under "Earliest gate". The rules describe the target picture so that the abuse limits are already fixed when a building block is added.

**1. Two axes: karma and standing**
- *Karma* stays the axis from #40. Sketch, all ranges test values; the limits apply to the value in hundredths, so every value below 0 is flagged. Of this, #40 includes only the matrix, flag rules, threshold and item loss; the penalty per deed is decided by #40. Tiers above 0, the Light claim, the shares and the bridge belong in a package of their own after the decision on #102.

| Karma tier (working name) | Range | Effect |
|---|---|---|
| Notorious | -1,000 to -700 | PK-flagged, warning, item-loss threshold per #40, Shadow Sovereign claim |
| Outlawed | -699 to -1 | PK-flagged, attackable by everyone (the owner's idea) |
| Blameless | 0 to 299 | start at 0 |
| Righteous | 300 to 799 | display only |
| Light | 800 to 1,000 | Light Bearer claim |

  - *Three shares* (proposal for #102 and the karma package). Displayed karma, flag, tiers and claims read the sum, limited to -1,000 to 1,000. Only the player himself sees the shares, in the standing book.
    - *Deed karma:* falls through deeds against non-consenting players per the matrix from #40 and through NPC kills up to their daily cap (Shadow Sovereign section, Rule 12). It recovers with time, but never above 0.
    - *Path karma:* comes from the staged deeds of the Yin and Yang paths (#102), including the atonement deeds. It does not recover with time and changes only through path deeds; a deed against non-consenting players does not hit it, it hits the deed share and the bridge share (open question 10). That way a Yin candidate stays in the lowest tier without topping up (Step 4, point 6).
    - *Bridge share:* comes only from combat help (Rule 8), is never negative and breaks at every deed.
  - *Recovery:* +10 deed karma per recovery hour (test value), until deed karma reaches 0. A recovery hour counts only:
    - in the open world outside city, gate, guard belt and hideout;
    - with visible flag and attackable;
    - as an active hour per Rule 7;
    - at most 4 recovery hours (+40) per calendar day (test value).
    So whoever launders is hunted the whole time, and from -700 it takes at least 18 days. If the sum is not negative despite negative deed karma, for example through positive path karma, the flag is missing; then the recovery hour counts without the flag condition, otherwise deed karma would stay in the minus forever. Never do thanks, chat, help or money raise deed karma. Observed precedent: in Ultima Online a murder count decays every 40 hours of play time.
  - From 0, karma rises through good deeds and protective deeds of the Yang path (#102, path karma) and through the bridge (Rule 8).
- *Standing* is new: standing points (SP), only from help and thanks (Rules 2 to 6). Booked in hundredths (1 SP = 100 units), rounded down per booking and displayed as an integer; karma likewise. It applies per account in the realm, because the limits against collusion are computed per account. It is displayed at most on one character that the player chooses (Rule 10).
- *Two tracks:*
  - The *SP track* counts for tiers, titles and thresholds.
  - The *newcomer track* counts help to accounts under 50 active hours (test value): without level-gap reduction, at most 1 event per helper per day and 1 per newcomer per day. It leads only to a title of its own (working name "Trailblazer", after 20 events to 20 different persons, test values) and opens no threshold. Help to such accounts does not count in the SP track and not for the bridge. So newcomer help counts in full but is worthless for farmers.
- *Tiers* over the last 90 play days, that is calendar days with at least one active hour (test values). A break freezes the standing; staying away costs no status:

| Standing tier (working name) | Condition in 90 play days | Opens |
|---|---|---|
| I Helpful | at least 20 SP from at least 5 different persons | title, first cosmetic |
| II Reliable | 80 SP from 15 persons | title, application for the Wayfinder role, honor board; reached from combat help alone, threshold for the Light Bearer (Rule 11) |
| III Exemplar | 200 SP from 40 persons | title, cosmetic, special NPC reactions |

  - *Persons* are connectedness clusters (Rule 7), not accounts. Accounts connected with each other count together as one person. What is counted is from whom a thanks came or whom one helped in combat.
  - At most half of the SP and persons of a tier comes from thanks and accepted answers.
  - A *lifetime* counter sums all SP for the own standing book. Unlocked cosmetics stay permanently, just as reputation in `docs/content-research.md` is permanent; the only exception is reversal after a ban (Rule 7). Displayed tier and titles with a tier reference apply only as long as the tier is currently reached. The server checks thresholds at fixed points in time (Rule 11).
  - Standing never becomes negative. It falls only because old points drop out of the window or are reversed after a ban (Rule 7); after a confirmed chat sanction it is dormant (Rule 9).
  - Reason for play days instead of calendar days: according to `docs/content-research.md` PEGI has since June 2026 rated games in which staying away costs reward or status as PEGI 12; the USK lists penalties for not playing under "pressure to play a lot".
- *Server events:* `KarmaChanged` (with share and reason code: deed, NPC kill, path deed, recovery, bridge, bridge break), `StandingPending` (provisional hold), `StandingGranted`, `StandingTierChanged` (working names), `StandingReversed`, each booked with a booking key; as input for recovery `ActiveHourCredited` with zone and flag state (Rule 7).

**2. Danger window: assistance and rescue in PvE**
- *Applies to* fights against monsters and NPC bandits, not to PvP (Rule 12).
- *Does not apply to* encounters with their own contribution meter (world boss per #54, Unique) and to fortress battles. Their reward comes from the contribution meter. At most one window per encounter counts per helper.
- *Opening:* for each fight the server remembers only the start of the distressed player's combat (first entry on a threat list) and the danger value of the enemies from the first 10 seconds. A danger window arises only if this value is threatening or the distressed player lights a signal fire (Rule 4). It always begins with the start of combat, independent of helpers. Routine fights open no window.
- *Closing:* no enemy has him on its list for 8 seconds, he dies, or 180 seconds are over (test values). If he takes PvP damage in the window, it closes immediately without a rescue pot; assistance is given only for the contribution up to then. Otherwise healing against the damage of a friendly Thief would count as PvE help (Rule 12).
- *Contribution* is measured by the same principle as the contribution meter for the world boss (#54, #100), on the events from #25:
  - damage to enemies that attack him;
  - effective healing without overheal and consumed shields on him;
  - intercepted damage and threat drawn onto oneself;
  - interrupts and control of these enemies;
  - cleanse. A resurrection is no contribution in the window, because death closes the window; it counts separately (below).
  - Evaluation happens at closing. For this the server uses the contribution record per enemy that #25 needs anyway for loot eligibility, and a counter for healing and shields per distressed player. There is no event stream of its own per player pair.
- *Eligible* is a helper with at least 10% of the total effective contribution in the window, that of the distressed player included (test value).
- *Danger value,* determined from the enemies of the first 10 seconds: the sum over all attacking enemies of base weight times level factor.
  - Base weights (test values): Normal 1, Party 2, Champion 3, Giant 5, Party Champion 6, Party Giant 10, Unique 10 (only for a Unique without its own contribution meter).
  - Level factor: 1 + 0.1 x (enemy level - level of the distressed player), limited to 0.5 to 2.0.
  - Enemies added later raise the value only if the distressed player pulled them himself. It never falls. From 3.0 the encounter is *threatening* (test value).
  - *Foreign pull:* an attacking enemy on whose threat list another player than the distressed one stood in the 60 seconds before its attack counts as 0.
- *Availability:* as long as a window is open, the server remembers for every unconnected player within 40 meters from when he was there, not in combat and with inputs. Measured from the opening of the window, for a signal fire from the lighting.
  - If he was available for longer than 10 seconds before his first contribution, he gets half of his pot share.
  - If he was available for longer than 20 seconds and contributed only when the distressed player was below 25% health, he gets only assistance (test values).
  - This distance query runs only for open windows, so rarely.
- *Reward* (before level gap and limits):
  - *Assistance:* every eligible player gets 1 SP, even if the distressed player dies. The attempt counts.
  - *Rescue:* if the encounter was threatening (in the first version: every signal-fire window) and the distressed player survives, a pot of 4 SP is added (test value), divided by contribution share of the eligible and reduced by availability. A single rescuer thus gets 5 SP, two equally strong helpers 3 each. That is the owner's "little for helping, more for rescuing" without waiting paying off.
  - No pot, only assistance, is given if at least half of the danger value before zeroing comes from foreign pull (in the first version: at least half of the attacking enemies), or if the strongest eligible helper at closing stands more than 10 levels above all attacking enemies.
  - *Life save:* a heal, a shield, an intercept or a control without which a hit within the next 3 seconds would have killed him (counter-calculation on the damage log) is reported by the server as a life save. This applies only if the rescuer was available for at most 10 seconds before the distressed player fell below 50% health; so he came running or was busy himself. Then it appears in the statistics of both players, and the rescued gets the prompt "Thank?". Otherwise it stands as assistance in the statistics, without prompt. There is no automatic extra point; the thanks counts per Rule 5. With a foreign pull there is no life save.
- *Reviving strangers:* if an unconnected player revives another within 5 minutes after his death in PvE (test value), he gets assistance (1 SP), with level gap, limits, provisional hold and exclusions as in a window; Dragger and Perpetrator refer to the fight in which the other died. One revive counts per death. It is at the same time context for the thanks (Rule 5).
- *Provisional hold after the window:* SP, bridge karma and thanks from a window stay provisionally held for 30 minutes (test value). If the helper or an account connected to him damages the distressed player, his pack animal or his caravan in this time, they lapse, as a counter-booking with the same key.
- *Exclusions,* each no reward in this window:
  - *Dragger:* an attacking enemy had the helper on its threat list in the 30 seconds before its attack on the distressed player or had been hit by him before.
  - *Perpetrator:* the helper or an account connected to him damaged the distressed player, his pack animal or his caravan in the last 30 minutes.
  - *Connected* per Rule 7, also via a running escort contract.
  - *Shadow Sovereign in mode* (Rule 12).
- *Pull originator:* whoever triggered a foreign pull first is logged. Three pulls in 24 hours in which an unconnected player dies go to human review; nothing happens automatically.
- *Loot:* help never takes experience, loot or quest progress from the distressed player for enemies he attacked first. This is a requirement on #25 and #142.
- *Server events:* as inputs in memory only `CombatAction` with encounter, source, target and effect (#25), `ThreatListChanged`, `HealthChanged`, `Death`, `EncounterReset`, `FlareFired`; as booking `HelpWindowClosed` with window ID, contribution shares, danger value, outcome, availability of the eligible helpers only, and life saves, only if there is an eligible helper; `ReviveCredited` for reviving strangers; in addition `PullerLogged`. The availability of players who do not intervene never leaves memory.

**3. Level gap**

Δ is the level of the helper minus the level of the helped (test values):

| Δ | Standing (SP track) | Karma via the bridge |
|---|---|---|
| up to 5, also negative | 100% | 100% |
| 6 to 10 | 75% | 50% |
| 11 to 20 | 50%, only after a signal fire | 0% |
| over 20 | 25%, only after a signal fire | 0% |

- With a gap over 10 there is standing only if the distressed player lit a signal fire, that is asked for help. From such help at most 3 SP per day come (test value). This applies in the newcomer track too: there is no reduction there, but without a signal fire help with Δ over 10 does not count. That way high-level players do not take enemies from newcomers, and requested help for newcomers keeps counting.
- Standing keeps a floor of 25%, because help for newcomers is exactly what we want. Abuse by high-level players with alt accounts is slowed by Rule 7, the provisional hold and the newcomer track.
- Karma falls to zero at a large gap, because an effortless rescue should not move a PvP consequence axis.
- For thanks and answers no level gap applies: knowledge does not depend on level.
- The owner's variant "no negative karma at all for high-level players" is moot as long as there is no minus (open question 5). If the owner chooses option C, it applies there: more than 10 levels above the victim, no minus.
- *Server events:* the levels of helper and helped, recorded at closing in `HelpWindowClosed` and in `ReviveCredited`; `FlareFired` for the condition over 10 levels; the daily cap for it is counted by the server via `StandingGranted` with its own reason code.

**4. Signal fire instead of bystander penalty**
- *Lighting:* whoever is in PvE combat (an enemy has him on its threat list, no PvP damage for 30 seconds) can light a signal fire if his encounter is threatening or his health is below 40%; in the first version without danger value only below 40% health. Cooldown 5 minutes (test values). Not in city, gate and guard belt.
- *Suggestion in the client:* the server itself tells the distressed player when his encounter is threatening; only then does the client suggest the fire with a key. In the first version without danger value there is no suggestion, only the key and a note in the tutorial. That way no permanent fire burns in Huayin.
- *Recipients:* players within 60 meters who are not in combat and who see the lighter at that moment anyway after the relevance check from #44.
  - Never active Thieves, as long as the lighter carries job cargo or is in an escort contract. For these cases the call for help from #38 replaces the fire; it goes only to Hunters. That way the fire reveals to no Thief a position and weakness that his scroll does not show (`CLAUDE.md`, Rule 2).
  - Never the Shadow Sovereign in mode. He cannot help anyway (Rule 12), and the fire would show him weakened victims.
  - Every recipient gets sign and sound at most once per 60 seconds.
  - Recipients can mute the signal fires of a player, and sign and sound can be switched off entirely in the options (Rule 10).
- *Effect:* the recipients see for 60 seconds a sign at the lighting spot and hear a short call (test values). The sign stays in place, does not follow the player and appears on no map. That way #44 (no live tracking) stays untouched, and the sign is equally readable on Low and High. The server shows flag and alias as always.
- *Reward:* the signal fire opens the danger window (Rule 2). "Signal fire answered" counts in the statistics.
- *Ignoring* costs nothing (recommendation, open question 5, A).
- *Variant B, if the owner wants feedback:* a private counter "signal fire seen, not answered" that only the bystander himself sees. It counts only fires whose lighter died afterwards, and comes solely from the recipient list of the fire. No point loss, never public, no input signs of life and no position probes. Because nothing is lost, it is useless as a weapon.
- *Option C* (the owner's karma minus) remains for decision; the reasons against are in Step 5.
- *Server events:* `FlareFired`, `FlareShown` only as a counter per recipient, `FlareAnswered`.
- *Test case:* an active Thief 60 meters from a lighter with job cargo receives no `FlareShown`.

**5. Thank action**
- *Who to whom:* every player to every other with whom he had a verifiable contact in the last 15 minutes (test value). Not to oneself, not to the Shadow Sovereign in mode. To connected accounts (Rule 7) the thanks arrives but does not count; that way no rejection reveals that the server recognized a hidden connection.
- *Verifiable contact* is only:
  - a message with a reply reference to a message of the other;
  - a whisper exchange with at least two messages per side;
  - the same danger window or a revive;
  - trade or a fulfilled contract.
  - Mere order in the channel does not count. Message IDs and times are checked, no text.
- *Where:* right click on a name in chat or world, the combat overview after a danger window, after trade, escort, contract or revive, the prompt after a life save. On request the character plays a short thank gesture from the emote catalog (#146).
- *Tag:* "helped" or "friendly". The thanks with "friendly" is the only way in which chat behavior counts positively.
- *Value:* 1 SP times pair weight (Rule 7). Thanks from new accounts stays provisionally held (Rule 7).
- *Reciprocity:* if B counting-ly thanked A or accepted an answer from A in the last 30 days, a thanks or acceptance from A to B does not count. The thanks arrives, only without points. Real thanks mostly goes in one direction.
- *Dense network:* if more than half of the thankers of an account also thanked each other in 90 days, their thanks counts at 0.25 (test values). This is a counting rule published in advance, not a sanction; anything further only after human review.
- *Limits:* per giver 5 counting thanks per day; per recipient at most 15 SP per week from thanks and answers (test values). Beyond that the thanks keeps arriving, only without points.
- This resolves the owner's objection: a "thanks" to the room brings no one a point, because a thanks goes to exactly one person and is limited.
- *What the recipient sees:* "<name> thanks you (helped)". If the giver currently shows a job alias (active Thief, Sovereign in mode), the alias appears there. The giver can thank anonymously; then it reads "Someone thanks you". No score appears with the thanks: the recognition is the thanks itself; the points work in the background for the tiers.
- *Typed "thanks":* if an own chat message contains a thanks word from a localized list (English, German, Polish, for example "thanks", "thx", "danke", "dzięki"), the own client shows a one-click prompt with up to three players from the context. The server gets only the click. Irony does no harm, because nobody gets points unasked. At most one thanks prompt per 10 minutes, can be switched off (Rule 10).
- *Server events:* `ThankSubmitted` (giver, recipient, context ID, tag, anonymous), `ChatMessageMeta` (message ID, channel, sender, time, reply-to; memory only), as further contexts `HelpWindowClosed`, `ReviveCredited`, `TradeCompleted` and `ContractCompleted`.

**6. Help channel and Wayfinder**
- *Help channel:* realm-wide across all channels (#80), selectable per language (English, German, Polish).
  - Never automatic: at first login a tab with "Join" by click appears, without preselection.
  - A language channel exists only once a moderator is named for that language. The Polish interface exists even without a Polish channel.
  - Slow mode with one message per 10 seconds, no links, a report button on every message. Observed precedent: World of Warcraft has a newcomer chat with guides; newcomers leave it from a certain level or play time.
- *Whispering:* whispers from non-friends to accounts in the first 50 active hours are off by default and can be switched on by oneself (test value).
- *Question and answer:* an own message can be marked as a question, at most 5 open questions per day. Within 30 minutes the asker can accept exactly one answer that was written as a reply to his question (test values). The accepted answer gives 2 SP and counts for limits, pair weight, reciprocity and provisional hold like a thanks. That is the owner's "question answered well": the asker judges, not the server. Observed precedent: Stack Overflow awards 15 points for accepting an answer, outside the daily limit from votes.
- *Wayfinder* (working name of the mentor role), voluntary:
  - The role is obtained only on application and after approval by a human of moderation, at most 20 per language (test value). Prerequisite: standing tier II, level 30, 100 active hours and no confirmed chat sanction in the last 90 play days (test values).
  - Visible only in the help channel as a small text tag; never in whispers, no crown, no world symbol. Observed precedent: in Final Fantasy XIV players describe the mentor crown as a status symbol and complain about cliques (forum voices, unverified).
  - No duties, no shifts, no quotas, no pay. Observed precedent: AOL let about 14,000 volunteers work with training and shift sheets; a class action for wages ended in 2010 with a settlement (according to Wikipedia, partly without citation, unverified).
  - During absence the role is dormant and hidden and does not count against the maximum. On return it revives without new qualification as soon as a slot is free. It ends only through resignation or a decision of moderation (Rule 9).
- *Companion:* only after the lawyer review "age verification, parental consent and GDPR" (`docs/content-research.md`, Section 7, checklist point 3).
  - A newcomer can choose a Wayfinder as a pair for 20 active hours; both must be unconnected beforehand. This is the mentor pair from `docs/content-research.md`, also for the pair bonus in the summit run.
  - The pair opens no private channel and no tracking. The newcomer can end it at any time without reason and report while doing so.
  - Within the pair help gives no standing, because both count as connected.
  - The Companion mark exists only if the newcomer reaches level 30, not when the time expires. Both must have spent at least 5 hours within 50 meters, and the newcomer's account must be booked per the provisional hold rule.
  - One pair at a time per Wayfinder and at most one completed pair per 14 days (test values).
- *Server events:* `ChatMessageMeta`, `HelpChannelJoined`, `WhisperPreferenceChanged`, `QuestionMarked`, `AnswerAccepted`, `MentorRoleChanged`, `MentorPairOpened`, `MentorPairClosed`, `LevelChanged` (level 30 of the newcomer), the pair counter of shared presence (Rule 7), `ReportFiled`.

**7. Limits against farming (for all rules)**
- *One function:* the server answers "connected?" with exactly one function `IsConnected(a, b, context)`. Contexts are, for example, "standing", "PvP reward" (cross-cutting rule from `docs/content-research.md`) and "throne" (Shadow Sovereign section). Per context, features and decay table stand in the data asset. The Shadow Sovereign section should refer to the same function.
- *Connected in the standing context* (test values):
  - shared guild, shared alliance (#143) or friend list in the last 90 days; leaving dissolves the connection only after 90 days;
  - shared party in the last 24 hours;
  - a Companion pair;
  - a running escort contract between the parties, only for danger windows and only until contract end; thanks after a fulfilled contract stays allowed;
  - shared presence: in 14 days more than 5 hours simultaneously within 50 meters outside cities, or logged in and out at least three times within 60 seconds.
  - Standing uses only data from the game. It does not match device, payment method or IP address (open question 14); that stays reserved for the throne and an election, where the stakes justify it.
  - The 90 days deliberately deviate from the 30 days of the cross-cutting rule, because otherwise a shadow guild counts again after 30 days. A false connection, for example between regulars of a grind spot, costs only SP, never a sanction.
- *Person:* a connectedness cluster. Accounts connected with each other count as one person (Rule 1).
- *Active hour:* only time with server-verified activity, that is at least 300 meters of movement or a combat, gathering or delivery action per 10 minutes (test value). From G09 bot detection is added, which according to `docs/content-research.md` is permanent work. The same check applies to provisional hold, newcomer track, Wayfinder and karma recovery.
- *Provisional hold:* an account with fewer than 20 active hours or younger than 30 days can trigger, as thanker, accepter or helped, SP, person credit and newcomer-track events. These stay provisionally held. They are booked only when the account within 60 days is at least 30 days old, has reached 20 active hours and level 20 and is not banned; otherwise they lapse (test values). Real newcomers usually keep playing, so their thanks counts later (estimate, unverified). Alt accounts must actually be played for this.
- *Pair weight:* per pair (helper and helped, giver and recipient, counted together) at most one event per 24 hours counts. Within 7 days they count at 1.0, then 0.5, then 0.25, afterwards 0 (test values).
- *Reciprocity and dense network:* Rule 5.
- *Caps* (test values):
  - per helper at most 8 SP per day and 30 SP per week from combat help;
  - at most 3 SP per day from help with Δ over 10 (Rule 3);
  - per recipient 15 SP per week from thanks and answers;
  - per giver 5 counting thanks per day.
  - Rounding is done per booking in hundredths; tests check rounding at the caps.
- *Diversity:* tiers demand different persons, at most half from thanks (Rule 1).
- *Decay:* tiers apply over the last 90 play days.
- *Reversal:* if an account is banned after human review for bots, multi-accounts or account trading, the server cancels all SP, person credits and all bridge karma that it received or procured for others in the last 90 days. This runs via the booking keys as an idempotent counter-booking. Tiers are recomputed; cosmetics from cancelled tiers expire. Whoever buys boosting loses his gain.
- *Review:* a suspicion of collusion leads to human review, never to automatic removal. Reports never trigger anything automatically (`docs/content-research.md`).
- *Server events:* as inputs `GuildMembershipChanged`, `AllianceMembershipChanged` (#143), `FriendListChanged`, `PartyMembershipChanged`, `EscortContractChanged` (#38), `MentorPairOpened` and `MentorPairClosed`, `SessionStarted` and `SessionEnded` (login and logout), `CoPresenceSampled` (pair counter of shared presence), `ActiveHourCredited` (activity check) and `AccountSanctioned` (ban after human review, trigger of the reversal); as bookings `StandingPending`, `StandingGranted` (release of a provisional hold with the same key) and `StandingReversed`.

**8. Karma bridge** (in the karma package after #40 and #102, not in the first version)
- Only combat help from Rule 2 raises karma, never thanks, answer or chat.
- Only if the helper's karma is at least 0. The bridge does not lead out of the minus.
- Only for help to accounts with at least 50 active hours, and per helped cluster at most one bridge event in 30 days (test values).
- *Probation period:* for 7 days after every karma loss through a deed against non-consenting players the bridge is closed (test value). A deed thus cannot be helped away immediately.
- *Value:* assistance +2, a rescue +5 karma in total (test values), times level gap (Rule 3) and pair weight. At most +30 karma per week via the bridge. From 0 to the Light tier (800) help alone would thus need at least 27 weeks; the main way up stays the Yang deeds from #102.
- *Fragile:* bridge karma is kept as a bridge share of its own (Rule 1). Every deed against non-consenting players first sets the entire bridge share to 0; afterwards the penalty from #40 acts on the remaining karma. Help keeps raising toward Light, as the owner wants, but never pays for a deed. Path karma is not hit by a deed per Rule 1; whether #102 wants this differently for the Yang path, the owner decides with open question 10.
- *Proposal for #40, so that karma does not become a cushion:* every deed against non-consenting players flags immediately for a fixed time, regardless of karma standing. Positive karma thus does not protect from the flag.
- Bridge karma stays provisionally held for 30 minutes per Rule 2.
- With frozen karma (Shadow Sovereign in office) the bridge is closed.
- *Server events:* `HelpWindowClosed`, `KarmaChanged` with reason code `help_bridge` and share, the deed event from #40.

**9. Chat behavior and moderation**
- *No karma from chat,* neither plus nor minus (Step 4).
- *Positive:* conduct counts only through the thanks with the tag "friendly" (Rule 5).
- *Negative:* it counts only through a moderation decision confirmed by humans after a report. #82 (MMO-G11-05) demands clear responsibilities for report, review, decision and appeal.
  - Consequence for standing: it is *dormant* for 30 days, on repetition 90 days (test values). Tier and title are not displayed, thresholds count as not met, and no SP are added. Existing SP are not deleted.
  - The dormancy begins only after the appeal period has expired or after the appeal decision. Only chat measures (warning, mute, chat ban) take effect immediately.
  - A dormancy that ends the Wayfinder role requires at least a mute of 24 hours or more, no mere warning. If it withdraws a checked threshold (Light Bearer, or an office if #68 introduces a standing threshold), it needs a second human confirmation.
- *Report reasons* only for chat and conduct: insult, harassment, hate, spam, disclosure of personal data, fraud. There is no category "PvP" or "griefing" for actions within the rules; moderation closes such reports with a standard reason. Bot and cheat reports run separately via bot defense. The terms of use should contain the sentence that rule-conforming Thief and Yin play is not sanctioned; Art. 14 DSA requires clear moderation rules in the terms of use, if the DSA applies (unverified).
- *Bundling reports* (test values):
  - The server bundles reports per target and day into one case. The number of reports alone changes neither result nor order.
  - Reports from accounts under 10 active hours, or about a message that the reporter by channel and time in the moderation buffer cannot have received, open no case of their own as long as no other account reports along; they go into a low-priority collective review. Whether this satisfies the duties from Art. 16 DSA is unverified.
  - At most 5 reports per account and day.
  - If at least 10 accounts report the same target within an hour and at least 3 of them are connected with each other, the server marks the case as a possible campaign. Moderation then also checks the reporters.
  - The case shows the last 10 messages of both sides from the moderation buffer (Rule 13); provocation by the reporter is evaluated too.
- *Reasons and appeal:* every decision names reason and rule and states that no automatic text evaluation decided (precedent Art. 17 DSA). An appeal is possible, with its own deadline, proposal 14 days (test value, the owner's legal decision, open question 23); Art. 20 DSA may not bind a small enterprise per Art. 19 (Step 8).
- *Reporting route also for non-players* (web form or e-mail), because Art. 16 DSA provides it for any person or entity, if it applies (unverified).
- *No automation:* reports never trigger anything automatically, not even many (`docs/content-research.md`, mass reports). A voluntary word filter in the client only hides for the reader, sends nothing to the server and is never evidence. An automatic text evaluation does not exist even for pre-sorting, because it is unreliable in our three languages and rates German texts in a biased way (Step 8); the order of review follows report reason and receipt.
- *Abuse of reporting:* whoever after a warning repeatedly reports in an obviously unfounded way can be unable to report for a time. The report ban applies to the whole connectedness cluster. Precedent is Art. 23 DSA.
- *Player juries* not in the first version. If later, only advisory, and their reward does not depend on whether they vote with the majority. Observed precedents: the League of Legends Tribunal rewarded only votes with the majority, which rewards going along (assessment of the research, unverified). A cheater ring used the player review "Overwatch" in CS:GO against rivals for years.
- *Capacity:* a language channel opens only with a named moderator for that language (Rule 6). Phase 3 comes only with a moderation budget in hours per month, as with bot defense in `docs/content-research.md`. Information not found: moderation hours and a Polish-speaking moderation.
- *Server events:* `ReportFiled` with message ID, `ReportCampaignFlagged`, `ModerationDecision` (case ID, result, reason code), `AppealDecided`, `StandingSuspended`.

**10. Statistics and visibility**
- *Standing book (private):* SP of the last 90 play days, lifetime, newcomer track, different persons, assistances, rescues, life saves, accepted answers, answered signal fires, Companion mark and the own karma shares; with variant B also the private counter. No list of who thanked; only the latest thanks notices, as they arrived.
- *Public only on the player's own wish:*
  - The display is off by default. On first reaching a tier the game asks once "Show tier publicly?", without preselection. This follows Art. 25(2) GDPR: personal data must by default not be made accessible to an indefinite number of persons without the person's intervention (verified). #53 also says: "Personal visibility is voluntary."
  - "Hidden" and "no tier" look the same to others. That way nobody reads "never helps" into newcomers and quiet players.
  - Titles appear only if the player actively chooses them.
  - Tier and title appear on at most one character per account, which the player chooses, and never while that character shows a job alias (active Thief, Sovereign in mode). That way standing links neither alias and character nor alt characters; this keeps the promise in the Shadow Sovereign section (Rule 1) and the separation of alias and ownership attribution in #40.
  - No numbers public. The server checks thresholds independent of the display.
- *Honor board* in every city: weekly up to 10 randomly drawn players from tier II up from the region who have agreed, with character name and chosen title, never with a job alias (test values). Chance instead of rank, so no race arises. Observed precedent: randomly awarded Wikipedia awards raised the output of very active authors by 60%, over 90 days.
- *No leaderboard by standing* and no list of kills or thefts. `docs/content-research.md` recommends cooperative metrics.
- *Prompts can be switched off:* the prompt "Thank?" after a life save, the typing prompt at "thanks" and sign and sound of the signal fire can be switched off individually in the options. At most one thanks prompt per 10 minutes (test value).
- *Server events:* `StandingTierChanged`, `HonorBoardDrawn`, `VisibilityPreferenceChanged`.

**11. What standing counts for and what never**
- *Light Bearer:* the claim additionally requires standing tier II from measured combat help alone, so 80 SP from 15 persons from assistance and rescue in the SP track, not dormant. Thanks, answers and the newcomer track do not count for it, so that thanks rings open no combat role.
  - Checked once when the claim is registered. The threshold applies as long as the registration stands, and for a following term of office. It can be withdrawn only by a sanction that two humans confirmed (Rule 9).
  - Standing does not flow into Light renown, otherwise thanks rings decide the order.
  - In the Shadow Sovereign section (Rule 10) this threshold is not yet stated. On adoption add it there or strike it here (open question 13).
- *Mayor and king:* no standing threshold until the design round on #68 decides; #68 expressly reserves candidate selection and ranking criteria to itself. Until then at most a display of the tier on the candidate list if the candidate shows it publicly. No vote weighting by standing.
  - If #68 later wants a threshold: check once at registration deadline, valid for election and term of office, withdrawable only by a sanction that two humans confirmed.
  - *For the design round on #68, voting right:* #68 provides the election per playable origin. Entitled to vote for the election of his origin is an account with a character of that origin from level 30, at least 50 active hours in the last 90 days and a registration 14 days before the election. One vote per connectedness cluster, here also via device and payment method, because office and taxes (#68: for example 1% of taxes) are at stake. Counting after a review period of 48 hours; votes from accounts that by then were banned after human review for bots or multi-accounts drop out (test values). The matching processes personal data; the owner decides this as a legal question.
  - Information not found: a mayor or a city treasury in the repository. Until then the NPC city bailiff from the Shadow Sovereign section stands.
- *Titles:* one per standing tier; "Trailblazer" from the newcomer track; "Lifesaver" after 10 life saves to 10 different persons, at most one per pair in 30 days; "Companion" after 5 completed pairs (working names, test values). Player text runs through Unreal localization; the server sends only IDs.
- *Cosmetics:* for example a lantern as a back item or a pennant for the pack animal. It never changes silhouette, hit zone, detection or the readability of the job role (`CLAUDE.md`, Rule 3). Like a title it appears only if the player equips it, and not while the character shows a job alias (Rule 10). Type and sound only with provenance.
- *NPC reactions:* greetings, calls, a guard salute. Pure atmosphere: no prices, no access to content with value. Others see and hear them only if the player shows his tier publicly on this character; otherwise they run only in his own client, and never while he shows a job alias. That way no NPC reveals a hidden tier (Rule 10). Calls need voice recordings with provenance in three languages.
- *Never:* coins, XP, drop chance, discounts, less karma or item loss, combat values, speed, carrying capacity. None of this is purchasable, SP and tiers included.
- *Server events:* `StandingThresholdChecked` at registration of the Light Bearer claim (registration per the Shadow Sovereign section); `TitleUnlocked` and `CosmeticUnlocked` from `StandingTierChanged` and the counters from Rule 10; NPC reactions read `StandingTierChanged` and `VisibilityPreferenceChanged`; a withdrawal runs via `ModerationDecision` and `StandingSuspended` (Rule 9).

**12. Thieves, Yin path and Shadow Sovereign**
- The axes are independent. A Thief on the Yin path with notorious karma can be "Exemplar" in standing: a villain in PvP may be helpful in chat. The tier is displayed only as long as he shows no job alias (Rule 10).
- *Who reads what:*
  - The Shadow Sovereign reads karma (lowest tier, frozen in office) and Shadow renown. Standing plays no role for him.
  - The Light Bearer reads karma (Light tier and karma floor), Light renown and the combat-help threshold from Rule 11.
  - Offices read nothing from standing for now (Rule 11).
- *Sovereign in mode:* healing and buffs do not act in mode between him and others (Shadow Sovereign section, Rule 3). His standing is dormant in mode: thanks to him is not possible (Rule 5), he gets no SP and receives no signal fires (Rule 4). Afterwards it continues.
- *An action books either to standing or to path and renown, never to both.* Yin and Yang deeds (#102) therefore neither give nor cost standing; Yang deeds raise path karma and Light renown, as the Shadow Sovereign section provides. This is a rule of its own: #102 expressly excludes doubling only for the oath restart.
- *PvP rescues* give no standing, for example when a player helps a Trader against a Thief. That is Hunter work with pay, Light renown and the flag consequences from #40. That way staged raids by friendly Thieves do not pay off.
- *Escort:* a Hunter in an escort contract is connected with the contract parties for the duration of the contract (Rule 7). If he defends his caravan against NPC bandits, he gets the pay from #38, but no standing and no bridge karma. Thanks after a fulfilled contract stays allowed. #38 checks staged sham escorts anyway.
- A Thief who defends a foreign caravan against NPC bandits that he did not attack himself gets assistance and rescue like anyone else. SP, bridge karma and thanks stay provisionally held for 30 minutes; if he or a connected account attacks the caravan in this time, they lapse (Rule 2). The signal fire of a cargo carrier never reaches him (Rule 4); he finds the caravan only via his scroll (#39) or by sight.
- Rule-conforming Thief and Yin play is no reason for a report (Rule 9).
- *Server events:* the mode state of the Sovereign from its section (`SovereignModeChanged`), the job alias as character state (`JobAliasChanged`, #40), `CombatAction` with PvP source for the exclusion of PvP rescues, `EscortContractChanged` (#38) for the escort.

**13. Data and booking**
- *Inputs and bookings separate:* inputs (combat actions, threat lists, health, availability, chat metadata) live only in memory and are never persisted. Only bookings, settings and moderation cases are persisted:
  - `StandingPending`, `StandingGranted`, `StandingReversed`, `StandingTierChanged`, `StandingSuspended`, `StandingThresholdChecked`, `TitleUnlocked`, `CosmeticUnlocked`, `KarmaChanged`;
  - `HelpWindowClosed` and `ReviveCredited`, only if there is an eligible helper;
  - `ThankSubmitted`, `AnswerAccepted`, `MentorRoleChanged`, `MentorPairOpened`, `MentorPairClosed`, `HonorBoardDrawn`;
  - `ReportFiled`, `ReportCampaignFlagged`, `ModerationDecision`, `AppealDecided`;
  - settings from `VisibilityPreferenceChanged` and `WhisperPreferenceChanged`;
  - `FlareShown` only as a counter per recipient;
  - active hours as a counter per account and day, shared presence as a pair counter over 14 days and the log of pull originators over 30 days (test values).
- *Chat metadata* for the context check (message ID, channel, sender, time, reply-to) the server keeps only 15 minutes in memory, for messages marked as questions and the answers to them 30 minutes (Rule 6).
- *Moderation buffer:* a separate buffer stores the text of public channels, of the help channel and of whisper messages for 72 hours (test value, the owner's legal decision). It is read only via a report with message ID, never by standing. Afterwards the server deletes it automatically; in an open case it stays until the end of the appeal period. Whisper messages enter the case only on report by a participant, as a server copy. That way a client cannot forge evidence. Whether the buffer may store private messages is a legal question (unverified, open question 21).
- *Retention periods:* pair-related records at most 90 days, afterwards only daily aggregates without pair reference. This deviates from the roughly 30 days for raw data in the cross-cutting rule of `docs/content-research.md`; the documented reason is diversity of different persons, reciprocity, dense network and reversal. Provisional holds stay at most 60 days.
- *Booking keys:* window ID and helper; giver, recipient and context ID. Every booking is idempotent as in MMO-G04-02 (#30). Reconnect and duplicate reports create no second booking. Lapse of a provisional hold and reversal are counter-bookings with the same key.
- *Units:* SP and karma in hundredths as an integer, rounded down per booking.
- The client sends only actions (click with target and context ID). It computes no SP, no danger value and no tier.
- *Tests* with rejected client commands and abuse cases:
  - thanks without context, thanks to a connected account (arrives, books nothing), a second thanks in the same pair on the same day, forged context ID, thanks back to someone who thanked within 30 days;
  - signal fire without combat or without danger, accepting an answer to someone else's question;
  - report with forged message ID is rejected; report after the buffer expired yields "not verifiable";
  - no `FlareShown` to an active Thief next to a lighter with job cargo and none to the Shadow Sovereign in mode;
  - PvP damage in the window closes it without pot;
  - counter-booking if the helper attacks the caravan within 30 minutes;
  - thanks from a new account stays provisionally held and lapses after 60 days;
  - reversal, executed twice, gives the same result;
  - rounding at daily and weekly caps.
- Standing events are personal data: right of access, deletion with the account, note in the privacy policy. Tests use only synthetic data; tester data stays out of the repository.

### Dependencies, earliest gate, effort

| Building block | Source | Gate |
|---|---|---|
| Combat events with encounter, source, target and effect; aggro; death; loot eligibility | #25 (MMO-G03-04) | G03 |
| Seven encounter types for the danger value | #24 (MMO-G03-03) | G03 |
| Path deeds, path karma, names | #102 (decision log with label "gate: G03", no package) | open |
| Persistence, idempotent booking, reconnect | #29, #30, #31 (MMO-G04) | G04 |
| Party, level gap and loot distribution; help takes no loot | #142 (draft) | G04 |
| Thank gesture | #146 (draft, labels "gate: G04" and "status: locked") | G04, locked |
| Karma scale, flags, victim rules, threshold, item loss | #40 (MMO-G05-05) | G05 |
| Tiers above 0, recovery, shares, bridge | package of its own after #40 and #102 | open |
| Call for help to Hunters, replaces the fire for cargo and escort | #38 (MMO-G05-03) | G05 |
| Relevance check, no live tracking, same information on Low and High | #44 (MMO-G06-02) | G06 |
| Reward simulation | #52 (MMO-G07-03) | G07 |
| Endgame goals, voluntary visibility | #53 (MMO-G07-04) | G07 |
| Contribution meter, real life save | #54 (MMO-G07-05), #100 | G07 |
| Bot detection as permanent task | `docs/content-research.md` (cross-cutting) | from G09 |
| Guild rights, alliances and guild chat | #143 (draft) | G09 |
| King election, voting right | #68 (MMO-G09-05, idea store) | G09 |
| Light Bearer | Shadow Sovereign section | after G08 |
| Public chat, help channel, friend list, whisper protection, moderation buffer | Information not found: no package | new |
| Age verification, parental consent, GDPR (lawyer review) | `docs/content-research.md`, Section 7, checklist point 3 | at the latest before MMO-G10-04 |
| Realm-wide channels | #80 (MMO-G11-03) | G11 |
| Report, review, decision, appeal | #82 (MMO-G11-05) | G11 |
| Mayor, city treasury | Information not found | open |

**Earliest gate**
- *Phase 0, measuring:*
  - On the basis of the simulator from #52 (G07), as a test assignment of its own and not as an extension of #52, calculate danger windows and contributions on synthetic combat logs, for correctness and abuse. The abuse cases become test cases: waiting, dragging, foreign pull, ring of alt accounts, thanks ring, dying before bystanders, karma laundering via recovery and bridge, mass reports.
  - The closed playtest (G08) is only a technical log test without reward. Four to eight testers presumably know each other (unverified), so it runs with a test configuration without friend and party exclusion or with bot clients; it says nothing about help between strangers.
  - The baseline "how often do strangers help each other" comes only from alpha logs (G09), without reward and without visible interface. After that the owner decides on reward.
- *Phase 1, first version:*
  - Thank action in world contexts: trade, contract, signal-fire window, revive;
  - signal fire with the recipient rules from Rule 4, without suggestion in the client;
  - danger window only after a signal fire, plus reviving strangers; assistance and rescue on survival, with availability, provisional hold after the window and simple foreign pull, without danger value formula;
  - private standing book, tiers I and II, newcomer track, one title and one cosmetic per tier, visibility choice;
  - caps, pair weight, reciprocity, provisional hold, connectedness only from the game, reversal;
  - idempotent booking in hundredths, tests with rejected client commands.
  - Earliest as a package of its own after G05-05 and with the contribution meter from G07; realistically with the alpha (G09), because only there do strangers play together. No moderation hours needed, because there is no chat reference.
- *Phase 2, expansion:* danger value formula with the seven encounter types, window at a threatening encounter also without fire, suggestion in the client, foreign pull with danger value, life save and title "Lifesaver", tier III, honor board, NPC reactions, further cosmetics. The karma bridge with the shares comes with the karma package after #40 and #102.
- *Phase 3, chat:* help channel, question and answer, thanks prompt in the client with word lists, whisper protection, Wayfinder, moderation buffer, reporting route per #82 with bundling and appeal, reporting route for non-players, moderation section in the terms of use, dormancy after sanction. Earliest G09, and only with a named moderator per language and a moderation budget in hours per month. #82 lies in G11; before a public channel its core would have to be moved forward. This is a governance decision (open question 16); the legal questions on it are in open question 23. The Companion comes only after the lawyer review on minors.
- *Phase 4, thresholds:* Light Bearer threshold from combat help with the Light Bearer (after G08); offices only after the design round on #68.
- A new package arises only through the owner's governance decision (`docs/gates.md`).

**Effort** (classes as in the Shadow Sovereign section: S up to about 20 h, M about 20 to 60 h, L about 60 to 150 h, XL over 150 h; without art and sound). The effort-per-content-type table in Part 1 uses other ranges (M 40 to 120 h, L 160 to 480 h); this should be unified before adoption. All classes are estimates (unverified).
- Phase 0, measurement and simulation: **S**
- Phase 1, first version: **M** if the contribution meter from #54 exists, otherwise **L**
- Phase 2, expansion without bridge: **M**; karma shares and bridge in the karma package: **S** to **M**
- Phase 3, chat: **L**; presupposes a chat package that does not exist yet, plus ongoing moderation hours
- Phase 4, thresholds: **S**
- Total: **L** without chat (Phases 0 to 2), **XL** with chat. In addition art and sound with provenance (signal fire, lantern, pennant, thank gesture, NPC calls in three languages). Unreal automation tests run on the owner's Windows machine.

**What first:** Phase 0. It costs little, needs no new system beyond the event log from #25 and checks the rules against the abuse cases before anyone receives anything. The baseline of how often strangers help each other comes only from the alpha; that way no reward displaces voluntary help before we have measured it.

### Open questions (no pop-ups)

1. **Adoption:** A) as a section in Part 3 of `docs/content-research.md`; measure first (G07 simulation, alpha baseline), reward later, first version as a package of its own at the earliest with the alpha **(recommendation)** · B) only as an idea store in #102 · C) discard
2. **Axes:** A) karma and standing separate, with a narrow, fragile bridge only from measured combat help, only in the karma package after the first version **(recommendation)** · B) strictly separate, help never raises karma · C) one axis: help and chat behavior move karma, capped
3. **Name:** A) "Standing" as working name until a naming round of its own, as #102 provides for the paths **(recommendation)** · B) "Honor", after the owner's honor · C) fix now
4. **Trigger for thanks:** A) explicit thank action to exactly one person; a typed "thanks" only offers a one-click prompt in the own client **(recommendation)** · B) only the action, without prompt · C) the server evaluates "thanks" in chat
5. **Bystanders:** A) no minus; signal fire with only positive reward **(recommendation)** · B) private counter "signal fire seen, not answered", visible only to the bystander, without point loss · C) karma minus as in the owner's idea; an automatic minus with consequences for flag and item loss would possibly be a decision under Art. 22 GDPR (Step 8, unverified)
6. **Rescue:** A) window from start of combat, fixed pot by contribution over the whole window, reduction for watching despite free hands; life save only for those who rushed to help, as statistic with thanks prompt **(recommendation)** · B) bonus for help below 25% health · C) no rescue pot, only assistance
7. **Level gap:** A) table from Rule 3: over 10 levels standing only after signal fire and at most 3 SP per day, bridge karma zero from 11 levels; newcomer track without reduction **(recommendation)** · B) standing also zero from 11 levels · C) no reduction
8. **Bridge:** A) own bridge share, only from karma 0, only for help to accounts from 50 active hours, 7 days probation, at most +30 per week, every deed sets it to 0 **(recommendation)** · B) without probation and without erasing · C) like A, but probation 30 days
9. **Cushion (proposal for #40):** A) every deed against non-consenting players flags immediately, regardless of karma standing **(recommendation)** · B) flag only at negative karma
10. **Recovery from the minus (for #102 and the karma package):** A) karma split into deed, path and bridge share; only deed karma recovers with time, only attackable in the open world (without flag condition only if the sum is not negative) and at most 4 recovery hours per day; a deed against non-consenting players never hits path karma; never help, thanks or money **(recommendation)** · B) one number, recovery everywhere with time · C) no time recovery, only atonement deeds from #102
11. **Chat behavior:** A) moderation separate; only a sanction confirmed by humans makes standing dormant for 30 days after the appeal period; never karma **(recommendation)** · B) a confirmed sanction also lowers karma · C) no connection to standing
12. **Statistics:** A) private by default; tier and title only on own choice on one character and never next to a job alias; honor board randomly from consenting players **(recommendation)** · B) tier and title public by default and can be opted out · C) public leaderboard by standing
13. **Offices:** A) Light Bearer threshold tier II from combat help only, added in the Shadow Sovereign section (Rule 10); mayor and king no threshold until the design round on #68 decides, at most a display on the candidate list **(recommendation)** · B) standing tier II as threshold for Light Bearer, mayor and king · C) no connection
14. **Connectedness:** A) for standing only data from the game (guild, alliance and friend list in 90 days, party in 24 hours, pair, escort contract, shared presence), plus provisional hold, diversity, pair decay and caps; device and payment matching only for throne and election **(recommendation)** · B) additionally device, payment and IP matching also for standing; the owner decides data protection · C) no connectedness rule
15. **Help in party and guild:** A) does not count for standing, parties have their own reward (#142) **(recommendation)** · B) counts half · C) counts fully
16. **Help channel:** A) realm-wide per language, joining only by click, a language channel only with a named moderator, slow mode, question and answer acceptance; whispers from strangers to new accounts off by default; beforehand the core of #82 (report, review, decision, appeal) moved forward by governance decision **(recommendation)** · B) only the normal regional chat · C) no help channel
17. **Wayfinder:** A) on application with human approval, at most 20 per language, without duties and pay, visible only in the help channel, dormant on absence; Companion only after the lawyer review on minors **(recommendation)** · B) no mentor role · C) visible badge across the whole world
18. **Reward type:** A) only titles, cosmetics, NPC reactions and honor board **(recommendation)** · B) additionally small coin amounts per tier · C) additionally an XP bonus
19. **Thieves and Yin:** A) standing independent of the path, but never displayed next to a job alias; for the Shadow Sovereign it is dormant in mode; PvP rescues give no standing **(recommendation)** · B) the Yin path collects no standing
20. **First step:** A) Phase 0: G07 simulation, G08 only as a technical log test, baseline from alpha logs without reward; then the first version **(recommendation)** · B) test with visible reward right away
21. **Moderation buffer:** A) 72 hours for public channels, help channel and whispers, readable only via a report, whispers only on report by a participant **(recommendation, legal question)** · B) only public channels and help channel, whispers never · C) no buffer; reports are then not verifiable
22. **Voting right (for the design round on #68):** A) take the proposal from Rule 11 along: minimum level, minimum hours, registration period, one vote per cluster, review period before counting **(recommendation, legal question)** · B) one vote per account · C) decide only in the design round
23. **Legal framework for chat:** A) have a lawyer clarify before Phase 3 whether the game chat makes the service a hosting service or an online platform and whether Art. 19 DSA applies; until then voluntarily comply with the reporting route (Art. 16), reasons (Art. 17) and appeal with a 14-day deadline (precedent Art. 20) **(recommendation, legal question)** · B) fulfill only the duties that surely apply after clarification · C) build Phase 3 without clarification

### Red-team points that were resolved differently

M stands for the abuse review, R for the review on players, law and cost; the number is the point there.

- M7, from tier II at least 5 persons as newcomers under level 30: not adopted, because newcomer help now counts in a track of its own without threshold (R14) and the duty would pull high-level players into the starting region, which M5 wants to protect; thanks rings are slowed by the contact rule, reciprocity, dense network and the half rule.
- M3, connectedness via simultaneous use of the same IP address: not adopted for standing, because per R9 it uses only data from the game; open as option B in question 14.
- M2, one vote per cluster via device and payment method, against R9, no matching: both separated by stakes; standing without matching, voting right as a proposal for the design round on #68, because office and taxes are at stake there.
- M2 and M9, thresholds for mayor and king with check time and second confirmation before the election: adopted only as a requirement in case #68 introduces a threshold, because per R8 offices have no standing threshold for now; for the Light Bearer both apply.
- M6, assistance also "if the distressed player fell below 50% health": replaced by R7 (window only after signal fire or at a threatening encounter), because otherwise the server would have to keep a window for every routine fight; whoever falls below 40% can light the fire.
- M5, no pot if the strongest helper stands more than 10 levels above all enemies: adopted, but checked at closing, because the danger value is fixed before the first helper.
- M10, conditions for a minus from variant B (50 active hours, one minus per cluster and week): moot, because per R15 variant B is only a private counter without point loss.
- R2, suggestion of the fire only at danger value from 3, against M10, lighting at danger or below 40% health: both adopted and separated; one may light at a threatening encounter or below 40% health, the client suggests only at a threatening encounter, and the first version without danger value has only the key.
- R4, window over the last 150 active hours: adopted in principle, but counted as 90 play days, because 150 hours is under four weeks for heavy players and the weekly caps would then make tier III unreachable.
- R1, note on the exemption under Section 24a(3) JuSchG below one million users: not adopted; this exemption was in the version valid until 14 May 2024, the current version implements Art. 28(1) DSA and names defaults such as communication only in a self-chosen circle (verified on lexetius.com).
- R7, evaluation solely on the contribution record per enemy from #25: supplemented by a counter for healing and shields per distressed player, because a record per enemy does not capture healing.
- R16, 15 minutes provisional hold after the window, against M1, 30 minutes: 30 minutes adopted, symmetric to the Perpetrator rule, which looks back 30 minutes.
- R24, striking bridge, danger value, life save, help channel, Wayfinder, honor board, NPC calls and office thresholds: not struck, but moved to Phases 2 to 4, with the abuse limits attached; the first version stays as small as proposed, and the decision on the expansion stays with the owner. In addition the first version keeps availability and the newcomer track, because they carry the owner's own objection on waiting and the owner's intent for newcomers.
- R9 and M3, account weight by active hours: replaced by provisional hold (M3) and newcomer track (R14), because the account weight took thanks away from real newcomers and still let alt accounts count cheaply.
- M9, reports without verifiable contact "open no case": softened to a low-priority collective review, because Art. 16 DSA may require handling every report (unverified, R13).
