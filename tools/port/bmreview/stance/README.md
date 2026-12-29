# Battle stance review (variant C)

Compares three looks of every playable unit version on the map: A original, B battle-model mod,
C battle model with the battle clips (`pois_*` for standing, `move_*` for walking). The pictures
show game graphics: they stay out of the repository.

`WORK/` and `PORT/` in the scripts stand for the scratch folder and this checkout.

1. `run.sh NAME org|mod|bat LIST still|film` is one silent game without a window. `pool.py JOBS 2`
   runs a list of them and never lets more than three games run on the machine.
2. `clips.py` writes `<id>_stand.ga` / `<id>_move.ga` from the battle packs, plus the film lists
   with the measured map speed and the playback rate (a battle walk is sped up until the feet
   match the ground, but to no more than one loop in 20 frames, 30 for armour).
3. `film.sh` films and encodes, `compose.py` cuts the 8-direction strips (one crop for A, B and C),
   `gen.py` builds the page from `page.src.html`.

Traps: standing is motion slot 0 from the start, so an own standing clip has to be set explicitly;
the crystal of the map cursor cannot be hidden, `FE10_LINEUP_CURSOR` keeps it at the side.

Mia, Lucia (Swordmaster) and Rafiel (heron) have no entry in the current mod because the battle
skeleton shares no joint names with the map one. With battle clips they work (three `units.txt`
lines): `sworder2_r=swoUl:sw*1.80;sworder2_r=swoUl`, `sworder2_w=swoUw:sw*1.80;sworder2_w=wayu`,
`bird_he_ra=egretRA:no*1.15;bird_he_ra=egretRA`. Rafiel has no walk clip and would slide.

## Review page, second layout (one page per form)

- `sheet.py`: all 8 directions in one row, rows A with/without weapon, then B, then C -> `site/p/<id>.webp`.
- `idle.sh NAME MODE LIST SUFFIX` + `idle.py`: films of the standing motion (`FE10_LINEUP_FILM_STAND=1`, the film
  ends where the clip starts again), with and without weapon side by side -> `out/id/<id><A|B|C>.mp4`.
- `page2.py` writes `page.src.html`; `gen.py` writes `site/index.html` and one file per form, `site/d/<id>.mp4` (its six films one after the other).
- Picks: collection `choices`, document = form id, `a` standing with weapon, `b` standing without, `r` walking
  (1 original, 2 battle model with map motion, 3 battle model with battle motion, 0 open), `t` comment.
  Forms without a weapon only use `b` and `r`.

Corrections after the review (2026-12-26): `regen.sh OUT key…` runs battle_retarget.py per folder (cape_follow, wing trails, sleeve_rigid, heron_walk),
the result goes into `motF/`; `turn.py` writes standing battle clips turned to the original's facing into `clipX/`; `final.py` builds `clipF/` from the picks;
`run.sh … fix` films both; `result.py` puts original over new into `site/f/`; `page3.py`, `page4.py`, `gen3.py` build the page.

## Checks of the built mod (2026-12-26)

`allst.sh DIR` films every form standing, `cmpo.py` / `cmpr.py` compare with the reviewed pictures and clips,
`weap.py` checks the clip per weapon type, `play.sh NAME SAVE BOT` plays a real map with a bot script,
`tree.py` prints joint trees. They expect the work folder layout described above.

## Attack films (2026-12-26)

Real map (1-6 save), silent, no window, two games at once: `atkall.py AM [IDS]` (A original, M mod) writes bot scripts
with `atk.py` (bot commands `bmunit`, `film`, `rnglow 2`), runs them with `atk.sh`, and `enc.py` joins walk, transformation
and attack to `out/atk/<id><A|M>.mp4`. `rv.py OUT IDS` = 12 moments, original over mod; `zoom.sh OUT ID START STEP COUNT` =
single pictures large; `comb.py` = both in one clip for the page `site2/`, `page5.py` writes that page (verdicts in the
collection `angriff`: `ok` 1 fits, 2 not yet, `t` comment). `pt.py RUN FROM TO NODES` prints joint matrices of a run with
`FE10_TRACE_POSE=<node count>:1:100000`.
