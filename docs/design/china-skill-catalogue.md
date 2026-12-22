# China skill catalogue

Status: design for [#189](https://github.com/Maeximilion/roads-of-jade/issues/189), 2026-12-23. Owner decisions 22 to 31, 45, 70, 87 and 103 to 112 in [content research](../content-research.md) are settled; everything else is a proposal. **Nothing here is built.** G07 is locked, and the nine abilities in the game today are prototypes ([China combat rules probe](../china-combat-probe.md)).

Every number is a starting value for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55), calculated on paper and not played. Silkroad Online is the reference for mechanics ([reference](sro-mechanics-reference.md)); names, texts, movements and values are our own. The tables below are generated from one private data file per line, which a script checks: damage rule, caps of the states, prerequisites, skill points, and the levels without anything new.

The catalogue has seven mastery lines with 67 families and 207 steps, 73 of them up to rank 30. In each of the 35 combinations of three lines at most 4 levels pass without a new step. States are described in [combat states](combat-states.md), weapons and armour in [equipment](equipment.md).

## How to read it

- **Line:** a mastery with ranks 0 to 80, capped at the character's level. Each level gives three free ranks, so three lines can be full. Lines and weapons combine freely.
- **Family:** one movement with its own sound and effect.
- **Step:** a version of the family that becomes learnable at a rank of the line. "Raised to" is the rank of its last raise.
- **Damage** is the sum of all hits on each target, in percent of the attack value. **Mana** is a share of the mana, and **comparison life** the health, of a character of the same level with evenly spent attributes.

## Rules

1. **Bound time.** Cast and action hold the character in place for at least one second, the shared cooldown, and block the basic attack. Damage follows the bound time: seconds x 100% x role factor, with 1.00 for a single target, 1.15 for the bow, 0.85 for each target of an area and 1.30 for the follow-up on a fallen target. No order of abilities beats another by more than that.
2. **Raises count as in the reference.** Damage = (attack value + ability value) x percent. The ability value is 40% of a reference attack at the rank of the last raise. An ability left at rank 20 does about three quarters of its damage at level 80, so new steps stay worth learning. A new step never hits less hard than the old one; one that adds a state, targets or reach can do up to 8% less per second.
3. **What costs damage.** Reach above 10 m on a single target and every state. The filler of a line has no cooldown and does less per second than the line's other attacks on one target, unless those bring a state or more reach.
4. **Burst.** Great damage in a short time with at least 1 s of visible wind-up and at least 30 s of cooldown. It may kill a lightly armoured player (decision 105). On paper, at level 80 without the unleashing, a caster with much Intellect takes 44% to 121% of an equal opponent's health with the heaviest fire spell alone, depending on weapon and armour, and 83% to 231% with the bursts of all three elements within about 5 s.
5. **Shared cooldowns.** Steps of a family with the same effect, only stronger, share one cooldown. A step with another effect has its own.
6. **Areas between players.** The chosen target is always hit, also when it runs. Others are hit when they stand close by at the release. Only the heavy attacks of enemies can be walked out of (decision 87).
7. **Critical hits** double the damage of weapons and never that of spells.
8. **Weapons.** Weapon abilities need their weapon in hand, and their buffs rest with another one. Element and support abilities work with every weapon and use its spell attack. The hengdao is held in one hand, so all its abilities work with a shield.
9. **Buffs.** One of each family at a time, the player's own and others' together. A weaker one is refused with its reason. All sources together lower damage by at most 50%.
10. **Taunt** draws only NPC enemies: the chosen target and those already fighting the player, the group or the escorted caravan. For loot, experience and orbs it counts at most as much as the damage that enemy deals to the taunting player afterwards.
11. **Help follows the side.** Traders and Hunters may heal, strengthen and revive each other, Thieves each other, and players without an active job each other. Healing works in full in PvP and from high to low levels.
12. **Pack animals.** States work on them as on players. Healing and shields of players do not.

## What the game rules lack today

- A mana pool, skill points, critical hits, blocking, buff families, walls, companions, taunts, states and revival.
- Today an ability's cooldown starts when it lands ([target combat](../target-combat.md)). Here it starts with the use, so an interrupted burst is spent.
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
| Hengdao, Fire, Support | 107 | 116 | 125 |
| Polearm, Fire, Support | 106 | 110 | 121 |
| Bow, Fire, Support | 111 | 118 | 124 |
| Hengdao, Fire, Ice | 109 | 118 | 127 |
| Fire, Ice, Lightning | 107 | 112 | 115 |
| Support | 80 | 76 | 77 |

## Hengdao

Close combat with a one-handed blade, alone or with a shield. Protects, draws enemies, knocks down.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Swift Cut 1**: One cut. The filler between all other skills. | 22 | 0 + 1 s | none | 3 m | 1 | 84% | 1.2% |  |  |
| 3 | **Rising Slash 1**: Can knock the target down and so opens the Finishing Blow. | 24 | 0.5 + 1 s | 6 s | 3 m | 1 | 142% | 1.8% | Knocked down 35%, 2.6 s (2 s against players) |  |
| 5 | **Blade Sequence 1**: Three hits at full damage. Hard control costs the remaining hits; running away does not help. | 26 | 0 + 2 s | 8 s | 3 m | 1 | 200% | 2.4% |  |  |
| 8 | **Blade Parry 1**: 20% less damage taken for 6 s. Taunts up to three enemies within 6 m as strongly as a hit for 800% damage: only NPC enemies already attacking you, your group or the caravan you escort, and your selected target. The taunt never steers players. With a shield, the chance to block a weapon hit rises by 10 percentage points for the duration, to at most 50% in total. | 29 | at once | 12 s | self | 1 |  | 4% |  |  |
| 11 | **Blade Cast 1**: The line's only ranged attack, 12 m. | 32 | 0.3 + 0.9 s | 5 s | 12 m | 1 | 108% | 1.4% |  |  |
| 14 | **Finishing Blow 1**: Only on fallen targets, refused on standing ones. Checked at the start; a blow once begun always lands. The target stays down for its full time and is not held longer. Several blows are possible, including from several players. If pressed during the Rising Slash, the Finishing Blow starts right afterwards. | 35 | 0 + 1 s | 1.5 s | 3 m | 1 | 130% | 1.2% |  | Rising Slash 1 |
| 18 | **Blade Fan 1**: Hits up to three enemies in front. | 39 | 0.3 + 1.1 s | 4 s | 3 m | 3 (fan, depth 3 m) | 119% | 2.5% |  |  |
| 21 | **Steady Stance 1**: With a hengdao in hand, 6% less weapon damage taken at all times. With a shield, also 6 percentage points more chance to block weapon and spell hits. Shield, stones and passives together give at most 25%. | 57 | passive | none | self | 1 |  | 0% |  |  |
| 25 | **Swift Cut 2**: Cut and return cut, slightly more damage per second. | 46 | 0 + 1.2 s | none | 3 m | 1 | 104% | 1.4% |  | Swift Cut 1 |
| 29 | **Rising Slash 2**: Knocks down more often; enemies stay down longer. | 50 | 0.5 + 1.1 s | 6 s | 3 m | 1 | 152% | 1.9% | Knocked down 40%, 2.8 s (2 s against players) | Rising Slash 1 |
| 32 | **Blade Sequence 2**: Four hits, more damage per cooldown. | 53 | 0 + 2.5 s | 8 s | 3 m | 1 | 250% | 3% |  | Blade Sequence 1 |
| 35 | **Blade Parry 2**: 24% less damage taken; taunts four enemies at 900%. With a shield, 12 percentage points more block chance against weapons. | 56 | at once | 12 s | self | 1 |  | 4% |  | Blade Parry 1 |
| 38 | **Blade Cast 2**: 13 m range, can slow a fleeing target. | 59 | 0.3 + 1 s | 5 s | 13 m | 1 | 114% | 1.6% | Lamed 40%, 4 s (4 s against players) | Blade Cast 1 |
| 41 | **Finishing Blow 2**: A heavier blow on fallen targets. | 62 | 0 + 1.2 s | 1.5 s | 3 m | 1 | 156% | 1.4% |  | Finishing Blow 1, Rising Slash 2 |
| 44 | **Blade Fan 2**: Hits up to four enemies, slightly farther. | 65 | 0.3 + 1.3 s | 4 s | 3.5 m | 4 (fan, depth 3.5 m) | 136% | 2.9% |  | Blade Fan 1 |
| 46 | **Swift Cut 3**: Both cuts land harder. | 67 | 0 + 1.2 s | none | 3 m | 1 | 107% | 1.4% |  | Swift Cut 2 |
| 48 | **Rising Slash 3**: A heavier slash with a higher chance. | 69 | 0.6 + 1.2 s | 6 s | 3 m | 1 | 171% | 2.2% | Knocked down 45%, 3 s (2.2 s against players) | Rising Slash 2 |
| 51 | **Blade Sequence 3**: Five hits; the last can open a bleeding wound. | 72 | 0 + 3 s | 8 s | 3 m | 1 | 285% | 3.6% | Bleeding 50%, 10 s (6 s against players) | Blade Sequence 2 |
| 54 | **Blade Parry 3**: 27% less damage taken; taunts five enemies within 8 m at 1,000%. With a shield, 14 percentage points more block chance against weapons. | 75 | at once | 12 s | self | 1 |  | 4% |  | Blade Parry 2 |
| 57 | **Steady Stance 2**: With a hengdao in hand, also 4% less spell damage taken. With a shield, another 4 percentage points of block chance. | 78 | passive | none | self | 1 |  | 0% |  | Steady Stance 1 |
| 60 | **Blade Cast 3**: 15 m range, usually lames the target. | 78 | 0.4 + 0.9 s | 5 s | 15 m | 1 | 114% | 1.6% | Lamed 80%, 5 s (4 s against players) | Blade Cast 2 |
| 62 | **Finishing Blow 3**: Two blows on the same fallen target. | 80 | 0 + 1.5 s | 1.5 s | 3 m | 1 | 195% | 1.8% |  | Finishing Blow 2, Rising Slash 3 |
| 65 | **Blade Fan 3**: Two swings against up to five enemies, 4 m range. | 79 | 0.3 + 1.7 s | 4 s | 4 m | 5 (fan, depth 4 m) | 170% | 3.6% |  | Blade Fan 2 |
| 66 | **Blade Sequence 4**: Burst: a 1 s wind-up, then six heavy hits. Has its own cooldown, separate from step 3; causes bleeding more often. | 80 | 1 + 2.6 s | 45 s | 3 m | 1 | 648% | 4.3% | Bleeding 60%, 12 s (6 s against players) | Blade Sequence 3 |
| 68 | **Swift Cut 4**: Three cuts in one motion, the strongest filler of the line. | 80 | 0 + 1.5 s | none | 3 m | 1 | 135% | 1.8% |  | Swift Cut 3 |
| 71 | **Rising Slash 4**: Two slashes from below that knock down every second target. The second hit lands at the end of the motion, and the roll is made then; afterwards there is time for two Finishing Blows of your own. | 79 | 0.6 + 1.4 s | 6 s | 3 m | 1 | 190% | 2.4% | Knocked down 50%, 3.5 s (2.4 s against players) | Rising Slash 3 |
| 75 | **Blade Parry 4**: 30% less damage taken; taunts six enemies at 1,100%. With a shield, 16 percentage points more block chance against weapons. | 80 | at once | 12 s | self | 1 |  | 4% |  | Blade Parry 3 |

### How the families look and sound

- **Swift Cut** (`HengdaoCut`, today's `HengdaoCut`). A short cut from the wrist; the feet stay planted and the blade returns to guard at once. *Picture:* A small thin crescent in front of the wrist, there at once and frayed at once. *Sound:* A brief flutter of air, the hit dry and small. *Opponents read:* A small motion without a wind-up: a steady light attack with no state of its own; only an elemental weapon can add one.
- **Rising Slash** (`RisingSlash`, today's `RisingSlash`). A deep lunge; the blade is drawn from the ground over the shoulder and lifts the enemy off their feet. *Picture:* A narrow crescent rises from the ground past the shoulder and frays at its tip; from step 4, a second one follows. On a knockdown, dust spreads flat under the target. *Sound:* Steel scrapes, the air tears upward, the hit lands dry; a knockdown adds the dull thud of the body. *Opponents read:* The blade clearly drops to the ground before it rises: a knockdown is coming.
- **Blade Sequence** (`HengdaoChain`). A flowing sequence of cut, counter-cut and a wide final cut with a step forward, each blow from a different direction. Step 4 first winds up wide for 1 s and holds still briefly. *Picture:* Several crescents cross in quick succession, each from a different direction, the last one the largest. On step 4, three small crescents to the left and right of the target and above it first close in with three jolts, and the first hit carries the large crescent. *Sound:* Fluttering air at ever shorter intervals, ending with a deeper, dry hit. Before step 4, three low surges, each stronger, then 150 ms of silence. *Opponents read:* A long sequence on one target: only hard control cuts off the rest. Three jolts at the target announce step 4.
- **Blade Parry** (`HengdaoGuard`, today's `HengdaoGuard`). The blade is held across the body in one hand and the weight drops. With a shield, the shield moves forward and the blade lies across behind it. *Picture:* A standing crescent in front of the body, both tips bent back; it stays for 6 s, even while the character attacks, and incoming blows spray off its sides. *Sound:* Steel scrapes once as it is raised, then a hard short clack for every blow. *Opponents read:* A standing crescent in front: this character endures and draws enemies.
- **Blade Cast** (`BladeWave`). A turn on the front foot and a level draw at knee height; it is not the weapon that flies but the pressure of the blade. *Picture:* A flat crescent that runs to the target just above the ground and parts the grass. *Sound:* Fluttering air moving away, then a distant dry hit. *Opponents read:* A crescent on the ground aimed at the legs: from step 2 it can lame the target.
- **Finishing Blow** (`FinishingBlow`). A short leap; the sword arm stretches up and the blade falls straight onto the fallen target with full weight. The free hand or shield stays close to the body. *Picture:* An upright crescent falls from above onto the fallen target and breaks off at the ground. *Sound:* A short rush of air upward, then a deep, heavy blow. *Opponents read:* The character leaps over the fallen target; while the target is down, the next blow can follow.
- **Blade Fan** (`BladeFan`). A wide side step; the blade draws a flat arc in front of the body. *Picture:* A wide crescent at hip height from left to right, from step 3 also back again; its tips mark the edge of the area. *Sound:* A long flutter from left to right, from step 3 also back, with a dry hit per swing and target. *Opponents read:* The arc covers the front only: the selected target is hit for certain, others only if they stand in front when it goes off.
- **Steady Stance** (`SteadyStance`). A wider, lower combat stance. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* A low stance with the hengdao: withstands weapons better and blocks more often with a shield.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Aimed Shot 1**: An aimed single shot with 2 percentage points more critical chance. The filler of the line. | 25 | 1.5 + 0 s | none | 24 m | 1 | 110% | 1.8% |  |  |
| 3 | **Pinning Arrow 1**: An instant shot that can pin the target to the ground. | 23 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 70%, 3 s (1.5 s against players) |  |
| 6 | **Arrow Sequence 1**: Two arrows with no aiming time. | 26 | 0 + 1.2 s | 5 s | 24 m | 1 | 97% | 1.4% |  |  |
| 9 | **Steady Aim 1**: 25% more bow damage for 8 s, every 60 s. The start of the shot counts. Long enough for several shots, later for a Power Shot and an Arrow Sequence together. | 29 | at once | 60 s | self | 1 |  | 4% |  |  |
| 12 | **Hunting Bird 1**: Stays for 10 min and strikes hard at most once every 8 s, but only if a bow attack of yours hit your selected target in the last 3 s. It leaves when you die, log out or swap weapons. Steady Aim, elemental weapons and critical hits do not affect it. | 36 | 0 + 1 s | 1 s | self | 1 |  | 4% |  |  |
| 15 | **Hunter's Eye 1**: With a bow in hand, 2 percentage points more critical chance at all times. | 50 | passive | none | self | 1 |  | 0% |  |  |
| 18 | **Splinter Arrow 1**: Hits up to four enemies within 3 m of the target. | 38 | 1.2 + 0.2 s | 8 s | 24 m | 4 (circle, radius 3 m) | 102% | 2.5% |  |  |
| 20 | **Long Draw 1**: 3.5 m more range for 10 min. | 40 | at once | 1 s | self | 1 |  | 4% |  |  |
| 23 | **Leaping Arrow 1**: Leaps to a second target within 8 m. Instant, with no aiming time. | 43 | 0 + 1 s | 6 s | 24 m | 2 (chain, jump 8 m) | 68% | 1.8% |  |  |
| 26 | **Aimed Shot 2**: 3 percentage points more critical chance. | 46 | 1.5 + 0 s | none | 24 m | 1 | 110% | 1.8% |  | Aimed Shot 1 |
| 29 | **Power Shot 1**: Burst: a single shot with a good three times the force of an Aimed Shot, 2.5 s to aim. Can break armour. | 49 | 2.5 + 0 s | 60 s | 24 m | 1 | 345% | 3% | Armour broken 30%, 8 s (5 s against players) |  |
| 31 | **Pinning Arrow 2**: Roots more often; enemies stay rooted for longer. | 51 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 80%, 3.5 s (1.5 s against players) | Pinning Arrow 1 |
| 33 | **Arrow Sequence 2**: Three arrows. | 53 | 0 + 1.6 s | 5 s | 24 m | 1 | 129% | 1.9% |  | Arrow Sequence 1 |
| 35 | **Steady Aim 2**: 28% more bow damage. | 55 | at once | 60 s | self | 1 |  | 4% |  | Steady Aim 1 |
| 37 | **Hunting Bird 2**: Harder strikes; each can blind. | 57 | 0 + 1 s | 1 s | self | 1 |  | 4% | Blinded 20%, 5 s (3 s against players) | Hunting Bird 1 |
| 40 | **Splinter Arrow 2**: Five enemies; splinters can cause bleeding. | 60 | 1.5 + 0.2 s | 8 s | 24 m | 5 (circle, radius 3.5 m) | 118% | 3.1% | Bleeding 35%, 10 s (6 s against players) | Splinter Arrow 1 |
| 42 | **Long Draw 2**: 5 m more range. | 62 | at once | 1 s | self | 1 |  | 4% |  | Long Draw 1 |
| 44 | **Leaping Arrow 2**: Leaps across three targets. | 64 | 0 + 1.1 s | 6 s | 24 m | 3 (chain, jump 8 m) | 78% | 2% |  | Leaping Arrow 1 |
| 46 | **Aimed Shot 3**: 4 percentage points more critical chance, a bigger single shot. | 66 | 1.6 + 0 s | none | 24 m | 1 | 118% | 1.9% |  | Aimed Shot 2 |
| 48 | **Power Shot 2** (burst): More force, breaks armour more often. | 68 | 2.8 + 0 s | 60 s | 24 m | 1 | 451% | 3.4% | Armour broken 45%, 8 s (5 s against players) | Power Shot 1 |
| 50 | **Pinning Arrow 3**: Roots almost every time. | 70 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 90%, 4 s (1.5 s against players) | Pinning Arrow 2 |
| 52 | **Arrow Sequence 3**: Four arrows. | 72 | 0 + 2 s | 5 s | 24 m | 1 | 161% | 2.4% |  | Arrow Sequence 2 |
| 54 | **Steady Aim 3**: 31% more bow damage. | 74 | at once | 60 s | self | 1 |  | 4% |  | Steady Aim 2 |
| 56 | **Hunter's Eye 2**: With a bow in hand, two states work at half strength: blinded costs 10% weapon damage and halves the critical chance; shortsighted costs a quarter of the range. | 76 | passive | none | self | 1 |  | 0% |  | Hunter's Eye 1 |
| 58 | **Hunting Bird 3**: Even harder strikes that blind more often. | 78 | 0 + 1 s | 1 s | self | 1 |  | 4% | Blinded 30%, 6 s (4 s against players) | Hunting Bird 2 |
| 60 | **Splinter Arrow 3**: Six enemies within 4 m, bleeding more often. | 76 | 1.7 + 0.2 s | 8 s | 24 m | 6 (circle, radius 4 m) | 132% | 3.4% | Bleeding 50%, 10 s (6 s against players) | Splinter Arrow 2 |
| 62 | **Long Draw 3**: 6 m more range. | 78 | at once | 1 s | self | 1 |  | 4% |  | Long Draw 2 |
| 64 | **Leaping Arrow 3**: Four targets, leaps up to 10 m. | 79 | 0 + 1.3 s | 6 s | 24 m | 4 (chain, jump 10 m) | 95% | 2.3% |  | Leaping Arrow 2 |
| 67 | **Aimed Shot 4**: 5 percentage points more critical chance, the strongest filler of the line. | 77 | 1.8 + 0 s | none | 24 m | 1 | 132% | 2.2% |  | Aimed Shot 3 |
| 70 | **Power Shot 3** (burst): Breaks armour more often and for longer. | 80 | 3 + 0 s | 60 s | 24 m | 1 | 552% | 3.6% | Armour broken 60%, 10 s (6 s against players) | Power Shot 2 |
| 73 | **Pinning Arrow 4**: 100% base chance: always roots if the rank of the line equals your level and the target is neither higher in level nor protected, and does not block the arrow. | 77 | 0 + 1 s | 8 s | 24 m | 1 | 63% | 1.2% | Rooted 100%, 4.5 s (1.5 s against players) | Pinning Arrow 3 |
| 76 | **Arrow Sequence 4**: Five arrows, the strongest sequence. | 80 | 0 + 2.5 s | 5 s | 24 m | 1 | 201% | 3% |  | Arrow Sequence 3 |

### How the families look and sound

- **Aimed Shot** (`BowShot`, today's `BowShot`). A calm full draw to the chin, a held breath, a clean release. *Picture:* A straight hair-thin line from bow to target with a short cross stroke at the end of the arrow. *Sound:* A dry snap of the string, a narrow hiss, an impact like a small peg being driven in. *Opponents read:* The archer stands still and aims: only hard control interrupts the shot; running away does not help.
- **Pinning Arrow** (`PinningArrow`, today's `PinningArrow`). A quick shot from the hip, angled down, without a full draw. *Picture:* A flat line from the bow into the ground at the target's foot; a shaft stays there while the root holds. *Sound:* A short flat string snap, then the hard thud of a peg driven into wood and earth. *Opponents read:* An arrow stands by the foot: no walking, but striking and casting still work.
- **Arrow Sequence** (`ArrowVolley`). Several arrows between the fingers, nocked in quick succession without lowering the bow. *Picture:* Several parallel hairlines one after another onto the same point, the short cross strokes at the arrow ends lying over one another. *Sound:* String snaps at short, even intervals, each with its own peg-like thud. *Opponents read:* The bow stays up and arrow follows arrow: many small hits on one target.
- **Steady Aim** (`SteadyAim`, today's `SteadyAim`). The bow lowers, the shoulders drop, a long look at the target. *Picture:* A fine vertical line stands before the eye and follows the gaze. *Sound:* The string tightens softly, wood creaks, then quiet. *Opponents read:* Lowered bow and standing line: the next shots hit harder.
- **Hunting Bird** (`HuntingBird`). The arm rises, a whistle, the bird climbs and circles above the archer. To strike, it folds its wings and stoops. *Picture:* A small shadow circles around the archer; each strike is a steep straight line from above onto the target. *Sound:* A short whistle and wingbeats when called. Before each strike the air whistles briefly, then a sharp rake of talons. *Opponents read:* A shadow around the archer: every 8 s a strong strike comes from above while the archer attacks.
- **Hunter's Eye** (`KeenEye`). The gaze stays on the target while running. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* Recognisable only by its icon.
- **Splinter Arrow** (`SplinterArrow`). A heavy arrow with a thick head, drawn high and loosed steeply. *Picture:* A thick line falls steeply; short straight splinter lines spring from the impact to the edge of the area. *Sound:* A heavy string snap, a long hiss, then bursting wood. *Opponents read:* The bow points at the sky: the target is hit for certain; bystanders should move away in time.
- **Long Draw** (`LongDraw`). The archer tests the string and draws once past the ear. *Picture:* A level hairline runs forward from the bow and fades at the new range. *Sound:* A long creak of wood and string. *Opponents read:* A draw past the ear without a shot: this archer now hits from farther away.
- **Leaping Arrow** (`LeapingArrow`). A flat shot with a turned wrist; the arrow spins. *Picture:* A straight line flies to the first target and stands still, then a new one flies from there to the next; only one is ever visible. *Sound:* One string snap, then a peg-like thud per target, each a little softer. *Opponents read:* The arrow stands in the first target and leaps straight on, up to 8 m, on step 3 up to 10 m: spreading out helps.
- **Power Shot** (`PowerShot`). A wide stance; the bow bends to its limit and the arms tremble with force. *Picture:* While aiming, three hair-thin lines stand to the left and right of the target and above it, close in with three jolts and then stand still. Then a single line hits, twice as wide as that of an Aimed Shot. *Sound:* Three low surges with a soft creak of wood, each stronger, then 150 ms of silence while the arrow flies unheard, then a single heavy blow. *Opponents read:* Three jolts at the target, a standstill, then the impact: stun or knock down the archer, or raise a guard, now. Running away does not help.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Piercing Thrust 1**: Hits the target and one enemy behind it. The filler of the line. | 22 | 0 + 1 s | none | 4.5 m | 2 (lane, length 4.5 m) | 71% | 1.8% |  |  |
| 4 | **Broad Sweep 1**: Hits up to three enemies in front. | 28 | 0.4 + 1 s | 4 s | 4.5 m | 3 (fan, depth 4.5 m) | 119% | 2.5% |  |  |
| 7 | **Shaft Sequence 1**: Three hits on one target, the line's best single-target damage. | 34 | 0 + 2.2 s | 8 s | 4.5 m | 1 | 220% | 2.6% |  |  |
| 10 | **Shaft Whirl 1**: 35% less spell damage taken for 6 s. | 37 | at once | 12 s | self | 1 |  | 4% |  |  |
| 14 | **Crushing Blow 1**: Can stun, which also interrupts any cast. | 35 | 0.7 + 1.1 s | 8 s | 4.5 m | 1 | 162% | 2.2% | Stunned 35%, 2.5 s (2 s against players) |  |
| 17 | **Tough Frame 1**: With a polearm in hand, 8% more health. Your current health percentage stays the same when you swap weapons. | 53 | passive | none | self | 1 |  | 0% |  |  |
| 20 | **Wheel Strike 1**: Hits up to five enemies all around. The selected target is hit for certain; others can leave during the wind-up. | 41 | 1 + 1 s | 8 s | 4 m | 5 (circle, radius 4 m) | 170% | 3.6% |  |  |
| 24 | **Piercing Thrust 2**: A deeper thrust, more damage per second. | 45 | 0 + 1.2 s | none | 4.5 m | 2 (lane, length 4.5 m) | 88% | 2.2% |  | Piercing Thrust 1 |
| 27 | **Far Thrust 1**: Hits three enemies in a row up to 10 m away. | 48 | 0.8 + 1 s | 8 s | 10 m | 3 (lane, length 10 m) | 153% | 3.2% |  |  |
| 30 | **Broad Sweep 2**: There and back, two hits per target. | 51 | 0.4 + 1.2 s | 4 s | 4.5 m | 3 (fan, depth 4.5 m) | 136% | 2.9% |  | Broad Sweep 1 |
| 33 | **Crushing Blow 2**: Stuns more often; enemies stay stunned for longer. | 54 | 0.7 + 1.2 s | 8 s | 4.5 m | 1 | 171% | 2.3% | Stunned 40%, 3 s (2 s against players) | Crushing Blow 1 |
| 36 | **Shaft Sequence 2**: Four hits. | 72 | 0 + 2.8 s | 8 s | 4.5 m | 1 | 280% | 3.4% |  | Shaft Sequence 1 |
| 39 | **Shaft Whirl 2**: 42% less spell damage taken. | 60 | at once | 12 s | self | 1 |  | 4% |  | Shaft Whirl 1 |
| 42 | **Wheel Strike 2**: Six enemies, can lame them. | 63 | 1 + 1.1 s | 8 s | 4.5 m | 6 (circle, radius 4.5 m) | 170% | 3.8% | Lamed 40%, 4 s (3 s against players) | Wheel Strike 1 |
| 45 | **Piercing Thrust 3**: Reaches 5 m. | 66 | 0 + 1.2 s | none | 5 m | 2 (lane, length 5 m) | 90% | 2.2% |  | Piercing Thrust 2 |
| 48 | **Far Thrust 2**: Four enemies, can break the spell ward. | 69 | 0.8 + 1.1 s | 8 s | 11 m | 4 (lane, length 11 m) | 153% | 3.4% | Spell ward broken 40%, 8 s (5 s against players) | Far Thrust 1 |
| 51 | **Broad Sweep 3**: Four enemies, 5 m range. | 72 | 0.4 + 1.3 s | 4 s | 5 m | 4 (fan, depth 5 m) | 144% | 3.1% |  | Broad Sweep 2 |
| 54 | **Crushing Blow 3**: A heavier blow. | 75 | 0.8 + 1.3 s | 8 s | 4.5 m | 1 | 189% | 2.5% | Stunned 45%, 3.5 s (2.2 s against players) | Crushing Blow 2 |
| 56 | **Tough Frame 2**: With a polearm in hand, the rooted, lamed and chilled states are 20% shorter. | 77 | passive | none | self | 1 |  | 0% |  | Tough Frame 1 |
| 59 | **Shaft Sequence 3**: Burst: a 1 s wind-up, then five heavy hits. Has its own cooldown, separate from step 2. | 80 | 1 + 2.5 s | 45 s | 4.5 m | 1 | 630% | 4.2% |  | Shaft Sequence 2 |
| 62 | **Shaft Whirl 3**: 50% less spell damage taken. | 80 | at once | 12 s | self | 1 |  | 4% |  | Shaft Whirl 2 |
| 64 | **Wheel Strike 3**: Eight enemies within 5 m, lames them more often. | 80 | 1 + 1.3 s | 8 s | 5 m | 8 (circle, radius 5 m) | 186% | 4.1% | Lamed 60%, 5 s (3 s against players) | Wheel Strike 2 |
| 67 | **Piercing Thrust 4**: A double thrust, the strongest filler of the line. | 79 | 0 + 1.5 s | none | 5 m | 2 (lane, length 5 m) | 115% | 2.7% |  | Piercing Thrust 3 |
| 70 | **Far Thrust 3**: Five enemies up to 12 m away, breaks the spell ward more often. | 80 | 0.8 + 1.4 s | 8 s | 12 m | 5 (lane, length 12 m) | 178% | 4% | Spell ward broken 60%, 10 s (6 s against players) | Far Thrust 2 |
| 73 | **Broad Sweep 4**: Five enemies, the heaviest frontal sweep. | 80 | 0.4 + 1.6 s | 4 s | 5 m | 5 (fan, depth 5 m) | 170% | 3.6% |  | Broad Sweep 3 |
| 76 | **Crushing Blow 4**: A double blow that stuns every second target; the roll is made on the second hit. | 80 | 0.8 + 1.7 s | 8 s | 5 m | 1 | 225% | 3% | Stunned 50%, 4 s (2.4 s against players) | Crushing Blow 3 |

### How the families look and sound

- **Piercing Thrust** (`PiercingThrust`). Both hands drive the shaft straight ahead with the rear hip, then it returns along the same path. *Picture:* A narrow band with a blunt end that passes through the first target to the second. *Sound:* Wood slides through the hand, a short low rush of air, two dull hits. *Opponents read:* Shaft pointed straight at you: whoever stands behind another is hit as well.
- **Broad Sweep** (`BroadSweep`). The shaft lies along the forearm and is swung across the front from the hip, from step 2 there and back. *Picture:* A broad band forming an 80-degree fan in front, stopping bluntly at its end. *Sound:* A slow low rush of air and one dull blow per swing and target. *Opponents read:* The shaft moves to one side: a blow across the front is next.
- **Shaft Sequence** (`ShaftSequence`). Thrust, strike with the butt, thrust: the weapon alternates between its two ends. Step 3 first winds up wide for 1 s and holds still briefly. *Picture:* Short blunt bands from the front and the side in turn onto one target. On step 3, three blunt bands to the left and right of the target and above it first close in with three jolts, and the first hit carries the large band. *Sound:* Wood on body alternating with short rushes of air, the last hit deep and heavy. Before step 3, three low surges, each stronger, then 150 ms of silence. *Opponents read:* Both ends strike: a long sequence on one target, and the character is committed. Three jolts at the target announce step 3.
- **Shaft Whirl** (`ShaftWhirl`). The shaft spins upright in front of the body as the hands change grip. *Picture:* Two opposing pieces of band circle in front for 6 s, even while the character attacks; spells lose part of their force on them. *Sound:* An even, deep thrum in time with the spin. *Opponents read:* Circling pieces of band in front: spells are weak against it, weapons hit as usual.
- **Crushing Blow** (`CrushingBlow`). The shaft rises straight overhead and falls on the target with full body weight. *Picture:* A broad band falls straight down and ends bluntly; on a stun the target's outline shakes. *Sound:* A long downward rush, then a blow heavy in bass. *Opponents read:* Weapon high overhead: a stun is coming.
- **Tough Frame** (`RootedFrame`). An upright stance with the shaft planted on the ground. *Picture:* No effect in combat, only the icon in the bar. *Sound:* No sound of its own. *Opponents read:* Recognisable only by its icon.
- **Wheel Strike** (`WheelStrike`). A full turn on the standing leg; the shaft runs once around the character at knee height. *Picture:* A broad band runs once around the character close to the ground, its start and blunt end staying apart, with dust trailing its path. *Sound:* A rush of air travels audibly around the character with a low scrape over the ground. *Opponents read:* The character ducks and turns away: the blow sweeps all around at leg height.
- **Far Thrust** (`FarThrust`). Two quick steps in place, then a fully extended thrust with one hand at the butt. *Picture:* A long straight band shoots past the tip and ends bluntly at full range. *Sound:* A gathering low rush of air along the shaft, then a deep thrust that moves away. *Opponents read:* Weapon drawn far back with its tip on you: the selected target is hit for certain; anyone behind it should step aside.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Ember Shot 1**: Single shot, the line's filler without cooldown. | 22 | 1 + 0 s | none | 20 m | 1 | 80% | 1.2% |  |  |
| 6 | **Emberbound Weapon 1**: For 5 s every direct hit from a weapon or spell deals 9% extra fire damage. Burning is rolled once per skill and target. | 27 | at once | 5 s | self | 1 |  | 1% | Burning 15%, 10 s (6 s against players) | Ember Shot 1 |
| 9 | **Ground Blaze 1**: Fire bursts up beneath the target and up to two enemies beside it. | 30 | 0.5 + 1 s | 6 s | 20 m | 3 (circle, radius 2.5 m) | 127.5% | 2.7% |  | Ember Shot 1 |
| 12 | **Inner Warmth 1**: 10 min: Burning, Chilled, Frozen and Electrified land on you 15% less often and last for 15% less time. | 32 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  |  |
| 15 | **Hot Blood 1**: 10 min: you deal 4% more weapon damage. | 35 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Emberbound Weapon 1 |
| 19 | **Flame Screen 1**: Absorbs spell damage up to 30% of comparison life and prevents knockdown. The screen stands until it breaks or your mana runs out, and costs 1.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 39 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Inner Warmth 1 |
| 22 | **Ember Shot 2**: Two shots in quick succession that can set the target burning. | 43 | 1 + 0.5 s | none | 20 m | 1 | 127.5% | 1.8% | Burning 20%, 10 s (6 s against players) | Ember Shot 1 |
| 26 | **Emberbound Weapon 2**: For 6 s every direct hit from a weapon or spell deals 10% extra fire damage. Burning is rolled once per skill and target. | 47 | at once | 6 s | self | 1 |  | 1.2% | Burning 20%, 10 s (6 s against players) | Emberbound Weapon 1 |
| 29 | **Pillar of Flame 1**: Burst: the heaviest single blow of the three elements. Always hits the target, and also up to two enemies standing close to it when the pillar goes off. | 50 | 1.5 + 1 s | 60 s | 20 m | 3 (circle, radius 2 m) | 510% | 9% |  | Ground Blaze 1 |
| 30 | **Tinder Craft 1**: Your own burning deals 30% more damage. | 50 | passive | none | self | 1 |  | 0% |  | Ember Shot 2 |
| 33 | **Ground Blaze 2**: Larger circle in two waves, can set enemies burning. | 54 | 1 + 0.8 s | 7 s | 20 m | 4 (circle, radius 3 m) | 140.8% | 3.2% | Burning 20%, 10 s (6 s against players) | Ground Blaze 1 |
| 36 | **Seeking Glow 1**: 10 s: hidden enemies and players within 6 m become visible and cannot hide again for 5 s. Only your side sees this. Works as a lantern at night. | 57 | 0.3 + 0.7 s | 30 s | self | 8 (circle, radius 6 m) |  | 4% |  | Ground Blaze 1 |
| 39 | **Inner Warmth 2**: 10 min: Burning, Chilled, Frozen and Electrified land on you 25% less often and last for 25% less time. | 59 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Inner Warmth 1 |
| 42 | **Ember Shot 3**: Larger shots. Burning takes hold more reliably on players and higher-level enemies. | 63 | 1.3 + 0.5 s | none | 20 m | 1 | 154.8% | 2.2% | Burning 30%, 10 s (6 s against players) | Ember Shot 2 |
| 45 | **Hot Blood 2**: 10 min: you deal 5% more weapon damage. | 65 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Hot Blood 1 |
| 47 | **Flame Screen 2**: Absorbs spell damage up to 40% of comparison life and prevents knockdown. The screen stands until it breaks or your mana runs out, and costs 2% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 67 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Flame Screen 1 |
| 49 | **Emberbound Weapon 3**: For 7 s every direct hit from a weapon or spell deals 11% extra fire damage. Burning is rolled once per skill and target. | 70 | at once | 7 s | self | 1 |  | 1.4% | Burning 25%, 10 s (6 s against players) | Emberbound Weapon 2 |
| 51 | **Pillar of Flame 2** (burst): Taller pillar with a wider radius. | 72 | 1.5 + 1 s | 60 s | 20 m | 3 (circle, radius 2.5 m) | 573.8% | 9% |  | Pillar of Flame 1 |
| 52 | **Ground Blaze 3**: Five targets, burning more often. | 73 | 1 + 1 s | 7 s | 20 m | 5 (circle, radius 3.5 m) | 153% | 3.6% | Burning 25%, 10 s (6 s against players) | Ground Blaze 2 |
| 55 | **Tinder Craft 2**: Your own burning deals 60% more damage. | 75 | passive | none | self | 1 |  | 0% |  | Tinder Craft 1 |
| 58 | **Inner Warmth 3**: 10 min: Burning, Chilled, Frozen and Electrified land on you 35% less often and last for 35% less time. | 78 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Inner Warmth 2 |
| 61 | **Ember Shot 4**: One heavy, broad tongue of flame: a large single hit, longer cast, easier to interrupt. | 75 | 1.7 + 0.5 s | none | 20 m | 1 | 189.2% | 2.6% | Burning 40%, 10 s (6 s against players) | Ember Shot 3 |
| 64 | **Seeking Glow 2**: 20 s: hidden enemies and players within 12 m become visible and cannot hide again for 8 s. Only your side sees this. Works as a lantern at night. | 79 | 0.3 + 0.7 s | 30 s | self | 8 (circle, radius 12 m) |  | 4% |  | Seeking Glow 1 |
| 67 | **Hot Blood 3**: 10 min: you deal 6% more weapon damage. | 77 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Hot Blood 2 |
| 70 | **Emberbound Weapon 4**: For 8 s every direct hit from a weapon or spell deals 12% extra fire damage. Burning is rolled once per skill and target. | 77 | at once | 8 s | self | 1 |  | 1.6% | Burning 30%, 10 s (6 s against players) | Emberbound Weapon 3 |
| 73 | **Flame Screen 3**: Absorbs spell damage up to 50% of comparison life and prevents knockdown. The screen stands until it breaks or your mana runs out, and costs 2.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 78 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Flame Screen 2 |
| 74 | **Pillar of Flame 3** (burst): Can defeat characters with little health in one blow. Up to four targets. | 80 | 1.5 + 1 s | 60 s | 20 m | 4 (circle, radius 3 m) | 637.5% | 9% |  | Pillar of Flame 2 |
| 76 | **Ground Blaze 4**: Very large area in three waves with a long, visible build-up. | 80 | 1.5 + 1 s | 8.5 s | 20 m | 6 (circle, radius 5 m) | 187% | 4.5% | Burning 35%, 10 s (6 s against players) | Ground Blaze 3 |

### How the families look and sound

- **Ember Shot** (`FireBolt`, today's `FireBolt`). One hand scoops in a soft arc from the hip and pushes forward while the rear foot turns. *Picture:* A single tongue of flame leaves the hand, tumbles forward and flares upward at the target. Sparks rise behind it. *Sound:* Soft roar on release, fluttering flight; the impact flares wider and crackles briefly. *Opponents read:* A tumbling tongue of flame can be seen in flight: time to raise a guard before it lands.
- **Emberbound Weapon** (`FireWeapon`). No body motion of its own: the free hand brushes along the weapon in mid-swing. *Picture:* Small tongues of flame stand upright on the element area of the weapon however it is held. They lag behind during a swing. Hands and grip stay clear. *Sound:* A brushing flare, then a soft flutter that swells with every swing. *Opponents read:* The weapon's outline flickers upward: hits can now set you burning.
- **Ground Blaze** (`GroundBlaze`). Both hands reach low to the ground and tear the embers upward with the whole body. *Picture:* A circle starts to glow on the ground, then many broad tongues of flame shoot up from it at once and tear off at the top. On higher steps they rise in two or three waves from the inside out. *Sound:* Soft intake of air at ground level, then a broad roar upward, followed by scattered crackle. *Opponents read:* First the ground glows in a circle, then the fire rises. The chosen target is always hit. Bystanders escape only by moving away before it goes off.
- **Pillar of Flame** (`FlamePillar`). The character stands upright; both arms rise at the sides in three jerks, then the fists close above the head and hold still. Then the arms fall away to the sides. *Picture:* Three upright tongues of flame stand to the left and right of the target and above it, and close in with three jerks while the target darkens. Individual small tongues light up at the edge of the area in the same rhythm. Everything stands still, then one tongue as tall as a house shoots up, broad at the base and ragged at the top. *Sound:* Three deep surges with a soft roar on top, a short moment of silence, then one broad, deep outburst rushing away upward. *Opponents read:* Three upright tongues of flame at the target, three jerks, standstill: 1.5 s for a screen, a shield or an interrupt, as long as you can act. While you are frozen or knocked down, only your group can help. Running does not help the chosen target. The small tongues show bystanders how far the pillar reaches.
- **Inner Warmth** (`InnerWarmth`). Both palms rest on the belly; the shoulders sink with the exhale. *Picture:* One calm tongue of flame rises from belly to chest, stays there briefly, then draws inward. Steam lifts off the shoulders. *Sound:* Quiet, even roar that fades inward instead of flaring up. *Opponents read:* Not an attack. Afterwards Burning, Chilled, Frozen and Electrified take hold less often and do not last as long.
- **Hot Blood** (`HotBlood`). The fist strikes the chest once and the body straightens. *Picture:* Short tongues of flame run from both fists up the arms and tear off at the shoulders, twice in time with the heartbeat. *Sound:* Fist on cloth, then two short flares in time with the heartbeat. *Opponents read:* Not an attack. This character's weapon hits harder afterwards.
- **Flame Screen** (`FlameScreen`). Both hands draw a circle in front of the body and hold it with bent knees. *Picture:* Man-high tongues of flame stand close together in a circle around the character. Their height shows how much the screen can still take. *Sound:* Even roar; an absorbed spell hisses briefly and fades. *Opponents read:* Waving curtain: spells fizzle, weapons pass through. When it sinks it is nearly spent.
- **Seeking Glow** (`SeekingGlow`). The hand lifts an ember to eye level and the gaze follows it once around. *Picture:* A small tongue of flame stands above the hand and lights the ground out to the edge of its reach. A second one ignites above anyone it finds. *Sound:* Quiet flutter; when it finds someone, it flares briefly at that spot. *Opponents read:* Travelling light without damage: anyone hidden inside the circle becomes visible.
- **Tinder Craft** (`TinderCraft`). No motion, always active. *Picture:* Burning on the target flares higher. *Sound:* Burning on the target crackles more densely. *Opponents read:* This character's burning flares visibly higher than that of others.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Frost Needle 1**: Single splinter, the line's filler. Can slow. | 22 | 0.8 + 0.2 s | none | 20 m | 1 | 80% | 1.2% | Chilled 20%, 4 s (2 s against players) |  |
| 4 | **Frost Plate 1**: For 10 min you take 4% less weapon damage. | 24 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  |  |
| 7 | **Rimebound Weapon 1**: For 5 s every direct hit from a weapon or spell deals 6% extra ice damage. Chilled is rolled once per skill and target. | 25 | at once | 5 s | self | 1 |  | 1% | Chilled 20%, 4 s (2 s against players) | Frost Needle 1 |
| 11 | **Frost Circle 1**: Hits up to three enemies around the character and can slow them. Provokes the NPC enemies it hits as strongly as a hit for 500% damage, but only those already attacking you, your group or the caravan you escort. | 32 | 0.5 + 1 s | 8 s | self | 3 (circle, radius 4 m) | 121.1% | 2.7% | Chilled 50%, 4 s (2 s against players) | Frost Needle 1 |
| 14 | **Ice Bulwark 1**: Absorbs weapon damage up to 30% of comparison life and prevents knockdown. The bulwark stands until it breaks or your mana runs out, and costs 1.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 34 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Frost Plate 1 |
| 17 | **Frost Needle 2**: Larger splinter, slows more often and for longer. | 38 | 1 + 0.4 s | none | 20 m | 1 | 113.4% | 1.7% | Chilled 25%, 5 s (2.5 s against players) | Frost Needle 1 |
| 20 | **Ice Grip 1**: Freezes a single target with a 60% chance, enemies for 4 s, players for 2 s. Provokes an NPC enemy as strongly as a hit for 500% damage. | 41 | 0.5 + 0.5 s | 20 s | 20 m | 1 | 60% | 1.2% | Frozen 60%, 4 s (2 s against players) | Frost Needle 2 |
| 23 | **Frost Plate 2**: For 10 min you take 6% less weapon damage. | 43 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Frost Plate 1 |
| 27 | **Rimebound Weapon 2**: For 6 s every direct hit from a weapon or spell deals 7% extra ice damage. Chilled is rolled once per skill and target. | 45 | at once | 6 s | self | 1 |  | 1.2% | Chilled 25%, 4 s (2 s against players) | Rimebound Weapon 1 |
| 29 | **Icefall 1**: Burst: a heavy single blow from above that can slow. | 50 | 1.2 + 0.8 s | 60 s | 20 m | 1 | 280% | 4.5% | Chilled 50%, 4 s (2 s against players) | Ice Grip 1 |
| 30 | **Mana Rime 1**: For 60 s, 20% of every hit is paid from mana at 1.5 mana per point of damage. Ends when mana runs out. The same skill switches it off. | 50 | 0 + 1 s | 120 s | self | 1 |  | 4% |  | Frost Plate 2 |
| 33 | **Winter Skin 1**: Enemies that hit you in melee are Chilled with a 10% chance. At most one roll every 2 s, not against players. | 53 | passive | none | self | 1 |  | 0% | Chilled 10%, 4 s (not against players) | Frost Plate 2 |
| 36 | **Frost Circle 2**: Four enemies, slows more often. Provokes the NPC enemies it hits as strongly as a hit for 600% damage. | 57 | 1 + 0.8 s | 8 s | self | 4 (circle, radius 4.5 m) | 145.3% | 3.2% | Chilled 60%, 5 s (2.5 s against players) | Frost Circle 1 |
| 39 | **Ice Bulwark 2**: Absorbs weapon damage up to 40% of comparison life and prevents knockdown. The bulwark stands until it breaks or your mana runs out, and costs 2% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 59 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Ice Bulwark 1 |
| 41 | **Frost Needle 3**: Two splinters with one shared roll for Chilled. | 62 | 1.3 + 0.4 s | none | 20 m | 1 | 141.1% | 2% | Chilled 30%, 6 s (2.5 s against players) | Frost Needle 2 |
| 44 | **Ice Grip 2**: Freezes a single target with a 70% chance, enemies for 5 s, players for 2.5 s. Provokes an NPC enemy as strongly as a hit for 650% damage. | 65 | 0.7 + 0.5 s | 20 s | 20 m | 1 | 72% | 1.4% | Frozen 70%, 5 s (2.5 s against players) | Ice Grip 1 |
| 46 | **Frost Plate 3**: For 10 min you take 9% less weapon damage. | 66 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Frost Plate 2 |
| 49 | **Rimebound Weapon 3**: For 7 s every direct hit from a weapon or spell deals 8% extra ice damage. Chilled is rolled once per skill and target. | 67 | at once | 7 s | self | 1 |  | 1.4% | Chilled 30%, 4 s (2 s against players) | Rimebound Weapon 2 |
| 51 | **Icefall 2** (burst): Larger block, slows more often. | 72 | 1.2 + 0.8 s | 60 s | 20 m | 1 | 300% | 4.5% | Chilled 60%, 5 s (2.5 s against players) | Icefall 1 |
| 52 | **Mana Rime 2**: For 60 s, 30% of every hit is paid from mana at 1.5 mana per point of damage. Ends when mana runs out. The same skill switches it off. | 72 | 0 + 1 s | 120 s | self | 1 |  | 4% |  | Mana Rime 1 |
| 54 | **Frost Circle 3**: Five enemies, the first step that can freeze. Provokes the NPC enemies it hits as strongly as a hit for 700% damage. | 75 | 1 + 1 s | 12 s | self | 5 (circle, radius 5 m) | 149.6% | 3.6% | Chilled 70%, 6 s (3 s against players); Frozen 15%, 3 s (1.5 s against players) | Frost Circle 2 |
| 57 | **Frost Needle 4**: Three splinters in a row, the line's strongest filler. | 78 | 1.7 + 0.5 s | none | 20 m | 1 | 187% | 2.6% | Chilled 35%, 7 s (3 s against players) | Frost Needle 3 |
| 60 | **Winter Skin 2**: Enemies that hit you in melee are Chilled with an 18% chance. At most one roll every 2 s, not against players. | 80 | passive | none | self | 1 |  | 0% | Chilled 18%, 4 s (not against players) | Winter Skin 1 |
| 63 | **Ice Bulwark 3**: Absorbs weapon damage up to 50% of comparison life and prevents knockdown. The bulwark stands until it breaks or your mana runs out, and costs 2.5% of your mana every 5 s. It fully absorbs the blow that breaks it. The same skill switches it off. You can still attack and cast, but not sit or regenerate; potions work. The 60 s cooldown starts when the wall ends; only one wall at a time. | 78 | 0.3 + 0.7 s | 60 s | self | 1 |  | 6% |  | Ice Bulwark 2 |
| 66 | **Ice Grip 3**: Freezes a single target with an 80% chance, enemies for 6 s, players for 3 s. Provokes an NPC enemy as strongly as a hit for 800% damage. | 80 | 1 + 0.5 s | 20 s | 20 m | 1 | 90% | 1.8% | Frozen 80%, 6 s (3 s against players) | Ice Grip 2 |
| 68 | **Frost Plate 4**: For 10 min you take 12% less weapon damage. | 80 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Frost Plate 3 |
| 71 | **Rimebound Weapon 4**: For 8 s every direct hit from a weapon or spell deals 10% extra ice damage. Chilled is rolled once per skill and target. | 77 | at once | 8 s | self | 1 |  | 1.6% | Chilled 35%, 4 s (2 s against players) | Rimebound Weapon 3 |
| 73 | **Icefall 3** (burst): The line's strongest single blow. | 80 | 1.2 + 0.8 s | 60 s | 20 m | 1 | 320% | 4.5% | Chilled 70%, 6 s (3 s against players) | Icefall 2 |
| 74 | **Mana Rime 3**: For 60 s, 40% of every hit is paid from mana at 1.5 mana per point of damage. Ends when mana runs out. The same skill switches it off. | 78 | 0 + 1 s | 120 s | self | 1 |  | 4% |  | Mana Rime 2 |
| 77 | **Frost Circle 4**: 6 m radius, long build-up, freezes one in four. Provokes the NPC enemies it hits as strongly as a hit for 800% damage. | 80 | 1.5 + 1 s | 12 s | self | 6 (circle, radius 6 m) | 174.2% | 4.5% | Chilled 80%, 6 s (3 s against players); Frozen 25%, 4 s (2 s against players) | Frost Circle 3 |

### How the families look and sound

- **Frost Needle** (`IceNeedle`). Two fingers point straight at the target; the arm stays rigid after the thrust. *Picture:* A six-sided splinter grows in two jerks in front of the fingers, flies straight without spinning and stays stuck in the target. *Sound:* Dry cracking as it grows, barely audible flight, one short crack at the target, then silence. *Opponents read:* A rigid edge on a straight path. Splinters on the legs mean: slowed.
- **Frost Plate** (`FrostGuard`, today's `FrostGuard`). Both forearms strike together, crossed in front of the chest; the character stands still for a moment. *Picture:* Angular plates grow in two surges, first over chest and shoulders, then over the forearms, and lie flat afterwards. Only their edges stay visible. *Sound:* Two dry cracks that fade out quietly. Hits on it sound blunt and splinter. *Opponents read:* Angular edges on shoulders and arms: this character withstands weapons slightly better, but not spells.
- **Rimebound Weapon** (`IceWeapon`). No body motion of its own: the hand tightens on the grip in mid-swing. *Picture:* Splinters grow in two jerks on the element area of the weapon, then stand rigidly outward. They do not move during a swing. Hands and grip stay clear. On an unleashed weapon a dark gap separates them from the jade fringe. *Sound:* A short crackle running across the element area, then only a short crack on hits. *Opponents read:* The weapon looks wider and jagged: hits can now slow.
- **Frost Circle** (`FrostCircle`). One knee and both palms come down hard on the ground; the head stays lowered. *Picture:* Straight cracks push outward from the character in two jerks and spikes stand up from them. They stay rigid for a moment, then fall apart. *Sound:* A tearing in the ground that comes closer in two surges, one hard break, then quiet crumbling. *Opponents read:* The character kneels before the ground splits. Whoever stands in the circle when it splits is hit.
- **Ice Bulwark** (`IceWall`). One foot stamps, both fists pull up close to the body and stay there. *Picture:* Six-sided pillars push up in a circle in two jerks. Cracks in the pillars show how much the bulwark can still take. *Sound:* Two hard thrusts from the ground, then silence. Weapon hits splinter drily. *Opponents read:* Angular pillars: weapons bounce off, spells pass through. Many cracks mean it is almost broken.
- **Ice Grip** (`IceGrip`). The open hand reaches for the target and slowly closes into a fist. *Picture:* Splinters grow on the target from the feet upward in two surges: first to the knees, then to the chest. Only the second one holds it. *Sound:* Two cracks, the second denser than the first, then a faint crackling. *Opponents read:* The ice starts at your own feet, not at the caster. The spell can be interrupted until the second surge.
- **Icefall** (`IceFall`). One arm rises vertically in three jerks, holds still at the top, then drops straight down as the fist closes. *Picture:* Three splinters point at the target from the left, the right and above and close in with three jerks while the target darkens. Everything stands still, then a man-high, six-sided block drops vertically. *Sound:* Three deep, dull surges with dry cracking on top, silence, then a single heavy break. *Opponents read:* Three points aim at the target, three jerks, standstill: then the block falls. Anyone able to act has 1.2 s for a shield or an interrupt. The sign moves with the target, so running does not help.
- **Mana Rime** (`ManaRime`). One hand moves from crown to belt without touching the body. *Picture:* A thin layer of flat hexagons lies close to the outline. One hexagon pops out on each hit and grows back. *Sound:* Fine, short tearing when it forms; hits crack brightly and quietly. *Opponents read:* Flat hexagons instead of thick plates: health falls more slowly, mana falls instead. Once mana runs out, the layer drops.
- **Winter Skin** (`WinterSkin`). No motion, always active. *Picture:* Fine straight lines of rime on collar and sleeves. When someone hits the character in melee, two splinters jump to the attacker's legs. *Sound:* Silent; a single quiet crack when the splinters jump. *Opponents read:* The attacker suddenly has splinters on the legs although the character did nothing.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Spark Snap 1**: Hits the target and one enemy beside it, the line's filler. The cooldown it had in the probe is dropped. | 22 | 0 + 1 s | none | 12 m | 2 (circle, radius 2.5 m) | 68% | 1.8% |  |  |
| 5 | **Charged Mind 1**: 10 min: you deal 5% more spell damage. | 25 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  |  |
| 9 | **Stormbound Weapon 1**: For 5 s every direct hit deals 6% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 15% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 30 | at once | 5 s | self | 1 |  | 1% | Electrified 15%, 6 s (4 s against players) | Spark Snap 1 |
| 13 | **Arc Chain 1**: Jumps to up to three enemies, each at most once. | 34 | 0.5 + 1 s | 6 s | 20 m | 3 (chain, jump 4 m) | 127.5% | 2.7% |  | Spark Snap 1 |
| 16 | **Grounding 1**: For 30 s the next 3 hits against you deal 30% less damage. Damage over time uses no charge. | 36 | 0 + 1 s | 30 s | self | 1 |  | 4% |  |  |
| 19 | **Quick Stride 1**: 5 min: 15% faster on foot. Suspended for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while lamed, with cargo and for 10 s after handing it over. Speed effects do not stack; the highest counts. | 39 | 0 + 1 s | 10 s | self | 1 |  | 4% |  |  |
| 23 | **Spark Snap 2**: Stronger snap, jumps slightly farther. | 44 | 0 + 1.2 s | none | 12 m | 2 (circle, radius 3 m) | 83.6% | 2.2% |  | Spark Snap 1 |
| 26 | **Stormbound Weapon 2**: For 6 s every direct hit deals 8% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 20% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 47 | at once | 6 s | self | 1 |  | 1.2% | Electrified 20%, 6 s (4 s against players) | Stormbound Weapon 1 |
| 28 | **Sky Strike 1**: Burst: a heavy single blow with the shortest wind-up. | 49 | 1 + 0.5 s | 45 s | 20 m | 1 | 225% | 3.5% |  | Arc Chain 1 |
| 30 | **Short Path 1**: Attack spells of all lines cost 8% less mana. Healing and guards do not. | 51 | passive | none | self | 1 |  | 0% |  | Spark Snap 2 |
| 34 | **Flash Step 1**: Step of up to 10 m to a point in the same zone that can be reached on foot by a path no longer than 1.5 times the distance. Blocked for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while rooted or lamed, with cargo and for 10 s after handing it over. | 55 | 0.5 + 0.5 s | 20 s | 10 m | 1 |  | 4% |  | Quick Stride 1 |
| 37 | **Arc Chain 2**: Four enemies, can electrify. | 58 | 0.8 + 1 s | 6 s | 20 m | 4 (chain, jump 4.5 m) | 140.8% | 3.2% | Electrified 25%, 6 s (4 s against players) | Arc Chain 1 |
| 40 | **Charged Mind 2**: 10 min: you deal 6% more spell damage. | 60 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Charged Mind 1 |
| 43 | **Grounding 2**: For 30 s the next 4 hits against you deal 30% less damage. Damage over time uses no charge. | 63 | 0 + 1 s | 30 s | self | 1 |  | 4% |  | Grounding 1 |
| 46 | **Quick Stride 2**: 5 min: 20% faster on foot. Suspended for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while lamed, with cargo and for 10 s after handing it over. Speed effects do not stack; the highest counts. | 66 | 0 + 1 s | 10 s | self | 1 |  | 4% |  | Quick Stride 1 |
| 49 | **Stormbound Weapon 3**: For 7 s every direct hit deals 10% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 25% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 70 | at once | 7 s | self | 1 |  | 1.4% | Electrified 25%, 6 s (4 s against players) | Stormbound Weapon 2 |
| 52 | **Spark Snap 3**: Double snap on up to three enemies, can electrify. | 73 | 0 + 1.5 s | none | 12 m | 3 (circle, radius 3 m) | 107.1% | 2.7% | Electrified 20%, 6 s (4 s against players) | Spark Snap 2 |
| 54 | **Sky Strike 2** (burst): Stronger strike. | 75 | 1 + 0.5 s | 45 s | 20 m | 1 | 240% | 3.5% |  | Sky Strike 1 |
| 56 | **Short Path 2**: Attack spells of all lines cost 15% less mana. Healing and guards do not. | 77 | passive | none | self | 1 |  | 0% |  | Short Path 1 |
| 60 | **Arc Chain 3**: Five enemies, jumps up to 5 m. | 74 | 1 + 1.2 s | 6.5 s | 20 m | 5 (chain, jump 5 m) | 168.3% | 4% | Electrified 30%, 8 s (4 s against players) | Arc Chain 2 |
| 63 | **Charged Mind 3**: 10 min: you deal 7% more spell damage. | 78 | 0.5 + 0.5 s | 5 s | self | 1 |  | 4% |  | Charged Mind 2 |
| 67 | **Flash Step 2**: Step of up to 15 m to a point in the same zone that can be reached on foot by a path no longer than 1.5 times the distance. Blocked for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while rooted or lamed, with cargo and for 10 s after handing it over. | 74 | 0.5 + 0.5 s | 20 s | 15 m | 1 |  | 4% |  | Flash Step 1 |
| 70 | **Grounding 3**: For 30 s the next 5 hits against you deal 30% less damage. Damage over time uses no charge. | 80 | 0 + 1 s | 30 s | self | 1 |  | 4% |  | Grounding 2 |
| 73 | **Quick Stride 3**: 5 min: 25% faster on foot. Suspended for 8 s after PvP damage (including absorbed damage and damage to pack animals belonging to others), while lamed, with cargo and for 10 s after handing it over. Speed effects do not stack; the highest counts. | 78 | 0 + 1 s | 10 s | self | 1 |  | 4% |  | Quick Stride 2 |
| 74 | **Sky Strike 3** (burst): The line's heaviest blow on a single target. | 80 | 1 + 0.5 s | 45 s | 20 m | 1 | 255% | 3.5% |  | Sky Strike 2 |
| 76 | **Stormbound Weapon 4**: For 8 s every direct hit deals 12% extra lightning damage. Once per skill a spark jumps to an enemy within 3 m that has not been hit yet, for 30% of the damage to the main target. Electrified is rolled once per skill and target; the jump does not roll. | 80 | at once | 8 s | self | 1 |  | 1.6% | Electrified 30%, 6 s (4 s against players) | Stormbound Weapon 3 |

### How the families look and sound

- **Spark Snap** (`Spark`, today's `Spark`). The fingers snap forward from the hip; the body is already in its end pose. *Picture:* A short zigzag line stands at once between hand and target; one branch jumps to the enemy beside it. Gone after two frames. *Sound:* A single hard crack, dry and without lead-in. *Opponents read:* No flight and no warning, but only 12 m of reach. Distance protects.
- **Charged Mind** (`ChargedMind`). Index and middle fingers tap both temples; the gaze goes up. *Picture:* Two short zigzags jump from temple to temple; after that, one occasionally twitches at the hands. *Sound:* Two quick, thin cracks, then a crackle that breaks off within half a second. *Opponents read:* Not an attack. This character's spells hit harder afterwards.
- **Stormbound Weapon** (`LightningWeapon`). No body motion of its own: a jolt runs through the wrist in mid-swing. *Picture:* A zigzag jumps across the element area of the weapon for at most 0.1 s. Then the weapon stays bare for at least twice as long. Hands and grip always stay clear. On a hit a branch jumps onward. *Sound:* Irregular, very short cracks with pauses; hits end with a hard snap. *Opponents read:* The weapon flickers on and off: whoever stands near the target is hit too. Hits can electrify.
- **Arc Chain** (`ArcChain`). Both arms are flung apart; after the discharge one hand stays pointed at the first target. *Picture:* A long, branched zigzag links the targets one after another; each jump stands for two frames and vanishes. *Sound:* Short crackle at even volume, then one crack per jump in quick succession and a small clap of thunder afterwards. *Opponents read:* The arms spread before the discharge. Staying more than one jump apart breaks the chain.
- **Sky Strike** (`SkyStrike`). The index finger points up and holds still there, then snaps onto the target with no motion in between. *Picture:* Three zigzags stand to the left and right of the target and above it, and jump closer in three jerks while the target darkens. Everything stands still, then a thick, branched zigzag stands from sky to ground for two frames. *Sound:* Three deep surges with a short crackle on top, silence, then one hard crack across all pitches and a small clap of thunder shortly after. *Opponents read:* Three zigzags at the target, three fast jerks, standstill: it strikes in 1 s. The shortest warning of the three elements, and only useful to someone who can act.
- **Grounding** (`Grounding`). One hand points to the sky, the other to the ground; the heels click together. *Picture:* At short intervals as many zigzags flash at the shoulders at once as there are charges left. On a hit one of them shoots into the ground. *Sound:* Thin crackle; each spent charge is a hard crack downward with a short ground thud. *Opponents read:* The number of zigzags shows how many more hits will be dampened. Quick light blows clear them.
- **Quick Stride** (`QuickStride`). Two short taps with the ball of the foot, then longer, flatter strides. *Picture:* A small zigzag jumps from foot to ground with every stride; nothing is visible in between. *Sound:* Dry ticking in time with the strides. *Opponents read:* Sparks at the feet: this character is faster. One hit from a player takes that away for 8 s.
- **Flash Step** (`FlashStep`). Low crouch facing the end point; at the end the character rises from the same crouch. *Picture:* A vertical zigzag stands at the end point first, then a line links both places and the character is across. *Sound:* Crackle at the end point, crack at the start, a small clap of thunder on arrival. *Opponents read:* The zigzag on the ground reveals the end point 0.5 s in advance.
- **Short Path** (`LowResistance`). No motion, always active. *Picture:* Spells ignite with one branch fewer; the line looks straighter. *Sound:* No sound of its own. *Opponents read:* Not recognisable; shown only in the player's own status window.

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

| Rank | Step | Raised to | Cast + action | Cooldown | Range | Targets | Damage | Mana | State | Needs |
| ---: | --- | ---: | --- | --- | --- | --- | ---: | ---: | --- | --- |
| 1 | **Pressure Point 1**: Push from up to 12 m away, the line's filler and the supporter's own attack. | 21 | 0 + 1 s | none | 12 m | 1 | 80% | 0.8% |  |  |
| 3 | **Mend 1**: Heals another player for 10% of your comparison life. | 23 | 0.5 + 0.5 s | 4 s | 20 m | 1 |  | 2.5% |  |  |
| 6 | **Inner Breath 1**: Heals you for 10% of comparison life. | 26 | 0 + 1 s | 8 s | self | 1 |  | 2.5% |  |  |
| 9 | **Cleansing Touch 1**: Removes up to two random harmful states from yourself or another player, reliably up to state level 35, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed; they only run out. | 29 | 0 + 1 s | 10 s | 20 m | 1 |  | 2.5% |  | Mend 1 |
| 12 | **Silk Shield 1**: Absorbs damage up to 10% of your comparison life for 10 s, on yourself or another player. Only one shield per target; a smaller remaining shield is replaced. Never more than the recipient's maximum health. | 32 | 0.5 + 0.5 s | 20 s | 20 m | 1 |  | 2.5% |  | Mend 1 |
| 15 | **Fortify 1**: 20 min: 4% more maximum health and mana for yourself or another player, without refilling either. Works even when you are far away. | 35 | 0.5 + 0.5 s | 3 s | 20 m | 1 |  | 4% |  |  |
| 18 | **Call Back 1**: Revives a fallen player up to level 50 with 20% health, in PvP too. They must accept within 30 s and get back 10% of the lost experience. | 38 | 3 + 1 s | 5 s | 15 m | 1 |  | 10% |  | Mend 1 |
| 21 | **Breathing Ring 1**: 8 s, moves with you: heals up to 5 group members within 5 m for a total of 6% of your comparison life each. | 41 | 0 + 1.5 s | 25 s | self | 5 (circle, radius 5 m) |  | 3.7% |  | Mend 1 |
| 24 | **Mend 2**: Heals another player for 15% of your comparison life. | 44 | 1 + 0.5 s | 5.5 s | 20 m | 1 |  | 3.8% |  | Mend 1 |
| 27 | **Deep Well 1**: Permanently 5% more maximum mana. | 47 | passive | none | self | 1 |  | 0% |  |  |
| 30 | **Pressure Point 2**: Can enfeeble the target. | 50 | 0 + 1.4 s | none | 12 m | 1 | 112% | 1.1% | Enfeebled 20%, 6 s (4 s against players) | Pressure Point 1 |
| 32 | **Ward Ring 1**: 8 s stationary circle with a 5 m radius: up to five group members take 15% less damage until damage worth 20% of your comparison life has been prevented in total. | 52 | 0 + 1 s | 40 s | self | 5 (circle, radius 5 m) |  | 4% |  | Silk Shield 1 |
| 34 | **Quiet Presence 1**: 120 s: normal enemies up to level 50, but never above your own level, do not attack you first. Only out of combat and no sooner than 10 s after handing over cargo. Does not work on raiders, Champions, Giants, Party enemies or Uniques. Ends when you attack, help someone in combat, take damage, gather, open a container or take on cargo. | 54 | 1 + 0 s | 300 s | self | 1 |  | 4% |  |  |
| 35 | **Inner Breath 2**: Heals you for 15% of comparison life. | 55 | 0 + 1.5 s | 10 s | self | 1 |  | 3.7% |  | Inner Breath 1 |
| 37 | **Intercept 1**: 5 s: 30% of the damage a group member takes hits you instead, bypassing your shield and wall. Ends when your health falls below 20% or you are more than 15 m apart. The same target can be intercepted only once every 30 s, whoever does it. | 57 | 0 + 1 s | 30 s | 10 m | 1 |  | 4% |  | Silk Shield 1 |
| 39 | **Calming Ring 1**: For up to 5 group members within 8 m, lowers the hate of every enemy that has them on its hate list by 30%, but not its hate towards the player it is attacking. Experience and loot claim stay the same. | 59 | 0 + 1 s | 30 s | self | 5 (circle, radius 8 m) |  | 4% |  |  |
| 40 | **Cleansing Ring 1**: Removes up to two random harmful states each from up to five group members, reliably up to state level 60, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed; they only run out. | 60 | 0.5 + 1 s | 45 s | self | 5 (circle, radius 8 m) |  | 6% |  | Cleansing Touch 1 |
| 42 | **Cleansing Touch 2**: Removes up to two random harmful states from yourself or another player, reliably up to state level 60, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed; they only run out. | 62 | 0 + 1 s | 10 s | 20 m | 1 |  | 2.5% |  | Cleansing Touch 1 |
| 44 | **Mend 3**: Heals another player for 20% of your comparison life. | 64 | 1.5 + 0.5 s | 7 s | 20 m | 1 |  | 5% |  | Mend 2 |
| 45 | **Silk Shield 2**: Absorbs damage up to 15% of your comparison life for 10 s, on yourself or another player. Only one shield per target; a smaller remaining shield is replaced. Never more than the recipient's maximum health. | 65 | 0.5 + 1 s | 20 s | 20 m | 1 |  | 3.8% |  | Silk Shield 1 |
| 47 | **Call Back 2**: Revives a fallen player up to level 75 with 30% health, in PvP too. They must accept within 30 s and get back 20% of the lost experience. | 67 | 3 + 1 s | 5 s | 15 m | 1 |  | 10% |  | Call Back 1 |
| 49 | **Breathing Ring 2**: 8 s, moves with you: heals up to 5 group members within 6 m for a total of 8% of your comparison life each. | 69 | 0 + 2 s | 25 s | self | 5 (circle, radius 6 m) |  | 5% |  | Breathing Ring 1 |
| 51 | **Fortify 2**: 20 min: 7% more maximum health and mana for yourself or another player, without refilling either. Works even when you are far away. | 71 | 0.5 + 0.5 s | 3 s | 20 m | 1 |  | 4% |  | Fortify 1 |
| 52 | **Ward Ring 2**: 8 s stationary circle with a 5 m radius: up to five group members take 20% less damage until damage worth 30% of your comparison life has been prevented in total. | 72 | 0 + 1.5 s | 40 s | self | 5 (circle, radius 5 m) |  | 5.2% |  | Ward Ring 1 |
| 54 | **Deep Well 2**: Permanently 10% more maximum mana. | 74 | passive | none | self | 1 |  | 0% |  | Deep Well 1 |
| 56 | **Pressure Point 3**: Double push, enfeebles more often and enemies for longer. Against players the duration stays at 4 s. | 76 | 0 + 1.8 s | none | 12 m | 1 | 144% | 1.4% | Enfeebled 30%, 8 s (4 s against players) | Pressure Point 2 |
| 58 | **Quiet Presence 2**: 180 s: normal enemies up to level 80, but never above your own level, do not attack you first. Only out of combat and no sooner than 10 s after handing over cargo. Does not work on raiders, Champions, Giants, Party enemies or Uniques. Ends when you attack, help someone in combat, take damage, gather, open a container or take on cargo. | 78 | 1 + 0 s | 300 s | self | 1 |  | 4% |  | Quiet Presence 1 |
| 59 | **Inner Breath 3**: Heals you for 20% of comparison life. | 79 | 0 + 2 s | 12 s | self | 1 |  | 5% |  | Inner Breath 2 |
| 61 | **Intercept 2**: 6 s: 40% of the damage a group member takes hits you instead, bypassing your shield and wall. Ends when your health falls below 20% or you are more than 15 m apart. The same target can be intercepted only once every 30 s, whoever does it. | 77 | 0 + 1 s | 30 s | 10 m | 1 |  | 4% |  | Intercept 1 |
| 63 | **Mend 4**: Heals another player for 25% of your comparison life. | 79 | 2 + 0.5 s | 8 s | 20 m | 1 |  | 6.2% |  | Mend 3 |
| 65 | **Cleansing Ring 2**: Removes up to two random harmful states each from up to five group members, reliably up to state level 80, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed; they only run out. | 77 | 0.5 + 1 s | 45 s | self | 5 (circle, radius 10 m) |  | 6% |  | Cleansing Ring 1 |
| 66 | **Cleansing Touch 3**: Removes up to two random harmful states from yourself or another player, reliably up to state level 80, less often above that. Stunned, Knocked down, Petrified, Power blocked and Confused cannot be cleansed; they only run out. | 78 | 0 + 1 s | 10 s | 20 m | 1 |  | 2.5% |  | Cleansing Touch 2 |
| 68 | **Calming Ring 2**: For up to 5 group members within 10 m, lowers the hate of every enemy that has them on its hate list by 50%, but not its hate towards the player it is attacking. Experience and loot claim stay the same. | 80 | 0 + 1 s | 30 s | self | 5 (circle, radius 10 m) |  | 4% |  | Calming Ring 1 |
| 69 | **Silk Shield 3**: Absorbs damage up to 20% of your comparison life for 10 s, on yourself or another player. Only one shield per target; a smaller remaining shield is replaced. Never more than the recipient's maximum health. | 77 | 0.5 + 1.5 s | 20 s | 20 m | 1 |  | 5% |  | Silk Shield 2 |
| 71 | **Call Back 3**: Revives a fallen player up to level 80 with 40% health, in PvP too. They must accept within 30 s and get back 30% of the lost experience. | 79 | 3.5 + 1 s | 5 s | 15 m | 1 |  | 10% |  | Call Back 2 |
| 73 | **Breathing Ring 3**: 8 s, moves with you: heals up to 5 group members within 8 m for a total of 10% of your comparison life each. | 77 | 0 + 2.5 s | 25 s | self | 5 (circle, radius 8 m) |  | 6.2% |  | Breathing Ring 2 |
| 75 | **Ward Ring 3**: 8 s stationary circle with a 5 m radius: up to five group members take 25% less damage until damage worth 40% of your comparison life has been prevented in total. | 79 | 0 + 2 s | 40 s | self | 5 (circle, radius 5 m) |  | 6.5% |  | Ward Ring 2 |
| 77 | **Fortify 3**: 20 min: 10% more maximum health and mana for yourself or another player, without refilling either. Works even when you are far away. | 80 | 0.5 + 0.5 s | 3 s | 20 m | 1 |  | 4% |  | Fortify 2 |

### How the families look and sound

- **Pressure Point** (`PressurePoint`). Two unhurried steps, then a short push with the flat hand and straight back to an open stance. *Picture:* A small closed arc leaves the palm, settles around one spot on the target's body and draws tight. *Sound:* A short breath and silk drawn taut, then a soft press. *Opponents read:* A round arc stays visible on arm or chest: this target is weakened.
- **Mend** (`Mend`). Both open hands reach towards the ally and slowly draw apart. *Picture:* Two arcs close around the ally, one from above, one from below, and merge at chest height. *Sound:* A long inhale from the supporter, a soft exhale from the ally. *Opponents read:* The supporter stands open and still while an arc closes around the wounded ally. During that time the spell can be interrupted.
- **Inner Breath** (`InnerBreath`). The hands rise to the chest with the inhale and sink with the exhale. *Picture:* A single arc travels slowly around the character's own body, once up and once down. *Sound:* Only the character's own breath, one in, one out. *Opponents read:* Hands in front of the chest, no gesture towards others: this character heals only itself.
- **Cleansing Touch** (`Cleanse`). One hand strokes down in front of the body as if wiping off dust. *Picture:* An arc glides down the ally from head to foot and takes the marks of the states with it. *Sound:* Silk gliding over cloth and trailing off at the ground. *Opponents read:* A downward motion only: afterwards up to two state marks are gone from the target.
- **Silk Shield** (`SilkShield`). The forearm draws a large half circle in front of the body, palm facing out. *Picture:* A round, translucent shell surrounds the target at a distance. Hits dent it inward and thin it out. *Sound:* Silk tightens with a soft breath of bronze; hits sound muffled, as if on taut cloth. *Opponents read:* A round shell held off the body: break it first or wait 10 s.
- **Fortify** (`Fortify`). Both hands rest on unseen shoulders in front of the character and press gently down. *Picture:* A broad arc settles like a collar around the target's shoulders and sinks in. *Sound:* Deep, calm breath, silk settling into folds. *Opponents read:* Not an attack. The target can take more for 20 min afterwards.
- **Call Back** (`CallBack`). The character kneels before the fallen and raises both hands until they are above the head. *Picture:* Arcs rise slowly from the ground around the fallen and stand up together with them. *Sound:* A long silence, then the fallen's deep first breath. *Opponents read:* Long kneeling with raised hands: 3 to 3.5 s in which any hard control breaks it off.
- **Breathing Ring** (`HealingRing`). One slow full turn with arms spread, then the character walks on normally. *Picture:* A flat, closed ring lies around the supporter, travels along and rises and falls with the breath. *Sound:* Even breath in time with the healing, very quiet air above it. *Opponents read:* A breathing ring that moves with the supporter: whoever stands in it is slowly healed. Pushing the supporter away takes the healing from the others.
- **Deep Well** (`DeepWell`). No motion, always active. *Picture:* While the character is at rest, a faint arc rises along its body now and then. *Sound:* No sound of its own. *Opponents read:* Not recognisable; shown only in the player's own status window.
- **Ward Ring** (`WardRing`). The foot draws a circle on the ground, then both palms press outward. *Picture:* A stationary ring on the ground with shallow arcs bulging outward. The more the ring has absorbed, the flatter they become. *Sound:* Silk tightens all around; hits from outside sound dull and farther away. *Opponents read:* The ring stays in place: whoever is lured out loses its protection.
- **Quiet Presence** (`QuietPresence`). The character lowers head and shoulders; the hands vanish into the sleeves. *Picture:* A very shallow arc lies on the ground around the feet and barely moves. *Sound:* The character's own breath grows quieter; footsteps sound muffled. *Opponents read:* Lowered head and a shallow arc at the feet: enemies look briefly and turn away.
- **Intercept** (`Intercept`). A quick sidestep with an outstretched arm in front of the ally, then the character keeps facing them. *Picture:* A loose band of two arcs links both characters. With every hit a wave runs from the ally to the supporter. *Sound:* Silk pulls taut; every hit sounds quiet at the ally and full at the supporter. *Opponents read:* A band between two characters: the supporter shares the damage and is now the better target.
- **Calming Ring** (`CalmingRing`). Both hands sink palms down as if smoothing water. *Picture:* A wide, flat ring travels slowly outward from the supporter once and settles on the ground. *Sound:* A long exhale that grows quieter outward. *Opponents read:* No damage and no protection: afterwards enemies stay more firmly on their current target.
- **Cleansing Ring** (`CleansingRing`). Both arms sweep outward once low above the ground; the torso stays upright. *Picture:* A ring lifts from the ground to head height and sinks again, leaving the marks of the states on the ground. *Sound:* A great deal of silk at once, once up and once down. *Opponents read:* A ring travels up and down once: afterwards the group is rid of some of its states.
