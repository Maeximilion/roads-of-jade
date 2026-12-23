# Combat HUD

Status: approved template "for now", 2026-12-19 (owner decisions 53, 54, 57 to 61 and 63 to 65 in [content research](../content-research.md)). It replaces the template of 2026-12-15. The combat part of it is built with plain shapes in the [combat test arena](../combat-arena.md), which also lists what still differs; the rest of [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27) and later packages follow. The owner approved the fourth interactive 2D draft, which stays in the private design repository because it contains private images. Its portrait, figure, icons and flames are drawings in code and no target for the art; a painted concept image is outstanding. Sizes are pixels at 1920x1080 and a HUD size of 100%.

The HUD shows what the server decides. It sends IDs (slot content, target, `Unleash`) and the auto attack option and shows the result; it never predicts damage, orbs or cooldowns that the server has not confirmed. Events and rules: [combat signals](../combat-signals.md), [PvE encounters](../pve-encounters.md).

## Direction

The structure follows Silkroad Online, the look takes its direction from Black Desert Online ([reference](sro-mechanics-reference.md), "Interface"; decision 57). Only structure and behaviour come from there; every drawing, name and text is our own.

- **Floating parts instead of boxes.** Bars, names and slots stand on the picture without plates. Windows are dark translucent surfaces with a hairline border, sparse pale-gold lines and small corner marks.
- **Type carries it.** Names and titles in a serif, numbers with digits of equal width, small quiet labels in sentence case.
- **Our own materials:** ink black and lacquer, jade green, cinnabar red for the cord and health, pale gold for lines. Motifs with restraint: silk cord and knots, jade, one cloud-scroll line as a divider.

## Layout

Arrangement A, "classic", is the default (decision 58).

| Part | Place | Content |
| --- | --- | --- |
| Own frame | Top left, about 350 wide | Round portrait with the level: the face of the own figure with everything it wears, a disguise included, as a still picture that changes with the clothes; the cord of five beads in an arc along its left edge; name; health and focus as two thin bars with "current / maximum"; below them the hint for Tab at a full cord |
| Target | Top centre | Name above a thin wide health bar, tier and level beside it, a mark for special enemies; below it a Unique's announced skill with its name and the time left |
| Minimap | Top right | Round in a fine frame, region name above, coordinates below; an aerial picture with one dot per kind (owner, 2026-12-23): enemies red, Uniques violet, NPCs blue, all other players yellow-green, whatever their job. North is always up and the own arrow turns. Signs vanish near the edge; only the group and the tracked quest will stay there as arrows. The server sends kind and place only, and never a hidden player ([#141](https://github.com/Maeximilion/roads-of-jade/issues/141)) |
| Main bar | Bottom centre, flush with the edge | Experience as ten segments with its percent; level and skill points; ten slots of about 50, keys 1 to 0; the page F1 to F4 with arrows; buttons for character (C), inventory (I), abilities (K), the shop and the menu |
| Own bar | Starts below the minimap, vertical, two lines | Ten slots, Alt with 1 to 0 |
| Chat | Bottom left | Channel tabs and lines; its own rules are open |
| Above the main bar | Centre | Own cast or channel, active buffs with seconds, one line of text for a refused action |
| In the world | At the enemy | Name, target ring, the sign and the ground area of a Unique's heavy attack, damage numbers |

- **Arrangement B, "centre":** health and focus are wide thin bars directly above the main bar with the cord between them; the top left keeps only portrait, name and level. The player chooses A or B in the HUD settings.
- **Group frames** ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)) get the space below the own frame at the left edge; four placeholder frames fit there at 100%. Their design is open.
- **The shop button** is reserved and opens nothing yet; the shop belongs to MMO-G07-01.

## Size and settings

The default is small, as in a classic MMO, so that the picture stays free and group frames have room (decision 59). At 100% no text is smaller than 12 pixels.

- **HUD settings** open from the menu and from the gear at the own bar: a size slider from 70% to 150% in steps of 5 with its value and a reset, the arrangement A or B, the options of the own bar, auto attack on or off (on by default, decision 62), and the [effect level](../combat-signals.md#effect-levels) for the player, the group and others, and a switch for the damage numbers of others.
- One size scales the HUD and the windows together. Size and arrangement are saved like the options of the own bar.
- The range and the steps are the draft's values, not a rule.

## Bars

- **Health, focus and the target's health slide** to a new value: fast first, then slower (each step covers a tenth of what is left). The part lost or gained stays as a translucent ghost until the fill arrives.
- **Below 30%** the bar shows a warning mark and the edge of the screen pulses red. The mark carries the meaning; the colour only supports it.

## The cord

Five jade beads on a red silk cord are the bar of the unleashing. They fill from the bottom up; an empty socket is dark with a dashed ring. Rings in the HUD are fine lines, and everything that glows dies away softly; no hard circles side by side (owner, 2026-12-23).

- `OrbGained`: an orb flies from the enemy to the next empty bead. A Unique sends all five, one after the other.
- **Full:** every bead holds a small ember, and a round button appears at the top of the cord. A click on it or Tab starts the unleashing.
- `UnleashChannel`: the channel shows as the player's own cast.
- `Unleashed`: every bead burns with its own flame, and over 3 s the portrait takes on the unleashing: light on hair and shoulders, an aura behind the figure, rising vapour, and around the fine ring a soft light that breathes slowly; it leaves within the last second (owner, 2026-12-23). A short flash and a faint tint at the edge of the screen mark the start. **No text appears in the middle of the screen** (decision 60) and no line or buff at the frame (decision 63); only the cord shows the time left.
- **The cord is the clock.** Each bead stands for a fifth of the duration; the top-most bead that still burns goes out over 1 s, so the cord burns down from top to bottom.
- Flames are jade; light for the Yang path and violet for the Yin path later (decision 48).

## Attack signs

Only a Unique's heavy attacks are announced (decisions 65 and 87); the HUD decides it from the tier and the attack the server reports.

- **Heavy attack of a Unique:** its area lies on the ground from the start of the wind-up to the impact, and whoever leaves it takes no damage. Two rows of teeth above the enemy close during the wind-up. The target frame names the attack and counts down on a striped bar. While the player stands in the area, every usable guard ability has a thick outline.
- **Everything else shows nothing here:** light attacks, which always hit, and the heavy attacks of ordinary enemies. Movement and sound will announce the heavy ones; until they exist, nothing shows such a blow coming.
- The impact (`AreaStruck`) and the end of a wind-up without one (`CastInterrupted`) remove the sign and the area at once.
- Which attack comes next is drawn at random by the server (decision 56).

## Slots

- **Main bar:** four pages of ten slots. F1 to F4 or the arrows switch.
- **Own bar:** ten more slots. The player drags it by its grip; it always stays fully inside the screen. Options: vertical or horizontal, one or two lines, size (80, 100, 120%), transparent, lock slots, lock bar. An arrow folds it. "Lock slots" covers both bars: nothing is dragged out of a slot or dropped into one, also not from the ability window. A drag keeps the slot it started from, even when the page changes meanwhile.
- **Content:** abilities, consumables and actions such as sitting or the return scroll come from the ability window (K) by dragging. Dropping on a used slot swaps the two, also between bars; content from the window replaces what was there. Dropping beside the bars empties the slot. By keyboard the arrow keys choose an entry of the open window or Del chooses "empty", and the next slot key places it instead of using its slot; one choice serves one key, and locked slots take none. A consumable on a bar counts what the bag holds.
- **Attack:** an action like sitting, on the first slot of the first layout. A left click on the targeted enemy does the same. With auto attack the character walks up to a target out of reach. For an ability it always does; the slot meanwhile shows that it starts next. While the server repeats the attack the slot keeps a jade outline, and the dark sweep runs from swing to swing.
- **Damage numbers** rise over whoever is hit. The player's own, dealt and taken, are large and warm; those of other players are smaller and pale blue, so colour is not the only difference. The numbers of others are shown at first and can be switched off (owner decision 131). Nothing a hidden player deals or takes shows a number to anyone else; once clients are remote, the server must not send it to them either.
- **Use:** key or left click. Clicking and dragging are told apart by a distance of 6 pixels.
- **First layout:** a button in the HUD settings empties both bars and fills them as on the first start. It asks once, any other click takes the question back, and locked slots stay.
- **Saved:** slot content per character, position and options of the own bar. The draft keeps them locally; where the game stores them is open.

| State | Shown as |
| --- | --- |
| Ready | Full icon |
| Pressed | The slot sinks for a moment |
| Cooldown | Dark sweep with a bright edge and the seconds left |
| Shared cooldown, or the time to the next swing | Dark sweep without a number |
| Running (attack, cast, sitting) | Jade outline |
| Queued, starts next | Dashed outline and a triangle in the lower left corner |
| Not enough focus | Faded icon and a crossed-out drop |
| Target out of range | Faded icon and a double arrow; the target ring is dashed |
| Selected target defeated, gone, out of sight or not hostile | Faded icon and a crossed-out ring; without a target nothing is marked |
| Consumable | Amount in the lower corner |
| Empty | Dashed frame with its key |

A refused action marks its slot and shows its reason as text, for example "Too far away", "Not enough focus" or the seconds left. No state relies on colour alone. A cast that ends without its effect shows its bar broken in two for 0.7 s, with its name and "interrupted".

## Windows

The draft also shows the inventory, the equipment and a merchant, so that the HUD is judged together with them. **Only their structure is approved as a direction.** Bag size, locked slots, prices, buy-back, repair costs, coin tiers and the attack and defence numbers are invented demo data; these rules are open and belong to later packages.

- **Inventory (I):** docked to the right. Pages of 8 by 4 slots with page tabs, the count "used / available", the coins and a sort button. A locked slot is hatched and carries a lock.
- **Equipment (C, and with I):** to the left of the inventory. The slots stand in a ring around the figure, with a short summary below. A switch shows the appearance slots instead; cosmetics never change silhouette, hitbox or the readability of a job (hard rule 3).
- **Merchant:** a list with picture, name, kind and price under category tabs; the inventory opens beside it. Buying asks for the amount and shows the total, beside the row and never over it. Selling is a drag from the bag. A strip keeps the last five sold items for buying back. "Repair" and "Repair all" exist only at a smith.
- **All windows** move by their title, stay inside the screen and clear of the main bar, and close with their button or with Esc, the top-most first, after it has taken back a choice made by keyboard; with none open, Esc cancels the cast or the attack. A dragged item lifts; a purchase or sale shows its amount for a moment.

## Readability

- The size slider replaces the fixed second size.
- The lowest effect level drops glow, blur and particles and keeps signs, beads, outlines and texts. Reduced motion in the system settings is respected.
- The acceptance test of #27 repeats the same fight at 1080p low, at 1440p with a larger size, without colour and with reduced volume. Readable warnings there mean the heavy attacks of Uniques, and those of other enemies once they have animation and sound (decision 87); besides these it checks hits, health and the target.

## Open

- The painted concept image, and after it the final frame of the portrait, figure, icons, frames, typeface, flames and all sounds.
- Whether windows may cover the chat, the group frames and the line for refused actions.
- A separate size for the windows, and moving single HUD parts.
- Rebinding keys, the focus rules for chat and menus, and controller support.
- Where slots, size and options are stored, and more than one own bar.
- The rules of inventory, equipment and merchant (see "Windows").
- Texts go through Unreal localization in English, German and Polish.
