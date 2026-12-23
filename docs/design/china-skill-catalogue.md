# China skill catalogue

Status: design for [#189](https://github.com/Maeximilion/roads-of-jade/issues/189), 2026-12-23. Owner decisions 22 to 31, 45, 70, 87, 103 to 105, 107 to 112, 114, 125, 126, 128 and 129 in [content research](../content-research.md) are settled; everything else is a proposal. **Nothing here is built.** G07 is locked, and the nine abilities in the game today are prototypes ([China combat rules probe](../china-combat-probe.md)).

Every number is a starting value for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55), calculated on paper and not played. Silkroad Online is the reference for mechanics ([reference](sro-mechanics-reference.md)); names, texts and movements are our own, and so are the values unless the text says that one is the reference's. The tables below are generated from one private data file per line, which a script checks: damage rule, caps of the states, prerequisites, skill points, and the levels without anything new.

The catalogue has seven mastery lines with 67 families and 207 steps, 73 of them up to rank 30. In each of the 35 combinations of three lines at most 4 levels pass without a new step. States are described in [combat states](combat-states.md), weapons and armour in [equipment](equipment.md).

## How to read it

- **Line:** a mastery with ranks 0 to 80, capped at the character's level. Each level gives three free ranks, so three lines can be full. Lines and weapons combine freely.
- **Family:** one movement with its own sound and effect.
- **Step:** a version of the family that becomes learnable at a rank of the line. "Raises" gives their number and the rank of the last one, evenly spaced. What a later step does not mention stays as in the step before.
- **Damage** is the sum of all hits on each target, in percent of the attack value plus the ability value (rule 2). **Attack value** is the physical attack or, for spell damage, the spell attack that the held weapon gives with the character's attributes ([equipment](equipment.md)).
- **Mana** is a share of the mana, and **comparison life** the health, of a character of the same level with evenly spent attributes.

## Rules

1. **Bound time.** Cast and action hold the character in place and block the basic attack for as long as they last. "At once" holds nothing: the character keeps moving, the basic attack goes on, and only the shared cooldown runs. The three elemental weapons do not even use that one and start during another action too. The percent value of an attack = bound seconds, at least 1 for the shared cooldown, x 100% x role factor x step factor. The role factor is 1.00 for a single target, 1.15 for the bow, 0.85 for each target of an area and 1.30 for the follow-up on a fallen target. The step factor is at most 1.00, at most 0.90 for reach above 10 m on a single target and for fillers, below 1.00 with a state, and up to 3.00 for a burst. The tables already contain both.
2. **Raises.** Damage = (attack value + ability value) x percent. The ability value is 40% of the reference attack at the rank of the last raise; the reference attack of a level is 1.02^level x (10 + 0.5 x (20 + 2.5 x (level - 1))), an ordinary weapon with evenly spent attributes. An ability left at rank 20 does about three quarters of its damage at level 80, so new steps stay worth learning. A new step never hits less hard than the old one; one that adds a state, targets or reach can do up to 8% less per second. For everything except damage the table shows the value after the last raise: the first step of a family starts at 80% of it, each later one at 95%, a cooldown correspondingly longer.
3. **Filler.** Each line with attacks has one family without a cooldown of its own. It does less per second than the line's other attacks on one target, unless those bring a state, more targets or more reach.
4. **Burst.** Great damage in a short time with at least 1 s of visible wind-up and at least 30 s of cooldown. It may kill a lightly armoured player (decision 105). On paper, at level 80 and without the unleashing, a caster with much Intellect, Emberbound Weapon and Charged Mind takes 44% to 121% of an equal opponent's health with the heaviest fire spell alone and 83% to 231% with the bursts of all three elements within about 5 s. The low end is a hengdao against heavy armour and much Strength, the high end the strongest caster weapon against cloth and much Intellect. With the same attributes heavy armour loses the most, because it protects least from spells.
5. **Shared cooldowns** (decision 125). Attacks and control abilities of a family share one only three steps apart, the first with the fourth and the second with the fifth, as most series of the reference do; the steps between have their own, so two or three of a family are used in turn. The steps of Mend and Inner Breath each have their own, as such healing has there. Everything else shares one in the whole family, so that the steps do not follow each other: guards, buffs, movement, detection and other help, and bursts among themselves, never with the ordinary steps. That is a limit of our own; there only shields, the mana shield, the group heal and a few others do so. The cooldown of the step just used holds for all that share it.
6. **Areas between players.** The chosen target is always hit, also when it runs. Others are hit when they still stand in the area at the release, the end of the cast. Unlike here, the heavy attacks of enemies can be walked out of by their target too (decision 87). A fan opens 80 degrees, a lane is 1.5 m wide, and a circle around the own character has no chosen target. If more stand inside than the step allows, those nearest to the centre are hit, in a chain those nearest to the last target, on a tie the lower ID. Circles that last choose anew every second.
7. **Critical hits** double the damage of weapons and never that of spells. The chance comes from the weapon, as in the reference: hengdao 1%, double-edged sword 3%, bow and halberd 2%, spear 4%.
8. **Weapons.** Hengdao, bow and polearm abilities need their weapon in hand and deal weapon damage; their buffs end when a weapon of another line is taken in hand, and their passives rest until one of their own is back. Element and support abilities work with every weapon and deal spell damage, and so does the extra damage of an elemental weapon, which counts from the base damage of the hit. The hengdao is held in one hand, so all its abilities work with a shield. The double-edged sword uses the same line (decision 128).
9. **Buffs.** One of each family at a time, the player's own and others' together. An equal or stronger one replaces it and starts the time anew, a weaker one is refused with its reason, and a stranger never replaces a buff from the player or the group. Only one elemental weapon is active; a new one always replaces that of another line. A player can end a buff at its symbol, also in combat.
10. **Taunt** draws only NPC enemies: the chosen target and those already fighting the player, the group or the escorted caravan. It never counts as the first attack, and whoever is targeted only because of it inherits no loot. For loot, experience and orbs it counts at most as much as the damage that enemy deals to the taunting player afterwards, damage to their own shield or wall included, and toward strangers it brings at most 25% of their share.
11. **Help follows the side.** Traders and Hunters may heal, strengthen and revive each other, Thieves each other, and players without an active job each other. Healing works in full in PvP and from high to low levels.
12. **Pack animals and cargo.** States work on pack animals as on players, but the elemental ones have a duration of their own ([combat states](combat-states.md)); healing and shields of players do not. "With cargo" means carrying cargo or leading a loaded pack animal: Quick Stride, Flash Step and Quiet Presence are locked then and for 10 s afterwards.

## Rules in detail

- **Order of a hit:** block, armour and jewellery, reductions, Intercept, Silk Shield, protective wall, Mana Rime, health. A blocked hit deals no damage and brings no state; damage over time cannot be blocked. Reductions from abilities, passives and states add up to at most 50%; block, armour, jewellery and everything after the reductions stand outside this limit. What a shield or Mana Rime cannot hold moves on to the next step. A wall takes only its kind of damage and swallows the hit that breaks it.
- **Speed.** The running speed of a pure light set raises the base speed. On top counts only the highest increase, times the strongest slow, also while unleashed.
- **Damage in PvP** that locks speed buffs or Flash Step includes damage to a shield, to a wall and to another player's pack animal.
- **Help** is checked at the release, for circles every second, for Call Back again when the fallen player agrees. A buff that already runs stays. Refused help costs neither mana nor cooldown. A shield is never larger than the receiver's maximum health.
- **Call Back** works while the fallen player lies where they died. They stand up there with the mana they died with; cooldowns run on, states, protections and buffs are gone.
- **Cleansing** depends on the state level ([combat states](combat-states.md)).
- **An interrupted cast** costs its cooldown but no mana.

## What the game rules lack today

- Abilities that hit or help other players, areas and several hits in one ability, a mana pool, skill points, critical hits, blocking, buff families, walls, companions, taunts, states and revival.
- Today an ability's cooldown starts when it lands ([target combat](../target-combat.md)). Here it starts with the use, so an interrupted burst is spent.
- Today a target that runs out of range during the cast is not hit. Here the range counts only at the start. A target that has fallen, left or become hidden still ends the cast.
- `PinningArrow` does not hold its target today.
- The order of building is open and belongs to G07. Proposal: every line except the polearm up to rank 30 first, then the owner judges the feel.

### Skill points

Every learning and raising costs 1 + (rank / 10, rounded down). Ordinary levelling covers about 80% of what three full lines need (decision 70).

| Level | Three full lines need | Range over all 35 combinations | Ordinary levelling gives |
| ---: | ---: | ---: | ---: |
| 10 | 28 | 22 to 35 | 23 |
| 20 | 131 | 106 to 156 | 105 |
| 30 | 335 | 292 to 376 | 268 |
| 40 | 626 | 580 to 670 | 501 |
| 50 | 1034 | 959 to 1110 | 827 |
| 60 | 1574 | 1453 to 1692 | 1259 |
| 70 | 2213 | 2092 to 2346 | 1770 |
| 80 | 3193 | 3048 to 3335 | 2555 |

### Damage of whole builds

Percent of the attack value per second against one target, own buffs on average and the hunting bird included, always the strongest free step. A comparison on paper: no critical hits, no follow-up on fallen enemies, no states.

| Lines | Level 30 | Level 55 | Level 80 |
| --- | ---: | ---: | ---: |
| Hengdao, Fire, Support | 108 | 116 | 125 |
| Polearm, Fire, Support | 106 | 111 | 122 |
| Bow, Fire, Support | 111 | 118 | 124 |
| Hengdao, Fire, Ice | 109 | 118 | 127 |
| Fire, Ice, Lightning | 107 | 112 | 115 |
| Support | 80 | 76 | 77 |

## Hengdao

Close combat with the hengdao or the double-edged sword, alone or with a shield. Protects, draws enemies, knocks down.

8 families, 27 steps, 1111 skill points for all of it.

```mermaid
flowchart LR
  HengdaoCut["Swift Cut"]
  RisingSlash["Rising Slash"]
  HengdaoChain["Blade Sequence"]
  HengdaoGuard["Blade Parry"]
  BladeWave["Blade Cast"]
  FinishingBlow["Finishing Blow"]
  BladeFan["Blade Fan"]
  SteadyStance["Steady Stance"]
  RisingSlash -->|"1 to 1"| FinishingBlow
  RisingSlash -->|"2 to 2"| FinishingBlow
  RisingSlash -->|"3 to 3"| FinishingBlow
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Swift Cut 1**: One cut. The filler between all other skills. | 7 to 22 | 0 + 1 s | none | 3 m | 1 | 84% | 1.2% |  |  |
| 3 | **Rising Slash 1**: Can knock the target down and so opens the Finishing Blow. | 7 to 24 | 0.5 + 1 s | 6 s | 3 m | 1 | 142% | 1.8% | Knocked down 35%, 2.6 s (2 s against players) |  |
| 5 | **Blade Sequence 1**: Three hits at full damage. Hard control costs the remaining hits; running away does not help. | 7 to 26 | 0 + 2 s | 8 s | 3 m | 1 | 200% | 2.4% |  |  |
| 8 | **Blade Parry 1**: 20% less damage taken for 6 s. Taunts up to three enemies within 6 m as strongly as a hit for 800% damage: only NPC enemies already attacking you, your group or the caravan you escort, and your selected target. The taunt never steers players. With a shield, the chance to block a weapon hit rises by 10 percentage points for the duration, to at most 50% in total. | 7 to 29 | at once | 12 s | self | 1 |  | 4% |  |  |
| 11 | **Blade Cast 1**: The line's only ranged attack, 12 m. | 7 to 32 | 0.3 + 0.9 s | 5 s | 12 m | 1 | 108% | 1.4% |  |  |
| 14 | **Finishing Blow 1**: Only on fallen targets, refused on standing ones. Checked at the start; a blow once begun always lands. The target stays down for its full time and is not held longer. Several blows are possible, including from several players. If pressed during the Rising Slash, the Finishing Blow starts right afterwards. | 7 to 35 | 0 + 1 s | 1.5 s | 3 m | 1 | 130% | 1.2% |  | Rising Slash 1 |
| 18 | **Blade Fan 1**: Hits up to three enemies in front. | 7 to 39 | 0.3 + 1.1 s | 4 s | 3 m | 3 (fan, depth 3 m) | 119% | 2.5% |  |  |
| 21 | **Steady Stance 1**: With a hengdao or double-edged sword in hand, 6% less weapon damage taken at all times. With a shield, also 6 percentage points more chance to block weapon and spell hits. Shield, stones and passives together give at most 25%. | 9 to 57 | passive | none | self | 1 |  | 0% |  |  |
| 25 | **Swift Cut 2**: Cut and return cut, slightly more damage per second. | 7 to 46 | 0 + 1.2 s | none | 3 m | 1 | 104% | 1.4% |  | Swift Cut 1 |
| 29 | **Rising Slash 2**: Knocks down more often; enemies stay down longer. | 7 to 50 | 0.5 + 1.1 s | 6 s | 3 m | 1 | 152% | 1.9% | Knocked down 40%, 2.8 s (2 s against players) | Rising Slash 1 |
| 32 | **Blade Sequence 2**: Four hits, more damage per cooldown. | 7 to 53 | 0 + 2.5 s | 8 s | 3 m | 1 | 250% | 3% |  | Blade Sequence 1 |
| 35 | **Blade Parry 2**: 24% less damage taken; taunts four enemies at 900%. With a shield, 12 percentage points more block chance against weapons. | 7 to 56 | at once | 12 s | self | 1 |  | 4% |  | Blade Parry 1 |
| 38 | **Blade Cast 2**: 13 m range, can slow a fleeing target. | 7 to 59 | 0.3 + 1 s | 5 s | 13 m | 1 | 114% | 1.6% | Lamed 40%, 4 s (4 s against players) | Blade Cast 1 |
| 41 | **Finishing Blow 2**: A heavier blow on fallen targets. | 7 to 62 | 0 + 1.2 s | 1.5 s | 3 m | 1 | 156% | 1.4% |  | Finishing Blow 1, Rising Slash 2 |
| 44 | **Blade Fan 2**: Hits up to four enemies, slightly farther. | 7 to 65 | 0.3 + 1.3 s | 4 s | 3.5 m | 4 (fan, depth 3.5 m) | 136% | 2.9% |  | Blade Fan 1 |
| 46 | **Swift Cut 3**: Both cuts land harder. | 7 to 67 | 0 + 1.2 s | none | 3 m | 1 | 107% | 1.4% |  | Swift Cut 2 |
| 48 | **Rising Slash 3**: A heavier slash with a higher chance. | 7 to 69 | 0.6 + 1.2 s | 6 s | 3 m | 1 | 171% | 2.2% | Knocked down 45%, 3 s (2.2 s against players) | Rising Slash 2 |
| 51 | **Blade Sequence 3**: Five hits; the last can open a bleeding wound. | 7 to 72 | 0 + 3 s | 8 s | 3 m | 1 | 285% | 3.6% | Bleeding 50%, 10 s (6 s against players), 5% of the attack value every 2 s | Blade Sequence 2 |
| 54 | **Blade Parry 3**: 27% less damage taken; taunts five enemies within 8 m at 1,000%. With a shield, 14 percentage points more block chance against weapons. | 7 to 75 | at once | 12 s | self | 1 |  | 4% |  | Blade Parry 2 |
| 57 | **Steady Stance 2**: With a hengdao or double-edged sword in hand, also 4% less spell damage taken. With a shield, another 4 percentage points of block chance. | 7 to 78 | passive | none | self | 1 |  | 0% |  | Steady Stance 1 |
| 60 | **Blade Cast 3**: 15 m range, usually lames the target. | 6 to 78 | 0.4 + 0.9 s | 5 s | 15 m | 1 | 114% | 1.6% | Lamed 80%, 5 s (4 s against players) | Blade Cast 2 |
| 62 | **Finishing Blow 3**: Two blows on the same fallen target. | 6 to 80 | 0 + 1.5 s | 1.5 s | 3 m | 1 | 195% | 1.8% |  | Finishing Blow 2, Rising Slash 3 |
| 65 | **Blade Fan 3**: Two swings against up to five enemies, 4 m range. | 7 to 79 | 0.3 + 1.7 s | 4 s | 4 m | 5 (fan, depth 4 m) | 170% | 3.6% |  | Blade Fan 2 |
| 66 | **Blade Sequence 4**: Burst: a 1 s wind-up, then six heavy hits. Shares its cooldown with no other step; causes bleeding more often. | 7 to 80 | 1 + 2.6 s | 45 s | 3 m | 1 | 648% | 4.3% | Bleeding 60%, 12 s (6 s against players), 5% of the attack value every 2 s | Blade Sequence 3 |
| 68 | **Swift Cut 4**: Three cuts in one motion, the strongest filler of the line. | 6 to 80 | 0 + 1.5 s | none | 3 m | 1 | 135% | 1.8% |  | Swift Cut 3 |
| 71 | **Rising Slash 4**: Two slashes from below that knock down every second target. The second hit lands at the end of the motion, and the roll is made then; afterwards there is time for two Finishing Blows of your own. | 4 to 79 | 0.6 + 1.4 s | 6 s | 3 m | 1 | 190% | 2.4% | Knocked down 50%, 3.5 s (2.4 s against players) | Rising Slash 3 |
| 75 | **Blade Parry 4**: 30% less damage taken; taunts six enemies at 1,100%. With a shield, 16 percentage points more block chance against weapons. | 5 to 80 | at once | 12 s | self | 1 |  | 4% |  | Blade Parry 3 |

### How the families look and sound

- **Swift Cut** (`HengdaoCut`, today's `HengdaoCut`; raises improve the damage). A short cut from the wrist; the feet stay planted and the blade returns to guard at once. *Picture:* A small, narrow crescent in front of the wrist, filled and with a bright leading edge, there at once and frayed at once. It is the smallest of the line. *Sound:* A brief flutter of air, the hit dry and small. *Opponents read:* A small motion without a wind-up: a steady light attack with no state of its own; only an elemental weapon can add one.
- **Rising Slash** (`RisingSlash`, today's `RisingSlash`; raises improve the damage). A deep lunge; the blade is drawn from the ground over the shoulder and lifts the enemy off their feet. *Picture:* Before the cut a short steel-white crescent stands on the ground at the lowered tip of the blade for 0.2 s. Then a narrow crescent rises from the ground past the shoulder and frays at its tip; from step 4, a second one follows. On a knockdown, dust spreads flat under the target. *Sound:* Steel scrapes, the air tears upward, the hit lands dry; a knockdown adds the dull thud of the body. *Opponents read:* The blade clearly drops to the ground before it rises: a knockdown is coming.
- **Blade Sequence** (`HengdaoChain`; raises improve the damage). A flowing sequence of cut, counter-cut and a wide final cut with a step forward, each blow from a different direction. From step 3 the pauses are uneven: two quick cuts, a gap, then the rest in one go with a full turn. Step 4 first winds up wide for 1 s and holds still briefly. *Picture:* Several crescents cross in quick succession, each from a different direction, the last one the largest. On step 4, three small crescents to the left and right of the target and above it first close in with three jolts while the target darkens, and the first hit carries the large crescent. *Sound:* Fluttering air at ever shorter intervals; from step 3 instead two quick strokes, an audible gap, then the rest close together. It ends with a deeper, dry hit. Before step 4, three low surges, each stronger, then 150 ms of silence. *Opponents read:* A long sequence on one target: only hard control cuts off the rest. Three jolts at the target announce step 4.
- **Blade Parry** (`HengdaoGuard`, today's `HengdaoGuard`; raises improve the effect). The blade is held across the body in one hand and the weight drops. With a shield, the shield moves forward and the blade lies across behind it. *Picture:* A standing crescent in front of the body, both tips bent back; it stays for 6 s, even while the character attacks, and incoming blows spray off its sides. As the guard goes up, a second, thin steel-white crescent lies flat and motionless in front of the feet for 0.4 s, its tips pointing back. *Sound:* Steel scrapes once as it is raised, then a hard short clack for every blow. *Opponents read:* A standing crescent in front: this character endures and draws enemies.
- **Blade Cast** (`BladeWave`; raises improve the damage). A turn on the front foot and a level draw at knee height; it is not the weapon that flies but the pressure of the blade. *Picture:* A flat crescent runs to the target just above the ground and parts the grass. It is at least as wide as the character is tall. *Sound:* Fluttering air moving away, then a distant dry hit. *Opponents read:* A crescent on the ground aimed at the legs: from step 2 it can lame the target.
- **Finishing Blow** (`FinishingBlow`; raises improve the damage). A short leap; the sword arm stretches up and the blade falls straight onto the fallen target with full weight. The character lands on one knee and holds still for two to four frames. The free hand or shield stays close to the body. *Picture:* An upright crescent falls from above onto the fallen target and breaks off at the ground. *Sound:* A short rush of air upward, then a deep, heavy blow. *Opponents read:* The character leaps over the fallen target; while the target is down, the next blow can follow.
- **Blade Fan** (`BladeFan`; raises improve the damage). A wide side step; the blade draws a flat arc in front of the body. *Picture:* A wide crescent at hip height from left to right, from step 3 also back again; its tips mark the edge of the area. *Sound:* A long flutter from left to right, from step 3 also back, with a dry hit per swing and target. *Opponents read:* The arc covers the front only: the selected target is hit for certain, others only if they stand in front when it goes off.
- **Steady Stance** (`SteadyStance`; raises improve the effect). A wider, lower combat stance. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* A low stance with hengdao or sword: withstands weapons better and blocks more often with a shield.

## Bow

Single targets from a distance. Holds pursuers for a moment and hunts with a bird.

10 families, 32 steps, 1025 skill points for all of it.

```mermaid
flowchart LR
  BowShot["Aimed Shot"]
  PinningArrow["Pinning Arrow"]
  ArrowVolley["Arrow Sequence"]
  SteadyAim["Steady Aim"]
  HuntingBird["Hunting Bird"]
  KeenEye["Hunter's Eye"]
  SplinterArrow["Splinter Arrow"]
  LongDraw["Long Draw"]
  LeapingArrow["Leaping Arrow"]
  PowerShot["Power Shot"]
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Aimed Shot 1**: An aimed single shot with 2 percentage points more critical chance. The filler of the line. | 6 to 25 | 1.5 + 0 s | none | 24 m | 1 | 110% | 1.8% |  |  |
| 3 | **Pinning Arrow 1**: An instant shot that can pin the target to the ground. | 5 to 23 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 70%, 3 s (1.5 s against players) |  |
| 6 | **Arrow Sequence 1**: Two arrows with no aiming time. | 5 to 26 | 0 + 1.2 s | 5 s | 24 m | 1 | 97% | 1.4% |  |  |
| 9 | **Steady Aim 1**: 25% more bow damage for 8 s, every 60 s. The start of the shot counts. Long enough for several shots, later for a Power Shot and an Arrow Sequence together. | 5 to 29 | at once | 60 s | self | 1 |  | 4% |  |  |
| 12 | **Hunting Bird 1**: Stays for 10 min and strikes hard at most once every 8 s, but only if a bow attack of yours hit your selected target in the last 3 s. It leaves when you die, log out or swap weapons. Steady Aim, elemental weapons and critical hits do not affect it. | 6 to 36 | 0 + 1 s | 1 s | self | 1 | 90% per strike | 4% |  |  |
| 15 | **Hunter's Eye 1**: With a bow in hand, 2 percentage points more critical chance at all times. | 7 to 50 | passive | none | self | 1 |  | 0% |  |  |
| 18 | **Splinter Arrow 1**: Hits up to four enemies within 3 m of the target. | 5 to 38 | 1.2 + 0.2 s | 8 s | 24 m | 4 (circle, radius 3 m) | 102% | 2.5% |  |  |
| 20 | **Long Draw 1**: 3.5 m more range for 10 min. | 5 to 40 | at once | 1 s | self | 1 |  | 4% |  |  |
| 23 | **Leaping Arrow 1**: Leaps to a second target within 8 m. Instant, with no aiming time. | 5 to 43 | 0 + 1 s | 6 s | 24 m | 2 (chain, jump 8 m) | 68% | 1.8% |  |  |
| 26 | **Aimed Shot 2**: 3 percentage points more critical chance. | 5 to 46 | 1.5 + 0 s | none | 24 m | 1 | 110% | 1.8% |  | Aimed Shot 1 |
| 29 | **Power Shot 1**: Burst: a single shot with a good three times the force of an Aimed Shot, 2.5 s to aim. Can break armour. | 5 to 49 | 2.5 + 0 s | 60 s | 24 m | 1 | 345% | 3% | Armour broken 30%, 8 s (5 s against players) |  |
| 31 | **Pinning Arrow 2**: Roots more often; enemies stay rooted for longer. | 5 to 51 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 80%, 3.5 s (1.5 s against players) | Pinning Arrow 1 |
| 33 | **Arrow Sequence 2**: Three arrows. | 5 to 53 | 0 + 1.6 s | 5 s | 24 m | 1 | 129% | 1.9% |  | Arrow Sequence 1 |
| 35 | **Steady Aim 2**: 28% more bow damage. | 5 to 55 | at once | 60 s | self | 1 |  | 4% |  | Steady Aim 1 |
| 37 | **Hunting Bird 2**: Harder strikes; each can blind. | 5 to 57 | 0 + 1 s | 1 s | self | 1 | 105% per strike | 4% | Blinded 20%, 5 s (3 s against players) | Hunting Bird 1 |
| 40 | **Splinter Arrow 2**: Five enemies; splinters can cause bleeding. | 5 to 60 | 1.5 + 0.2 s | 8 s | 24 m | 5 (circle, radius 3.5 m) | 118% | 3.1% | Bleeding 35%, 10 s (6 s against players), 4% of the attack value every 2 s | Splinter Arrow 1 |
| 42 | **Long Draw 2**: 5 m more range. | 5 to 62 | at once | 1 s | self | 1 |  | 4% |  | Long Draw 1 |
| 44 | **Leaping Arrow 2**: Leaps across three targets. | 5 to 64 | 0 + 1.1 s | 6 s | 24 m | 3 (chain, jump 8 m) | 78% | 2% |  | Leaping Arrow 1 |
| 46 | **Aimed Shot 3**: 4 percentage points more critical chance, a bigger single shot. | 5 to 66 | 1.6 + 0 s | none | 24 m | 1 | 118% | 1.9% |  | Aimed Shot 2 |
| 48 | **Power Shot 2** (burst): More force, breaks armour more often. | 5 to 68 | 2.8 + 0 s | 60 s | 24 m | 1 | 451% | 3.4% | Armour broken 45%, 8 s (5 s against players) | Power Shot 1 |
| 50 | **Pinning Arrow 3**: Roots almost every time. | 5 to 70 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 90%, 4 s (1.5 s against players) | Pinning Arrow 2 |
| 52 | **Arrow Sequence 3**: Four arrows. | 5 to 72 | 0 + 2 s | 5 s | 24 m | 1 | 161% | 2.4% |  | Arrow Sequence 2 |
| 54 | **Steady Aim 3**: 31% more bow damage. | 5 to 74 | at once | 60 s | self | 1 |  | 4% |  | Steady Aim 2 |
| 56 | **Hunter's Eye 2**: With a bow in hand, two states work at half strength: blinded costs 10% weapon damage and halves the critical chance; shortsighted costs a quarter of the range. | 5 to 76 | passive | none | self | 1 |  | 0% |  | Hunter's Eye 1 |
| 58 | **Hunting Bird 3**: Even harder strikes that blind more often. | 5 to 78 | 0 + 1 s | 1 s | self | 1 | 120% per strike | 4% | Blinded 30%, 6 s (4 s against players) | Hunting Bird 2 |
| 60 | **Splinter Arrow 3**: Six enemies within 4 m, bleeding more often. | 4 to 76 | 1.7 + 0.2 s | 8 s | 24 m | 6 (circle, radius 4 m) | 132% | 3.4% | Bleeding 50%, 10 s (6 s against players), 4% of the attack value every 2 s | Splinter Arrow 2 |
| 62 | **Long Draw 3**: 6 m more range. | 4 to 78 | at once | 1 s | self | 1 |  | 4% |  | Long Draw 2 |
| 64 | **Leaping Arrow 3**: Four targets, leaps up to 10 m. | 5 to 79 | 0 + 1.3 s | 6 s | 24 m | 4 (chain, jump 10 m) | 95% | 2.3% |  | Leaping Arrow 2 |
| 67 | **Aimed Shot 4**: 5 percentage points more critical chance, the strongest filler of the line. | 5 to 77 | 1.8 + 0 s | none | 24 m | 1 | 132% | 2.2% |  | Aimed Shot 3 |
| 70 | **Power Shot 3** (burst): Breaks armour more often and for longer. | 5 to 80 | 3 + 0 s | 60 s | 24 m | 1 | 552% | 3.6% | Armour broken 60%, 10 s (6 s against players) | Power Shot 2 |
| 73 | **Pinning Arrow 4**: 100% base chance: always roots if the rank of the line equals your level and the target is neither higher in level nor protected, and does not block the arrow. | 4 to 77 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 100%, 4.5 s (1.5 s against players) | Pinning Arrow 3 |
| 76 | **Arrow Sequence 4**: Five arrows, the strongest sequence. | 4 to 80 | 0 + 2.5 s | 5 s | 24 m | 1 | 201% | 3% |  | Arrow Sequence 3 |

### How the families look and sound

- **Aimed Shot** (`BowShot`, today's `BowShot`; raises improve the damage). A calm full draw to the chin, a held breath, a clean release. *Picture:* A straight hair-thin line from bow to target with a short cross stroke at the end of the arrow. While the bow is drawn, a narrow bone-white shimmer lies on the shaft, brighter from step 3. *Sound:* A dry snap of the string, a narrow hiss, an impact like a small peg being driven in. *Opponents read:* The archer stands still and aims: only hard control interrupts the shot; running away does not help.
- **Pinning Arrow** (`PinningArrow`, today's `PinningArrow`; raises improve the damage). A quick shot from the hip, angled down, without a full draw. *Picture:* A flat line from the bow into the ground at the target's foot; a shaft stays there while the root holds. *Sound:* A short flat string snap, then the hard thud of a peg driven into wood and earth. *Opponents read:* An arrow stands by the foot: no walking, but striking and casting still work.
- **Arrow Sequence** (`ArrowVolley`; raises improve the damage). Several arrows between the fingers, nocked in quick succession without lowering the bow. *Picture:* Several parallel hairlines one after another onto the same point, the short cross strokes at the arrow ends lying over one another. With each hit a little dust jumps up in the direction of the shot. *Sound:* String snaps at short, even intervals, each with its own peg-like thud. *Opponents read:* The bow stays up and arrow follows arrow: many small hits on one target.
- **Steady Aim** (`SteadyAim`, today's `SteadyAim`; raises improve the effect). The bow lowers, the shoulders drop. One hand briefly shades the eyes, then a long look at the target. The gesture uses only the upper body, even while walking, and breaks off as soon as the next shot begins. *Picture:* A fine vertical line stands before the eye and follows the gaze. *Sound:* The string tightens softly, wood creaks, then quiet. *Opponents read:* Lowered bow and standing line: the next shots hit harder.
- **Hunting Bird** (`HuntingBird`; raises improve the damage). The arm rises, a whistle, the bird climbs and circles above the archer. To strike, it folds its wings and stoops. *Picture:* A bird, slightly wider than half the character's height, circles high enough above the archer to keep head and name clear. Its small shadow follows on the ground. Each strike is a steep straight line from above onto the target. *Sound:* A short whistle and wingbeats when called. Before each strike the air whistles briefly, then a sharp rake of talons. *Opponents read:* A shadow around the archer: every 8 s a strong strike comes from above while the archer attacks.
- **Hunter's Eye** (`KeenEye`; raises improve the effect). The gaze stays on the target while running. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* Recognisable only by its icon.
- **Splinter Arrow** (`SplinterArrow`; raises improve the damage). A heavy arrow with a thick head, drawn high and loosed steeply. *Picture:* A thick line falls steeply; short straight splinter lines spring from the impact to the edge of the area. Where they end, short straight strokes of dust with wide gaps mark that boundary for a moment. *Sound:* A heavy string snap, a long hiss, then bursting wood. *Opponents read:* The bow points at the sky: the target is hit for certain; bystanders should move away in time.
- **Long Draw** (`LongDraw`; raises improve the range). The archer tests the string and draws once past the ear. *Picture:* A fine thread of light runs along the string for 0.2 s. Then a level hairline runs forward from the bow and fades at the new range. *Sound:* A long creak of wood and string. *Opponents read:* A draw past the ear without a shot: this archer now hits from farther away.
- **Leaping Arrow** (`LeapingArrow`; raises improve the damage). A flat shot with a turned wrist; the arrow spins. *Picture:* A straight line flies to the first target and stands still, then a new one flies from there to the next. A small spark marks each point where it leaps off. Only one line is ever visible. *Sound:* One string snap, then a peg-like thud per target, each a little softer. *Opponents read:* The arrow stands in the first target and leaps straight on, up to 8 m, on step 3 up to 10 m: spreading out helps.
- **Power Shot** (`PowerShot`; raises improve the damage). A wide stance; the bow bends to its limit and the arms tremble with force. *Picture:* While aiming, three hair-thin lines stand to the left and right of the target and above it and close in with three jolts while the target darkens. Only during these jolts do fine straight rays run toward the arrowhead. Then everything stands still. After that a single line hits, twice as wide as that of an Aimed Shot. *Sound:* Three low surges with a soft creak of wood, each stronger, then 150 ms of silence while the arrow flies unheard, then a single heavy blow. *Opponents read:* Three jolts at the target, a standstill, then the impact: stun or knock down the archer, or raise a guard, now. Running away does not help.

## Polearm

Spear and halberd share this line; every ability works with both. Reach, several targets, stun.

8 families, 26 steps, 1134 skill points for all of it.

```mermaid
flowchart LR
  PiercingThrust["Piercing Thrust"]
  BroadSweep["Broad Sweep"]
  ShaftSequence["Shaft Sequence"]
  ShaftWhirl["Shaft Whirl"]
  CrushingBlow["Crushing Blow"]
  RootedFrame["Tough Frame"]
  WheelStrike["Wheel Strike"]
  FarThrust["Far Thrust"]
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Piercing Thrust 1**: Hits the target and one enemy behind it. The filler of the line. | 7 to 22 | 0 + 1 s | none | 4.5 m | 2 (lane, length 4.5 m) | 71% | 1.8% |  |  |
| 4 | **Broad Sweep 1**: Hits up to three enemies in front. | 8 to 28 | 0.4 + 1 s | 4 s | 4.5 m | 3 (fan, depth 4.5 m) | 119% | 2.5% |  |  |
| 7 | **Shaft Sequence 1**: Three hits on one target, the line's best single-target damage. | 9 to 34 | 0 + 2.2 s | 8 s | 4.5 m | 1 | 220% | 2.6% |  |  |
| 10 | **Shaft Whirl 1**: 35% less spell damage taken for 6 s. | 9 to 37 | at once | 12 s | self | 1 |  | 4% |  |  |
| 14 | **Crushing Blow 1**: Can stun, which also interrupts any cast. | 7 to 35 | 0.7 + 1.1 s | 8 s | 4.5 m | 1 | 162% | 2.2% | Stunned 35%, 2.5 s (2 s against players) |  |
| 17 | **Tough Frame 1**: With a polearm in hand, 8% more health. Your current health percentage stays the same when you swap weapons. | 9 to 53 | passive | none | self | 1 |  | 0% |  |  |
| 20 | **Wheel Strike 1**: Hits up to five enemies all around. The selected target is hit for certain; others can leave during the wind-up. | 7 to 41 | 1 + 1 s | 8 s | 4 m | 5 (circle, radius 4 m) | 170% | 3.6% |  |  |
| 24 | **Piercing Thrust 2**: A deeper thrust, more damage per second. | 7 to 45 | 0 + 1.2 s | none | 4.5 m | 2 (lane, length 4.5 m) | 88% | 2.2% |  | Piercing Thrust 1 |
| 27 | **Far Thrust 1**: Hits three enemies in a row up to 10 m away. | 7 to 48 | 0.8 + 1 s | 8 s | 10 m | 3 (lane, length 10 m) | 153% | 3.2% |  |  |
| 30 | **Broad Sweep 2**: There and back, two hits per target. | 7 to 51 | 0.4 + 1.2 s | 4 s | 4.5 m | 3 (fan, depth 4.5 m) | 136% | 2.9% |  | Broad Sweep 1 |
| 33 | **Crushing Blow 2**: Stuns more often; enemies stay stunned for longer. | 7 to 54 | 0.7 + 1.2 s | 8 s | 4.5 m | 1 | 171% | 2.3% | Stunned 40%, 3 s (2 s against players) | Crushing Blow 1 |
| 36 | **Shaft Sequence 2**: Four hits. | 9 to 72 | 0 + 2.8 s | 8 s | 4.5 m | 1 | 280% | 3.4% |  | Shaft Sequence 1 |
| 39 | **Shaft Whirl 2**: 42% less spell damage taken. | 7 to 60 | at once | 12 s | self | 1 |  | 4% |  | Shaft Whirl 1 |
| 42 | **Wheel Strike 2**: Six enemies, can lame them. | 7 to 63 | 1 + 1.1 s | 8 s | 4.5 m | 6 (circle, radius 4.5 m) | 170% | 3.8% | Lamed 40%, 4 s (3 s against players) | Wheel Strike 1 |
| 45 | **Piercing Thrust 3**: Reaches 5 m. | 7 to 66 | 0 + 1.2 s | none | 5 m | 2 (lane, length 5 m) | 90% | 2.2% |  | Piercing Thrust 2 |
| 48 | **Far Thrust 2**: Four enemies, can break the spell ward. | 7 to 69 | 0.8 + 1.1 s | 8 s | 11 m | 4 (lane, length 11 m) | 153% | 3.4% | Spell ward broken 40%, 8 s (5 s against players) | Far Thrust 1 |
| 51 | **Broad Sweep 3**: Four enemies, 5 m range. | 7 to 72 | 0.4 + 1.3 s | 4 s | 5 m | 4 (fan, depth 5 m) | 144% | 3.1% |  | Broad Sweep 2 |
| 54 | **Crushing Blow 3**: A heavier blow. | 7 to 75 | 0.8 + 1.3 s | 8 s | 4.5 m | 1 | 189% | 2.5% | Stunned 45%, 3.5 s (2.2 s against players) | Crushing Blow 2 |
| 56 | **Tough Frame 2**: With a polearm in hand, the rooted, lamed and chilled states are 20% shorter. | 7 to 77 | passive | none | self | 1 |  | 0% |  | Tough Frame 1 |
| 59 | **Shaft Sequence 3**: Burst: a 1 s wind-up, then five heavy hits. Shares its cooldown with no other step. | 7 to 80 | 1 + 2.5 s | 45 s | 4.5 m | 1 | 630% | 4.2% |  | Shaft Sequence 2 |
| 62 | **Shaft Whirl 3**: 50% less spell damage taken. | 6 to 80 | at once | 12 s | self | 1 |  | 4% |  | Shaft Whirl 2 |
| 64 | **Wheel Strike 3**: Eight enemies within 5 m, lames them more often. | 8 to 80 | 1 + 1.3 s | 8 s | 5 m | 8 (circle, radius 5 m) | 186% | 4.1% | Lamed 60%, 5 s (3 s against players) | Wheel Strike 2 |
| 67 | **Piercing Thrust 4**: A double thrust, the strongest filler of the line. | 6 to 79 | 0 + 1.5 s | none | 5 m | 2 (lane, length 5 m) | 115% | 2.7% |  | Piercing Thrust 3 |
| 70 | **Far Thrust 3**: Five enemies up to 12 m away, breaks the spell ward more often. | 5 to 80 | 0.8 + 1.4 s | 8 s | 12 m | 5 (lane, length 12 m) | 178% | 4% | Spell ward broken 60%, 10 s (6 s against players) | Far Thrust 2 |
| 73 | **Broad Sweep 4**: Five enemies, the heaviest frontal sweep. | 7 to 80 | 0.4 + 1.6 s | 4 s | 5 m | 5 (fan, depth 5 m) | 170% | 3.6% |  | Broad Sweep 3 |
| 76 | **Crushing Blow 4**: A double blow that stuns every second target; the roll is made on the second hit. | 4 to 80 | 0.8 + 1.7 s | 8 s | 5 m | 1 | 225% | 3% | Stunned 50%, 4 s (2.4 s against players) | Crushing Blow 3 |

### How the families look and sound

- **Piercing Thrust** (`PiercingThrust`; raises improve the damage). Both hands drive the shaft straight ahead with the rear hip, then it returns along the same path. *Picture:* A short, narrow band with a blunt end that drives past the tip of the weapon, through the first target to the second, and stops just behind it. Behind the first target it lights up once more. *Sound:* Wood slides through the hand, a short low rush of air, two dull hits. *Opponents read:* Shaft pointed straight at you: whoever stands behind another is hit as well.
- **Broad Sweep** (`BroadSweep`; raises improve the damage). The shaft lies along the forearm. The character draws it far out to the side until it is behind the hip, keeping it crosswise, then swings it across the front, from step 2 there and back. *Picture:* A broad band forming an 80-degree fan in front, stopping bluntly at its end. *Sound:* A slow low rush of air and one dull blow per swing and target. *Opponents read:* The shaft moves to one side: a blow across the front is next.
- **Shaft Sequence** (`ShaftSequence`; raises improve the damage). Thrust, strike with the butt, thrust: the weapon alternates between its two ends. Before the third hit the character makes one full turn, upright and tight, with the shaft held vertically close to the body. Step 3 first winds up wide for 1 s and holds still briefly. *Picture:* Short blunt bands from the front and the side in turn onto one target. On step 3, three blunt bands to the left and right of the target and above it first close in with three jolts while the target darkens, and the first hit carries the large band. *Sound:* Wood on body alternating with short rushes of air, the last hit deep and heavy. Before step 3, three low surges, each stronger, then 150 ms of silence. *Opponents read:* Both ends strike: a long sequence on one target, and the character is committed. Three jolts at the target announce step 3.
- **Shaft Whirl** (`ShaftWhirl`; raises improve the effect). The shaft spins upright in front of the body as the hands change grip. *Picture:* Two opposing pieces of band circle in front for 6 s, even while the character attacks; spells lose part of their force on them. Where a spell strikes, it breaks apart brightly in its own shape for 0.15 s. *Sound:* An even, deep thrum in time with the spin. *Opponents read:* Circling pieces of band in front: spells are weak against it, weapons hit as usual.
- **Crushing Blow** (`CrushingBlow`; raises improve the damage). The shaft rises straight overhead and falls on the target with full body weight. From step 3 the character leaps before the blow and lands in a crouch. *Picture:* A broad band falls straight down and ends bluntly; on a stun the target's outline shakes. *Sound:* A long downward rush, then a blow heavy in bass. *Opponents read:* Weapon high overhead: a stun is coming.
- **Tough Frame** (`RootedFrame`; raises improve the effect). An upright stance with the shaft planted on the ground. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* Recognisable only by its icon.
- **Wheel Strike** (`WheelStrike`; raises improve the damage). A full turn on the standing leg; the shaft runs once around the character at knee height. *Picture:* A broad band runs once around the character close to the ground, its start and blunt end staying apart. Dust follows the band's path, reaches the edge of the range and sinks back to the ground behind the blunt end within 0.3 s. *Sound:* A rush of air travels audibly around the character with a low scrape over the ground. *Opponents read:* The character ducks and turns away: the blow sweeps all around at leg height.
- **Far Thrust** (`FarThrust`; raises improve the damage). The whole body tenses for 0.3 s as if to throw a spear, the weapon far behind the shoulder. Then two quick steps in place and a fully extended thrust with one hand at the butt. *Picture:* A long straight band shoots past the tip and ends bluntly at full range. *Sound:* A gathering low rush of air along the shaft, then a deep thrust that moves away. *Opponents read:* Weapon drawn far back with its tip on you: the selected target is hit for certain; anyone behind it should step aside.

## Fire

Lasting damage, protection from spells and the strongest burst.

9 families, 28 steps, 1011 skill points for all of it.

```mermaid
flowchart LR
  FireBolt["Ember Shot"]
  FireWeapon["Emberbound Weapon"]
  GroundBlaze["Ground Blaze"]
  FlamePillar["Pillar of Flame"]
  InnerWarmth["Inner Warmth"]
  HotBlood["Hot Blood"]
  FlameScreen["Flame Screen"]
  SeekingGlow["Seeking Glow"]
  TinderCraft["Tinder Craft"]
  FireBolt -->|"1 to 1"| FireWeapon
  FireBolt -->|"1 to 1"| GroundBlaze
  GroundBlaze -->|"1 to 1"| FlamePillar
  FireWeapon -->|"1 to 1"| HotBlood
  InnerWarmth -->|"1 to 1"| FlameScreen
  GroundBlaze -->|"1 to 1"| SeekingGlow
  FireBolt -->|"2 to 1"| TinderCraft
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Ember Shot 1**: Single shot, the line's filler without cooldown. | 7 to 22 | 1 + 0 s | none | 20 m | 1 | 80% | 1.2% |  |  |
| 6 | **Emberbound Weapon 1**: For 5 s every direct hit from a weapon or spell deals 9% extra fire damage. Burning is rolled once per skill and target. | 7 to 27 | at once | 5 s | self | 1 |  | 1% | Burning 15%, 10 s (6 s against players) | Ember Shot 1 |
| 9 | **Ground Blaze 1**: Fire bursts up beneath the target and up to two enemies beside it. | 7 to 30 | 0.5 + 1 s | 6 s | 20 m | 3 (circle, radius 2.5 m) | 127.5% | 2.7% |  | Ember Shot 1 |
| 12 | **Inner Warmth 1**: 10 min: Burning, Chilled, Frozen and Electrified land on you 15% less often and last for 15% less time. | 4 to 32 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  |  |
| 15 | **Hot Blood 1**: 10 min: you deal 4% more weapon damage. | 5 to 35 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Emberbound Weapon 1 |
| 19 | **Flame Screen 1**: Absorbs spell damage up to 30% of comparison life and prevents knockdown. The screen stands until it breaks or your mana runs out, and costs 1.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 5 to 39 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Inner Warmth 1 |
| 22 | **Ember Shot 2**: Two shots in quick succession that can set the target burning. | 7 to 43 | 1 + 0.5 s | none | 20 m | 1 | 127.5% | 1.8% | Burning 20%, 10 s (6 s against players) | Ember Shot 1 |
| 26 | **Emberbound Weapon 2**: For 6 s every direct hit from a weapon or spell deals 10% extra fire damage. Burning is rolled once per skill and target. | 7 to 47 | at once | 6 s | self | 1 |  | 1.2% | Burning 20%, 10 s (6 s against players) | Emberbound Weapon 1 |
| 29 | **Pillar of Flame 1**: Burst: the heaviest single blow of the three elements. Always hits the target, and also up to two enemies standing close to it when the pillar goes off. | 7 to 50 | 1.5 + 1 s | 60 s | 20 m | 3 (circle, radius 2 m) | 510% | 9% |  | Ground Blaze 1 |
| 30 | **Tinder Craft 1**: Your own burning deals 30% more damage. | 4 to 50 | passive | none | self | 1 |  | 0% |  | Ember Shot 2 |
| 33 | **Ground Blaze 2**: Larger circle in two waves, can set enemies burning. | 7 to 54 | 1 + 0.8 s | 7 s | 20 m | 4 (circle, radius 3 m) | 140.8% | 3.2% | Burning 20%, 10 s (6 s against players) | Ground Blaze 1 |
| 36 | **Seeking Glow 1**: 10 s: hidden enemies and players within 6 m become visible and cannot hide again for 5 s. Only your side sees this. Works as a lantern at night. | 3 to 57 | 0.3 + 0.7 s | 30 s | self | 8 (circle, radius 6 m) |  | 4% |  | Ground Blaze 1 |
| 39 | **Inner Warmth 2**: 10 min: Burning, Chilled, Frozen and Electrified land on you 25% less often and last for 25% less time. | 4 to 59 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Inner Warmth 1 |
| 42 | **Ember Shot 3**: Larger shots. Burning takes hold more reliably on players and higher-level enemies. | 7 to 63 | 1.3 + 0.5 s | none | 20 m | 1 | 154.8% | 2.2% | Burning 30%, 10 s (6 s against players) | Ember Shot 2 |
| 45 | **Hot Blood 2**: 10 min: you deal 5% more weapon damage. | 5 to 65 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Hot Blood 1 |
| 47 | **Flame Screen 2**: Absorbs spell damage up to 40% of comparison life and prevents knockdown. The screen stands until it breaks or your mana runs out, and costs 2% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 5 to 67 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Flame Screen 1 |
| 49 | **Emberbound Weapon 3**: For 7 s every direct hit from a weapon or spell deals 11% extra fire damage. Burning is rolled once per skill and target. | 7 to 70 | at once | 7 s | self | 1 |  | 1.4% | Burning 25%, 10 s (6 s against players) | Emberbound Weapon 2 |
| 51 | **Pillar of Flame 2** (burst): Taller pillar with a wider radius. | 7 to 72 | 1.5 + 1 s | 60 s | 20 m | 3 (circle, radius 2.5 m) | 573.8% | 9% |  | Pillar of Flame 1 |
| 52 | **Ground Blaze 3**: Five targets, burning more often. | 7 to 73 | 1 + 1 s | 7 s | 20 m | 5 (circle, radius 3.5 m) | 153% | 3.6% | Burning 25%, 10 s (6 s against players) | Ground Blaze 2 |
| 55 | **Tinder Craft 2**: Your own burning deals 60% more damage. | 4 to 75 | passive | none | self | 1 |  | 0% |  | Tinder Craft 1 |
| 58 | **Inner Warmth 3**: 10 min: Burning, Chilled, Frozen and Electrified land on you 35% less often and last for 35% less time. | 4 to 78 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Inner Warmth 2 |
| 61 | **Ember Shot 4**: One heavy, broad tongue of flame: a large single hit, longer cast, easier to interrupt. | 7 to 75 | 1.7 + 0.5 s | none | 20 m | 1 | 189.2% | 2.6% | Burning 40%, 10 s (6 s against players) | Ember Shot 3 |
| 64 | **Seeking Glow 2**: 20 s: hidden enemies and players within 12 m become visible and cannot hide again for 8 s. Only your side sees this. Works as a lantern at night. | 3 to 79 | 0.3 + 0.7 s | 30 s | self | 8 (circle, radius 12 m) |  | 4% |  | Seeking Glow 1 |
| 67 | **Hot Blood 3**: 10 min: you deal 6% more weapon damage. | 5 to 77 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Hot Blood 2 |
| 70 | **Emberbound Weapon 4**: For 8 s every direct hit from a weapon or spell deals 12% extra fire damage. Burning is rolled once per skill and target. | 7 to 77 | at once | 8 s | self | 1 |  | 1.6% | Burning 30%, 10 s (6 s against players) | Emberbound Weapon 3 |
| 73 | **Flame Screen 3**: Absorbs spell damage up to 50% of comparison life and prevents knockdown. The screen stands until it breaks or your mana runs out, and costs 2.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 5 to 78 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Flame Screen 2 |
| 74 | **Pillar of Flame 3** (burst): Can defeat characters with little health in one blow. Up to four targets. | 6 to 80 | 1.5 + 1 s | 60 s | 20 m | 4 (circle, radius 3 m) | 637.5% | 9% |  | Pillar of Flame 2 |
| 76 | **Ground Blaze 4**: Very large area in three waves with a long, visible build-up. | 4 to 80 | 1.5 + 1 s | 8.5 s | 20 m | 6 (circle, radius 5 m) | 187% | 4.5% | Burning 35%, 10 s (6 s against players) | Ground Blaze 3 |

### How the families look and sound

- **Ember Shot** (`FireBolt`, today's `FireBolt`; raises improve the damage). One hand scoops in a soft arc from the hip and pushes forward while the rear foot turns. *Picture:* A tongue of flame leaves the hand, on steps 2 and 3 a second one right after it, and tumbles forward, sparks rising behind it. At the target it bursts open: first a bright core, then fire that rolls upward. *Sound:* Soft roar on release, fluttering flight; the impact flares wider and crackles briefly. *Opponents read:* A tumbling tongue of flame can be seen in flight: time to raise a guard before it lands.
- **Emberbound Weapon** (`FireWeapon`; raises improve the effect). No body motion of its own: in mid-swing the flame runs from the right hand into the weapon. *Picture:* Small tongues of flame stand upright on the element area of the weapon however it is held, and fire also wraps the right hand, on a bow the one that draws the string. At the start it blazes twice as high for 0.2 s, then settles. The tongues lag behind during a swing. With every step it grows larger and brighter and changes colour, from ember red over orange and golden orange to a white core. *Sound:* A brushing flare, then a soft flutter that swells with every swing. *Opponents read:* The weapon's outline flickers upward: hits can now set you burning.
- **Ground Blaze** (`GroundBlaze`; raises improve the damage). A small, upright tongue of flame stands in each hand. From step 2 the arms first wind up with them in one wide swing. Then both hands reach low to the ground and tear the embers upward with the whole body. *Picture:* A circle starts to glow on the ground, then many broad tongues of flame shoot up from it at once and tear off at the top. On higher steps they rise in two or three waves from the inside out. *Sound:* Soft intake of air at ground level, then a broad roar upward, followed by scattered crackle. *Opponents read:* First the ground glows in a circle, then the fire rises. The chosen target is always hit. Bystanders escape only by moving away before it goes off.
- **Pillar of Flame** (`FlamePillar`; raises improve the damage). The character stands upright; both arms rise at the sides in three jerks, then the fists close above the head and hold still. Then the arms fall away to the sides. *Picture:* Three upright tongues of flame stand to the left and right of the target and above it, and close in with three jerks while the target darkens. With each jerk a little dust slides a short way toward the target. Individual small tongues light up at the edge of the area in the same rhythm. Then everything stands still, the dust included. After that one tongue as tall as a house shoots up, broad at the base and ragged at the top. *Sound:* Three deep surges with a soft roar on top, a short moment of silence, then one broad, deep outburst rushing away upward. *Opponents read:* Three upright tongues of flame at the target, three jerks, standstill: 1.5 s for a screen, a shield or an interrupt, as long as you can act. While you are frozen or knocked down, only your group can help. Running does not help the chosen target. The small tongues show bystanders how far the pillar reaches.
- **Inner Warmth** (`InnerWarmth`; raises improve the effect). Both palms rest on the belly; the shoulders sink with the exhale. *Picture:* One calm tongue of flame rises from belly to chest, stays there briefly, then draws inward, and the chest glows briefly. Steam lifts off the shoulders. *Sound:* Quiet, even roar that fades inward instead of flaring up. *Opponents read:* Not an attack. Afterwards Burning, Chilled, Frozen and Electrified take hold less often and do not last as long.
- **Hot Blood** (`HotBlood`; raises improve the effect). The fist strikes the chest once and the body straightens. Once the tongues of flame have torn off at the shoulders, one arm shoots up. As it does, a single tongue flares at each foot for 0.4 s, no higher than the knee. *Picture:* Short tongues of flame run from both fists up the arms and tear off at the shoulders, twice in time with the heartbeat. *Sound:* Fist on cloth, then two short flares in time with the heartbeat. *Opponents read:* Not an attack. This character's weapon hits harder afterwards.
- **Flame Screen** (`FlameScreen`; raises improve what the wall can take). Both hands draw a circle in front of the body and hold it with bent knees. *Picture:* Man-high tongues of flame stand close together in a circle around the character. Their height shows how much the screen can still take. *Sound:* Even roar; an absorbed spell hisses briefly and fades. *Opponents read:* Waving curtain: spells fizzle, weapons pass through. When it sinks it is nearly spent.
- **Seeking Glow** (`SeekingGlow`; raises improve the radius). The hand lifts an ember to eye level and the gaze follows it once around. *Picture:* A small tongue of flame stands above the hand. Its light runs once brightly across the ground to the edge of its reach. After that it keeps lighting the ground out to that edge, but more dimly, like the light of a lantern, and moves with the character. A second tongue ignites above anyone it finds. *Sound:* Quiet flutter; when it finds someone, it flares briefly at that spot. *Opponents read:* Travelling light without damage: anyone hidden inside the circle becomes visible.
- **Tinder Craft** (`TinderCraft`; raises improve the effect). No motion, always active. *Picture:* Burning on the target flares higher. *Sound:* Burning on the target crackles more densely. *Opponents read:* This character's burning flares visibly higher than that of others.

## Ice

Slows, freezes, draws enemies and protects from weapons.

9 families, 30 steps, 1090 skill points for all of it.

```mermaid
flowchart LR
  IceNeedle["Frost Needle"]
  FrostGuard["Frost Plate"]
  IceWeapon["Rimebound Weapon"]
  FrostCircle["Frost Circle"]
  IceWall["Ice Bulwark"]
  IceGrip["Ice Grip"]
  IceFall["Icefall"]
  ManaRime["Mana Rime"]
  WinterSkin["Winter Skin"]
  IceNeedle -->|"1 to 1"| IceWeapon
  IceNeedle -->|"1 to 1"| FrostCircle
  FrostGuard -->|"1 to 1"| IceWall
  IceNeedle -->|"2 to 1"| IceGrip
  IceGrip -->|"1 to 1"| IceFall
  FrostGuard -->|"2 to 1"| ManaRime
  FrostGuard -->|"2 to 1"| WinterSkin
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Frost Needle 1**: Single splinter, the line's filler. Can slow. | 7 to 22 | 0.8 + 0.2 s | none | 20 m | 1 | 80% | 1.2% | Chilled 20%, 4 s (2 s against players) |  |
| 4 | **Frost Plate 1**: For 10 min you take 4% less weapon damage. | 4 to 24 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  |  |
| 7 | **Rimebound Weapon 1**: For 5 s every direct hit from a weapon or spell deals 6% extra ice damage. Chilled is rolled once per skill and target. | 6 to 25 | at once | 5 s | self | 1 |  | 1% | Chilled 20%, 4 s (2 s against players) | Frost Needle 1 |
| 11 | **Frost Circle 1**: Hits up to three enemies around the character and can slow them. Provokes the NPC enemies it hits as strongly as a hit for 500% damage, but only those already attacking you, your group or the caravan you escort. | 7 to 32 | 0.5 + 1 s | 8 s | self | 3 (circle, radius 4 m) | 121.1% | 2.7% | Chilled 50%, 4 s (2 s against players) | Frost Needle 1 |
| 14 | **Ice Bulwark 1**: Absorbs weapon damage up to 30% of comparison life and prevents knockdown. The bulwark stands until it breaks or your mana runs out, and costs 1.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 5 to 34 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Frost Plate 1 |
| 17 | **Frost Needle 2**: Larger splinter, slows more often and for longer. | 7 to 38 | 1 + 0.4 s | none | 20 m | 1 | 113.4% | 1.7% | Chilled 25%, 5 s (2.5 s against players) | Frost Needle 1 |
| 20 | **Ice Grip 1**: Freezes a single target with a 60% chance, enemies for 4 s, players for 2 s. Provokes an NPC enemy as strongly as a hit for 500% damage. | 7 to 41 | 0.5 + 0.5 s | 20 s | 20 m | 1 | 60% | 1.2% | Frozen 60%, 4 s (2 s against players) | Frost Needle 2 |
| 23 | **Frost Plate 2**: For 10 min you take 6% less weapon damage. | 4 to 43 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Frost Plate 1 |
| 27 | **Rimebound Weapon 2**: For 6 s every direct hit from a weapon or spell deals 7% extra ice damage. Chilled is rolled once per skill and target. | 6 to 45 | at once | 6 s | self | 1 |  | 1.2% | Chilled 25%, 4 s (2 s against players) | Rimebound Weapon 1 |
| 29 | **Icefall 1**: Burst: a heavy single blow from above that can slow. | 7 to 50 | 1.2 + 0.8 s | 60 s | 20 m | 1 | 280% | 4.5% | Chilled 50%, 4 s (2 s against players) | Ice Grip 1 |
| 30 | **Mana Rime 1**: For 60 s, 20% of every hit is paid from mana at 1.5 mana per point of damage. Ends when mana runs out. The same skill switches it off. | 4 to 50 | 0 + 1 s | 120 s | self | 1 |  | 4% |  | Frost Plate 2 |
| 33 | **Winter Skin 1**: Enemies that hit you in melee are Chilled with a 10% chance. At most one roll every 2 s, not against players. | 4 to 53 | passive | none | self | 1 |  | 0% | Chilled 10%, 4 s (not against players) | Frost Plate 2 |
| 36 | **Frost Circle 2**: Four enemies, slows more often. Provokes the NPC enemies it hits as strongly as a hit for 600% damage. | 7 to 57 | 1 + 0.8 s | 8 s | self | 4 (circle, radius 4.5 m) | 145.3% | 3.2% | Chilled 60%, 5 s (2.5 s against players) | Frost Circle 1 |
| 39 | **Ice Bulwark 2**: Absorbs weapon damage up to 40% of comparison life and prevents knockdown. The bulwark stands until it breaks or your mana runs out, and costs 2% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 5 to 59 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Ice Bulwark 1 |
| 41 | **Frost Needle 3**: Two splinters with one shared roll for Chilled. | 7 to 62 | 1.3 + 0.4 s | none | 20 m | 1 | 141.1% | 2% | Chilled 30%, 6 s (2.5 s against players) | Frost Needle 2 |
| 44 | **Ice Grip 2**: Freezes a single target with a 70% chance, enemies for 5 s, players for 2.5 s. Provokes an NPC enemy as strongly as a hit for 650% damage. | 7 to 65 | 0.7 + 0.5 s | 20 s | 20 m | 1 | 72% | 1.4% | Frozen 70%, 5 s (2.5 s against players) | Ice Grip 1 |
| 46 | **Frost Plate 3**: For 10 min you take 9% less weapon damage. | 4 to 66 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Frost Plate 2 |
| 49 | **Rimebound Weapon 3**: For 7 s every direct hit from a weapon or spell deals 8% extra ice damage. Chilled is rolled once per skill and target. | 6 to 67 | at once | 7 s | self | 1 |  | 1.4% | Chilled 30%, 4 s (2 s against players) | Rimebound Weapon 2 |
| 51 | **Icefall 2** (burst): Larger block, slows more often. | 7 to 72 | 1.2 + 0.8 s | 60 s | 20 m | 1 | 300% | 4.5% | Chilled 60%, 5 s (2.5 s against players) | Icefall 1 |
| 52 | **Mana Rime 2**: For 60 s, 30% of every hit is paid from mana at 1.5 mana per point of damage. Ends when mana runs out. The same skill switches it off. | 4 to 72 | 0 + 1 s | 120 s | self | 1 |  | 4% |  | Mana Rime 1 |
| 54 | **Frost Circle 3**: Five enemies, the first step that can freeze. Provokes the NPC enemies it hits as strongly as a hit for 700% damage. | 7 to 75 | 1 + 1 s | 12 s | self | 5 (circle, radius 5 m) | 149.6% | 3.6% | Chilled 70%, 6 s (3 s against players); Frozen 15%, 3 s (1.5 s against players) | Frost Circle 2 |
| 57 | **Frost Needle 4**: Three splinters in a row, the line's strongest filler. | 7 to 78 | 1.7 + 0.5 s | none | 20 m | 1 | 187% | 2.6% | Chilled 35%, 7 s (3 s against players) | Frost Needle 3 |
| 60 | **Winter Skin 2**: Enemies that hit you in melee are Chilled with an 18% chance. At most one roll every 2 s, not against players. | 4 to 80 | passive | none | self | 1 |  | 0% | Chilled 18%, 4 s (not against players) | Winter Skin 1 |
| 63 | **Ice Bulwark 3**: Absorbs weapon damage up to 50% of comparison life and prevents knockdown. The bulwark stands until it breaks or your mana runs out, and costs 2.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 5 to 78 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Ice Bulwark 2 |
| 66 | **Ice Grip 3**: Freezes a single target with an 80% chance, enemies for 6 s, players for 3 s. Provokes an NPC enemy as strongly as a hit for 800% damage. | 7 to 80 | 1 + 0.5 s | 20 s | 20 m | 1 | 90% | 1.8% | Frozen 80%, 6 s (3 s against players) | Ice Grip 2 |
| 68 | **Frost Plate 4**: For 10 min you take 12% less weapon damage. | 4 to 80 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Frost Plate 3 |
| 71 | **Rimebound Weapon 4**: For 8 s every direct hit from a weapon or spell deals 10% extra ice damage. Chilled is rolled once per skill and target. | 6 to 77 | at once | 8 s | self | 1 |  | 1.6% | Chilled 35%, 4 s (2 s against players) | Rimebound Weapon 3 |
| 73 | **Icefall 3** (burst): The line's strongest single blow. | 7 to 80 | 1.2 + 0.8 s | 60 s | 20 m | 1 | 320% | 4.5% | Chilled 70%, 6 s (3 s against players) | Icefall 2 |
| 74 | **Mana Rime 3**: For 60 s, 40% of every hit is paid from mana at 1.5 mana per point of damage. Ends when mana runs out. The same skill switches it off. | 4 to 78 | 0 + 1 s | 120 s | self | 1 |  | 4% |  | Mana Rime 2 |
| 77 | **Frost Circle 4**: 6 m radius, long build-up, freezes one in four. Provokes the NPC enemies it hits as strongly as a hit for 800% damage. | 3 to 80 | 1.5 + 1 s | 12 s | self | 6 (circle, radius 6 m) | 174.2% | 4.5% | Chilled 80%, 6 s (3 s against players); Frozen 25%, 4 s (2 s against players) | Frost Circle 3 |

### How the families look and sound

- **Frost Needle** (`IceNeedle`; raises improve the damage). Two fingers point straight at the target; the arm stays rigid after the thrust. *Picture:* A six-sided splinter grows in two jerks in front of the fingers, flies straight without spinning and stays stuck in the target. Three to five short splinters stand out along its shaft, all slanting backward in the same direction, and snap off after 0.3 s. *Sound:* Dry cracking as it grows, barely audible flight, one short crack at the target, then silence. *Opponents read:* A rigid edge on a straight path. Splinters on the legs mean: slowed.
- **Frost Plate** (`FrostGuard`, today's `FrostGuard`; raises improve the effect). Both forearms strike together, crossed in front of the chest; the character stands still for a moment. *Picture:* Angular plates grow in two surges, first over chest and shoulders, then over the forearms, and lie flat afterwards. Only their edges stay visible. On activation, thin low mist creeps at most one step away from the feet for 1 s; danger signs on the ground always lie on top of it. *Sound:* Two dry cracks that fade out quietly. Hits on it sound blunt and splinter. *Opponents read:* Angular edges on shoulders and arms: this character withstands weapons slightly better, but not spells.
- **Rimebound Weapon** (`IceWeapon`; raises improve the effect). No body motion of its own: the hand tightens on the grip in mid-swing. *Picture:* Splinters grow in two jerks on the element area of the weapon and then stand rigidly outward, and cold vapour wraps the right hand, on a bow the one that draws the string. The splinters do not move during a swing. The vapour sinks down. With every step they grow longer and brighter, from deep blue to icy white. On an unleashed weapon a dark gap separates them from the jade fringe. *Sound:* A short crackle running across the element area, then only a short crack on hits. *Opponents read:* The weapon looks wider and jagged: hits can now slow.
- **Frost Circle** (`FrostCircle`; raises improve the damage). A short, high leap from a crouch, then one knee and both palms come down hard on the ground; the head stays lowered. *Picture:* Straight cracks push outward from the character in two jerks and spikes stand up from them. They stay rigid for a moment, then fall apart. *Sound:* A tearing in the ground that comes closer in two surges, one hard break, then quiet crumbling. *Opponents read:* The character crouches and leaps: the ground splits when it lands. Whoever stands in the circle at that moment is hit.
- **Ice Bulwark** (`IceWall`; raises improve what the wall can take). One foot stamps, both fists pull up close to the body and stay there. *Picture:* Six-sided pillars push up in two jerks, packed close together, and form a closed shape, pointed at the top and almost twice as tall as the character. A collar of spikes stands at the base. The character stays recognizable through the ice; their name and any burst sign on them always stand in front of it. Cracks in the pillars show how much the bulwark can still take. *Sound:* Two hard thrusts from the ground, then silence. Weapon hits splinter drily. *Opponents read:* Angular pillars: weapons bounce off, spells pass through. Many cracks mean it is almost broken.
- **Ice Grip** (`IceGrip`; raises improve the damage). The open hand reaches for the target and slowly closes into a fist. *Picture:* Flat rime with straight edges shoots out beneath the target's feet. In the same surge splinters grow up to the knees, in the second up to the chest. If the freeze takes hold, the second one holds it; otherwise the splinters break off at once. *Sound:* Two cracks, the second denser than the first, then a faint crackling. *Opponents read:* The ice starts at your own feet, not at the caster. The spell can be interrupted until the second surge.
- **Icefall** (`IceFall`; raises improve the damage). One arm rises vertically in three jerks, holds still at the top, then drops straight down as the fist closes. *Picture:* Three splinters point at the target from the left, the right and above and close in with three jerks while the target darkens. Everything stands still, then a man-high, six-sided block drops vertically, point first. On impact two or three small splinters break off it and come to rest close to the target. *Sound:* Three deep, dull surges with dry cracking on top, silence, then a single heavy break. *Opponents read:* Three points aim at the target, three jerks, standstill: then the block falls. Anyone able to act has 1.2 s for a shield or an interrupt. The sign moves with the target, so running does not help.
- **Mana Rime** (`ManaRime`; raises improve the effect). One hand moves from crown to belt without touching the body. *Picture:* A thin layer of flat hexagons lies close to the outline and glows faintly about every 1.5 s. One hexagon pops out on each hit and grows back. *Sound:* Fine, short tearing when it forms; hits crack brightly and quietly. *Opponents read:* Flat hexagons instead of thick plates: health falls more slowly, mana falls instead. Once mana runs out, the layer drops.
- **Winter Skin** (`WinterSkin`; raises improve the chance). No motion, always active. *Picture:* Fine straight lines of rime on collar and sleeves. When the chill takes hold of an enemy that strikes the character in melee, two splinters jump to its legs. *Sound:* Silent; a single quiet crack when the splinters jump. *Opponents read:* The attacker suddenly has splinters on the legs although the character did nothing.

## Lightning

Several targets at once, movement and speed.

9 families, 26 steps, 1012 skill points for all of it.

```mermaid
flowchart LR
  Spark["Spark Snap"]
  ChargedMind["Charged Mind"]
  LightningWeapon["Stormbound Weapon"]
  ArcChain["Arc Chain"]
  SkyStrike["Sky Strike"]
  Grounding["Grounding"]
  QuickStride["Quick Stride"]
  FlashStep["Flash Step"]
  LowResistance["Short Path"]
  Spark -->|"1 to 1"| LightningWeapon
  Spark -->|"1 to 1"| ArcChain
  ArcChain -->|"1 to 1"| SkyStrike
  QuickStride -->|"1 to 1"| FlashStep
  Spark -->|"2 to 1"| LowResistance
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Spark Snap 1**: Hits the target and one enemy beside it, the line's filler. The cooldown it had in the probe is dropped. | 7 to 22 | 0 + 1 s | none | 12 m | 2 (circle, radius 2.5 m) | 68% | 1.8% |  |  |
| 5 | **Charged Mind 1**: 10 min: you deal 5% more spell damage. | 5 to 25 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  |  |
| 9 | **Stormbound Weapon 1**: For 5 s every direct hit deals 6% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 15% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 7 to 30 | at once | 5 s | self | 1 |  | 1% | Electrified 15%, 6 s (4 s against players) | Spark Snap 1 |
| 13 | **Arc Chain 1**: Jumps to up to three enemies, each at most once. | 7 to 34 | 0.5 + 1 s | 6 s | 20 m | 3 (chain, jump 4 m) | 127.5% | 2.7% |  | Spark Snap 1 |
| 16 | **Grounding 1**: For 30 s the next 3 hits against you deal 30% less damage. Damage over time uses no charge. | 5 to 36 | 0 + 1 s | 30 s | self | 1 |  | 4% |  |  |
| 19 | **Quick Stride 1**: 5 min: 15% faster on foot. Suspended for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while lamed, with cargo and for 10 s after handing it over. Speed effects do not stack; the highest counts. | 5 to 39 | 0 + 1 s | 10 s | self | 1 |  | 4% |  |  |
| 23 | **Spark Snap 2**: Stronger snap, jumps slightly farther. | 7 to 44 | 0 + 1.2 s | none | 12 m | 2 (circle, radius 3 m) | 83.6% | 2.2% |  | Spark Snap 1 |
| 26 | **Stormbound Weapon 2**: For 6 s every direct hit deals 8% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 20% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 7 to 47 | at once | 6 s | self | 1 |  | 1.2% | Electrified 20%, 6 s (4 s against players) | Stormbound Weapon 1 |
| 28 | **Sky Strike 1**: Burst: a heavy single blow with the shortest wind-up. | 7 to 49 | 1 + 0.5 s | 45 s | 20 m | 1 | 225% | 3.5% |  | Arc Chain 1 |
| 30 | **Short Path 1**: Attack spells of all lines cost 8% less mana. Healing and guards do not. | 7 to 51 | passive | none | self | 1 |  | 0% |  | Spark Snap 2 |
| 34 | **Flash Step 1**: Step of up to 10 m to a point in the same zone that can be reached on foot by a path no longer than 1.5 times the distance. Blocked for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while rooted or lamed, with cargo and for 10 s after handing it over. | 7 to 55 | 0.5 + 0.5 s | 20 s | 10 m | 1 |  | 4% |  | Quick Stride 1 |
| 37 | **Arc Chain 2**: Four enemies, can electrify. | 7 to 58 | 0.8 + 1 s | 6 s | 20 m | 4 (chain, jump 4.5 m) | 140.8% | 3.2% | Electrified 25%, 6 s (4 s against players) | Arc Chain 1 |
| 40 | **Charged Mind 2**: 10 min: you deal 6% more spell damage. | 5 to 60 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Charged Mind 1 |
| 43 | **Grounding 2**: For 30 s the next 4 hits against you deal 30% less damage. Damage over time uses no charge. | 5 to 63 | 0 + 1 s | 30 s | self | 1 |  | 4% |  | Grounding 1 |
| 46 | **Quick Stride 2**: 5 min: 20% faster on foot. Suspended for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while lamed, with cargo and for 10 s after handing it over. Speed effects do not stack; the highest counts. | 5 to 66 | 0 + 1 s | 10 s | self | 1 |  | 4% |  | Quick Stride 1 |
| 49 | **Stormbound Weapon 3**: For 7 s every direct hit deals 10% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 25% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 7 to 70 | at once | 7 s | self | 1 |  | 1.4% | Electrified 25%, 6 s (4 s against players) | Stormbound Weapon 2 |
| 52 | **Spark Snap 3**: Double snap on up to three enemies, can electrify. | 7 to 73 | 0 + 1.5 s | none | 12 m | 3 (circle, radius 3 m) | 107.1% | 2.7% | Electrified 20%, 6 s (4 s against players) | Spark Snap 2 |
| 54 | **Sky Strike 2** (burst): Stronger strike. | 7 to 75 | 1 + 0.5 s | 45 s | 20 m | 1 | 240% | 3.5% |  | Sky Strike 1 |
| 56 | **Short Path 2**: Attack spells of all lines cost 15% less mana. Healing and guards do not. | 7 to 77 | passive | none | self | 1 |  | 0% |  | Short Path 1 |
| 60 | **Arc Chain 3**: Five enemies, jumps up to 5 m. | 7 to 74 | 1 + 1.2 s | 6.5 s | 20 m | 5 (chain, jump 5 m) | 168.3% | 4% | Electrified 30%, 8 s (4 s against players) | Arc Chain 2 |
| 63 | **Charged Mind 3**: 10 min: you deal 7% more spell damage. | 5 to 78 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Charged Mind 2 |
| 67 | **Flash Step 2**: Step of up to 15 m to a point in the same zone that can be reached on foot by a path no longer than 1.5 times the distance. Blocked for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while rooted or lamed, with cargo and for 10 s after handing it over. | 7 to 74 | 0.5 + 0.5 s | 20 s | 15 m | 1 |  | 4% |  | Flash Step 1 |
| 70 | **Grounding 3**: For 30 s the next 5 hits against you deal 30% less damage. Damage over time uses no charge. | 5 to 80 | 0 + 1 s | 30 s | self | 1 |  | 4% |  | Grounding 2 |
| 73 | **Quick Stride 3**: 5 min: 25% faster on foot. Suspended for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while lamed, with cargo and for 10 s after handing it over. Speed effects do not stack; the highest counts. | 5 to 78 | 0 + 1 s | 10 s | self | 1 |  | 4% |  | Quick Stride 2 |
| 74 | **Sky Strike 3** (burst): The line's heaviest blow on a single target. | 6 to 80 | 1 + 0.5 s | 45 s | 20 m | 1 | 255% | 3.5% |  | Sky Strike 2 |
| 76 | **Stormbound Weapon 4**: For 8 s every direct hit deals 12% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 30% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 4 to 80 | at once | 8 s | self | 1 |  | 1.6% | Electrified 30%, 6 s (4 s against players) | Stormbound Weapon 3 |

### How the families look and sound

- **Spark Snap** (`Spark`, today's `Spark`; raises improve the damage). The fingers snap forward from the hip; the body is already in its end pose. *Picture:* A short zigzag line stands at once between hand and target; one branch jumps to the enemy beside it. It is gone after two frames. On step 3 it stands twice in quick succession, with up to two branches. Over the following half second two or three small branches flash on the target one at a time, each for two frames at most. *Sound:* A single hard crack, dry and without lead-in; two of them on step 3. *Opponents read:* No flight and no warning, but only 12 m of reach. Distance protects.
- **Charged Mind** (`ChargedMind`; raises improve the effect). Index and middle fingers tap both temples; the gaze goes up. *Picture:* First a zigzag flashes at each hand. Then two short zigzags jump from temple to temple; after that, one occasionally twitches at the hands or the temples, but not at the right hand while Stormbound Weapon is active. *Sound:* Two quick, thin cracks, then a crackle that breaks off within half a second. *Opponents read:* Not an attack. This character's spells hit harder afterwards.
- **Stormbound Weapon** (`LightningWeapon`; raises improve the effect). No body motion of its own: a jolt runs through the wrist in mid-swing. *Picture:* At the start three zigzags flash on the weapon at once, for at most 0.1 s. After that only one zigzag at a time jumps across its element area, also for at most 0.1 s. After every flash, including the first, the weapon stays bare for at least twice as long. A small ball keeps glowing at the right hand, on a bow the one that draws the string. With every step ball and zigzags grow and change colour, from sulphur yellow to royal blue. On a hit a branch jumps onward. *Sound:* Irregular, very short cracks with pauses; hits end with a hard snap. *Opponents read:* The weapon flickers on and off: whoever stands near the target is hit too. Hits can electrify.
- **Arc Chain** (`ArcChain`; raises improve the damage). Both arms are flung apart; after the discharge one hand stays pointed at the first target. *Picture:* A long, branched zigzag links the targets one after another; each jump stands for two frames and vanishes. Each starts broad at the target just hit and narrows toward the next, and all jumps are equally strong. *Sound:* Short crackle at even volume, then one crack per jump in quick succession and a small clap of thunder afterwards. *Opponents read:* The arms spread before the discharge. Staying more than one jump apart breaks the chain.
- **Sky Strike** (`SkyStrike`; raises improve the damage). The index finger points up and holds still there, then snaps onto the target with no motion in between. *Picture:* Three zigzags stand to the left and right of the target and above it, and jump closer in three jerks while the target darkens. Everything stands still, then a thick, branched zigzag stands from sky to ground for two frames. *Sound:* Three deep surges with a short crackle on top, silence, then one hard crack across all pitches and a small clap of thunder shortly after. *Opponents read:* Three zigzags at the target, three fast jerks, standstill: it strikes in 1 s. The shortest warning of the three elements, and only useful to someone who can act.
- **Grounding** (`Grounding`; raises improve the cooldown). One hand points to the sky, the other to the ground; the heels click together. *Picture:* On activation, branched lightning stands at once across the ground from the heels, twice in quick succession, each time for two frames at most and all within 0.3 s. After that, at short intervals, as many zigzags flash at the shoulders at once as there are charges left. On a hit one of them shoots into the ground. *Sound:* Thin crackle; each spent charge is a hard crack downward with a short ground thud. *Opponents read:* The number of zigzags shows how many more hits will be dampened. Quick light blows clear them.
- **Quick Stride** (`QuickStride`; raises improve the effect). Two short taps with the ball of the foot, then longer, flatter strides. *Picture:* On activation, two zigzags twitch at the ankles for 0.3 s. After that, a small zigzag jumps from foot to ground with every stride; nothing is visible in between. *Sound:* Dry ticking in time with the strides. *Opponents read:* Sparks at the feet: this character is faster. One hit from a player takes that away for 8 s.
- **Flash Step** (`FlashStep`; raises improve the range). Low crouch facing the end point; at the end the character rises from the same crouch. *Picture:* A vertical zigzag stands at the end point first, then a line links both places and the character is across. At the old place the character's outline, made of fine zigzags, stands for two frames. *Sound:* Crackle at the end point, crack at the start, a small clap of thunder on arrival. *Opponents read:* The zigzag on the ground reveals the end point 0.5 s in advance.
- **Short Path** (`LowResistance`; raises improve the effect). No motion, always active. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* Not recognisable; shown only in the player's own status window.

## Support

Heals, shields, cleanses, revives and strengthens others. Playable alone.

14 families, 38 steps, 1068 skill points for all of it.

```mermaid
flowchart LR
  PressurePoint["Pressure Point"]
  Mend["Mend"]
  InnerBreath["Inner Breath"]
  Cleanse["Cleansing Touch"]
  SilkShield["Silk Shield"]
  Fortify["Fortify"]
  CallBack["Call Back"]
  HealingRing["Breathing Ring"]
  DeepWell["Deep Well"]
  WardRing["Ward Ring"]
  QuietPresence["Quiet Presence"]
  Intercept["Intercept"]
  CalmingRing["Calming Ring"]
  CleansingRing["Cleansing Ring"]
  Mend -->|"1 to 1"| Cleanse
  Mend -->|"1 to 1"| SilkShield
  Mend -->|"1 to 1"| CallBack
  Mend -->|"1 to 1"| HealingRing
  SilkShield -->|"1 to 1"| WardRing
  SilkShield -->|"1 to 1"| Intercept
  Cleanse -->|"1 to 1"| CleansingRing
```

Each family also needs its own previous step. The numbers on the arrows are the steps.

| Rank | Step | Raises | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | --- | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Pressure Point 1**: Push from up to 12 m away, the line's filler and the supporter's own attack. | 4 to 21 | 0 + 1 s | none | 12 m | 1 | 80% | 0.8% |  |  |
| 3 | **Mend 1**: Heals another player for 10% of your comparison life. | 4 to 23 | 0.5 + 0.5 s | 4 s | 20 m | 1 |  | 2.5% |  |  |
| 6 | **Inner Breath 1**: Heals you for 10% of comparison life. | 4 to 26 | 0 + 1 s | 8 s | self | 1 |  | 2.5% |  |  |
| 9 | **Cleansing Touch 1**: Removes up to two random harmful states from yourself or another player, reliably up to state level 35, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed. | 4 to 29 | 0 + 1 s | 10 s | 20 m | 1 |  | 2.5% |  | Mend 1 |
| 12 | **Silk Shield 1**: Absorbs damage up to 10% of your comparison life for 10 s, on yourself or another player. Only one shield per target; a smaller remaining shield is replaced. Never more than the recipient's maximum health. | 4 to 32 | 0.5 + 0.5 s | 20 s | 20 m | 1 |  | 2.5% |  | Mend 1 |
| 15 | **Fortify 1**: 20 min: 4% more maximum health and mana for yourself or another player, without refilling either. Works even when you are far away. | 4 to 35 | 0.5 + 0.5 s | 3 s | 20 m | 1 |  | 4% |  |  |
| 18 | **Call Back 1**: Revives a fallen player up to level 50 with 20% health, in PvP too. They must accept within 30 s and get back 10% of the lost experience. | 4 to 38 | 3 + 1 s | 5 s | 15 m | 1 |  | 10% |  | Mend 1 |
| 21 | **Breathing Ring 1**: 8 s, moves with you: heals up to 5 group members within 5 m for a total of 6% of your comparison life each. | 4 to 41 | 0 + 1.5 s | 25 s | self | 5 (circle, radius 5 m) |  | 3.7% |  | Mend 1 |
| 24 | **Mend 2**: Heals another player for 15% of your comparison life. | 4 to 44 | 1 + 0.5 s | 5.5 s | 20 m | 1 |  | 3.8% |  | Mend 1 |
| 27 | **Deep Well 1**: Permanently 5% more maximum mana. | 4 to 47 | passive | none | self | 1 |  | 0% |  |  |
| 30 | **Pressure Point 2**: Can enfeeble the target. | 4 to 50 | 0 + 1.4 s | none | 12 m | 1 | 112% | 1.1% | Enfeebled 20%, 6 s (4 s against players) | Pressure Point 1 |
| 32 | **Ward Ring 1**: 8 s stationary circle with a 5 m radius: up to five group members take 15% less damage until damage worth 20% of your comparison life has been prevented in total. | 4 to 52 | 0 + 1 s | 40 s | self | 5 (circle, radius 5 m) |  | 4% |  | Silk Shield 1 |
| 34 | **Quiet Presence 1**: 120 s: normal enemies up to level 50, but never above your own level, do not attack you first. Only out of combat and no sooner than 10 s after handing over cargo. Does not work on raiders, Champions, Giants, Party enemies or Uniques. Ends when you attack, help someone in combat, take damage, gather, open a container or take on cargo. | 4 to 54 | 1 + 0 s | 300 s | self | 1 |  | 4% |  |  |
| 35 | **Inner Breath 2**: Heals you for 15% of comparison life. | 4 to 55 | 0 + 1.5 s | 10 s | self | 1 |  | 3.7% |  | Inner Breath 1 |
| 37 | **Intercept 1**: 5 s: 30% of the damage a group member takes hits you instead, bypassing your shield and wall. It is measured after the member's own reductions, not reduced again at you and never passed on to a third player. Ends when your health falls below 20% or you are more than 15 m apart. The same target can be intercepted only once every 30 s, whoever does it. | 4 to 57 | 0 + 1 s | 30 s | 10 m | 1 |  | 4% |  | Silk Shield 1 |
| 39 | **Calming Ring 1**: For up to 5 group members within 8 m, lowers the hate of every enemy that has them on its hate list by 30%, but not its hate towards the player it is attacking. Experience and loot claim stay the same. | 4 to 59 | 0 + 1 s | 30 s | self | 5 (circle, radius 8 m) |  | 4% |  |  |
| 40 | **Cleansing Ring 1**: Removes up to two random harmful states each from up to five group members, reliably up to state level 60, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed. | 4 to 60 | 0.5 + 1 s | 45 s | self | 5 (circle, radius 8 m) |  | 6% |  | Cleansing Touch 1 |
| 42 | **Cleansing Touch 2**: Removes up to two random harmful states from yourself or another player, reliably up to state level 60, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed. | 4 to 62 | 0 + 1 s | 10 s | 20 m | 1 |  | 2.5% |  | Cleansing Touch 1 |
| 44 | **Mend 3**: Heals another player for 20% of your comparison life. | 4 to 64 | 1.5 + 0.5 s | 7 s | 20 m | 1 |  | 5% |  | Mend 2 |
| 45 | **Silk Shield 2**: Absorbs damage up to 15% of your comparison life for 10 s, on yourself or another player. Only one shield per target; a smaller remaining shield is replaced. Never more than the recipient's maximum health. | 4 to 65 | 0.5 + 1 s | 20 s | 20 m | 1 |  | 3.8% |  | Silk Shield 1 |
| 47 | **Call Back 2**: Revives a fallen player up to level 75 with 30% health, in PvP too. They must accept within 30 s and get back 20% of the lost experience. | 4 to 67 | 3 + 1 s | 5 s | 15 m | 1 |  | 10% |  | Call Back 1 |
| 49 | **Breathing Ring 2**: 8 s, moves with you: heals up to 5 group members within 6 m for a total of 8% of your comparison life each. | 4 to 69 | 0 + 2 s | 25 s | self | 5 (circle, radius 6 m) |  | 5% |  | Breathing Ring 1 |
| 51 | **Fortify 2**: 20 min: 7% more maximum health and mana for yourself or another player, without refilling either. Works even when you are far away. | 4 to 71 | 0.5 + 0.5 s | 3 s | 20 m | 1 |  | 4% |  | Fortify 1 |
| 52 | **Ward Ring 2**: 8 s stationary circle with a 5 m radius: up to five group members take 20% less damage until damage worth 30% of your comparison life has been prevented in total. | 4 to 72 | 0 + 1.5 s | 40 s | self | 5 (circle, radius 5 m) |  | 5.2% |  | Ward Ring 1 |
| 54 | **Deep Well 2**: Permanently 10% more maximum mana. | 4 to 74 | passive | none | self | 1 |  | 0% |  | Deep Well 1 |
| 56 | **Pressure Point 3**: Double push, enfeebles more often and enemies for longer. Against players the duration stays at 4 s. | 4 to 76 | 0 + 1.8 s | none | 12 m | 1 | 144% | 1.4% | Enfeebled 30%, 8 s (4 s against players) | Pressure Point 2 |
| 58 | **Quiet Presence 2**: 180 s: normal enemies up to level 80, but never above your own level, do not attack you first. Only out of combat and no sooner than 10 s after handing over cargo. Does not work on raiders, Champions, Giants, Party enemies or Uniques. Ends when you attack, help someone in combat, take damage, gather, open a container or take on cargo. | 4 to 78 | 1 + 0 s | 300 s | self | 1 |  | 4% |  | Quiet Presence 1 |
| 59 | **Inner Breath 3**: Heals you for 20% of comparison life. | 4 to 79 | 0 + 2 s | 12 s | self | 1 |  | 5% |  | Inner Breath 2 |
| 61 | **Intercept 2**: 6 s: 40% of the damage a group member takes hits you instead, bypassing your shield and wall. It is measured after the member's own reductions, not reduced again at you and never passed on to a third player. Ends when your health falls below 20% or you are more than 15 m apart. The same target can be intercepted only once every 30 s, whoever does it. | 4 to 77 | 0 + 1 s | 30 s | 10 m | 1 |  | 4% |  | Intercept 1 |
| 63 | **Mend 4**: Heals another player for 25% of your comparison life. | 4 to 79 | 2 + 0.5 s | 8 s | 20 m | 1 |  | 6.2% |  | Mend 3 |
| 65 | **Cleansing Ring 2**: Removes up to two random harmful states each from up to five group members, reliably up to state level 80, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed. | 4 to 77 | 0.5 + 1 s | 45 s | self | 5 (circle, radius 10 m) |  | 6% |  | Cleansing Ring 1 |
| 66 | **Cleansing Touch 3**: Removes up to two random harmful states from yourself or another player, reliably up to state level 80, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed. | 4 to 78 | 0 + 1 s | 10 s | 20 m | 1 |  | 2.5% |  | Cleansing Touch 2 |
| 68 | **Calming Ring 2**: For up to 5 group members within 10 m, lowers the hate of every enemy that has them on its hate list by 50%, but not its hate towards the player it is attacking. Experience and loot claim stay the same. | 4 to 80 | 0 + 1 s | 30 s | self | 5 (circle, radius 10 m) |  | 4% |  | Calming Ring 1 |
| 69 | **Silk Shield 3**: Absorbs damage up to 20% of your comparison life for 10 s, on yourself or another player. Only one shield per target; a smaller remaining shield is replaced. Never more than the recipient's maximum health. | 4 to 77 | 0.5 + 1.5 s | 20 s | 20 m | 1 |  | 5% |  | Silk Shield 2 |
| 71 | **Call Back 3**: Revives a fallen player up to level 80 with 40% health, in PvP too. They must accept within 30 s and get back 30% of the lost experience. | 4 to 79 | 3.5 + 1 s | 5 s | 15 m | 1 |  | 10% |  | Call Back 2 |
| 73 | **Breathing Ring 3**: 8 s, moves with you: heals up to 5 group members within 8 m for a total of 10% of your comparison life each. | 4 to 77 | 0 + 2.5 s | 25 s | self | 5 (circle, radius 8 m) |  | 6.2% |  | Breathing Ring 2 |
| 75 | **Ward Ring 3**: 8 s stationary circle with a 5 m radius: up to five group members take 25% less damage until damage worth 40% of your comparison life has been prevented in total. | 4 to 79 | 0 + 2 s | 40 s | self | 5 (circle, radius 5 m) |  | 6.5% |  | Ward Ring 2 |
| 77 | **Fortify 3**: 20 min: 10% more maximum health and mana for yourself or another player, without refilling either. Works even when you are far away. | 3 to 80 | 0.5 + 0.5 s | 3 s | 20 m | 1 |  | 4% |  | Fortify 2 |

### How the families look and sound

- **Pressure Point** (`PressurePoint`; raises improve the damage). Two steps in place, then a short push with the flat hand and straight back to an open stance. *Picture:* A small round ripple opens at the palm for 0.2 s. Then a small closed arc leaves the hand, settles around one spot on the target's body and draws tight. It stays only while the target is enfeebled. *Sound:* A short breath and silk drawn taut, then a soft press. *Opponents read:* A round arc stays visible on arm or chest: this target is weakened.
- **Mend** (`Mend`; raises improve the healing). Both open hands reach towards the ally and slowly draw apart. *Picture:* A short, soft, rounded piece of light glides from the supporter to the ally in 0.3 s and leaves no link standing behind it. There two arcs close around the ally, one from above, one from below, and merge at chest height. *Sound:* A long inhale from the supporter, a soft exhale from the ally. *Opponents read:* The supporter stands open and still while an arc closes around the wounded ally. During that time the spell can be interrupted.
- **Inner Breath** (`InnerBreath`; raises improve the healing). The hands rise to the chest with the inhale and sink with the exhale. At the end the forearms open briefly while the elbows stay close to the body. *Picture:* A single arc travels slowly around the character's own body, once up and once down. *Sound:* Only the character's own breath, one in, one out. *Opponents read:* Hands in front of the chest, no gesture towards others: this character heals only itself.
- **Cleansing Touch** (`Cleanse`; raises improve the cooldown). One hand strokes down in front of the body as if wiping off dust. *Picture:* An arc glides down the ally from head to foot and takes the marks of the states with it. *Sound:* Silk gliding over cloth and trailing off at the ground. *Opponents read:* A downward motion only: afterwards up to two state marks are gone from the target.
- **Silk Shield** (`SilkShield`; raises improve the shield). The forearm draws a large half circle in front of the body, palm facing out. *Picture:* A round, translucent shell surrounds the target at a distance. Hits dent it inward and thin it out. *Sound:* Silk tightens with a soft breath of bronze; hits sound muffled, as if on taut cloth. *Opponents read:* A round shell held off the body: break it first or wait 10 s.
- **Fortify** (`Fortify`; raises improve the effect). Both hands rest on unseen shoulders in front of the character and press gently down. *Picture:* A broad arc settles like a collar around the target's shoulders and sinks in. The shoulders keep a faint sheen for another 0.5 s. *Sound:* Deep, calm breath, silk settling into folds. *Opponents read:* Not an attack. The target can take more for 20 min afterwards.
- **Call Back** (`CallBack`; raises improve the health after revival). The character kneels before the fallen and raises both hands until they are above the head. *Picture:* Arcs rise slowly from the ground around the fallen and stand up together with them. At that moment a narrow glow, closed in a round arch at the top and about three times the character's height, stands behind them for 0.5 s. It fades in and out softly; head and name stay readable in front of it. *Sound:* A long silence, then the fallen's deep first breath. *Opponents read:* Long kneeling with raised hands: 3 to 3.5 s in which any hard control breaks it off.
- **Breathing Ring** (`HealingRing`; raises improve the healing). One slow full turn with arms spread, then the character walks on normally. *Picture:* A flat, closed ring lies around the supporter, travels along and rises and falls with the breath. With each heal the chest of everyone healed lights up for 0.3 s. *Sound:* Even breath in time with the healing, very quiet air above it. *Opponents read:* A breathing ring that moves with the supporter: whoever stands in it is slowly healed. Pushing the supporter away takes the healing from the others.
- **Deep Well** (`DeepWell`; raises improve the effect). No motion, always active. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* Not recognisable; shown only in the player's own status window.
- **Ward Ring** (`WardRing`; raises improve the effect). The foot draws a circle on the ground, then both palms press outward. *Picture:* At the start a soft arc sweeps once all the way around the edge in 0.5 s and closes. It becomes a stationary ring on the ground with shallow arcs bulging outward. The more the ring has absorbed, the flatter they become. *Sound:* Silk tightens all around; hits from outside sound dull and farther away. *Opponents read:* The ring stays in place: whoever is lured out loses its protection.
- **Quiet Presence** (`QuietPresence`; raises improve the duration). The arms rise slowly to the sides and sink in front of the body, 0.6 s in all. Then the character lowers head and shoulders; the hands vanish into the sleeves. *Picture:* A very shallow arc lies on the ground around the feet and barely moves. *Sound:* The character's own breath grows quieter; footsteps sound muffled. *Opponents read:* Lowered head and a shallow arc at the feet: enemies look briefly and turn away.
- **Intercept** (`Intercept`; raises improve the share). A quick sidestep in place with an outstretched arm toward the ally, then the character keeps facing them. *Picture:* A loose band of two arcs links both characters. It grows thinner the farther apart they stand. With every hit a wave runs from the ally to the supporter. *Sound:* Silk pulls taut; every hit sounds quiet at the ally and full at the supporter. *Opponents read:* A band between two characters: the supporter shares the damage and is now the better target.
- **Calming Ring** (`CalmingRing`; raises improve the amount of hate). Both hands sink palms down as if smoothing water. *Picture:* A wide, flat ring travels slowly outward from the supporter once and settles on the ground. In front of the feet of every enemy whose hate drops, a small, flat ripple rises on the ground for 0.4 s and smooths out again. *Sound:* A long exhale that grows quieter outward. *Opponents read:* No damage and no protection: afterwards enemies stay more firmly on their current target.
- **Cleansing Ring** (`CleansingRing`; raises improve the cooldown). Both arms sweep outward once low above the ground; the torso stays upright. *Picture:* At the edge of the range a large, faint ring appears on the ground and fades again without travelling. Around each ally it reaches, a small ring of their own lifts to head height as a thin line and sinks again as a broad, flat band, taking the marks of the states down with it and leaving them on the ground. *Sound:* A great deal of silk at once, once up and once down. *Opponents read:* Small rings rise and sink once around several characters: afterwards they are rid of some of their states.
