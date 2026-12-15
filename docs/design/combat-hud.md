# Combat HUD

Status: approved template, 2026-12-15 (owner decisions 53 to 55 in [content research](../content-research.md)). It belongs to [MMO-G03-06](https://github.com/Maeximilion/roads-of-jade/issues/27); a placeholder build with plain shapes runs in the [combat test arena](../combat-arena.md). The owner approved an interactive 2D draft, which stays in the private design repository because it contains private images. Its icons, frames and effects are simple drawings and no target for the art. Sizes are pixels at 1920x1080.

The HUD shows what the server decides. It sends IDs (slot content, target, `Unleash`) and shows the result; it never predicts damage, orbs or cooldowns that the server has not confirmed. Events and rules: [combat signals](../combat-signals.md), [PvE encounters](../pve-encounters.md).

## Layout

| Part | Place | Content |
| --- | --- | --- |
| Own frame | Top left | Name, level, health, focus, the cord, and the unleashing line below it |
| Target frame | Right of the own frame | Name, tier, level, health; below it the announced attack with its name and the time left |
| Main bar | Bottom centre | Ten slots of 66, keys 1 to 0; page buttons F1 to F4 on its right |
| Own bar | Starts at the right edge, vertical, two lines | Ten slots of 56, Alt with 1 to 0 |
| Above the main bar | Centre | Own cast or channel, active buffs with seconds, one line of text for a refused action |
| In the world | At the enemy | Name, target ring, attack sign, damage numbers |

Minimap ([#141](https://github.com/Maeximilion/roads-of-jade/issues/141)) and group frames ([#142](https://github.com/Maeximilion/roads-of-jade/issues/142)) have their own drafts. The own bar must stay movable around them.

## The cord

Five beads on a red cord are the bar of the unleashing.

- `OrbGained`: an orb flies from the enemy to the next empty bead. A Unique sends all five, one after the other.
- Full: the beads glow and the line below reads "Tab: unleash".
- `UnleashChannel`: the channel shows as the player's own cast.
- `Unleashed`: the same cord becomes the clock. Each bead stands for a fifth of the duration and empties from top to bottom, last bead first; the line below counts the seconds.
- Beads are jade; light for the Yang path and violet for the Yin path later (decision 48).

## Attack signs

- **Basic strike:** a small ring above the enemy closes on a dot during the wind-up.
- **Skill:** two rows of teeth above the enemy close during the wind-up, about twice the size of the ring. The target frame names the skill and counts down on a striped bar.
- **No area on the ground.** A strike cannot be avoided by walking (decision 52), so a marked area would mislead. Instead, every usable guard ability gets a thick outline while a skill is announced.
- The end of a wind-up without a hit (`CastInterrupted`) removes the sign at once.

## Bars

- **Main bar:** four pages of ten slots. F1 to F4 or the page buttons switch.
- **Own bar:** ten more slots. The player drags it by its grip; it always stays fully inside the screen. Options: vertical or horizontal, one or two lines, size (80, 100, 120%), transparent, lock slots, lock bar. An arrow folds it. "Lock slots" covers both bars: nothing is dragged out of a slot or dropped into one, also not from the ability window. A drag keeps the slot it started from, even when the page changes meanwhile.
- **Content:** abilities, consumables and actions such as sitting or the return scroll come from the ability window (K) by dragging. Dropping on a used slot swaps the two, also between bars; content from the window replaces what was there. Dropping beside the bars empties the slot.
- **Use:** key or left click. Clicking and dragging are told apart by a distance of 6 pixels.
- **Saved:** slot content per character, position and options of the own bar. The draft keeps them locally; where the game stores them is open.

| State | Shown as |
| --- | --- |
| Ready | Full icon |
| Cooldown | Dark sweep and the seconds left |
| Shared cooldown | Dark sweep without a number |
| Not enough focus | Faded icon and a crossed-out drop |
| Target out of range | Faded icon and a double arrow; the target ring is dashed |
| Consumable | Amount in the lower corner |
| Empty | Dashed frame with its key |

A refused action shakes its slot and shows its reason as text, for example "Too far away", "Not enough focus" or the seconds left. No state relies on colour alone.

## Readability

- A second size at 125% for larger screens or weaker eyes.
- The lowest effect level drops glows and aura and keeps signs, beads, outlines and texts.
- The acceptance test of #27 repeats the same fight at 1080p low, at 1440p with the larger size, without colour and with reduced volume.

## Open

- Final icons, frames, typeface, animation and all sounds.
- Rebinding keys, the focus rules for chat and menus, and controller support.
- Where slots and options are stored, and more than one own bar.
- Texts go through Unreal localization in English, German and Polish.
