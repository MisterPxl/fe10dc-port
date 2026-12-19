# Randomizer

A reference script mod (`fe10.luau@1`) for the gameplay hooks: the enemies a map places, the weapon
triangle and the stats of the characters who join. Nothing on the disc changes. It is off by
default. For growth rates, use [growth_randomizer](../growth_randomizer/README.md) next to it.

## Settings

| Setting | Default | Meaning |
|---|---|---|
| `seed` | 0 | 0 picks a seed once, stores it in the mod's `seed.txt` and logs it. Any other value is used as is. |
| `enemy_level` | 2 | Largest change of an enemy's level (1 to 20, or to 40 for a laguz above 20). |
| `enemy_stats` | 2 | Largest change of each of the eight stats of an enemy. |
| `enemy_weapons` | on | Every weapon becomes one of the same type and rank, E to A. |
| `enemy_skills` | 15 | Chance in percent that an enemy gets one more skill. |
| `weapon_triangle` | on | Each matchup keeps or reverses its advantage. |
| `recruit_stats` | 3 | Largest change of each stat of a character who joins. |
| `log_changes` | off | One log line per change. |

## How it works

- **Enemies**: `map.on_deploy`. The game reads a deployment record several times (planning, the
  units, the models) and each reading must give the same unit, so every draw comes from the seed and
  the record itself (serial, person, class, tile), never from a counter. Dropped items (`/D`) stay
  dropped; siege weapons, personal weapons and ranks S and above are left alone. The weapon pools
  are read from the item table at run time.
- **Weapon triangle**: `battle.on_triangle`, which the game calls for the preview and the battle. A
  matchup is an unordered pair of weapon types, so both sides agree.
- **Characters who join**: `units.on_side`. A new unit of the player's army, or an enemy or ally who
  changes sides, gets its `gain_*` values changed once. They are part of the unit, so the game
  saves them. The persons already changed are kept with the save slot (`fe10.save`).

## Limits

- A save started without the mod keeps the characters it has: only those who join later change.
- With an E-rank axe or light, fire, thunder or wind magic there is one weapon in the pool: no swap.
- The reversed triangle shows in the battle numbers; the arrows of the preview were not checked.
- Not balanced. Combining it with another mod that uses the same hooks works, in load order.

## Tested

`tools/port/script_checks/examples/check.sh` on Windows x64 with RFEE01 Rev 1: see
[SCRIPTING.md](../../../docs/port/SCRIPTING.md), "Example mods".
