# Randomizer

A script mod (`fe10.luau@1`) that changes characters, enemies, weapons, shops, found items and the weapon triangle, and a
worked example of the services it uses. Nothing on the disc changes. It is off by default.

**Each game keeps its own seed and choices.** They are taken from the settings when a new game starts and stay with its
saves. Changing the settings later counts for the next new game only. A save made without the randomizer loads as the
normal game, unless *Also in other saves* is on.

## Settings

| Setting | Default | Meaning |
|---|---|---|
| `preset` | Custom | Light, Balanced, Wild and Chaos replace all the choices below, except the seed. |
| `seed` | 0 | 0 picks another seed for each new game and logs it. The same seed and choices give the same game. |
| `growths` | Original | Shuffle: skill, speed, luck, defence and resistance change places. Spread: each rate moves by up to 30, the total stays. Chaos: 5 to 100 each. |
| `bases` | off | The same five base stats change places. HP, strength and magic stay, so everybody can still fight. |
| `recruit_stats` | 3 | Largest change of each stat of a character who joins. |
| `personal_skills` | off | Characters exchange skills of the same cost, among those that beorc and laguz may both have. Herons keep theirs. |
| `affinities` | off | Each character gets another affinity. |
| `enemy_level` | 2 | Largest change of an enemy's level (1 to 20, or to 40 for a laguz above 20). |
| `enemy_stats` | 2 | Largest change of each of the eight stats of an enemy. |
| `enemy_classes` | off | Ordinary soldiers become another class of the same tier, on foot or mounted as before, with weapons to match. |
| `enemy_weapons` | on | Every weapon becomes one of the same type and rank, E to A. |
| `enemy_skills` | 15 | Chance in percent that an enemy gets one more skill. |
| `weapon_stats` | 0 | Largest change of might and weight; hit and critical change by up to five times as much. Ranks E to A only. |
| `weapon_triangle` | on | Each matchup keeps or reverses its advantage. |
| `shops` | off | Weapons of the base shops become others of the same type and rank, scrolls other scrolls, stat boosters other boosters. |
| `found_items` | off | The same for what chests, villages, conversations and enemies give. |
| `any_save` | off | Also change a game that was started without the randomizer. |
| `log_changes` | off | One log line per change. |

## How it works

- **The choices of a game** (`options.luau`): `fe10.save`. A new game writes its first save before a script hears of it,
  so the choices also wait in the mod's own storage until the next save.
- **Characters and weapons** (`tables.luau`): `data.set` and `data.set_ref`. The first value of each field is remembered,
  so loading another save puts back the disc's values before anything else.
- **Found items** (`items.luau`): the chapter scripts name what they give. `vfs.add_buffer` serves a copy with another name
  written over the old one. It cannot be longer than the old one, so short names have few alternatives.
- **Shops** (`items.luau`): `events.on_shop` and `set_shop_stock`. One-time entries stay one-time entries.
- **Enemies** (`main.luau`): `map.on_deploy`. The game reads a deployment record several times (planning, the units, the
  models) and each reading must give the same unit, so every draw comes from the seed and the record itself (serial, person,
  class, tile), never from a counter. Dropped items (`/D`) stay dropped.
- **Weapon triangle**: `battle.on_triangle`, for the preview and the battle. Both sides of a matchup agree.
- **Characters who join**: `units.on_side`. The `gain_*` values are part of the unit, so the game saves them. The persons
  already changed are kept with the save slot.

## Limits

- Characters keep their class, and join in the original order. Another class would need battle models of its own.
- Bosses, thieves, bandits, healers, fliers, laguz and whoever carries a siege or personal weapon keep their class.
- With an E-rank axe or light, fire, thunder or wind magic there is one weapon in the pool: no swap.
- Keys, coins, gems, promotion items, staves and personal weapons stay where they are.
- Growths, bases and skills of a character count for units made after the choice: with *Also in other saves*, those who are
  already there keep their stats and skills, but level up with the new growths.
- The reversed triangle shows in the battle numbers; the arrows of the preview were not checked.
- Not balanced.

## Tested

`tools/port/script_checks/randomizer/check.sh` and `tools/port/script_checks/examples/check.sh`, macOS ARM64, RFEE01 Rev 0,
2026-12-29: Part 1 from the prologue to the base before chapter 4, with Chaos. Not played: later chapters, and so the
classes of the second tier and mounted ones; a new game after another save was loaded in the same session. Version 2 has not
run on Windows.
