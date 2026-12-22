# Equipment up to level 80

Status: design proposal for [#191](https://github.com/Maeximilion/roads-of-jade/issues/191), 2026-12-22. Owner decisions 19, 22, 69, 71, 73 to 75, 86, 88, 89, 101 and 102 in [content research](../content-research.md) are settled; everything else here is a proposal. Nothing is built: G07 is locked. It should stand before [#29](https://github.com/Maeximilion/roads-of-jade/issues/29) so that the right fields are stored ("[Fields for #29](#fields-for-29)").

Every number is a starting value for [#50](https://github.com/Maeximilion/roads-of-jade/issues/50) (power budget), [#52](https://github.com/Maeximilion/roads-of-jade/issues/52) (progression) and [#55](https://github.com/Maeximilion/roads-of-jade/issues/55) (comparison fights), calculated on paper and not measured. The tables come from one private script with a self-test. Silkroad Online gives structure and the kind of formula only; no name, table or value is taken from it. Statements about it come from the [mechanics reference](sro-mechanics-reference.md) or, for items, rare steps, sets and drops, from one fan database: srocodex.com on [items](https://srocodex.com/mechanics/items), [sets](https://srocodex.com/mechanics/sets), [drops](https://srocodex.com/mechanics/drops) and [combat](https://srocodex.com/mechanics/combat), read on 2026-12-22, one source each. The rule for broken items comes from the notes of the OpenSRO emulator (`skill_gear.md`, commit `34e1d97`).

## Slots, grades and levels

- **Slots:** weapon, off-hand (shield), six armour pieces (head, shoulders, chest, hands, legs, feet), one earring, one necklace, two rings. Each has a second place for a skin, which shows even over an empty slot (decision 101); underwear stays beneath everything (decision 102). Proposal: values come only from the equipped item. Job clothing keeps its own place ([#193](https://github.com/Maeximilion/roads-of-jade/issues/193)).
- **Eight grades:** four in Huayin (from levels 1, 7, 14, 22), two in Huazhou (30, 43), two in Chang'an (55, 68). Each has three variants A, B and C. Variants share the look and differ in level and values.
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

Base 10 for the own value and 0.5 for the share. All three weapon kinds have the same average attack, physical and spell; they differ in reach, spread and skills. Proposed spread around the average: hengdao 6%, bow 10%, polearm 12%. The table assumes an even split of the attribute points; what a pure build changes stands under "Power budget".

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

The probe never said how armour works against spells. If heavy armour were also the best there, a pure weapon fighter would pay nothing for it. The table therefore gives light cloth the better protection from spells (open question E3).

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

Each piece counts by its weight, for protection and for the elemental damage. The table shows the pure sets for a caster (elemental damage dealt x damage survived, 1.00 = unarmoured):

| Damage a caster faces | Light | Medium | Heavy |
| --- | ---: | ---: | ---: |
| Weapons only | 1.25 | 1.32 | 1.44 |
| One quarter spells | 1.30 | 1.31 | 1.27 |
| Half and half | 1.35 | 1.29 | 1.14 |
| Spells only | 1.47 | 1.26 | 0.94 |

The script also compares all 729 combinations at every share of spell damage in steps of 1%. The best mix gains at most 2.6% over the best pure set for a caster (at 19% spell damage) and 0.8% for a pure weapon fighter, so mixing needs no ban for balance. No mix is as good as pure medium armour in all three values. Medium is the best choice for a caster only while 19 to 28% of the damage comes from spells; otherwise it is the safe middle.

Others see the armour class with the larger share of the weight, not the class of the chest alone, and the character carries its mark, also on Low and over a skin (proposal). Open question E2.

## Quality and rarity

One bought quality and three better ones from play. The IDs match the words of the [encounter catalog](../china-encounter-tiers.md):

- `Common`: sold by the smith, also dropped.
- `Uncommon` and `Rare`: from play, with the catalog's chances.
- `Exquisite`: a new step above the catalog. Every roll for a rare item has a 5% chance to become `Exquisite`. The named Uniques set their own rows (#54).

Expected drops of one solo player at 180 kills per hour, all kinds of equipment together, with the spawn shares of decision 19 (Champion 8.4%, Giant 1.5%). Champions start at level 10 and Giants at 11; before that only `Common` drops.

| Quality | Item values | Drops per hour | In grade 6 | In grade 8 |
| --- | --- | ---: | ---: | ---: |
| `Common` | +0% | 3.24 | 845 | 3,373 |
| `Uncommon` | +5% | 6.48 | 1,689 | 6,738 |
| `Rare` | +10% | 0.26 | 67 | 267 |
| `Exquisite` | +15% | 0.01 | 4 | 14 |

**Conflict with the catalog.** Giants already give 10% `Rare` there. In the reference the best qualities come up about once in a thousand gear rolls. If `Rare` were our best quality, it would be common in grade 8. With `Exquisite` above it the catalog stays as it is: a complete `Rare` set of one's own armour kind and weapon takes about 89 rare finds or 328 hours alone, without trade, if every find has the right variant (assumed: a quarter weapons, half armour, a quarter jewellery, every kind and slot equally likely, rings twice, no shields). **Second conflict:** a Giant's guaranteed `Uncommon` and the Champion's 25% make `Uncommon` twice as frequent as `Common`. That is tolerable only because a merchant pays little for finds (see "Prices"); #52 checks both numbers. **Third conflict:** from grade 5 on, repairing a worn `Uncommon` find costs at most about 6% of a new `Common` weapon. The smith's set then only bridges the first hours of a grade and must not be counted as a coin sink; #52 checks the `Uncommon` rate and the purchase prices together.

A better quality never lowers the level requirement in this proposal. In the reference the better items of a grade can all be worn from the grade's first level; here that would give an advantage of 1.50 in a duel at that moment (1.34 in Huayin), instead of 1.21 (open question E4).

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

The off-hand slot, its levels and the stored field exist from the start. The rule and the model for players wait until the owner has decided on a one-handed weapon; the shield of human enemies is only look and part of their role. Two limits are proposed already: the slot stays empty with a bow or a polearm, and a shield never adds attack.

## Sets

A full set is six pieces of one grade and one armour kind. Proposal: it only shows one extra visual detail and gives no values. In the reference, bonuses of named item sets start above the China cap, with the eleventh grade; a full set of cloth or protector also gives a bonus (see E2). A small bonus would have to fit the budget of #50 (open question E5).

## Durability and repair

- Weapons and armour have 100 points; `Uncommon`, `Rare` and `Exquisite` have 110, 120 and 130. The grade changes nothing.
- A weapon loses 1 point per 40 attacks or damaging abilities that land, spells included; an ability counts once, however many hits or targets it has. An enemy hit wears one random armour piece; it loses 1 point per 5 such hits. A death costs every worn weapon and armour piece 10 points.
- **Finds lie on the ground worn,** with 10 points. Otherwise every find would be a free spare part and nobody would repair. As it is, finds cover about 20% of the wear, or up to 38% if a player also wears finds of other armour kinds (E2, choice A).
- **No loss** when a Thief kills someone in the protected area (#40).
- **At 0 the item gives no values** but is never destroyed, and stays in its slot. The skills of a broken weapon are locked; the bare hand can still strike with a quarter of the reference attack at 2 m (open question E6).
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
- **Merchants pay for finds by the hour, not by the price:** 1, 2, 4 and 8% of an hour's income per quality, about 17% of the income in total. They never pay more than 35% of the price of the variant A piece; without that limit a grade 1 ring could be bought and sold at a profit, and a new piece could be cheaper than a repair. The price does not rise when the find is repaired. A share of the purchase price would make selling finds worth more than the coins themselves in the late grades.
- **Never for real money:** upgrade protection and better chances (decision 75); equipment, repair and durability as #191 asks, and elixirs (still a proposal, see decision 69). Hard rule 3 covers all of them.

## Changing equipment

- **Weapons** can be placed on both bars and changed by key, in combat too. A change interrupts the running cast, adds 1 s to whatever remains of the shared cooldown or the running action, and locks another change for 3 s after that second. All other cooldowns keep running. Buffs tied to the old weapon end, as the probe already does.
- **Changing quickly costs a quarter of the attack time:** the fastest cycle is 4 s with 3 s of attacks. That leaves at most 86% of the attack per second at the bow's 115%, and 98% with nothing but follow-up blows on a downed target (130%). The private skill draft for [#189](https://github.com/Maeximilion/roads-of-jade/issues/189) aims at 80 to 100% for one line alone, so a change can still pay for a character with two trained weapon lines. #55 measures it.
- **Armour and jewellery** change only outside combat, 10 s after the last hit dealt or taken. Health and mana never change with equipment.
- The server checks owner, slot, level, state and combat for every change and refuses the rest. Two changes at the same time are applied in the order of arrival. Open question E7.

## Power budget

What each equipment source adds between two otherwise equal characters with an even split. Extra lines (#192), skills and companions are not included yet. "Advantage in a duel" multiplies the damage dealt by the damage survived, in medium armour and with no other difference:

| Source, level 80 | Item values | Advantage in a duel |
| --- | ---: | ---: |
| Grade 8 against grade 7, same variant | 1.29 | 1.42 |
| Best variant against the first of the same grade | 1.17 | 1.24 |
| `Exquisite` against `Common` | 1.15 | 1.21 |
| +7 against +0, 2% per plus | 1.14 | 1.19 |
| Four jewellery pieces against none | 1.00 | 1.05 |
| The last four together | 1.51 | 1.85 |

Decision 71 lets all of this count in job PvP. A level 80 character in grade 8 C against a level 60 one in grade 7 A comes to 3.7, and to 5.2 with `Exquisite` and +7. #50 sets the maximum per source, #55 measures how often a weaker escort still wins.

**First finding for #50: level.** The 5% that #55 tests as the level advantage between 60 and 80 with the same equipment does not fit decision 22. Health alone grows by 1.93 there. With these formulas the advantage is:

| Same equipment (level 60) | Advantage in a duel |
| ---: | ---: |
| 61 against 60 | 1.04 |
| 62 against 60 | 1.09 |
| 70 against 60 | 1.50 |
| 80 against 60 | 2.19 |

Level 62 against 60 comes to 9% on paper; #55 tests whether players notice it. For level 80 either the 5% has to go or job PvP needs a rule of its own for level, which does not touch equipment (open question E9).

**Second finding for #50: attributes.** With the same equipment at level 80, pure Strength beats an even split by 2.7 and pure Intellect by 3.3 in a duel with weapon against spell. Decision 22 puts health on Strength, and this proposal adds attack and protection from weapons. That is more than all equipment sources together and needs a counterweight in #50, for example a share of health from Intellect or stronger spell skills.

## Weapon kinds and who carries them

- **Players:** hengdao (reach 3 m), polearm (4.5 m), bow (30 m), one look per city. Within a city the grades differ by material, colour and one added part; each looks more splendid (decision 73). The outline of the weapon kind stays the same in every grade and must be recognised at 20 m. Polearm: the owner chooses on the private weapon sheet (E1).
- **Human enemies and NPC thieves** (decision 88) carry the same three outlines in plainer versions of the same grades. The grade follows the enemy's level by the weapon column of the level table.

| Role | Weapon | From level | Light attack | Added later |
| --- | --- | ---: | --- | --- |
| Shield bearer | Hengdao and shield | 1 | Cut | From 22: heavy cut with a wind-up, shield push |
| Spearman | Polearm | 7 | Thrust | From 22: wide sweep that hits several targets |
| Archer | Bow | 7 | Arrow | From 30: volley on an area, then a step back |

- Within one town the grades of enemy weapons also differ in form: rings on the shaft and grip, a band, the shield boss. Tassels, buds and pennants belong to players.
- **Still open in #205:** armour of human enemies by grade, the outfit of NPC thieves (alone or with visible armour, an owner question there), the list of suitable enemy families, the caster and healer roles, and a peculiarity for the spearman.
- What an enemy carries is look and value only and never drops automatically. Animals carry no weapons.

## Looks and approval

- **Familiar but our own** (decision 73): silhouette and sense of size should feel familiar to players of the reference; parts, patterns and details are our own.
- **Scope:** nine weapon designs (three towns, three kinds) and nine armour designs (three towns, three armour kinds, each fitted to Adam and Eve). One shape language per town: angular rock, millet and lotus bud in Huayin; canal wave and silk band in Huazhou; symmetrical blossom and gilt silver in Chang'an. The armour sheets are still outstanding.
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
| `ItemId` | Row in the game data: slot, kind, armour kind, grade, variant, level, set |
| `OwnerId`, `Location`, `LocationSlot` | Exactly one place: worn, skin, bag, storage, trade, mail or ground, with the slot there. The only record of what is worn |
| `Quality` | `Common`, `Uncommon`, `Rare`, `Exquisite` |
| `Plus` | 0 to 7, default 0 |
| `Durability`, `DurabilityMax` | Integers in thousandths of a point (25 per weapon hit, 200 per armour hit) |
| `Lines` | List of line ID and value; empty now, room for #192 |
| `Protections` | Charges per protection kind (#192) |
| `Binding`, `BoundTo` | Free or bound to the character |
| `AdminMark` | Yes or no; spawned items are marked and bound, replacements neither (decision 89) |
| `Origin`, `GrantKey` | Drop, merchant, quest, craft or admin; the key makes the grant idempotent |
| `CreatedAt`, `Version` | UTC; a counter against two changes at once |

Worn equipment and appearance are two separate views on these rows (#29): `Location` worn with the slots `Weapon`, `OffHand`, `Head`, `Shoulders`, `Chest`, `Hands`, `Legs`, `Feet`, `Earring`, `Necklace`, `Ring1`, `Ring2` and `JobClothing`, and `Location` skin with the slots that can show one. An empty slot has no row, and one slot never holds two items. A skin is an item of its own kind without quality, plus, durability or values. Body, face, hair and colours stay in the separate appearance record of #29. Not stored: attack, protection, set state and "broken", which follow from the fields above. The server refuses a level that is too high, a wrong slot, a foreign owner, an item in two places and a shield beside a two-handed weapon.

## Open questions for the owner

| No. | Question | Choices (recommendation first) | In Silkroad Online |
| --- | --- | --- | --- |
| E1 | Which polearm? | A: spear (*qiang*). B: halberd (*ji*) | A spear and a glaive in one weapon line; some of the spears have side blades or hooks |
| E2 | May the six pieces mix armour kinds? | A: yes, each piece counts by its weight. B: yes, but a pure set gets a small bonus. C: no, one kind only | Six pieces of one kind give a bonus: cloth 20% speed and 20% cheaper skills, protector 10% each, heavy none; one piece of another kind cancels it ([srocodex.com](https://srocodex.com/mechanics/items)). Protector and armour can be mixed, according to one [player guide](https://www.elitepvpers.com/forum/sro-guides-templates/2545842-guide-set-what-should-i-use-answer-here.html) |
| E3 | What protects best from spells? | A: light cloth. B: all kinds the same. C: heavy, as against weapons | Cloth has the most magical defence, heavy armour the most physical |
| E4 | From which level can better qualities be worn? | A: at the level of their variant. B: from the first level of the grade | B |
| E5 | What does a full set do? | A: only a visual detail. B: a small bonus | No named item sets up to level 80, they start with the eleventh grade; one armour kind throughout can give a bonus, see E2 |
| E6 | What happens with a broken weapon? | A: weak strikes with the bare hand, weapon skills locked. B: no attack at all | A broken item meets no skill's weapon requirement; the bare hand has an attack of its own |
| E7 | May weapons change in combat? | A: yes, it costs one second and locks the next change for 3 s; two trained lines may still gain a little damage, which #191 does not want, and a longer lock would correct it. B: yes, without a lock. C: only outside combat | Weapons lie on the bar and change by key; a lock is not documented |
| E8 | Which quality is the best? | A: `Exquisite` above `Rare`, the catalog stays. B: `Rare` is the best, and Giants drop it at 1% instead of 10% | Three rare steps above the shop item, about one in a thousand gear rolls |
| E9 | How much may level alone count between 60 and 80 in job PvP? | A: the formulas stand and the 5% target goes. B: a level rule only for job PvP that keeps the 5% | 3% more damage per level of difference, at most 30%, stated in #50 |
