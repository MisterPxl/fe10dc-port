# Battle-model review (lineup scene)

Captures every playable unit version with and without the "battle models on the map" mod, for
side-by-side review. Images stay local (never commit them).

1. `python tools/port/bmreview/lineup.py OUTDIR` writes `lineup.txt` (one line per version:
   `id PID JID IID|-`, class chain with transformed Laguz forms, iron weapon of the best rank)
   and `versions.json` (names for the review page).
2. Split `lineup.txt` into a few files and run one `fe10_host` per file, each with a bot script
   `wait 3000 / cursor 31 43 / wait 200 / lineup 1 <file> / quit` on a battle save of map 1-6
   (`FE10_AUTOPRESS` to skip the intro), once with `FE10_BATTLE_MODELS=1` and once with `=0`.
   Settings used: `FE10_OFFSCREEN=5120x3840`, `FE10_LINEUP_TILE=34,41`,
   `FE10_LINEUP_CROP=3480,450,960,1100`, `FE10_SHOT_DIR=<dir>`, `FE10_FAST=1`.
   The cursor sits 3 tiles away so its floating crystal stays outside the crop.
   Each version gives 8 directions x (standing + 3 walk phases) = 32 captures
   `<id>_<pose>_<dir>.ppm` (`bmlineup.cpp` documents the other `FE10_LINEUP_*` knobs).
3. `python tools/port/bmreview/sheets.py --mod A,B,C --org A,B,C PAGEDIR` builds one JPEG strip
   per version (`--only v001,v002 --suffix _r2` for a later round).

## Final state after the review (2026-12-19)

Most folders come from `tools/mods/battle_retarget.py OUT` (no `--units`). Three units were
approved in an older or special state and must be generated separately afterwards, then merged
over the full output (replace the folder and its `units.txt` lines):

| Folder | Tool and settings | `units.txt` line |
|---|---|---|
| `armor_2hi` (Black Knight) | `BM_RARM_DOWN=0.5 python tools/mods/battle_retarget_bk.py OUT --only armor_2hi` (main-branch tool of 2f36895 plus the lowered right upper arm) | `armor_2hi=black:ja*1.98^1.9;armor_2hi=black` (the tool writes `ja*1.98`: add `^1.9` by hand, weapon scale) |
| `sanaki` | `python tools/mods/battle_retarget_r1.py OUT --only sanaki` (round-1 tool) | as written by the tool: `sanaki=sanak:mg*1.80;sanaki=sanak` |
| `kainegis` (Caineghis) | current `battle_retarget.py` (REVIEW entry `cloth_bind`, round 8) | `kainegis=caine:cr*1.80;kainegis=caine` |

`battle_retarget_r4.py` is no longer used. Weapons: the internal item ids are swapped against
the shown names (IID_ETTARD is shown as "Alondite" and is the Black Knight's sword,
IID_ALONDITE is shown as "Ettard" and is Ike's from 3-P on); the port keeps the game's mapping.