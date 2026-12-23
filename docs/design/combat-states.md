# Combat states

Status: design for [#190](https://github.com/Maeximilion/roads-of-jade/issues/190), 2026-12-23. The owner decided on 2026-12-22 and 2026-12-23 how states work on pack animals, that hits can break a stun, and that chances are evened out against bad luck (decisions 108, 109, 116 and 126 in [content research](../content-research.md)). Everything else is a proposal, and every number a starting value for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55). The reference's resistances of enemies and players (decision 103) are not in the durations and chances below yet; which of its values are taken over is still open. Only pack animals have them. **Nothing here is built:** the game has no states yet. The abilities that cause them are in the [China skill catalogue](china-skill-catalogue.md).

## Common rules

- **Hard control** lasts at most 3 s against players. Then 12 s of protection from every hard state follow, and 5 s from being rooted. No player is helpless for more than 12 of 60 seconds, however many attack. Pack animals get the same protection; freezing has its own duration on them. Giants and all party enemies: half the duration and 10 s of protection.
- **Damage over time** of the same kind is refreshed and never adds up.
- **State level** is the rank of the last raise of the ability that caused the state, for enemies their level. A cleanse is certain up to the level named in its step; above it the chance is 100% divided by the difference.
- **Remedies** are consumables. The elemental remedy (20 s lock) ends all of these at once: frozen, chilled, burning, poisoned, electrified, potions inverted. The clearing remedy (30 s lock) ends one of the states that name it as their cure, at random.
- **Pack animals** count with their own animal level. On them frozen, chilled, burning, poisoned and electrified last as in the reference (decision 126): the duration grows with the state level, and the animal's resistance shortens it by 40% at animal level 20, 60% at 30, 80% at 45, 84% at 60 and 87% at 75; the gap lowers only the chance. Freezing then holds 2 to 3.5 s when attacker and animal have the same level. Potions inverted, for which the reference names no length, lasts as on players, shortened by the same resistance. NPC hunters count as players, NPC thieves as enemies. The owner's remedies also work on the owner's animal, with the same lock.
- **Interrupting an enemy's attack** (owner, 2026-12-22, [#213](https://github.com/Maeximilion/roads-of-jade/issues/213)). Rising Slash and Pinning Arrow stop an attack when they hit within its interruptible time: the attack is lost and the enemy staggers for 0.65 s. That is certain, needs no roll and brings no protection. Whether the enemy is also knocked down or rooted is rolled separately with the chance of the step, and only the state brings protection. Every hard state ends an attack or a charge at any moment, because the target can no longer act; a root alone does not. Uniques are immune to both, as in the reference. Proposal for [#55](https://github.com/Maeximilion/roads-of-jade/issues/55): Giants and all party enemies cannot be interrupted again for 10 s, so that a group cannot hold them forever.
- **Blocking** is not possible during hard control.
- Every state is readable by the shape of its symbol, without colour, without sound and at the lowest graphics level.

## Overview

| State | Kind | Against enemies | Against players, at most | From the China lines |
| --- | --- | --- | --- | --- |
| Frozen | Hard control | 3 s to 6 s | 3 s | Ice: Frost Circle from rank 54; Ice: Ice Grip from rank 20 |
| Stunned | Hard control | 2.5 s to 4 s | 2.4 s | Polearm: Crushing Blow from rank 14 |
| Asleep | Hard control | 5 s to 14 s | 3 s | none yet |
| Knocked down | Hard control | 2.6 s to 3.5 s | 2.4 s | Hengdao: Rising Slash from rank 3 |
| Petrified | Hard control | 4 s to 8 s | 3 s | none yet |
| Chilled | Movement | 4 s to 8 s | 3 s | Ice: Frost Needle from rank 1; Ice: Rimebound Weapon from rank 7; Ice: Frost Circle from rank 11; Ice: Icefall from rank 29; Ice: Winter Skin from rank 33 |
| Rooted | Movement | 3 s to 4.5 s | 1.5 s | Bow: Pinning Arrow from rank 3 |
| Lamed | Movement | 4 s to 5 s | 4 s | Hengdao: Blade Cast from rank 38; Polearm: Wheel Strike from rank 42 |
| Burning | Damage over time | 10 s to 15 s | 6 s | Fire: Ember Shot from rank 22; Fire: Emberbound Weapon from rank 6; Fire: Ground Blaze from rank 33 |
| Poisoned | Damage over time | 10 s to 15 s | 8 s | none yet |
| Bleeding | Damage over time | 10 s to 15 s | 6 s | Hengdao: Blade Sequence from rank 51; Bow: Splinter Arrow from rank 40 |
| Electrified | Weakening | 6 s to 8 s | 4 s | Lightning: Spark Snap from rank 52; Lightning: Stormbound Weapon from rank 9; Lightning: Arc Chain from rank 37 |
| Feared | Weakening | 4 s to 8 s | 3 s | none yet |
| Shortsighted | Weakening | 6 s to 10 s | 5 s | none yet |
| Blinded | Weakening | 5 s to 8 s | 4 s | Bow: Hunting Bird from rank 37 |
| Sickly | Weakening | 8 s to 12 s | 6 s | none yet |
| Armour broken | Weakening | 8 s to 10 s | 6 s | Bow: Power Shot from rank 29 |
| Spell ward broken | Weakening | 8 s to 10 s | 6 s | Polearm: Far Thrust from rank 48 |
| Enfeebled | Weakening | 6 s to 12 s | 6 s | Support: Pressure Point from rank 30 |
| Vulnerable | Weakening | 6 s to 12 s | 5 s | none yet |
| Heal blocked | Weakening | 6 s to 10 s | 5 s | none yet |
| Power blocked | Weakening | 6 s to 10 s | 5 s | none yet |
| Potions inverted | Weakening | 6 s to 10 s | 4 s | none yet |
| Confused | Weakening | 4 s to 8 s | 3 s | none yet |
| Kindling mark | Weakening | 4 s to 6 s | 4 s | none yet |

## Chance and duration

The same for every state:

- Gap = max(0; target level − own level) + (own level − rank of the line). When the attacker is an enemy, the second part is dropped. For a pack animal, its own animal level counts. Sickly lowers the gap by 10, never below 0.
- Effective chance = shown chance × max(0.2; 1 − 0.04 × gap). Duration = base duration × max(0.5; 1 − 0.02 × gap). After that, all of the target's increases and reductions apply, and the maximum is applied last.
- A skill tries to apply each of its states once per target, on the last hit if there are several, and the state begins after that hit. If the elemental weapon carries the same state, the higher chance counts.
- Bad-luck protection: one counter per attacker, step, target and state starts at a random value between 0 and 100. Each try adds the effective chance; once the counter reaches 100, the try succeeds and the counter drops by 100. On a blocked hit, against protection or immunity, or while an active state blocks the new one, nothing is rolled or counted. The counter expires 60 s after the last try; logging in again does not reset it.
- No roll is made for anyone who leaves the area of a heavy enemy attack before the impact.

## Hard control

**Protection.** While one of the five hard states or fear is active, none of the others takes hold and none is extended. From the moment the state actually ends, players are protected from all of them for 12 s, and from a root for 5 s. Normal enemies and Champions: 5 s. Giants and all Party enemies: half duration and 10 s. Uniques: immune. Enemies cause this state only with heavy attacks that can be avoided.

### Frozen (`Frozen`)

- **Effect:** No walking, attacking or casting; a cast in progress is interrupted. Potions and remedies still work. The ice absorbs 30% of weapon damage.
- **Duration:** 3 s to 6 s against enemies, at most 3 s against players.
- **Cure:** Elemental remedy (20 s lock), also usable while frozen. The support line's cleanse
- **Sources:** Ice: Frost Circle from rank 54; Ice: Ice Grip from rank 20; Proposed enemy: frost spider from level 50, heavy spray attack
- **Symbol:** Hexagon with a closed rim
- **Pack animals:** A duration of its own by the state level: 1.9 s plus 0.195 s per level, shortened by the animal's resistance (40% from animal level 20, 60% from 30, 80% from 45, 84% from 60 and 87% from 75). Neither the level gap nor the maximum for players changes it. At equal level that is 2 to 3.5 s. Then 12 s of protection. The animal stands still; the cargo stays loaded. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Stunned (`Stunned`)

- **Effect:** No walking, attacking or casting; a cast in progress is interrupted. Potions and remedies still work. Every hit has a 25% chance to end the stun; damage over time does not count as a hit.
- **Duration:** 2.5 s to 4 s against enemies, at most 2.4 s against players.
- **Cure:** Any hit, with a 25% chance; otherwise it runs out
- **Sources:** Polearm: Crushing Blow from rank 14; Proposed enemy: bandit captain with a club from level 38
- **Symbol:** Three staggered bars over a head
- **Pack animals:** Works as on players, with the same duration and 12 s of protection afterwards. The animal stands still; the cargo stays loaded.

### Asleep (`Asleep`)

- **Effect:** No walking, attacking or casting; a cast in progress is interrupted. Potions and remedies still work. Any damage wakes the target, including damage over time.
- **Duration:** 5 s to 14 s against enemies, at most 3 s against players.
- **Cure:** Any hit, clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: blossom spirit from level 33, heavy scent cloud
- **Symbol:** Reclining crescent moon
- **Pack animals:** Works as on players: at most 3 s, then 12 s of protection. Any damage wakes the animal. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Knocked down (`KnockedDown`)

- **Effect:** Lies on the ground: no walking, attacking or casting; a cast in progress is interrupted. Potions and remedies still work. Opens the Finishing Blow, which can land more than once. Hits neither shorten nor extend the time on the ground. Nobody behind a protective wall is knocked down.
- **Duration:** 2.6 s to 3.5 s against enemies, at most 2.4 s against players.
- **Cure:** None; it has to run out
- **Sources:** Hengdao: Rising Slash from rank 3; Proposed enemy: stone giant from level 40, heavy stomp
- **Symbol:** Lying figure above a ground line
- **Pack animals:** Works as on players, including the Finishing Blow, which can land more than once. The animal stays down as long as a player would, then has 12 s of protection. The cargo stays loaded.

### Petrified (`Petrified`)

- **Effect:** No actions and no drinking; a cast in progress is interrupted. Takes only half damage.
- **Duration:** 4 s to 8 s against enemies, at most 3 s against players.
- **Cure:** None; it has to run out
- **Sources:** Proposed enemy: only a Unique from level 60, announced area attack
- **Symbol:** Angular block without a crack
- **Pack animals:** Works as on players, with the same duration and 12 s of protection afterwards. The animal stands still; the cargo stays loaded.

## Movement

**Protection.** While a movement state is active, only a stronger one replaces a weaker one: rooted outranks lamed, and lamed outranks chilled. Equal or weaker ones do not take hold. Afterwards players are protected for 10 s: after rooted or lamed against all three, after chilled only against chilled. Normal enemies: 5 s after a root against the next one; Champions, Giants and all Party enemies: 10 s. Giants and Party enemies: half duration. Uniques: immune to roots; slows work at half strength.

### Chilled (`Chilled`)

- **Effect:** Moves 30% slower. Casting and attacking keep their pace.
- **Duration:** 4 s to 8 s against enemies, at most 3 s against players.
- **Cure:** Elemental remedy (20 s lock), the support line's cleanse
- **Sources:** Ice: Frost Needle from rank 1; Ice: Rimebound Weapon from rank 7; Ice: Frost Circle from rank 11; Ice: Icefall from rank 29; Ice: Winter Skin from rank 33; Proposed enemy: frost spider from level 50, light bite
- **Symbol:** Open six-armed flake
- **Pack animals:** A duration of its own by the state level: 5 s plus 0.5 s per level, shortened by the animal's resistance (40% from animal level 20, 60% from 30, 80% from 45, 84% from 60 and 87% from 75). Neither the level gap nor the maximum for players changes it. Works on the animal's speed too, then the same protection as on players. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Rooted (`Rooted`)

- **Effect:** No walking and no Flash Step. Attacking, casting and drinking still work.
- **Duration:** 3 s to 4.5 s against enemies, at most 1.5 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Bow: Pinning Arrow from rank 3; Proposed enemy: web spider from level 25
- **Symbol:** Foot with a vertical peg
- **Pack animals:** Works as on players: 1.5 s, then 10 s of protection. The animal stands still; the cargo stays loaded. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Lamed (`Lamed`)

- **Effect:** Moves 40% slower; Quick Stride and Flash Step are locked.
- **Duration:** 4 s to 5 s against enemies, at most 4 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Hengdao: Blade Cast from rank 38; Polearm: Wheel Strike from rank 42; Proposed enemy: wolf from level 22, bite to the leg
- **Symbol:** Leg with a slanting cut
- **Pack animals:** Works as on players, including on the animal's speed, and with the same protection. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

## Damage over time

**Protection.** Counts towards hate, loot claim and contribution for the source. No protection afterwards. The same kind never stacks: damage at least as strong takes over and refreshes the duration, never to less than what is left; weaker damage changes nothing.

### Burning (`Burning`)

- **Effect:** 8% of the source's attack value every 2 s as spell damage, reduced by the spell ward.
- **Duration:** 10 s to 15 s against enemies, at most 6 s against players.
- **Cure:** Elemental remedy (20 s lock), the support line's cleanse
- **Sources:** Fire: Ember Shot from rank 22; Fire: Emberbound Weapon from rank 6; Fire: Ground Blaze from rank 33; Proposed enemy: fire spirit from level 27
- **Symbol:** Flame with three tongues
- **Pack animals:** A duration of its own by the state level: 15 s plus 1.5 s per level, shortened by the animal's resistance (40% from animal level 20, 60% from 30, 80% from 45, 84% from 60 and 87% from 75). Neither the level gap nor the maximum for players changes it. The damage per tick is as against players and counts for the attacker. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Poisoned (`Poisoned`)

- **Effect:** 4% of the source's attack value every 2 s. Natural recovery pauses meanwhile.
- **Duration:** 10 s to 15 s against enemies, at most 8 s against players.
- **Cure:** Elemental remedy (20 s lock), the support line's cleanse
- **Sources:** Proposed enemy: scorpion from level 21 and poison blossom from level 34
- **Symbol:** Drop with a dot in its centre
- **Pack animals:** A duration of its own by the state level: 20 s plus 2 s per level, shortened by the animal's resistance (40% from animal level 20, 60% from 30, 80% from 45, 84% from 60 and 87% from 75). Neither the level gap nor the maximum for players changes it. The damage per tick is as against players and counts for the attacker. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Bleeding (`Bleeding`)

- **Effect:** Every 2 s, weapon damage that armour does not reduce. The skill states the amount.
- **Duration:** 10 s to 15 s against enemies, at most 6 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Hengdao: Blade Sequence from rank 51; Bow: Splinter Arrow from rank 40; Proposed enemy: tiger from level 36, claw strike
- **Symbol:** Three parallel cuts
- **Pack animals:** Works fully and lasts as long as against players; the damage counts for the attacker. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

## Weakening

**Protection.** Against players and Uniques, the same state can take hold again no sooner than 5 s after it ends. Uniques: half duration.

### Electrified (`Electrified`)

- **Effect:** Hits against the target have 10 percentage points more critical chance.
- **Duration:** 6 s to 8 s against enemies, at most 4 s against players.
- **Cure:** Elemental remedy (20 s lock), the support line's cleanse
- **Sources:** Lightning: Spark Snap from rank 52; Lightning: Stormbound Weapon from rank 9; Lightning: Arc Chain from rank 37; Proposed enemy: storm eagle from level 60
- **Symbol:** Zigzag in a circle
- **Pack animals:** A duration of its own by the state level: 10 s plus 1 s per level, shortened by the animal's resistance (40% from animal level 20, 60% from 30, 80% from 45, 84% from 60 and 87% from 75). Neither the level gap nor the maximum for players changes it. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Feared (`Feared`)

- **Effect:** Cannot select or attack the source or cast spells on it. All other targets remain possible. Enemies switch to the next on their hate list.
- **Duration:** 4 s to 8 s against enemies, at most 3 s against players.
- **Protection:** While one of the five hard states or fear is active, none of the others takes hold and none is extended. From the moment the state actually ends, players are protected from all of them for 12 s, and from a root for 5 s. Normal enemies and Champions: 5 s. Giants and all Party enemies: half duration and 10 s. Uniques: immune.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: death spirit from level 55, heavy scream
- **Symbol:** Wide-open eye
- **Pack animals:** Lasts as long as on players but has no consequence, because the animal does not attack. On the animal, fear therefore blocks no hard state and triggers no protection.

### Shortsighted (`Shortsighted`)

- **Effect:** The range of all attacks and spells is halved, but never below 4.5 m. Shorter ranges stay as they are.
- **Duration:** 6 s to 10 s against enemies, at most 5 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: sand spirit from level 45
- **Symbol:** Broken arrow in front of a wall
- **Pack animals:** Lasts as long as on players but has no consequence: the animal does not attack.

### Blinded (`Blinded`)

- **Effect:** 20% less weapon damage and no critical hits. Attacks still always land.
- **Duration:** 5 s to 8 s against enemies, at most 4 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Bow: Hunting Bird from rank 37; Proposed enemy: powder bandit from level 28, blinding powder
- **Symbol:** Crossed-out eye
- **Pack animals:** Lasts as long as on players but has no consequence: the animal does not attack.

### Sickly (`Sickly`)

- **Effect:** The gap in the chance rule drops by 10, never below 0. Other states last 20% longer, but against players never longer than the state's maximum in this list.
- **Duration:** 8 s to 12 s against enemies, at most 6 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: swamp spirit from level 40
- **Symbol:** Drooping leaf
- **Pack animals:** Works as on players; further states take hold on the animal more easily. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Armour broken (`ArmorBroken`)

- **Effect:** Takes 12% more weapon damage; at most 20% together with vulnerable.
- **Duration:** 8 s to 10 s against enemies, at most 6 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Bow: Power Shot from rank 29; Proposed enemy: bandit with a battle axe from level 36
- **Symbol:** Shield with a vertical crack
- **Pack animals:** Works and lasts as long as against players. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Spell ward broken (`WardBroken`)

- **Effect:** Takes 12% more spell damage; at most 20% together with vulnerable.
- **Duration:** 8 s to 10 s against enemies, at most 6 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Polearm: Far Thrust from rank 48; Proposed enemy: bandit sorcerer from level 37
- **Symbol:** Diamond split into two offset halves
- **Pack animals:** Works and lasts as long as against players. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Enfeebled (`Enfeebled`)

- **Effect:** Deals 15% less damage with weapons and spells.
- **Duration:** 6 s to 12 s against enemies, at most 6 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Support: Pressure Point from rank 30; Proposed enemy: bog witch from level 38
- **Symbol:** Hanging arm
- **Pack animals:** Lasts as long as on players but has no consequence: the animal does not attack.

### Vulnerable (`Vulnerable`)

- **Effect:** Takes 8% more damage from every source.
- **Duration:** 6 s to 12 s against enemies, at most 5 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: bandit elder from level 39
- **Symbol:** Target circle with a gap
- **Pack animals:** Works and lasts as long as against players. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Heal blocked (`HealBlocked`)

- **Effect:** Healing works at half strength; health potions stay locked for 2 s longer.
- **Duration:** 6 s to 10 s against enemies, at most 5 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: death spirit from level 55
- **Symbol:** Cross with a slanting stroke
- **Pack animals:** Works as on players, here on the animal's food and healing items. Healing from players never works on animals. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Power blocked (`PowerBlocked`)

- **Effect:** Mana does not recover; mana potions stay locked for 2 s longer.
- **Duration:** 6 s to 10 s against enemies, at most 5 s against players.
- **Cure:** None; it has to run out
- **Sources:** Proposed enemy: fire spirit from level 65
- **Symbol:** Empty bowl
- **Pack animals:** Lasts as long as on players but has no consequence: the animal does not attack.

### Potions inverted (`PotionsInverted`)

- **Effect:** Health potions take health away, never below 1. Automatic drinking pauses. Healing spells work as usual.
- **Duration:** 6 s to 10 s against enemies, at most 4 s against players.
- **Cure:** Elemental remedy (20 s lock), the support line's cleanse
- **Sources:** Proposed enemy: undead warrior from level 60
- **Symbol:** Bottle upside down
- **Pack animals:** Works as on players, also on healing items for the animal. The animal's resistance shortens the duration by 40% from animal level 20, 60% from 30, 80% from 45, 84% from 60 and 87% from 75. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.

### Confused (`Confused`)

- **Effect:** Enemies attack the nearest member of their own group. Players cannot heal or strengthen allies, but they never harm them.
- **Duration:** 4 s to 8 s against enemies, at most 3 s against players.
- **Cure:** None; it has to run out
- **Sources:** Proposed enemy: fox spirit Unique from level 50
- **Symbol:** Two opposing arrows
- **Pack animals:** Lasts as long as on players but has no consequence: the animal does not attack.

### Kindling mark (`KindlingMark`)

- **Effect:** Bursts when it runs out and deals, once only, the damage stated by the skill. Removed earlier: no damage. Counts towards hate, loot claim and contribution for the source.
- **Duration:** 4 s to 6 s against enemies, at most 4 s against players.
- **Cure:** Clearing remedy (30 s lock, removes one state), the support line's cleanse
- **Sources:** Proposed enemy: powder bandit from level 45, thrown charge
- **Symbol:** Circle with a short fuse
- **Pack animals:** Works fully and lasts as long as against players; the damage counts for the attacker. The owner's remedies help, with the same lock as on the owner; the support line's cleanse does not work on animals.
