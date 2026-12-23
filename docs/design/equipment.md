# Equipment up to level 80

Status: design proposal for [#191](https://github.com/Maeximilion/roads-of-jade/issues/191), 2026-12-23. Owner decisions 19, 22, 69, 71, 73 to 75, 86, 88, 89, 101 to 103, 105, 112 and 113 in [content research](../content-research.md) are settled, and so are the owner's answers of 2026-12-22 and 2026-12-23 listed under "[Decided by the owner](#decided-by-the-owner)"; everything else here is a proposal. Nothing is built: G07 is locked. It should stand before [#29](https://github.com/Maeximilion/roads-of-jade/issues/29) so that the right fields are stored ("[Fields for #29](#fields-for-29)").

Every number is a starting value for [#50](https://github.com/Maeximilion/roads-of-jade/issues/50) (power budget), [#52](https://github.com/Maeximilion/roads-of-jade/issues/52) (progression) and [#55](https://github.com/Maeximilion/roads-of-jade/issues/55) (comparison fights), calculated on paper and not measured. The tables come from one private script with a self-test. Silkroad Online gives structure, the kind of formula and some ratios; no name and no table is taken from it. Where a starting value is the reference's own, such as the 10% block chance or the bonus of a pure armour set, the text says so. Statements about it come from the [mechanics reference](sro-mechanics-reference.md) or, for items, rare steps, sets and drops, from one fan database: srocodex.com on [items](https://srocodex.com/mechanics/items), [sets](https://srocodex.com/mechanics/sets), [drops](https://srocodex.com/mechanics/drops) and [combat](https://srocodex.com/mechanics/combat), read on 2026-12-22, one source each. The rule for broken items comes from the notes of the OpenSRO emulator (`skill_gear.md`, commit `34e1d97`).

## Slots, grades and levels

- **Slots:** weapon, off-hand (a shield beside the hengdao), six armour pieces (head, shoulders, chest, hands, legs, feet), one earring, one necklace, two rings. Each has a second place for a skin, which shows even over an empty slot (decision 101); underwear stays beneath everything (decision 102). Proposal: values come only from the equipped item. Job clothing keeps its own place ([#193](https://github.com/Maeximilion/roads-of-jade/issues/193)).
- **Eight grades:** four in Huayin (from levels 1, 7, 14, 22), two in Huazhou (30, 43), two in Chang'an (55, 68). Each has three variants A, B and C. Variants share the look and differ in level and values; each grade has a design of its own (see "Looks and approval").
- **Staggered slots:** the weapon comes first, the chest four levels later, so a new variant arrives over five levels and not in one step. The last piece, the grade 8 C chest, is worn at level 80; nothing lies above.
- **The only requirement is the character level.** Items never ask for Strength, Intellect or a mastery, so an attribute reset (decision 86) can never leave a worn item invalid.
- **Changed from the proposal in #191:** its levels for grades 2 and 3 were the same as in the reference in every slot. Grade starts, variants and the order of the slots are now our own; the last piece is still at level 80.
- Below level 5 a new character lacks single armour pieces. The starter clothes fill those slots and have no values.

| Grade | City | Variant | Weapon | Shield | Hands | Feet | Rings | Head | Shoulders | Earring | Legs | Necklace | Chest |
| ---: | --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | Huayin | A | 1 | 1 | 2 | 2 | 2 | 3 | 3 | 3 | 4 | 4 | 5 |
| 1 | Huayin | B | 3 | 3 | 4 | 4 | 4 | 5 | 5 | 5 | 6 | 6 | 7 |
| 1 | Huayin | C | 5 | 5 | 6 | 6 | 6 | 7 | 7 | 7 | 8 | 8 | 9 |
| 2 | Huayin | A | 7 | 7 | 8 | 8 | 8 | 9 | 9 | 9 | 10 | 10 | 11 |
| 2 | Huayin | B | 9 | 9 | 10 | 10 | 10 | 11 | 11 | 11 | 12 | 12 | 13 |
| 2 | Huayin | C | 11 | 11 | 12 | 12 | 12 | 13 | 13 | 13 | 14 | 14 | 15 |
| 3 | Huayin | A | 14 | 14 | 15 | 15 | 15 | 16 | 16 | 16 | 17 | 17 | 18 |
| 3 | Huayin | B | 16 | 16 | 17 | 17 | 17 | 18 | 18 | 18 | 19 | 19 | 20 |
| 3 | Huayin | C | 18 | 18 | 19 | 19 | 19 | 20 | 20 | 20 | 21 | 21 | 22 |
| 4 | Huayin | A | 22 | 22 | 23 | 23 | 23 | 24 | 24 | 24 | 25 | 25 | 26 |
| 4 | Huayin | B | 24 | 24 | 25 | 25 | 25 | 26 | 26 | 26 | 27 | 27 | 28 |
| 4 | Huayin | C | 26 | 26 | 27 | 27 | 27 | 28 | 28 | 28 | 29 | 29 | 30 |
| 5 | Huazhou | A | 30 | 30 | 31 | 31 | 31 | 32 | 32 | 32 | 33 | 33 | 34 |
| 5 | Huazhou | B | 34 | 34 | 35 | 35 | 35 | 36 | 36 | 36 | 37 | 37 | 38 |
| 5 | Huazhou | C | 38 | 38 | 39 | 39 | 39 | 40 | 40 | 40 | 41 | 41 | 42 |
| 6 | Huazhou | A | 43 | 43 | 44 | 44 | 44 | 45 | 45 | 45 | 46 | 46 | 47 |
| 6 | Huazhou | B | 47 | 47 | 48 | 48 | 48 | 49 | 49 | 49 | 50 | 50 | 51 |
| 6 | Huazhou | C | 51 | 51 | 52 | 52 | 52 | 53 | 53 | 53 | 54 | 54 | 55 |
| 7 | Chang'an | A | 55 | 55 | 56 | 56 | 56 | 57 | 57 | 57 | 58 | 58 | 59 |
| 7 | Chang'an | B | 59 | 59 | 60 | 60 | 60 | 61 | 61 | 61 | 62 | 62 | 63 |
| 7 | Chang'an | C | 63 | 63 | 64 | 64 | 64 | 65 | 65 | 65 | 66 | 66 | 67 |
| 8 | Chang'an | A | 68 | 68 | 69 | 69 | 69 | 70 | 70 | 70 | 71 | 71 | 72 |
| 8 | Chang'an | B | 72 | 72 | 73 | 73 | 73 | 74 | 74 | 74 | 75 | 75 | 76 |
| 8 | Chang'an | C | 76 | 76 | 77 | 77 | 77 | 78 | 78 | 78 | 79 | 79 | 80 |

## Values

An item has two values, always shown separately:

- **Own value** = base x 1.02^level of the item. It works for every character.
- **Share** = base x 1.02^level per attribute point. A weapon turns Strength into physical attack and Intellect into spell attack; armour turns Strength into protection from weapons and Intellect into protection from spells (decision 22).

`value = (own value + share x attribute) x (1 + quality + plus)`

Quality and plus add up and do not multiply. The server rounds down once, at the end. A character's own level never changes an item's values.

### Weapons

Base 10 for the own value and 0.5 for the share. The table shows the reference attack; every weapon kind takes its percentage of it. It assumes an even split of the attribute points; what a pure build changes stands under "Power budget".

| Weapon | Level | Own value | Share per attribute point | Attribute at an even split | From the attribute | Attack |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 A | 1 | 10.2 | 0.510 | 20 | 10.2 | 20.4 |
| 1 C | 5 | 11.0 | 0.552 | 30 | 16.6 | 27.6 |
| 2 A | 7 | 11.5 | 0.574 | 35 | 20.1 | 31.6 |
| 2 C | 11 | 12.4 | 0.622 | 45 | 28.0 | 40.4 |
| 3 A | 14 | 13.2 | 0.660 | 52.5 | 34.6 | 47.8 |
| 3 C | 18 | 14.3 | 0.714 | 62.5 | 44.6 | 58.9 |
| 4 A | 22 | 15.5 | 0.773 | 72.5 | 56.0 | 71.5 |
| 4 C | 26 | 16.7 | 0.837 | 82.5 | 69.0 | 85.8 |
| 5 A | 30 | 18.1 | 0.906 | 92.5 | 83.8 | 101.9 |
| 5 C | 38 | 21.2 | 1.061 | 112.5 | 119.4 | 140.6 |
| 6 A | 43 | 23.4 | 1.172 | 125 | 146.4 | 169.9 |
| 6 C | 51 | 27.5 | 1.373 | 145 | 199.0 | 226.5 |
| 7 A | 55 | 29.7 | 1.486 | 155 | 230.3 | 260.0 |
| 7 C | 63 | 34.8 | 1.741 | 175 | 304.7 | 339.5 |
| 8 A | 68 | 38.4 | 1.922 | 187.5 | 360.4 | 398.8 |
| 8 C | 76 | 45.0 | 2.252 | 207.5 | 467.3 | 512.3 |

The own value and the share both grow by a factor of 1.49 from level 60 to 80. In the reference the weapon's attack roughly doubles there (about 1.9, stated in #191), so this curve is flatter, as #191 asks.

**Seven weapon kinds,** three of them for casters. Any weapon goes with any element or support line; only the skills of a weapon line need their own weapon (owner, 2026-12-22). Nobody is tied to one finished build.

| Weapon kind | Physical attack | Spell attack | Physical, level 76 | Spell, level 76 | Shield |
| --- | ---: | ---: | ---: | ---: | --- |
| Hengdao | 100% | 100% | 512 | 512 | yes |
| Bow | 100% | 100% | 512 | 512 | no |
| Spear | 100% | 109% | 512 | 558 | no |
| Halberd | 109% | 100% | 558 | 512 | no |
| Disc staff | 30% | 130% | 154 | 666 | no |
| Mirror | 30% | 108% | 154 | 553 | no |
| Ring staff | 30% | 70% | 154 | 359 | no |

- **Spear and halberd** share the polearm line, and every skill of it works with both. The spear has 9% more spell attack, the halberd 9% more physical attack, the distance the reference has between its two polearms.
- **The three caster weapons** have no line of their own. Each carries fire, ice, lightning and support, needs both hands and leaves no room for a shield. They differ by role (owner, 2026-12-23):
  - **Disc staff:** the most damage per spell. Its spell attack is about 1.2 times that of the spear, again the distance of the reference between a caster's staff and a spear. The owner wants it for the fire caster.
  - **Mirror:** elemental skills take 20% less cast time, never less than 1 s in total, and do somewhat less damage each. With all three elements it does as much over two minutes as the disc staff, from about level 18 on; before that the short first skills already take 1 s, and the mirror stays about 10% behind. Cooldowns stay the same, so it gains only where casting is the limit: with fire or ice, hardly with lightning.
  - **Ring staff:** healing, reviving and wards tie the caster down for 25% less time, never less than 1 s; buffs take only 1 s with any weapon. Cooldowns stay the same, so over a long fight it does not heal more, it frees time. It does clearly less damage.
- **The basic attack of all three** is a plain bolt without an element, 15 m, every 2 s, 60% of the spell attack per second. It is spell damage, the exception to the physical basic attacks in [combat signals](../combat-signals.md), and armour lowers it like elemental damage. That is less than the filler skill of any element line, so it only bridges a lack of mana. The server repeats it like every basic attack (decision 62).
- Proposed spread around the average: hengdao 6%, bow and caster weapons 10%, spear and halberd 12%.

None of the three wins everywhere, and the script checks that. Damage at level 80, 1.00 is a hengdao; the times come from the private skill draft for [#189](https://github.com/Maeximilion/roads-of-jade/issues/189), one target, 120 s:

| Situation, level 80 | Disc staff | Mirror | Ring staff |
| --- | ---: | ---: | ---: |
| Damage of one spell or burst | 1.21 | 1.06 | 0.79 |
| Damage over 120 s, fire | 1.21 | 1.23 | 0.79 |
| Damage over 120 s, ice | 1.21 | 1.24 | 0.79 |
| Damage over 120 s, lightning | 1.21 | 1.09 | 0.79 |
| Damage over 120 s, all three elements | 1.21 | 1.22 | 0.79 |
| Cast time of the fire filler | 1.7 s | 1.4 s | 1.7 s |
| Healing per second of cast time | 1.00 | 1.00 | 1.33 |

What the choice of hands gives at level 80, with an even split, `Common` items and medium armour; 1.00 is a hengdao without a shield. The damage includes the skill value of the same draft (40% of the reference attack), which does not grow with the weapon:

| Build | In the hands | Damage dealt | Survives weapons | Survives spells | Together, against weapons / spells |
| --- | --- | ---: | ---: | ---: | ---: |
| Weapon fighter | Hengdao | 1.00 | 1.00 | 1.00 | 1.00 / 1.00 |
| Weapon fighter | Hengdao and shield | 1.00 | 1.19 | 1.16 | 1.19 / 1.16 |
| Weapon fighter | Spear | 1.00 | 1.00 | 1.00 | 1.00 / 1.00 |
| Weapon fighter | Halberd | 1.06 | 1.00 | 1.00 | 1.06 / 1.06 |
| Caster | Hengdao | 1.00 | 1.00 | 1.00 | 1.00 / 1.00 |
| Caster | Hengdao and shield | 1.00 | 1.19 | 1.16 | 1.19 / 1.16 |
| Caster | Spear | 1.06 | 1.00 | 1.00 | 1.06 / 1.06 |
| Caster | Disc staff | 1.21 | 1.00 | 1.00 | 1.21 / 1.21 |
| Caster | Mirror | 1.06 | 1.00 | 1.00 | 1.06 / 1.06 |
| Caster | Ring staff | 0.79 | 1.00 | 1.00 | 0.79 / 0.79 |

A shield always beats an empty off-hand and on paper gives a weapon fighter the best combined value; polearm and bow pay with reach and area instead. The disc staff leads in damage: 30% more spell attack, 21% more damage. The table counts one spell; the mirror's shorter cast time is in the table above. Healing does not depend on spell attack, so the ring staff heals as much per skill as any weapon, only in less time. A good shield draws level with the disc staff, and at the block cap it overtakes it (see "Shield"); #55 checks that first.

### Armour

Protection is a ratio and not a subtraction, so that no hit is ever swallowed whole and a missing grade hurts without making a character helpless:

`damage taken = damage / (1 + protection / reference)`

The reference is the attack of an even split with a `Common` weapon at the defender's own level. The place of this step in the damage order belongs to #50.

The six pieces carry fixed parts of the protection. The three armour kinds keep the trade of the [China combat probe](../china-combat-probe.md): against weapons 100, 85 and 65% damage taken, elemental damage dealt 100, 90 and 75%.

| Armour | Damage taken from weapons | The same, light cloth = 100% | Damage taken from spells | Outgoing elemental damage |
| --- | ---: | ---: | ---: | ---: |
| Light | 80% | 100% | 68% | 100% |
| Medium | 68% | 85% | 71% | 90% |
| Heavy | 52% | 65% | 80% | 75% |

The probe never said how armour works against spells. If heavy armour were also the best there, a pure weapon fighter would pay nothing for it. The table therefore gives light cloth the better protection from spells (as in the reference, where cloth has the most magical defence).

Values of the grade 8 A pieces, written as own value + share per attribute point:

| Piece | Weight | Level | Weapons, light | Weapons, medium | Weapons, heavy | Spells, light | Spells, medium | Spells, heavy |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Chest | 26% | 72 | 2.70 + 0.1352 | 5.08 + 0.2542 | 9.95 + 0.4977 | 5.08 + 0.2542 | 4.33 + 0.2164 | 2.70 + 0.1352 |
| Legs | 20% | 71 | 2.04 + 0.1020 | 3.83 + 0.1917 | 7.51 + 0.3753 | 3.83 + 0.1917 | 3.26 + 0.1632 | 2.04 + 0.1020 |
| Head | 16% | 70 | 1.60 + 0.0800 | 3.01 + 0.1504 | 5.89 + 0.2944 | 3.01 + 0.1504 | 2.56 + 0.1280 | 1.60 + 0.0800 |
| Feet | 14% | 69 | 1.37 + 0.0686 | 2.58 + 0.1290 | 5.05 + 0.2525 | 2.58 + 0.1290 | 2.20 + 0.1098 | 1.37 + 0.0686 |
| Shoulders | 12% | 70 | 1.20 + 0.0600 | 2.26 + 0.1128 | 4.42 + 0.2208 | 2.26 + 0.1128 | 1.92 + 0.0960 | 1.20 + 0.0600 |
| Hands | 12% | 69 | 1.18 + 0.0588 | 2.21 + 0.1106 | 4.33 + 0.2164 | 2.21 + 0.1106 | 1.88 + 0.0941 | 1.18 + 0.0588 |

### Worked examples

Even split, medium armour, the best `Common` items the character can wear at that level, no jewellery, no skills beyond 100% of the attack per second. At level 1 only the weapon can be worn, so all damage arrives:

| Level | Weapon level | Health | Attack | Damage taken in medium armour | Time to defeat an equal, 100% of attack per second |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 1 | 200 | 20.4 | 100% | 9.8 s |
| 30 | 30 | 1,643 | 101.9 | 69% | 23.5 s |
| 60 | 59 | 5,388 | 301.6 | 69% | 26.0 s |
| 80 | 76 | 10,396 | 534.9 | 69% | 28.3 s |

Health follows decision 22 and grows much faster than an own value alone. Because the share multiplies the attribute, attack nearly keeps up: fights between equals get longer until about level 30 and only slowly after that.

### Mixing armour kinds

As in the reference (owner, 2026-12-22 and 2026-12-23): medium and heavy pieces can be mixed. Cloth is worn only by itself; the server refuses a cloth piece beside another kind and names the pieces in the way. Each piece counts by its weight, for protection and for the elemental damage.

**A pure set of six pieces of one kind gives a bonus,** whatever their grades. One piece of another kind or one empty slot cancels it. The percentages are the reference's and serve as starting values:

| Six pieces of | Running speed | Mana cost of skills |
| --- | --- | --- |
| Light | +20% | -20% |
| Medium | +10% | -10% |
| Heavy | no bonus | no bonus |

The speed counts for running on foot, also in job PvP. A pack animal keeps its own speed. #55 measures whether a cloth Thief gets away too easily.

The table shows the pure sets for a caster without that bonus (elemental damage dealt x damage survived, 1.00 = unarmoured):

| Damage a caster faces | Light | Medium | Heavy |
| --- | ---: | ---: | ---: |
| Weapons only | 1.25 | 1.32 | 1.44 |
| One quarter spells | 1.30 | 1.31 | 1.27 |
| Half and half | 1.35 | 1.29 | 1.14 |
| Spells only | 1.47 | 1.26 | 0.94 |

The script compares all 65 allowed combinations at every share of spell damage in steps of 1%. The best mix gains at most 1.4% over the best pure set for a caster and 0.8% for a pure weapon fighter. Medium is the best choice for a caster only while 19 to 28% of the damage comes from spells; otherwise it is the safe middle.

Others see the armour class with the larger share of the weight, and the character carries its mark, also on Low and over a skin (proposal).

## Quality and rarity

As in the reference (owner, 2026-12-22): the smith sells the three variants of a grade as `Common`. Above them stand three rare steps that only drop. Each is the twin of one variant, 15% stronger, and can be worn from the first level of its grade, that is from the level of variant A in its slot.

| Quality | Twin of variant | Item values | Worn from the level of | Finds per hour | In grade 6 | In grade 8 |
| --- | --- | --- | --- | ---: | ---: | ---: |
| `Common` | A, B and C | +0% | its own variant | 9.7 | 2,532 | 10,101 |
| `Uncommon` | A | +15% | variant A | 0.0058 | 1.5 | 6.1 |
| `Rare` | B | +15% | variant A | 0.0029 | 0.8 | 3.0 |
| `Exquisite` | C | +15% | variant A | 0.0010 | 0.3 | 1.0 |

- **Rarity:** every piece of equipment that drops has a chance of 1 in 1,000 to be one of the three rare steps, together. The split of 60, 30 and 10% between them is our own; no source gives the reference's. The level of the enemy sets the grade.
- **What that means:** at 180 kills per hour one player finds a rare piece about every 103 hours and one of the own weapon or armour kind about every 256 hours. In the whole of grade 8 that is about 10 pieces, 4 of them for the own build. Nobody completes a rare set alone; trade between players and the named Uniques ([#54](https://github.com/Maeximilion/roads-of-jade/issues/54)) have to carry that.
- **Value of a find:** an `Exquisite` piece at the start of its grade gives an advantage of 1.50 in a duel over a `Common` variant A (1.34 in Huayin), and still 1.21 over variant C at the end. #50 has to budget it, because equipment counts in full in job PvP (decision 71).

### What has to change in the catalog and in the code

This document changes neither. `docs/china-encounter-tiers.md` lies outside the design lane, and the loot rows are game code; one package should change both together with their tests.

| Tier | Row today | New row |
| --- | --- | --- |
| `Normal` | Common equipment 2% | unchanged |
| `Champion` | Uncommon 25% | Common equipment 25% |
| `Giant` | Uncommon 100%, rare 10% | Common equipment 100%, no rare row |
| `Party` | Uncommon 30% | Common equipment 30% |
| `PartyChampion` | Uncommon 100%, rare 10% | Common equipment 100%, no rare row |
| `PartyGiant` | Rare 50%, rare material 100% | Common equipment 100%, rare material 100% |

- **Catalog:** the table "Rewards and levels" as above, and in the table of the tiers the words "a chance of uncommon", "a guaranteed uncommon item; a chance of rare" and "one quality step above". One sentence is new: every equipment row rolls the rare step once, 1 in 1,000.
- **`EncounterRules.cpp`:** the rows `Champion.UncommonItem`, `Giant.UncommonItem`, `Giant.RareItem`, `Party.UncommonItem`, `PartyChampion.UncommonItem`, `PartyChampion.RareItem` and `PartyGiant.RareItem`. Row IDs are idempotency keys and must not change once shipped; nothing is shipped yet, so they can be renamed now.
- **The rare roll** needs a rule of its own. Chances are stored in thousandths, so 1 in 1,000 fits as a second roll on a dropped piece, but not multiplied into a row. It has to use the same seeded grant key, so that a repeated kill report gives the same quality.
- **`EncounterTests.cpp`:** `TierData` expects `UncommonItem` from a Party Champion; a new test counts the rare step over many seeded kills.
- **Still open for [#52](https://github.com/Maeximilion/roads-of-jade/issues/52):** with these rows a player finds about 10 `Common` pieces per hour and a usable weapon every 3 hours. From grade 5 on, repairing such a find costs at most about 5% of a new weapon. The smith's set then only bridges the first hours of a grade and is no real coin sink, unless the rows of Champion and Giant fall.

## Jewellery

Every piece lowers all damage taken by a small percentage and carries one resistance. The reduction grows with the item's level; the four pieces add up.

| Piece | Grade 1, variant A | Grade 8, variant C |
| --- | ---: | ---: |
| Ring | 0.41% | 0.98% |
| Earring | 0.54% | 1.28% |
| Necklace | 0.72% | 1.69% |

- **Cap:** at most 8% from all four pieces, quality and plus included. The best set with +7 reaches 6.3%, so there is room for extra lines.
- **Resistance:** each piece shortens one named state by 5%. The same state counts at most 20%. No jewellery makes anyone immune.
- Jewellery does not wear out and is shown as an icon first; models come later.

## Shield

A shield goes in the off-hand beside the hengdao, for fighters and for casters alike; fire and ice behind a shield is a build the owner wants. Bow, polearms and the caster weapons need both hands: equipping one of them puts the shield into the bag, and is refused when the bag is full.

- **It blocks by itself.** Before anything else the server rolls whether a direct hit is blocked, from a weapon or a spell, single or area. A blocked hit does no damage and brings no state. Damage over time cannot be blocked. This follows the reference, where the block is rolled first and also stops spells. It is no miss in the sense of decision 87: the attack reaches its target, light attacks included, and the shield stops it. [Combat signals](../combat-signals.md) and the [combat HUD](combat-hud.md) need an event and a sign for it when the shield is built.

| Shield | Block chance | Survives weapons | Survives spells |
| --- | ---: | ---: | ---: |
| `Common` | 10% | 1.19 | 1.16 |
| `Uncommon` | 11% | 1.22 | 1.18 |
| `Rare` | 12% | 1.23 | 1.19 |
| `Exquisite` | 13% | 1.25 | 1.20 |
| Cap with stones and passives | 25% | 1.43 | 1.39 |

- **The roll keeps an account** per character, as the reference does it: every miss raises the next chance a little and every success lowers it, so the rate is right over many hits and streaks stay short.
- **Caps:** at most 25% from shield, stones (#192) and passive skills together, at most 50% while a short active skill runs. In the reference a plain shield has 10% and stones raise it to 20%; a [passive skill](https://srocodex.com/skill/shield-protection) adds up to 15% at the highest rank, and a late [active skill](https://srocodex.com/skill/giant-shield) 41% against weapons for 15 s once a minute. Whether the hengdao line gets such skills is up to #189. The last row of the table shows why the cap matters.
- **Protection:** a shield also has an own value and a share like armour: 12% of a full heavy set against weapons and 12% of a full cloth set against spells. It never adds attack and never lowers elemental damage.
- **Levels** are those of the weapon. The price is 12% of a set on top. It has the durability of its quality and loses 1 point per 5 blocked hits; the blocked hit wears no armour. A point costs twice as much to repair as one of the hands piece, in line with its price; the economy table leaves the shield out. At 0 it blocks nothing.
- **Form:** every grade has an outline of its own, mostly curved and angular and round only once, for the variety and the feel of the reference (owner, 2026-12-23). Outlines and their order are our own and follow the town and Tang shields: an administrative code of 738/739 names round, lacquered, wooden, joined-wood and hide shields, and a mural of the early eighth century shows long narrow ones with a gable. Proposed order: joined planks, ox-hide, three rock peaks, lotus petal in Huayin; wave crest, round silk medallion in Huazhou; tall gable with gilt vines, large blossom outline in Chang'an, the last one the most splendid. No beast faces or masks. The designs follow after the hengdao; each is compared with the reference before its approval.
- The character shows the shield on the arm in combat and on the back otherwise. A skin may change its look, never its outline class (decision 101).

## Sets

A full set is six pieces of one grade and one armour kind. Apart from the bonus for a pure set (see "Mixing armour kinds"), it only shows one extra visual detail and gives no values of its own. In the reference, bonuses of named item sets start above the China cap, with the eleventh grade.

## Durability and repair

- Weapons and armour have 100 points; each better quality has 10 more. The grade changes nothing.
- A weapon loses 1 point per 40 attacks or damaging abilities that land, spells included; an ability counts once, however many hits or targets it has. An enemy hit wears one random armour piece; it loses 1 point per 5 such hits. A death costs every worn weapon, shield and armour piece 10 points.
- **Finds lie on the ground worn,** with 10 points. Otherwise every find would be a free spare part and nobody would repair. As it is, finds cover about 13% of the wear.
- **No loss** when a Thief kills someone in the protected area (#40).
- **At 0 the item gives no values** but is never destroyed, and stays in its slot. The skills of a broken weapon are locked; the bare hand can still strike with a quarter of the reference attack at 2 m. Element and support skills stay usable with a broken weapon or an empty hand; they then count the same quarter as spell attack.
- **Warning:** a symbol and a short sound at 20 points and again at 0. Broken items are marked in the bag and the equipment window by shape, not by colour alone.
- Only a smith repairs, only for coins. The maximum durability falls only through failed upgrades, if #192 keeps that.
- With the assumptions below a weapon lasts about 3.6 hours and an armour piece about 5 hours.

## Prices, repair and income

Assumptions: the section totals of #52's start curve, 180 kills per hour (its parameter runs from 60 to 240; it calculates a ceiling of 176 to 200 without potions and walking), the coins per kill of the encounter catalog, doubled from level 30 and tripled from level 55 ([PvE encounters](../pve-encounters.md)), 5 hits landed and 2.5 taken per fight, one death every two hours. The steps inside the sections are our own: no level is faster than the one before, and 60 to 61 takes 1.5 times as long as 59 to 60. Trade, quests and potions are not included. A set is a weapon, six armour pieces and four jewellery pieces, `Common`.

| Grade | Hours in the grade | Coins per hour | Set A | Set B | Set C | Weapon A | Repair per hour | Share | Left in a bad hour |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 2 | 1,800 | 350 | 430 | 540 | 88 | 34 | 2% | 804 |
| 2 | 9 | 2,106 | 1,500 | 1,900 | 2,300 | 375 | 146 | 7% | 642 |
| 3 | 18 | 2,291 | 3,300 | 4,200 | 5,200 | 825 | 275 | 12% | 361 |
| 4 | 27 | 2,291 | 4,900 | 6,100 | 7,600 | 1,225 | 275 | 12% | 361 |
| 5 | 133 | 4,583 | 49,000 | 61,000 | 76,000 | 12,250 | 550 | 12% | 721 |
| 6 | 261 | 4,583 | 96,000 | 120,000 | 150,000 | 24,000 | 550 | 12% | 721 |
| 7 | 591 | 6,874 | 320,000 | 410,000 | 510,000 | 80,000 | 825 | 12% | 1,082 |
| 8 | 1,040 | 6,874 | 570,000 | 710,000 | 890,000 | 142,500 | 825 | 12% | 1,082 |

- **Purchase:** set A costs 8% of what the grade brings in, B 10%, C 12.5%.
- **Repair** is 12% of the income from grade 3 on. A full repair of a `Common` item never costs more than 60% of the price of the variant A piece, otherwise a new item would be cheaper; this lowers the share in grades 1 and 2, where equipment is replaced faster than it wears out.
- **Bad hour:** half the kills, four deaths and `Exquisite` items, which cost 30% more to repair. The last column shows the coins that remain. Such an hour ends in a loss from 7 deaths on, a normal one with `Common` items from 17 (grade 3 and above).
- **Merchants pay for finds by the hour, not by the price:** 1% of an hour's income for a `Common` find, a quarter, a half and a full hour for the three rare steps, about 10% of the income in total. They never pay more than 35% of the price of the variant A piece; without that limit a grade 1 ring could be bought and sold at a profit, and a new piece could be cheaper than a repair. The price does not rise when the find is repaired. A share of the purchase price would make selling finds worth more than the coins themselves in the late grades.
- **Never for real money:** upgrade protection and better chances (decision 75); equipment, repair and durability as #191 asks, and elixirs (still a proposal, see decision 69). Hard rule 3 covers all of them.

## Changing equipment

- **Weapons and shields** can be placed on both bars and changed by key, in combat too and without a lock, as in the reference (owner, 2026-12-22). A change interrupts the running cast, waits for the shared cooldown and the running action and costs no time of its own. All other cooldowns keep running. Buffs tied to the old weapon end, as the probe already does. A hengdao and a shield change together as one entry. Putting a shield on in the last moment does not help, because the change waits like a skill.
- **Two trained weapon lines gain 3 to 9% damage by changing,** which the owner accepts. The numbers come from the calculation of the private skill draft for [#189](https://github.com/Maeximilion/roads-of-jade/issues/189), one target, 120 s, always the strongest free skill, at no cost for the change and for a weapon with 100% attack; the halberd adds 6% to the polearm skills. The bow's hunting bird, about 15 of its 99 points, leaves when the bow is put away and does not count in the pairs:

| Weapon lines | Damage per second, level 80 | Against the better line alone |
| --- | ---: | --- |
| Hengdao | 99% | - |
| Bow | 99% | - |
| Polearm | 96% | - |
| Hengdao and Bow | 104% | +5% |
| Hengdao and Polearm | 108% | +9% |
| Bow and Polearm | 102% | +3% |

- **Weapon and fire is stronger:** that gain stays below any single weapon line with fire (121 to 125%), which needs no change at all. The bigger gain of a change is reach: a bow for the approach, a blade for the fight. #191 asked for no gain; the owner keeps the change free.
- **Changes with a caster weapon,** by the same calculation:
  - Between disc staff and mirror: at most 2% more damage than the better one alone.
  - Between a weapon line and a caster weapon for the spells: 1 to 12% more, the most with ice.
  - Healing at every chance with the ring staff and attacking with the disc staff: 20 to 32% more damage than either alone, with about the same healing. A free change makes the ring staff a tool for the heal and not a whole weapon, for anyone who carries both. The owner knows this and keeps the change free, without a price or a lock (2026-12-23). #55 measures whether the ring staff keeps a role of its own.
- **Armour and jewellery** change only outside combat, 10 s after the last hit dealt or taken. Health and mana never change with equipment.
- The server checks owner, slot, level, state and combat for every change and refuses the rest. Two changes at the same time are applied in the order of arrival.

## Power budget

What each equipment source adds between two otherwise equal characters with an even split. Extra lines (#192), skills and companions are not included yet. "Advantage in a duel" multiplies the damage dealt by the damage survived, in medium armour and with no other difference:

| Source, level 80 | Item values | Advantage in a duel |
| --- | ---: | ---: |
| Grade 8 against grade 7, same variant | 1.29 | 1.42 |
| Best variant against the first of the same grade | 1.17 | 1.24 |
| `Exquisite` against `Common` C | 1.15 | 1.21 |
| +7 against +0, 2% per plus | 1.14 | 1.19 |
| Four jewellery pieces against none | 1.00 | 1.05 |
| The last four together | 1.51 | 1.85 |

Decision 71 lets all of this count in job PvP. A level 80 character in grade 8 C against a level 60 one in grade 7 A comes to 3.7, and to 5.2 with `Exquisite` and +7. #50 sets the maximum per source, #55 measures how often a weaker escort still wins.

**Level.** The owner lets the formulas count in full in job PvP and drops the 5% that #55 tested as the level advantage between 60 and 80 (2026-12-22). With the same equipment the advantage is:

| Same equipment (level 60) | Advantage in a duel |
| ---: | ---: |
| 61 against 60 | 1.04 |
| 62 against 60 | 1.09 |
| 70 against 60 | 1.50 |
| 80 against 60 | 2.19 |

Level 62 against 60 comes to 9% on paper; #55 tests whether players notice it. The text of #50 and #55 still names the 5%; decision 112 drops it.

**Finding for #50: attributes.** With the same equipment at level 80, a pure Strength fighter beats an even split by 2.7 and a pure Intellect caster by 3.7 in medium armour. Decision 22 puts health on Strength, and this proposal adds attack and protection from weapons. With the right tools the gap closes only partly: a halberd fighter in heavy armour still beats a pure caster in cloth with the disc staff by 2.8 if both deal 100% of their attack per second. Distance, control and burst have to carry the rest, as the owner wants for the fire caster. The strongest spell burst of the skill draft (637.5% of attack plus skill value) takes 54% of the health of an even split in cloth, 45% of the heavy fighter and 102% of another pure caster, all with `Common` items, without jewellery and before resistances. So it can defeat a pure caster in cloth from full health, which the owner allows for lightly armoured targets. A caster who has trained all three elements can also cast the three bursts one after the other, in about 5.5 s: 102% of the even split in cloth, 86% of the heavy fighter and 194% of the pure caster, with the disc staff and without strengthening skills. Only distance, blocks, interruption and control stand against it. #55 checks both.

## Weapon kinds and who carries them

- **Players:** hengdao with or without a shield (reach 3 m), spear and halberd (4.5 m), bow (24 m, up to 30 m with a skill of its line), disc staff, mirror and ring staff (15 m for the basic attack). Every grade has its own design, but the weapon kind must be recognised by its outline at 20 m. The halberd needs a picture comparison with the reference before its approval.
- **The mirror** is only 24 cm wide and needs a sign of its own: both hands hold it high in front of the face, two silk ribbons 90 cm long hang from it, and the disc flashes white with every cast.
- **The ring staff only helps.** Its model is a sacred object of Buddhist monks. It stays upright, never strikes, never points at anyone and never touches the ground; for damage spells and the basic attack one hand leaves the shaft. It has four rings and frame shapes of our own, no pagoda, no six or twelve rings, and copies no surviving piece.
- **Human enemies and NPC thieves** (decision 88) carry the outlines of hengdao, shield, polearm and bow in plainer versions of the same grades. The grade follows the enemy's level by the weapon column of the level table.

| Role | Weapon | From level | Light attack | Added later |
| --- | --- | ---: | --- | --- |
| Shield bearer | Hengdao and shield | 1 | Cut | From 22: heavy cut with a wind-up, shield push |
| Spearman | Polearm | 7 | Thrust | From 22: wide sweep that hits several targets |
| Archer | Bow | 7 | Arrow | From 30: volley on an area, then a step back |

- Enemy weapons are plainer versions of the design of their grade, without tassels and pennants.
- **Still open in #205:** armour of human enemies by grade, the outfit of NPC thieves (alone or with visible armour, an owner question there), the list of suitable enemy families, the caster and healer roles (a caster can now carry the disc staff or the mirror, a healer the ring staff), and a peculiarity for the spearman.
- What an enemy carries is look and value only and never drops automatically. Animals carry no weapons.

## Looks and approval

- **Familiar but our own** (decision 73): silhouette and sense of size should feel familiar to players of the reference; parts, patterns and details are our own.
- **The reference comes first** (owner, 2026-12-23). Before a weapon kind is drawn, its models in the reference are looked at grade by grade and written down in words: outline, parts, colours, decoration and the one thing players look forward to. No picture is saved. From it we take the mood of each grade: a similar colour world and a similar step in size and splendour. Outline, patterns and parts are our own designs; the basic shape, the mounts and many ornaments follow Tang models. An independent reviewer compares every design with the reference before the owner sees it. The same will hold for armour later.
- **One design per grade,** as in the reference: blade or head, guard, grip, pommel, scabbard and pattern change with every grade, and each grade looks clearly more splendid than the one before. This replaces the earlier rule of one shape per town. The town still gives the theme of the patterns: millet, rock and lotus in Huayin; canal wave and silk knot in Huazhou; grapevine and symmetrical blossom in Chang'an.
- **Colour world per grade,** the same for all weapon kinds: 1 iron and brown wood; 2 verdigris with violet; 3 bright steel with gold and red-brown; 4 silver and midnight blue; 5 gold on black with red; 6 turquoise with gold; 7 gold on black with dark green; 8 pale blue steel, deep blue and gold with red tassels. These colours follow the game and not a find. Green, turquoise and red are material here and never shine by themselves.
- **Growth:** in the reference the one-handed blades grow by at least a third from grade 1 to 8 (estimated in a model viewer), ours by 38% in length. Grades 1 to 3 stay simple, grade 4 brings a clear step in width, and from grade 6 on the outline itself becomes special.
- **Scope:** 64 weapon designs (eight grades; hengdao, shield, bow, spear, halberd, disc staff, mirror, ring staff). The hengdao comes first, the other seven follow after its approval. Armour gets one design per grade too: 24 (eight grades, three armour kinds), each fitted to Adam and Eve (owner, 2026-12-23). It comes after the weapons.
- **The eight hengdao** stay straight and single-edged. Lengths are those of the blade and of the whole sabre without the tassel:

| Grade | Theme | Length | Blade | Guard | Grip | Pommel | Scabbard |
| ---: | --- | ---: | --- | --- | --- | --- | --- |
| 1 | Road blade | 56 / 79 cm | Mottled iron, slanted tip | Brass collar only | Red-brown wood, hemp | Plain ring | Raw wood, hemp bindings |
| 2 | Granary watch | 60 / 84 cm | Green patina, millet stalk | Small oval | Straw bast | Ring with a millet ear | Green lacquer, violet leather |
| 3 | Rock ridge | 64 / 89 cm | Bright steel, grind line in four large steps | Stepped on both sides | Red-brown leather | Hexagonal ring | Red-brown lacquer, ribs |
| 4 | Stone lotus | 68 / 93 cm | Broad and bright, four nested lotus petals in blue | Petals open flat | Midnight-blue leather | Lotus bud | Midnight-blue lacquer, clouds |
| 5 | Canal wave | 72 / 97 cm | Black back, one gold wave along the edge | S-shaped sweep | Red leather, gold rings | Oval ring with a wave | Black lacquer, red silk spiral |
| 6 | Silk knot | 75 / 100 cm | Turquoise band on the spine, open braidwork below | Two open knots | Copper-red silk | Large knot, two tassels | Turquoise brocade |
| 7 | Grapevine | 79 / 104 cm | Blackened, golden vine relief, dense below and light above | Two vine leaves | Black leather, gold wire | Ring with a grape cluster | Black lacquer, golden vines |
| 8 | Palace blossom | 83 / 109 cm | Pale blue steel, drifting gold petals | Open half blossom of five petals | Blue leather, ray skin | Eight-petalled blossom | Deep blue lacquer, gold blossoms |

- **Order:** measured drawing, painted sheet, the owner's approval, then the first model. No 3D model starts before the owner has approved a drawn or painted design. The first complete set is measured in hours before the rest is estimated.
- **Each set** gets a name of its own and a provenance record that names its Tang-era models. A comparison with Silkroad Online belongs to every approval and must show no part or pattern taken over.
- **Reserved light:** glowing jade belongs to the unleashing and cinnabar to danger, so no weapon, armour or upgrade glows in either colour by itself. Both stay allowed as material: jade as stone, inlay or pommel, red as lacquer, cord or tassel, without any light of its own. This is a proposal of the combat signal design.
- **Upgrade glow** (decision 74): a cool white sheen of the metal itself, the same in all three towns. +3 runs along the edge, +5 lies on the whole blade or limb, never on grip, lacquer or tassel, +7 adds slow fine sparks and a quiet sound. During the unleashing its jade replaces the upgrade glow. The colour is a proposal.
- **Reading test:** three people who do not know the designs sort armour kind and order of the grades without text, at game distance and on Low; at least eight of ten answers are right.

## Fields for #29

Base values stay in the game data. One row per item instance:

| Field | Content |
| --- | --- |
| `ItemInstanceId` | Permanent and unique |
| `ItemId` | Row in the game data: slot, weapon kind, hands (one or two), armour kind, grade, variant, level needed to wear it, level that sets its values, set, block chance. The two levels differ only for the rare steps: an `Exquisite` piece has the values of variant C and is worn from the level of variant A |
| `OwnerId`, `Location`, `LocationSlot` | Exactly one place: worn, skin, bag, storage, trade, mail or ground, with the slot there. The only record of what is worn |
| `Quality` | `Common`, `Uncommon`, `Rare`, `Exquisite`; fixed when the item is created. A rare step fixes the variant (A, B, C) |
| `Plus` | 0 to 7, default 0 |
| `Durability`, `DurabilityMax` | Integers in thousandths of a point (25 per weapon hit, 200 per armour or blocked hit) |
| `Lines` | List of line ID and value; empty now, room for #192 |
| `Protections` | Charges per protection kind (#192) |
| `Binding`, `BoundTo` | Free or bound to the character |
| `AdminMark` | Yes or no; spawned items are marked and bound, replacements neither (decision 89) |
| `Origin`, `GrantKey` | Drop, merchant, quest, craft or admin; the key makes the grant idempotent |
| `CreatedAt`, `Version` | UTC; a counter against two changes at once |

Worn equipment and appearance are two separate views on these rows (#29): `Location` worn with the slots `Weapon`, `OffHand`, `Head`, `Shoulders`, `Chest`, `Hands`, `Legs`, `Feet`, `Earring`, `Necklace`, `Ring1`, `Ring2` and `JobClothing`, and `Location` skin with the slots that can show one. An empty slot has no row, and one slot never holds two items. A skin is an item of its own kind without quality, plus, durability or values. Body, face, hair and colours stay in the separate appearance record of #29. Not stored: attack, protection, set state and "broken", which follow from the fields above. The server refuses a level that is too high, a wrong slot, a foreign owner, an item in two places, a shield beside a two-handed weapon and a cloth piece beside another armour kind. Changing to a two-handed weapon moves the shield to the bag in the same transaction. The account of the block roll is part of the running fight and is not stored.

## Decided by the owner

Answers in chat on 2026-12-22 and 2026-12-23. The owner's principle: when in doubt, the reference applies, and nobody is tied to one finished build.

| No. | Question | Decision |
| --- | --- | --- |
| E1 | Which polearm? | Both. Spear and halberd share one line; the spear has a little more spell attack, the halberd a little more physical attack |
| Z0 | A weapon for casters? | Yes, with high spell attack, hardly any physical attack and no line of its own |
| S0 | Shield? | Now and not later: it blocks passively, also for casters with a hengdao |
| E2 | Mixing armour kinds? | As in the reference: mixing gives nothing extra, a pure set gives a bonus |
| E2a | May cloth be mixed with the other kinds? | No, cloth only by itself; medium and heavy can be mixed. In the reference garments cannot be worn with any other armour, according to a [player guide](http://www.silkroadforums.com/viewtopic.php?t=1228) of 2006 |
| E4 | From which level are better qualities worn? | From the first level of their grade |
| E7 | Weapon change in combat? | Yes, without a lock and without a price, also when healing with one weapon and attacking with another (confirmed on 2026-12-23) |
| E8 | How rare are good finds? | Very rare: three steps above the smith's goods, together about 1 in 1,000 finds |
| E9 | Level in job PvP? | The formulas count in full, the 5% target is dropped |
| Z1 | Which caster weapon? | All three, each with its own role: disc staff for damage, mirror for speed, ring staff for healing |
| S1 | Which shield form? | Every grade its own form, mostly curved and angular, rarely round. The variety follows the reference, outlines and order are our own |
| D1 | How do the grades differ? | Every grade gets its own design, as in the reference; the hengdao comes first. The reference gives colours, growth and splendour, the designs are our own |
| A1 | Does armour also get one design per grade? | Yes, as in the reference: 24 designs, after the weapons |

Taken over from the principle without a separate question: E3 cloth protects best from spells, E5 a full set is only visual, E6 a broken weapon leaves weak strikes with the bare hand.

## Open questions for the owner

| No. | Question | Choices (recommendation first) | In Silkroad Online |
| --- | --- | --- | --- |
| D2 | Are the eight hengdao designs approved? | Decided on the painted pictures, one by one | |
