# Custom Skill Demo

A skill the game does not have, written in Luau: **Grudge** adds half of the HP its holder has lost
to the damage of a strike. The activation chance is the holder's skill stat. No C++, nothing on
the disc changes. It is off by default.

## Settings

| Setting | Default | Meaning |
|---|---|---|
| `holders` | `PID_EDDIE` | Person IDs of the player's army that get the skill, separated by spaces. |
| `chance` | 0 | Activation chance in percent. 0 uses the holder's skill stat. |

## How it works

1. **A record.** The skill table cannot grow, and a unit's skill list holds records of that table.
   Grudge takes over `SID_SERENITY`, a leftover: it has an icon and a capacity cost (5), its name in
   the game is "dummy", and no character, class, unit placement, shop, event script or game code names it. `SID_TEMPEST` is
   a second one.
2. **Texts.** `events.set_message` gives the record its name and help text, again whenever the game
   has loaded its message file.
3. **Holders.** `units.add_skill` adds it like a scroll would: slots, capacity and the save file
   follow the game's rules. The skill then shows on the status screen. While a person is in
   `holders`, a removed skill comes back.
4. **The effect.** `battle.on_strike` sees the final damage of a strike and may replace it. A battle
   is resolved in one frame and `units.get(unit).hp` follows later, so the script keeps the HP the
   strikes of the battle leave. The chance uses `fe10.rng`, the mod's own random numbers: the
   game's stream does not move.

## Limits

- No skill banner or animation: the bonus shows as damage only. The preview does not show it.
- HP a strike gives back (Sol, Aether) is counted from the next time the holder is struck.
- Without the mod, a save made with it still holds the record: the status screen shows "dummy",
  which does nothing. Remove the skill at the base first.

## Tested

`tools/port/script_checks/examples/check.sh` on Windows x64 with RFEE01 Rev 1: see
[SCRIPTING.md](../../../docs/port/SCRIPTING.md), "Example mods".
