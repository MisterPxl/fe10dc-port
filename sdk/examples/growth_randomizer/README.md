# Growth Randomizer

A reference script mod (`fe10.luau@1`). Once the game has loaded its data tables it gives every
character a new random set of the eight growth rates, in memory. It is off by default: switch it
on in the launcher's Mods screen (or `[mods] growth_randomizer = on` in `settings.ini`).

## Settings

| Setting | Default | Meaning |
|---|---|---|
| `seed` | 0 | 0 picks a seed once, stores it in the mod's `seed.txt` (`<user dir>/mod-data/growth_randomizer/`) and logs it; later runs reuse it. Any other value (1 to 2147483647) is used as is. |
| `spread` | 20 | Largest change of one growth, in percentage points (0 to 100). 0 changes nothing. |
| `keep_total` | on | Each character keeps the sum of their eight growths. |
| `log_changes` | off | One log line per changed character (old and new growths). |

The same seed, spread and `keep_total` give the same result on every run. A character's growths
depend only on the seed and the character's `pid`, not on the order of the table.

## Method

For each person record with at least one non-zero growth: every growth `g` becomes a uniform integer
in `[max(0, g - spread), min(255, g + spread)]`. With `keep_total`, the missing or surplus points are
then handed out one at a time, round robin from a random stat, to stats that are still inside those
bounds. The old values lie inside the bounds, so the sum can always be restored, and no growth ever
moves more than `spread`. The generator is a 32-bit xorshift written in `res/prng.luau`, seeded by an
FNV-1a hash of the seed and the `pid`. The game's own RNG is never used. The whole pass runs in one
`on_update` call (about 5 ms for 461 records, far below the 250 ms limit).

## Limits

- It changes the runtime tables only: nothing on the disc is touched, and quitting the game undoes it.
- It does not touch class (job) growths or item growth bonuses. Enemies and allies are persons too and
  get the same changes.
- A save made while the mod is on stores nothing of it. Without the mod, the saved characters grow by
  the original rates again.
- `data.set` is not checked against the game's own computations in long play. Treat it as a showcase.

## Install

Copy this folder into the port's mods folder (or use the launcher's Mods screen to install it), switch
it on, and start the game. It carries code only, no game data.

## Tested

With a RFEE01 Rev 0 disc extract, fast-forward session, seed 12345, spread 20, `keep_total` on: 187 of
461 person records have growths and all 187 changed; all new growths within 0..255 and within 20 of the
original; every sum unchanged; all other person fields unchanged, compared with
`tools/formats/fe10data.py`. The same seed gave identical values on a second run, another seed gave
different values, spread 0 and the mod switched off changed nothing, and the game kept running.
