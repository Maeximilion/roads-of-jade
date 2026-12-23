# Silkroad Online mechanics reference

Status: research for the owner's decisions 12 to 22 and 103 to 112 in [content research](../content-research.md), checked on 2026-12-14, the section on skills on 2026-12-23. Silkroad Online (2005) is a mechanic reference only: we adopt formulas and ratios, never its names, art, text, areas or data tables (CLAUDE.md hard rule 4). Nothing here is a value for our game until a decision or a balance pass says so. Decision 138 took these values as the start for the Chinese lines; decision 139 replaces them with values of our own balancing before the lines are built in G07.

## Sources and confidence

All binary-derived figures are for vSRO 1.188. No official documentation was found; retail values of other versions may differ.

**None of the sources below except FOR shows the official game.** The emulators read server and client files, and CDX states on its [about page](https://srocodex.com/about) (read on 2026-12-23) that all its data comes from the IronSro v3.2 files, a server package with content of its own. Values from CDX alone are therefore not evidence of the original game. See "Check against the official game".

| Key | Source |
| --- | --- |
| OSR | OpenSRO emulator, commit `b459b3d12dc248b7ff8e455120563b965bb215da` ([repository](https://github.com/TheOpenSRO/OpenSRO)); its docs cite addresses in the original server and client executables |
| AEG | AegisCore-SRO emulator, commit `076c63663a100e19053b86a72f1ea9c8a3b55bfe` ([repository](https://github.com/kahme247/AegisCore-SRO)) |
| CDX | [srocodex.com](https://srocodex.com) mechanics pages; data from the IronSro v3.2 server package, not from the official game; may share research with OSR |
| FOR | silkroadforums.com threads from 2006 to 2012 (player measurements) |
| OPR | openroad client for client version 1.188, commit `62a7e5ed0d64d191f9ef8c14d48e92dde0cd5639` ([repository](https://github.com/ferdoran/openroad)); used only for the colours of the minimap signs |
| OVS | OpenVSRO, a C++ reconstruction of the original modules, commit `e404152d5f92dd56a484e9e60d871ac6d084afd6` ([repository](https://github.com/OpenVSRO/OpenVSRO)); its code cites addresses in the original client |
| OSW | OpenSRO browser client and server for client version 1.150, commit `77bf2e0e1da31727d0b71d18d788280baa67d746` ([repository](https://github.com/opensro-dev/opensro)); its code cites addresses in the original client. A different project from OSR |

Confidence: **C** two sources agree (for OSR, AEG and CDX that means server files agree with each other, not that the official game is confirmed), **S** one source, **X** sources conflict. A second agent re-opened every cited source; corrections are applied below.

## Check against the official game

Checked on 2026-12-23 against posts of players on the official servers (silkroadforums.com, about 2006 to 2011). Except for the shared experience, only search excerpts could be read, because the forum refused several pages.

| Value here | Players on the official servers | Result |
| --- | --- | --- |
| Potion lock 1.1 s, European side 15.1 s | [about 1 s and 15 s](http://www.silkroadforums.com/viewtopic.php?f=4&t=54668) | agrees |
| Berserk 60 s | [1 minute](http://www.silkroadforums.com/viewtopic.php?f=3&t=112523), higher titles add about 3 s each | agrees; the bonus of the titles is missing here |
| Champion x2, Party x10 health | [the same](http://www.silkroadforums.com/viewtopic.php?f=5&t=23381&start=30) | agrees |
| Giant x20 health | x20 in [one thread](http://www.silkroadforums.com/viewtopic.php?f=2&t=65897), x15 in another | open |
| Maximum health, Strength x 10 x 1.02^(level - 1) | [the same factors](http://i2.silkroadforums.com/viewtopic.php?f=4&t=7285) | agrees |
| Groups of 8 and 4 | [the same](http://www.silkroadforums.com/viewtopic.php?f=7&t=19130) | agrees |
| Shared experience +10% per member | [about 20% for a full group of eight](http://www.silkroadforums.com/viewtopic.php?f=2&t=34502) in 2007 | conflicts |
| Shared cooldown, first with fourth and second with fifth | [bow guide](http://www.silkroadforums.com/viewtopic.php?f=5&t=88484): the second and third share one since a patch | conflicts for the bow |
| Length of the states, 14 steps of a passive, one sealed piece in 1,000 | nothing found | unconfirmed |

## Monster ranks

| Rank | Health | Damage | Size | Experience | Drop passes, item cap | Gold | Conf. |
| --- | ---: | ---: | ---: | ---: | --- | ---: | --- |
| Normal | x1 | x1 | x1 | x1 | 1, 8 | x1 | C |
| Champion | x2 | x1 | x1.5 | x2 | 2, 9 | x1 | C |
| Giant | x20 | x1 or x1.5 (X) | x3 | x15 | 5, 30 | x4 | C, damage X |
| Party | x10 | x1.2 | x1, blue marker | x7.5 | slot chances about x9 | x9 | C, damage S |
| Party Champion | x20 | x1.2 | x1.5 | x15 | as Champion, x9 | x9 | C |
| Party Giant | x200 | x1.2 | x3 | x112.5 | 5, 30 | x36 | C, drops S |
| Unique | authored per unique | authored | x1 | authored | 10 passes | x30 | C |

Health and damage never scale with group size; only experience does.

## Spawning

- **Champion and Giant** (OSR, CDX; C). Every spawn rolls: 10/101 of spawns on a nest with the usual 10% setting become rank-rolled, and of those 15/101 become Giants. Result: Champion 8.4%, Giant 1.5% per spawn. No Giant at level 10 or below; it becomes a Champion. About a quarter of nests (0%) and species without a champion behaviour never roll.
- **Party enemies** (OSR binary read, one 2012 forum report; S, X against AEG). A kill by a group that shares experience, with at least two members alive within 100 m, arms the spawn point. The next spawn there becomes a party enemy with 50/101 (49.5%). The point stays armed until a party enemy appears, so solo players meet party enemies where groups hunted earlier. At most one party enemy per arming kill. Level bands: none below 10, Party from 10, Party Champion from 20, Party Giant from 30. Shares per armed spawn at level 30 and above: Party 44.6%, Party Champion 4.2%, Party Giant 0.73%. AEG instead treats party enemies as authored rows.
- **Respawn** (OSR, one private server's data; S). Ordinary spawn points refill one enemy per 1 to 3 s window. Uniques: 3 to 6 h after death at one of 6 to 13 places (CDX) against 20 to 37 min on that private server (X).

## Attributes and health

- **Attributes** (OSR, AEG, CDX; C). Start at level 1 with 20 Strength and 20 Intellect. Each level adds one of each automatically and three free points, each spent on Strength or Intellect; nothing else.
- **Maximum health** (C): Strength x 10 x 1.02^(level - 1), plus flat item bonuses, then times (1 + the sum of percentage buffs). Mana is the same with Intellect. Level 1: 200 health. Level 80 without equipment: 4,732 (all Intellect), 10,372 (even split), 16,060 (all Strength).
- **Armour gives no health** (C). It gives physical and magical defence; heavy has the most physical, cloth the most magical defence. Health comes from attributes, item options, skills and avatar options. Avatar options are shop power and excluded for us (hard rule 3).
- **Strength and Intellect** also add physical and magical attack and defence (OSR; exact coefficients X between emulators).

## Regeneration and potions

- **Regeneration** (OSR, CDX; C). Every 4 s: 0.8% of maximum health and mana while standing still, 8% while sitting; nothing while walking, running or attacking; at least 1 point. Sitting down and standing up take 1.5 s each with no regeneration in between. A hit stands a sitting character up; moving or attacking stands the player up first.
- **Fixed potions** (OSR, AEG; C). Grades by level; the amount is the grade value x (1 + attribute / 416) x 1.02^(level - 1), delivered in 5 equal steps over 4 s. Lock per potion kind (health, mana, vigor): 1.1 s for the Chinese side, 15.1 s for the European side. A refused use keeps the potion.
- **Percentage potions** (C, values S): 20 to 100% of maximum, at once, 4.1 s lock that shares the kind's lock with fixed potions. Forum guides of 2007 to 2008 and a later iSRO guide give 3 to 5 s; the mobile version 3 s (8 s in the arena). No source gives 25 or 60 s; long locks belong to other items (purification pills 20 s, the berserk potion 180 s).
- **Price** (CDX; S). A fixed potion costs about what one or two ordinary enemies of its level drop in gold, and 50 fit in one stack. At level 80, drinking one potion per second for a minute costs as much gold as 87 such enemies drop.
- **Vigor potions** restore health and mana together and have their own lock (C): fixed vigor potions by grade, and vigor grains with 25% of both at once. In the official game the grains were shop items, which hard rule 3 excludes for us.
- **Regeneration buffs from items** do not exist in the base game; only skills and avatar options raise the regeneration rate (C for the absence).

## Aggro

- **Target choice** (OSR binary read; S). Each species' behaviour row picks one rule: keep the first attacker, face the latest attacker, or by hate. Under hate the enemy tracks only its target and one challenger; a hit adds hate of about damage x 1.15, skills can add or remove hate. The challenger takes over with more hate or when the target has not hit for two attack intervals; a third attacker takes a seat only when it stands farther away than the target.
- **Aggro link** (OSR; S). A hit pulls nearby enemies into the fight, each further link with half the hate (server setting, default 50%).

## Berserk and avoiding blows

Added on 2026-12-15 for the unleashing of MMO-G03-06; read once, without the second agent of the other sections.

- **Bar** (OSR, AEG, CDX; C). Five points, stored with the character. Activation needs and spends all five, at once and without a channel. AEG also accepts fewer points for a shorter time.
- **Earning** (OSR, AEG; C for the numbers, X for the trigger). 8% for one point, giant 40%, elite 16%, a unique fills all five. From six levels above the monster the chance falls by 0.25 points per level to 0.25%. No gain while berserk. Both emulators roll once for the player who lands the killing blow; CDX describes a roll on every hit.
- **Effect** (OSR, AEG, CDX; C). 60 s, damage times 2; walking and running speed times 2 (AEG, CDX). No source limits it in PvP. No shockwave found.
- **No miss** (OSR, CDX; C). Attack and parry rate move the damage inside its range. A block, from a shield or other bonuses, cancels a blow. Walls take blows until worn down, and knockdown or knockback stops an attacker.
- **Monster skills** (CDX, OSR, OSW; C for the draw). Up to ten per monster, each with preparing, casting and action time. A skill bound to a condition comes first: once when health falls to a set share, or every set interval. Otherwise the next attack is drawn at random by weight, where a skill that reaches further past the target gains weight. No rule against the same skill twice in a row was found. A monster with one attack skill always uses it; of the eleven species around the first town, seven have one (OSR).

## Auto attack

Added on 2026-12-19 for the basic attack of MMO-G03-06; read once, in OSR at its later commit `c405cd89b5696bb19527510cab1ebfb405f3f877` (`docs/protocol/auto_command.md`, read there from the original server binary). All S.

- **Default attack.** Every weapon type has one, also the bare hand. It is an attack row like a skill, with its own damage share, number of hits and reuse delay. The server looks it up again for every swing, so another weapon takes effect with the next one.
- **One command, then the server fights.** It swings, waits exactly the reuse delay of the default attack, walks the character back into reach when needed and swings again, until the target is dead or the player does something else.
- **End.** An explicit cancel clears the attack; the original client sends it on a click to move. A new action queues behind the running swing, and the repetition ends when it sees that. A second start of the same running attack is refused. OSR's own server also ends it on a move, a zone change, a disconnect and the player's death.
- **Hand-over from skills.** After a skill whose row carries the auto attack flag, the server starts the default attack by itself if the target is still alive and nothing else is queued. Sword skills are the page's example; staff, wand and harp bolts and all buffs do not hand over. Bow skills are not named.
- **Switching it off:** no such option was found in the option lists of OSR and OSW. That does not prove that the original had none.

## Skills, states and help

Added on 2026-12-23 for [#189](https://github.com/Maeximilion/roads-of-jade/issues/189) and [#190](https://github.com/Maeximilion/roads-of-jade/issues/190), with OSR at commit `34e1d97`; read without the second agent of the other sections.

- **Cast and reach** (OSR, CDX; C). A skill has a preparing, a casting and an action time, and the body is bound for their sum. Used out of reach, the character walks up and casts on arrival; walking alone costs nothing. One press is kept while the body is busy.
- **Cooldown** (OSR, CDX; C). It runs from the start of the cast and never ends before the action does. Attack skills of one series share it mostly with the third skill after them, the first with the fourth and the second with the fifth, so two or three of a series are used in turn. Shields and the mana shield share it within the whole series, and so does the group heal; healing spells for one target do not share it at all (CDX; S).
- **Areas** (OSR, CDX; C for the area around the target). The chosen target is always hit. Others are gathered around the target, around the caster, along a line or along a chain, up to a cap, and each further one takes a smaller share of the damage.
- **Critical hits** (OSR; S). Twice the damage, for weapon damage only; spells never land one. The weapon kind sets the chance: single-edged blade 1%, bow and glaive 2%, sword 3%, spear 4% (CDX; S).
- **Luck** (CDX; S). Critical hits, blocks, knockdowns and states keep an account per skill and target, so a run of failures is paid back sooner than by pure chance.
- **States** (CDX; S). The length of an elemental state depends only on the rank of the skill's last raise: freeze 1.9 s plus 0.195 s per rank, frostbite 5 s plus 0.5 s, shock 10 s plus 1 s, burn 15 s plus 1.5 s, poison 20 s plus 2 s; all 37 entries of the Chinese skills fit within two ranks. Resistance lowers the strength and with it the length. Ordinary enemies resist by 2% per level up to 78% at level 39, then slowly up to 88% at 80; a character gets it from stones in jewellery, at most 80% in four pieces, and from a shield skill. For all other states resistance lowers the chance; the others have a fixed length that shrinks against higher levels. Every blow ends a stun with a chance of one in four and always wakes a sleeper. No blow ends or shortens a freeze: only time, a pill or another player's cure does. One kind of pill answers the elemental states, another removes one of the rest at random. No pill removes stun, petrification, confusion or the lock on mana recovery.
- **Knockdown** (CDX; S). The chance falls against higher levels. All 16 uniques read are immune to knockdown and knockback, almost every other monster is not. The target stays down for its recovery time plus the action of the skill.
- **Protective walls** (OSR, CDX; C). A buff with its own health against either weapons or spells. It takes every covered blow, the breaking one included, costs mana every 5 s and ends with the same skill. Only one stands at a time. Walking is allowed, sitting and regeneration are not, and nobody is knocked down behind it.
- **Passives** (CDX; S). Six of the seven Chinese lines have one each that is always on: block chance, maximum health, hit chance, defence against weapons, weapon damage and maximum mana. Lightning has none. A passive has 14 steps, one for every ten ranks from rank 10, and each is bought with skill points.
- **Support line** (CDX; S). It protects through healing, more defence and resistance; nothing in it absorbs damage. A resting skill of 5 minutes brings health and mana back 80%, 160% or 205% faster and keeps enemies up to a certain level from attacking first. A blessing guards the whole group against states for 5 minutes, and one skill revives every fallen group member within 25 m.
- **Knockback** (CDX; S). The bow's fourth arrow series throws the target back by 2 m with 30% per hit.
- **Buffs** (CDX; S). One per family: another of the family is refused, the same one starts anew. A buff ends with a weapon or armour it does not hold with.
- **Help** (OSR; S). A friendly skill is refused on everything that is not a player, transports included, and on a player whose murder or job flag differs from the caster's.
- **Revival** (OSR; S). Each version has a highest level of the fallen and gives back a share of the lost experience. The fallen player has 30 s to agree and stands up on the spot. No limit in fights between players was found.

## Quick slots

Added on 2026-12-15 for the HUD of MMO-G03-06; read once.

- **Main bar** (OSR; CDX for the pages). Four pages of ten slots, F1 to F4 switch, 1 to 0 use. The server stores the slots.
- **Additional bar** (OSR; S). Ten further slots, used with Space held and a digit or by right click. Options: vertical or horizontal, one or two lines, transparent, lock slots, lock bar; it can be folded and dragged. Its options are kept on the player's computer, its position only for the session.

## Interface

Added on 2026-12-19 for the HUD template of MMO-G03-06; read once, in OSR at its later commit `c405cd89b5696bb19527510cab1ebfb405f3f877` and in OSW. Sizes belong to the original 1024x768 screen. This is structure and behaviour only; no image, name or text of the game was opened or taken. Portrait and minimap were read again on 2026-12-23 in OSR at `d4615860526fb78884ca6351b09141c08b74faeb`, OSW at `7e7748d7737f833875ea9aa0c70f2faf919751bb` and OVS.

- **Own frame** (OSR, OSW; C). Top left, 212x70: a round portrait, name and level, health and mana as two bars of 124x12 with "current / maximum". The five berserk orbs stand in an arc at the portrait and light from the bottom up.
- **Portrait** (OSR, OSW, OVS; S, as they may share research). Neither a fixed image nor live: a picture of the own dressed 3D figure, 128x128, shown at 48x48 in a round mask on black. It is taken again only after a change of equipment or cosmetic clothes, in a still pose, close to the head and turned a little to the side, in the light of the zone. A helmet, a hat and a job suit therefore appear as worn; whether the thief's suit covers the face was not found. The own frame keeps the character's name while a suit is worn. The target has no portrait; the slots of the group have one.
- **Moving bars** (OSW; S). A bar moves a tenth of the remaining distance per step, so it starts fast and ends slowly. Until it arrives, the difference shows as a translucent part (alpha 96 of 255). Below 30% an animated warning plays at the bar.
- **Berserk display** (OSR, OSW; C). At five orbs a round button appears, and a click on it starts the berserk like the key does. On the start each orb gets its own flame of twelve frames, faded in over 1 s, and the portrait and a glow fade in over 3 s. Every fifth of the duration the top-most orb and its flame fade out over 1 s. A white flash covers the screen for 0.2 s in and 0.5 s out (OSW). Flames show only while it lasts, not when the bar is merely full.
- **Target** (OSR; S). Top centre, 7 from the top, 236 wide, with a taller piece for special monsters.
- **Minimap** (OSR, OSW, OVS; S, as they may share research). Top right, a round opening of 105 in a frame of 140x184 with the region name above, the coordinates, two buttons for the zoom and one for the world map. North is always up. The own sign is an arrow of 16 in the middle that turns with the figure and lies above all others.
  - **Signs** of 8x8, one per kind: monster red, NPC blue, other player yellow-green, one for every pet, mount and transport; a Unique has its own in purple (colours: OPR). There is no sign for trader, hunter, thief, guild, enemy player, gate or dropped item, no name on hover and no flashing. These signs vanish near the edge.
  - **Kept at the edge:** members of the group and the NPCs of the tracked quest turn into an arrow on a ring near the edge that points to them, at any distance in the same area.
  - **Hidden** players have no sign unless the viewer may see them (OVS, OSW).
  - **Range:** about 63 m from the middle to the edge, 39 m to 158 m in eleven steps of zoom. The server reports monsters only within 32 to 64 m, so a wider view shows more ground, not more of them (OSR; S).
- **Bottom bar** (OSR, OSW; C). Centred and flush with the bottom, 800x68: experience as ten parts, one per tenth of a level, with its percent; level and skill points; the ten quick slots with the page; buttons for character, inventory, skills and the shop, and a menu that lists the other windows.
- **Inventory** (OSR, OSW; C). One window with two panes: the bag with pages of 32 slots, four wide, on up to three page tabs, and the equipment around the character figure with a switch to the cosmetic slots. A slot beyond the bag's size is shown as locked. The colour of the coin amount changes with its size.
- **Merchant** (OSR, OSW; C). Choosing the store in the talk window closes it and opens the store with the inventory beside it. Tabs on top, 30 goods a page, a field for the amount when buying, selling by dragging from the bag, a row of five slots for buying back, and repair buttons at a smith. A worn item cannot be sold (OSW).
- **Shop** (OSR; S). The real-money shop is a window of its own, opened from the bottom bar after a confirmation.

## Trade transports

- **Speeds** (AEG data, OSR measured; C). A character walks at 16 and runs at 50 units per second. Fast transports (horse types, lizard) run at 48, heavy ones (camel, ox, donkey, behemoth) at 36, later rows at 50; ordinary riding mounts run at 70 to 150. A forum ratio of 4:3 between horse and camel matches.
- **No load or tier speed** (both emulators silent, no source; not found). Cargo sets only the trade scale (stars, raider waves, payout share). Heavy transports earn about a quarter fewer scale points per unit, so they carry about a third more before the next star. A transport's level tier changes health and the level requirement, not speed. Roads and jobs do not change speed.
- **Health, protection and room** (CDX; S), added on 2026-12-23. Horses and the donkey have four times, camels and the ox eight times the health of a character of the same level with evenly spent attributes. Weapon and spell damage is divided by 1 plus the transport's level in percent, so 75% lets 57% through (OSR, CDX; C). The six elemental states are resisted by 40% at level 20, 60% at 30, 80% at 45, 84% at 60 and 87% at 75; knockdown and knockback work on all of them. Slots at level 30, 45, 60 and 75: horses 33, 47, 60 and 74, camels and the ox 44, 62, 81 and 99; the donkey has 32.
- **Following** (OSR; C). A led transport follows its owner at its own run speed; the owner cannot move more than 100 m away from it.

## Loot and groups

- **One roll per kill** (AEG, OSR; C). The drop list is rolled once per kill; group size and members change nothing. Only party enemies and higher ranks raise chances and gold.
- **Variants and seals** (CDX; S), added on 2026-12-23. Every kind and grade has three plain variants with the same model and rising values and level requirements, and three sealed ones, Star, Moon and Sun, all worn from the level of the first variant. A sealed piece has the same model, an effect around it that grows with the step, and better values: for one sword of the fifth degree 24%, 53% and 86% more attack than the first plain variant, with 1, 2 and 3 points more critical chance. About one in a thousand equipment drops comes from the sealed table; how that splits among the three was not found.
- **Ownership** (OSR; C for the timer). A drop is reserved for its owner for 30 s, then anyone may pick it up; untradeable items stay reserved. Drops lie about 180 s (measured; data says 10 to 40 s; X). Who becomes the item owner is not recovered by any source; the experience credit goes to the biggest hitter of the group with the most damage (OSR; S), and players commonly assume the same for items.
- **Group types** (OSR, AEG, FOR; C). The founder sets two switches when forming the group, fixed for its life: experience free for all or shared, items free for all or shared. Shared experience allows 8 members, free for all 4.
- **Shared items** (OSR; S). Whoever picks up passes the item in turn to the next member who is alive and within 100 m; a full inventory leaves it on the ground.
- **Shared coins** (OSR, FOR; C). Split equally among members within 100 m of the pickup; the picker gets the remainder.
- **Shared experience** (OSR, CDX; C). Members within 100 m share by level, including members who dealt no damage; bonus +10% per member after the first (Chinese side). Free-for-all groups pay each contributor by own damage, +3% per member.
