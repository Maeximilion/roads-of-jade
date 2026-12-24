# China encounter tiers

Work package [MMO-G03-03](https://github.com/Maeximilion/roads-of-jade/issues/24) defines the PvE encounter catalog for the China launch, so that solo players and groups find fitting fights along the route. It is a paper design on top of the [target combat rules](target-combat.md) and the [China combat rules probe](china-combat-probe.md). [MMO-G03-04](https://github.com/Maeximilion/roads-of-jade/issues/25) turns it into server-authoritative encounters. The playable fight against the named Unique belongs to [#54](https://github.com/Maeximilion/roads-of-jade/issues/54).

Every level, health value, damage value, timer, quantity and rate below is a balance proposal for later playtests, not a measured result ([#55](https://github.com/Maeximilion/roads-of-jade/issues/55) owns balance comparisons). The paper fights are computed step by step from the rules in `CombatRules.cpp` at commit 3ae1a47. That calculation reproduces the measured armor trial of the probe (72, 63 and 54 damage from three Fire Bolts). It is not an engine run.

## Rules every tier follows

- **The server decides.** It owns spawn, aggro, attacks, defeat, reset, loot eligibility and grants. Clients send only IDs; server and client exchange the stable tier IDs below, never display names.
- **Open world.** The launch encounters of this catalog live in the open world, on the roads and fields that caravans, escorts, thieves and explorers share. Instanced content is an open owner question (F21) and outside this catalog. Every encounter counts against a regional encounter budget, so the roads do not fill with enemies.
- **Readable.** Each tier has a silhouette that still reads on the lowest effect level. A Unique's own attack patterns also have a signal, visible and audible, that still reads there and without sound ([#27](https://github.com/Maeximilion/roads-of-jade/issues/27)); every other enemy announces its heavy attacks by movement and sound only, and light attacks show no warning (owner decisions 65 and 87). Size alone never marks a tier.
- **Loot comes only from play.** No tier sells drop chance, experience or combat values. Paid random rewards stay excluded ([content research](content-research.md), sections 6 and 7). Coins are integers in their smallest unit.
- **Idempotent grants.** Each reward a kill entitles a player to is granted at most once: one grant key per kill, player and reward source, also after duplicate or late events, a reconnect or a full inventory.
- **Original.** Every enemy is our own design. A creature drawn from a classical source keeps its documented traits; the rest is designed here.

**Loot and experience** (owner decisions 17, 23 and 25 in [content research](content-research.md), replacing the personal loot of decision 11). An ordinary kill rolls its loot once. The first attacker holds the claim unless away for more than 60 s or holding less than 10% of the hate, which passes it to the aggro holder; drops are the claim holder's for 60 s, then the aggro holder's for 60 s, then free. Experience is split by hate share. The named Unique keeps personal loot and its party main find (#54). A group has up to five players (owner decision 10, [#142](https://github.com/Maeximilion/roads-of-jade/issues/142)); group encounters are tuned for four.

## Catalog

The stable tier IDs are `Normal`, `Champion`, `Giant`, `Unique`, `Party`, `PartyChampion` and `PartyGiant`. Following [the game brief](game.md), Normal enemies come first, Champion, Giant and Unique encounters enter with progression, and the three party tiers appear infrequently. Each tier appears only from its unlock level (owner decision 13), so new players meet only Normal enemies and the entry Unique. Huayin (from level 1), Huazhou (recommended from 30) and Chang'an (recommended from 55) are guidance, not lockouts. The China level cap is 80 (owner decision 9).

| Tier | Role | Intended situation | Spawn rule | Loot profile | Readability |
| --- | --- | --- | --- | --- | --- |
| `Normal` | Everyday road and field enemy; teaches the kit | One player with any starter build | Spawn zones near the road with several candidate positions; one or two enemies per zone; random respawn window of 60 to 120 s | Coins and common materials; small chance of common equipment | Default silhouette of its family; one wind-up sound per heavy attack |
| `Champion` | A tougher variant of a Normal family that tests build and play | One player who uses armor, guard and focus well | Any ordinary spawn from level 10 with about 8.4% (owner decision 19); respawn window of 10 to 20 min | More coins than Normal; a guaranteed common material; a chance of uncommon | Family silhouette plus a distinct marker (banner, armor plates or colouring); a heavier attack sound |
| `Giant` | A large creature that rewards the right build | One player with a fitting build and recovery; two players for the others | Any ordinary spawn from level 11 with about 1.5% (owner decision 19); respawn window of 45 to 90 min | A guaranteed uncommon item; a chance of rare; large crafting materials (hide, bone, horn) | Large silhouette that reads at distance; a ground-shake cue before each swing |
| `Unique` | A named world creature with its own spawn, loot and story | Entry level: one player with the starter kit; companion waves draw others in | One active at a time per Unique in the China region; spawns from a checked set of reachable places; a world message names the search area | Configured per Unique, not from the tier table (see [Ershu](#unique-ershu)) | Its own silhouette and its own named attack signals |
| `Party` | A group-sized enemy | A group of four or five | Any ordinary spawn from level 10: a very small base chance, about 49.5% where a group kill armed the spawn point (owner decision 18); respawn window of 15 to 30 min | One quality step above `Normal` | Camp banner and group marker visible before the pull |
| `PartyChampion` | The leader of a camp; asks for roles | A group of four or five with one player holding aggro | A party spawn that also rolls Champion, from level 20; respawn window of 30 to 60 min | One quality step above `Champion` | Leader marker plus the `Champion` marker; a distinct call before heavy attacks |
| `PartyGiant` | A rare group hunt | A group of four or five with a heavily armoured aggro holder | A party spawn that also rolls Giant, from level 30; respawn window of 2 to 4 h | One quality step above `Giant`; rare crafting materials | `Giant` readability plus a group marker |

Event encounters reuse these tiers ([content research](content-research.md), section 3: mostly reskins, at most one new mesh set and one new boss behaviour per event). The draft danger weights of the standing proposal ([content research](content-research.md), part 3) use these tier IDs: Normal 1, Party 2, Champion 3, Giant 5, Party-Champion 6, Party-Giant 10, and Unique 10 only for a Unique without its own contribution meter (the Ershu has one, #54). Those weights predate this catalog and need re-rating against it: here a `Party` enemy outlasts every solo build, yet its weight is below `Champion`. NPC raiders and noise-drawn bandits, which interrupt runs, use the `Normal` and `Champion` IDs for danger, budget and loot, not an eighth tier (owner decision 14). The higher a caravan's cargo value, the more raiders appear and the higher the chance of `Party` and `PartyChampion` raiders, always within the unlock levels.

### Scaling targets

Owner decision 12 takes the tier scaling of Silkroad Online as a mechanic reference: a Champion is larger than a Normal enemy, a Giant larger than a Champion, and health, damage and experience scale by tier. Only the ratios are adopted; names, art and areas of that game are not. The values below are multipliers on a Normal enemy of the same level. The reference values come from public game-data research (srocodex.com and open-source server emulators, cross-checked with player measurements); where sources disagreed, the table takes the value most of them share. The `Unique` has its own values.

| Tier | Unlock level | Health | Damage | Size | Experience |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Normal` | 1 | ×1 | ×1 | ×1 | ×1 |
| `Champion` | 10 | ×2 | ×1 | ×1.5 | ×2 |
| `Giant` | 11 | ×20 | ×1.5 | ×3 | ×15 |
| `Party` | 10 | ×10 | ×1.2 | ×1, plus the group marker | ×7.5 |
| `PartyChampion` | 20 | ×20 | ×1.2 | ×1.5 | ×15 |
| `PartyGiant` | 30 | ×200 | ×1.2 | ×3 | ×112.5 |

Health does not scale with the number of group members. These are targets: today's kit (flat 100 health, no healing, no potions) cannot carry a ×20 Giant or a ×200 Party Giant. The kit gains player health by level and healing potions and regeneration first (see the hand-over), and the paper fights are recomputed with these targets then.

### Rewards and levels

Balance proposal. Coins are integers in the smallest unit. A party tier pays each eligible member. Drop chances are per eligible player and kill.

| Tier | Level band | Coins per kill | Drops |
| --- | --- | ---: | --- |
| `Normal` | Every area, at its level | 10 | Common material 60%, common equipment 2% |
| `Champion` | From level 10, at area level plus 2 | 30 | Common material 100%, uncommon 25% |
| `Giant` | From level 11, at area level plus 5 | 80 | Uncommon 100%, rare 10%, large material 100% |
| `Unique` (Ershu) | Entry, levels 1 to 15 | 50 | See [Ershu](#unique-ershu) |
| `Party` | From level 10 | 40 | Uncommon 30% |
| `PartyChampion` | From level 20 | 100 | Uncommon 100%, rare 10% |
| `PartyGiant` | From level 30 | 200 | Rare 50%, rare material 100% |

## Paper fights

### Setup

These fights use prototype values that today's kit can carry, not the scaling targets above; they are recomputed once player health by level and recovery exist. Each fight uses one enemy whose health, damage and interval are the prototype value for its tier. The enemy stands in melee contact: enemies do not move yet, and chasing belongs to MMO-G03-04. Players have the flat 100 health of today's rules and no healing. Each player uses the abilities below in priority order whenever the global cooldown is free. Self buffs are used only when none is active. Players never move, so no cast is interrupted. The [basic attack](combat-signals.md#the-players-basic-attack) came later and changes none of these results: an ability is free every second and goes before it. Used alone, the hengdao's, every 1.2 s, defeats a `Normal` in 8.4 s and never a `Champion`.

| Build | Armor | Priority |
| --- | --- | --- |
| Hengdao + Ice | Medium | `FrostGuard`, `RisingSlash`, `HengdaoCut` |
| Hengdao | Heavy | `HengdaoGuard`, `RisingSlash`, `HengdaoCut` |
| Bow | Light | `SteadyAim`, `PinningArrow`, `BowShot` |
| Fire | Light | `FireBolt` |
| Fire + Ice | Medium | `FrostGuard`, `FireBolt` |

Solo builds are level 30 with the matching mastery ranks.

### Tier values

| Tier | Health | Damage | Interval |
| --- | ---: | ---: | ---: |
| `Normal` | 60 | 8 | 2 s |
| `Champion` | 240 | 12 | 2 s |
| `Giant` | 360 | 20 | 3 s |
| `Party` | 600 | 16 | 2 s |
| `PartyChampion` | 900 | 18 | 2 s |
| `PartyGiant` | 1000 | 30 | 3 s |

### Solo results

A win shows the time and the player's remaining health. A loss shows the enemy's remaining health.

| Tier | Hengdao + Ice, medium | Hengdao, heavy | Bow, light | Fire, light | Fire + Ice, medium |
| --- | --- | --- | --- | --- | --- |
| `Normal` | Win, 5 s, 97 | Win, 5 s, 97 | Win, 6.5 s, 84 | Win, 3 s, 100 | Win, 4 s, 100 |
| `Champion` | Win, 19 s, 45 | Win, 19 s, 59 | Loss, enemy at 65 | Win, 10 s, 52 | Win, 14 s, 55 |
| `Giant` | Loss, enemy at 44 | Win, 29.5 s, 3 | Loss, enemy at 214 | Win, 15 s, 20 | Win, 20 s, 42 |
| `Party` and above | Loss | Loss | Loss | Loss | Loss |

### Group comparison

The group has four level 30 players: Hengdao + Ice in heavy armor, Bow in light armor, Fire in medium armor, and Lightning with a bow in light armor (`SteadyAim`, `Spark`, `PinningArrow`, `BowShot`). The first hit draws and keeps an enemy's attacks, so the Hengdao player opens with `HengdaoCut` and the others start 0.5 s later. The Hengdao player is the only one who takes damage.

| Tier | Result | Hengdao + Ice: damage dealt, damage taken, health left | Bow: damage dealt | Fire: damage dealt | Lightning + bow: damage dealt |
| --- | --- | --- | ---: | ---: | ---: |
| `Champion` | Win, 5.5 s | 70, 6, 94 | 41 | 84 | 45 |
| `Party` | Win, 11.5 s | 152, 35, 65 | 98 | 231 | 119 |
| `PartyChampion` | Win, 17.5 s | 222, 58, 42 | 146 | 353 | 179 |
| `PartyGiant` | Win, 19 s | 246, 74, 26 | 175 | 378 | 201 |

### Rewards in the comparison

A Champion respawns in its zone after 10 to 20 min, 15 min on average, and only one is up per zone. A solo player who kills it in 19 s gets about 3.9 kills per hour in that zone. A group that kills it in 5.5 s gets about 4.0, the same number. With personal rolls each member gets the solo reward: 30 coins per kill, about 118 to 119 coins per hour from that zone. The respawn window and the one-per-zone cap limit farming; the group's speed does not.

### What the comparison shows

- **Weapons have different jobs.**
  - The heavily armoured hengdao holds aggro and absorbs every hit.
  - Fire deals the most damage from 20 m.
  - The bow contributes from 30 m.
  - Lightning adds burst between bow shots.
- **A group clears solo content fast.** A Champion falls in 5.5 s instead of 19 s. The respawn window and the per-zone cap keep that from multiplying rewards per player.
- **Armor matters more than the guard at Giant level.** Heavy armor carries the hengdao through a Giant; Ice's guard in medium armor does not.
- **The bow loses solo against a Champion while standing still.** Its damage per second is the lowest of the kit. With chasing enemies (MMO-G03-04), kiting decides this. The gap goes to #55.
- **Without healing, the aggro holder's 100 health limits every group fight.** That limit applies until threat transfer, healing or tier-specific player recovery exists. Party tiers must end before the holder's health does. These values keep the holder at 26 health or more in a four-player group.

## Unique: Ershu

**Origin evidence.** The Ershu (耳鼠, Ěrshǔ, "ear-rat") is attested in the [Shan hai jing, Classic of the Northern Mountains](https://zh.wikisource.org/zh-hant/%E5%B1%B1%E6%B5%B7%E7%B6%93/%E5%8C%97%E5%B1%B1%E7%B6%93) (public domain; Wikisource text read on 2026-12-14). The source attaches it to Danxun Mountain (丹熏之山):

> 有獸焉，其狀如鼠，而菟首麋身，其音如獆犬，以其尾飛，名曰耳鼠，食之不䐆，又可以禦百毒。

Translated literally: "There is a beast there. It is shaped like a rat, with a hare's head and the body of a milu deer. Its voice is like a howling dog. It flies by means of its tail. It is called the ear-rat. Whoever eats it does not suffer a swollen belly, and eating it also wards off the hundred poisons." The text does not say how it flies. Gliding is our interpretation, not the source. The online text has been proofread by only one Wikisource editor (quality 75%), so check the passage against a printed edition before it reaches player-facing text.

**Our design.** These parts are ours: the place (the Millet Slope near Huayin), the low entry difficulty, its behaviour, the look of the in-game creature and the companion waves.

| Aspect | Design |
| --- | --- |
| Silhouette | Goat-sized, with a rat's overall shape and low, crouching posture. A hare's head with a blunt muzzle and very long upright ears (its name). The body and long slender legs of a milu deer. A broad flat tail it spreads like a sail. The ears and the spread tail separate it from every Normal rodent at distance. |
| Attack signal | A double howl, like a dog's. Then the tail lifts and spreads, and a trail runs through the millet towards the target before the glide strike. The howl carries the warning without effects; the trail and the tail carry it without sound. |
| Companions | Two announced waves of Normal-tier field rats. Their number grows when more players engage (#54 tests more than eight). |
| Paper values | 150 health, 10 damage every 2 s. A level 1 character with only the starter kit wins in light armor: hengdao in 10 s with 50 health left, bow in 17 s with 20 health left. The companion waves add to this; their values come with #54. |
| Spawn | One active Ershu at a time in the China region, on a checked set of reachable places on the Millet Slope. A world message names the search area. Respawn 3 to 6 hours after its defeat (owner decision 15). |
| Loot | Guaranteed coins and general loot for every eligible participant. Ershu meat as an ingredient for a later medicine lifeskill, after the source, where eating it prevents a swollen belly and wards off poisons; it grants no combat power. A keepsake in both forms (owner decision 15, [#100](https://github.com/Maeximilion/roads-of-jade/issues/100)): a rare class-neutral cosmetic straight from the chest, and fragments from every win that guarantee it after a fixed number of wins as bad-luck protection. The special chests, MVP award and party main find of #54 are configured there. |

## Hand-over to MMO-G03-04 and later packages

The catalog assumed these parts, which the rules lacked when it was written. Items that the acceptance criteria of #25 do not cover need an added criterion there (route A of F18) or a later package. MMO-G03-04 built the rows assigned to it and the four added criteria; the [PvE encounter rules](pve-encounters.md) describe the result. The wind-up timing did not become a criterion of #25; [combat signals](combat-signals.md) describes it.

| Missing today | Needed for | Package |
| --- | --- | --- |
| Enemy definitions as data: tier ID, family, level, health, damage, interval, loot profile row | Every tier | MMO-G03-04 |
| Movement, chase, leash and reset to the initial state | Melee contact in the paper fights, kiting, the reset rule | MMO-G03-04 |
| Spawn zones, candidate positions and respawn windows | Spawn rules | MMO-G03-04 |
| Regional encounter budget | Keeping the roads readable | Added criterion in #25 or a later package |
| Loot rows keyed by tier and level, with data-driven test cases for scaling and pickup eligibility; a separate loot configuration per named Unique (Ershu); idempotent grant keys; drop ownership that expires after 2 minutes | Loot profiles and rewards | MMO-G03-04; persistence in G04 |
| Loot rows with an event condition, a UTC window and an idempotency key, tested at the window edges | Event loot (owner decision 16) | Added criterion in #25 |
| Player health by level, healing potions and regeneration | The scaling targets | Added criterion in #25 (owner decision 12) |
| Contribution events per encounter and phase: source, target and actual effect; intended attack before armor and threat taken, separate from health loss; interrupts and intercepts; effective healing, consumed shields, buff effects, cleanses and revives, each attributed once; the reward decision traceable after a reset, reconnect, repeated kill report and full inventory | Loot eligibility in groups, the Unique chests of #54, the standing proposal | MMO-G03-04 (the event types; healing itself comes later) |
| Telegraphed attacks with wind-up time | Readability of heavy attacks | Wind-up timing and server events: built in MMO-G03-06 ([combat signals](combat-signals.md)); animation, sound and effects follow there |
| Threat beyond the first hit, a party of up to five | Longer group fights, party tiers | Later packages |
| Level effects on health and damage | Level bands per tier | [#50](https://github.com/Maeximilion/roads-of-jade/issues/50) |

## Owner decisions and open points

The owner answered the open questions of this catalog on 2026-12-14 (decisions 9 to 16 in [content research](content-research.md)): China cap 80, groups of up to five, personal loot that frees up after a short time, Silkroad Online's tier scaling and unlock levels as targets, raiders on the `Normal` and `Champion` tiers scaled by cargo value, the Ershu's 3 to 6 hour respawn with both keepsake forms, and event loot rows in MMO-G03-04.

Still open: the danger weights of the standing proposal need re-rating against these tiers; the 2 minute drop release and all values marked as proposals wait for playtests.
