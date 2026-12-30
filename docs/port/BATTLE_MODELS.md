# Battle models on the map (prototype, branch port-battle-models)

Mod switch `settings.ini` `[map] battle_models_on_map = on` (mod menu "Mods" ->
"Battle models on map", takes effect at the next start). Code:
`port/rvl-extra/battlemodels.cpp`, hooks in `dvd_rvl.cpp` (DVDInit) and rE `unitFigureMatrixUpdate`.

## How the game picks the models

| | map unit | battle scene |
|---|---|---|
| folder | `ymu/<model>/` (e.g. `mikaya1`, `sworder1_e`, `archer1_le`) | `zu/<model>/` (e.g. `micL`, `swoLe`, `arcLl`) |
| mesh + skeleton | `pack.cmp`: `body.gs`, `skeleton.g` (+ `<model>.tpl`, `wait_1`/`move_1`/`twait_1.ga`) | `pack.cmp`: `body.gs`, `skeleton.g` |
| texture | `<model>.tpl` (`unitModelTexturePathBuild`, colour variant from the character data) | `<model>.tpl` (3 images: body, eyes, extra) |
| motions | loose `<motion>_<n>.ga` (`unitAnimFilePathResolve`, motion table per weapon type) | `<weapon>.pak` (`mg`, `sw`, `bw`, ...) with `<motion>_<weapon>.ga`, `no.pak` = unarmed |
| path builders | rE `unitModelFilePathBuild` (pack/pak), `unitModelBodyPathBuild` (body.gs), `unitModelSkeletonPathBuild` (skeleton.g), `unitModelTexturePathBuild` (tpl), `unitAnimFilePathResolve` (ga), all `sprintf` into `lbl_803E8F98` from the model name in the character data | rG `fxEntityLoad` etc. (`zu/%s/pack.cmp`, `zu/%s/%s.pak`, `zu/%s/%s_%s.ga`) |
| size | big-headed, ~16 units tall | realistic proportions, ~8.5 units tall (hips at 4.6) |

The map unit (`MapUnit`, rE 800F3360..) holds a generic model instance at +0x28; its world
matrix is built in `unitFigureMatrixUpdate` from the position, the facing angle (+0xC4, deg*64, the map
code turns the unit toward its walking direction) and a scale `0.0001 * 0.06 * unkC6 *
lbl_804CA4AC` (unkC6 = 100 %).

## What the prototype does

* At DVDInit (`fe10_battle_models_apply`), for each entry of `map.battle_models_units`
  (default `mikaya1=micL:mg,sworder1_e=swoLe:sw,archer1_le=arcLl:bw`), every file of
  `ymu/<model>/` that exists on the disc gets new data in memory (FST entry kept, only data
  and length change; nothing is written to disk):
  * `pack.cmp`: rebuilt pack (stored LZ10, literals only) with the battle `body.gs`,
    `skeleton.g`, `.tpl` and mapped motions under the original entry names.
  * loose `.tpl` -> battle texture; loose `<motion>_<n>.ga` -> battle motion:
    wait/poise -> `pois`, twait -> `tpoi`, move/walk -> `move` (only swords have one, else
    `pois`), atk/tack/mag/rod/arc5 -> `att1`, atk2/mag2 -> `att2`, avoid -> `dog1`,
    damage/flip/flip2 -> `dam1` (`flip` is the recoil after a 0-damage hit; with `att1`, which has a
    hit event, `battleSeqKindEffectStepCond` restarted it at every hit and the map battle never ended), dead -> `dead`; everything else -> `pois`.
* `unitFigureMatrixUpdate` multiplies the scale by `fe10_battle_model_scale(unitAnimRecordForUnit(m))` (1.8 for
  replaced models). A scale on the battle skeleton's root node "all" had no visible effect
  (no motion animates node 0, but the instance rebuilds it), hence the matrix hook.

* **Map motions on the battle skeleton** (since 2026-11-21, default when available):
  `tools/mods/battle_retarget.py OUT` retargets every map motion of the mapped units (loose and
  in pack.cmp) onto the battle skeleton; the port reads `OUT/<map model>/<motion>.ga` from
  `<user dir>/mods/battle-models/motions/` (while the mod `battle-models` is on; env
  `FE10_BATTLE_MODELS_MOTIONS=DIR` for tests) and falls back to the battle motions above for
  missing files. `map.battle_models_motions = battle` switches back to the battle motions.
  Method per frame: model-space rotation change of each map joint against its rest pose,
  applied to the battle joint after turning the battle rest bone onto the map rest bone (map
  skeletons rest with the arms down, battle skeletons in a T-pose); joints: body->Hips,
  chest->Spine, head->Neck, shoulder/arm/hand -> Arm/ForeArm/Hand, thigh/knee/foot ->
  UpLeg/Leg/Foot. Hip translation = map body movement times the ratio of the hip heights
  (0.52-0.63). Battle joints off those chains (hair, scarf, fingers, skirt, bags) hold the
  first frame of the battle idle `pois` (the bind pose has the cloth sticking out). Output:
  s16 keys, one per frame, header values and the type-5 event blocks of the map motion copied
  behind the keys (offsets shifted). 73 motions for the three units take 15 s.
  Result: Edward crouches, walks and turns exactly like the map model, Micaiah stands like
  hers (images `private/battle_models_on_map/kartenanimationen/`). The run to turn 3 is stable
  with them too.

Nothing in the map code had to change for loading, skinning (battle bodies are envelope
skinned; rA handles it as in the battle scene), texturing, animation playback or facing.

## Results (prologue, HD pack, 2560x1660 offscreen)

Images: `../private/battle_models_on_map/` (not in git).

* Works: Micaiah, Edward, Leonardo load and draw with the battle mesh, battle texture and
  battle idle; the stance loops; walking plays `move_sw` (Edward) and the model turns toward
  the walking direction; selection marker, HP bar, move range, cursor all unchanged. A run from
  `prologue_pp1` through Edward's battle (full battle scene still uses `zu/` normally),
  turn ends, enemy phase, Leonardo's arrival, the Indirect Combat tutorial demo and turn 3 ran
  without a crash or heap message (`bm_turn.scn`, ~18000 frames).
* Scale 1.8 makes them about as tall as the map models (battle models are slimmer, the heads
  much smaller, so they read smaller from the map camera).

## Known problems / limits

* Weapons: see "Weapons" (from the equipped item; bow string and arrow not linked).
* With the battle motions (`map.battle_models_motions = battle` or no retargeted files) the
  idle is the sideways combat stance and mages/archers slide while walking; the retargeted
  map motions fix both. Retargeted: hands keep the battle bind (open fingers, the map models'
  hands are rigid fists holding the weapon), spine bends only at Spine (no spread over
  Spine1/2), no foot locking (the shorter battle legs can slide a little).
* **Map-mode attacks** (battle anims "Map only") play `att1`/`dam1`/`dog1`, which are full
  battle motions with their own root travel (dashes, jumps); not checked yet, may leave the
  tile visually. Event motions (`evt*`, `up`, `down`) fall back to `pois`.
* **Attacks without a hit event** (fixed 2026-12-12): without the retargeted motions, Leonardo's map attack
  plays `att1_bw`. Battle attacks with a projectile (`bw`, `bg`, `ha`, `ja`, `kt`) have the release event 0x12 but
  no hit event 0 and no dodge event 1 (in the battle scene the projectile reports the hit), and the map battle waits
  for these two (`effectActorUnitAtAnimEvent0`, `effectActorUnitHasNode1`): no damage number, hp unchanged until the motion ended. `addHitEvent`
  (battlemodels.cpp) adds event 1 at release + 1 and event 0 at release + 3, the distances in
  `ymu/archer1_le/atk_1.ga`. Checked in the Prologue with "Map Only" (two arrows, 25 -> 14 -> 3). The retargeted
  motions carry the map motion's own events and were never concerned. A miss (event 1) was not seen in a run.
* **Colour variants**: every `<model>*.tpl` gets the battle model's base texture (enemy/ally
  palettes of generic classes would lose their colour); fine for the three named units.
* **Restart needed** to switch, like the other file mods (the FST data is set at DVDInit).
* **Memory**: per unit the map pack grows from ~25-60 KB to ~200-400 KB (battle mesh
  140-160 KB, skeleton 20-35 KB, texture 90 KB, motions 10-90 KB each). Three units are fine;
  a full army (30+ units on later maps) may hit the game's map heap. Not measured yet.
* **Performance**: Micaiah's battle mesh has ~7,800 triangles with CPU envelope skinning
  (3,600 skinned vertices) instead of ~630 rigid triangles on the map model. Not noticeable
  with 3 units; not measured (the fast-forward run times depend on what else runs on the Mac).
  A full map needs profiling.
* The unit -> battle model mapping is a hand-written table; the real class/character ->
  `zu/` model choice is in the battle data (`FE10Battle.cms` BUnit records) and should be read
  from there.

## Every unit: battle model picked from the battle data (2026-11-21)

`tools/mods/battle_retarget.py OUT` (no `--units`) maps every map model folder the way the
game picks a battle unit and writes `OUT/units.txt` plus the retargeted motions:
* FE10Anim.cms `FE10AnimData` (0x14 records): AID, animation name, model index, map texture
  name (`ymu/<dir>/<tex>.tpl`);
* FE10Battle.cms `FE10BAnimData` (0x14 records at label offset 4): AID, PID, JID -> battle unit
  name (Japanese); used: the record of the AID, else the generic record (no AID/PID) of a class
  whose FE10Data JobData animation set is that AID (bandits: AID_BARBARIAN -> JID_BANDIT ->
  "ならず者" -> zu/bandi);
* `FE10BUnit` (0x154): +0 name, +4 model (`zu/<model>/`), +0x14D texture count; `FE10BTex`
  (8 bytes, consecutive per unit): team label or PID, texture; the first (own army) is used,
  map colour variants take the battle texture with the same suffix (archer1_c -> arcL_c).
182 map model folders map to a battle model; models with fewer than 12 humanoid joints mapped
are skipped (beasts, dragons keep their map model). units.txt line:
`<map model>=<battle model>:<weapon pak>[;<map tpl>=<battle tpl>,...]`.

The port reads `units.txt` from the motion folder (else the built-in three, or
`map.battle_models_units`) and builds a folder's replacements on first use (dvd_rvl.cpp
DVDFastOpen -> `fe10_battle_models_touch`), so 182 planned models cost nothing at start.

Prologue: Micaiah (micL), Edward (swoLe), Leonardo (arcLl), the bandits (bandi, bronze axes),
and the tutorial demo's archer (arcL) and fighter (figL) all draw as battle models with their
own map motions and weapons. Map-only battles (battle.anims = map) work with them: the map
units play the retargeted attack/dodge/damage motions and hold their weapons.

## Mounts, sizes, heap, other chapters (2026-11-21, later)

* Riders: map skeletons hang the rider on the mount (horse/pegasus `hip_j > body_j > hip`,
  wyvern `body_d > chest_d > body`); battle skeletons keep two trees (`horse_all` /
  `dragon_all` and `human_all`) with the same joint names. `MountRetarget` maps both
  (MOUNT_JOINTS / RIDER_JOINTS in battle_retarget.py, map names compared in lower case, "food_r"
  typo) and moves both roots; base translations come from the battle idle (rider seated).
* Size in units.txt (`*scale`): one factor per kind so the battle models keep their own size
  differences (Tauroneo bigger than Zihark): people 1.8, riders 1.15 (was 1 / hip ratio per model,
  which shrank big units; old note:
  Jill's wyvern 1.0), clamped to 0.8..2.5; when the map body joint sits near the ground (armour
  skeletons) the ratio of the skeleton heights is used. `map.battle_models_scale` multiplies it
  (1.8 = as generated).
* A folder shared by a named unit and generic ones (armor_2_ta: Tauroneo + generic generals,
  also Fiona/Geoffrey cavalry folders) takes the set named like the folder and is marked "!"
  in units.txt with only the named unit's textures. Per unit the port reads the FE10AnimData
  record (unitAnimRecordForUnit: +0xC texture, +0x10 model record): units wearing a listed texture load
  the virtual folder `ymu/<model>~/` (the path builders unitModelFilePathBuild/0BC8/0C18/0C68/0CBC call
  `fe10_bm_path`; dvd_rvl.cpp `fe10_dvd_add_virtual`, extra entries after the FST found by
  path), everyone else keeps the original files and map model (play-test: generic generals keep
  their map model). Size, weapon and scale hooks use the same per-unit test. Beast forms (no
  hand nodes) keep their map model.
* Heap: chapter 1-5 with ~20 battle models ran BMAP_MEM full (crash in heapAllocBestFit through the
  fatal out-of-memory). `port/rvl-extra/heapover.cpp`: failed game-heap allocations take a
  block from a 256 MB overflow region (0x40000000 in the window) with the normal 32-byte
  header; gameHeapFree returns them, heapCreate drops a heap's blocks when the heap is rebuilt.
  1-5: 2.4 MB overflow, 1-2/1-3: 0.5-0.7 MB.
* Spot checks with sound (intros need it): 1-2 and 1-3 from their chapter-start saves reach the
  player phase, 1-5 battle save (ch1_5_pp1) runs; 1-4/1-5 chapter-start saves crash in rI
  itemTradeScreenBuild with and without the mod (existing port bug, blind OK presses in the base).
* Cost: chapter 1-5 fast-forward, 6000 frames: ~23 s / 38 s CPU without, ~66 s / 88 s CPU with
  battle models (measured on a quiet machine; later runs were disturbed by other test runs):
  ~2.5x, mostly CPU envelope skinning (paired-single quantised load/store emulation,
  positionsTransformByBlend/fn_8001D2FC) and hashing of the larger vertex buffers. Still >60 fps on an M3
  Max; an iPhone will need the skinning moved to SIMD or the GPU. gekko.h: GQR scale without
  ldexpf. Memory: ~60 MB more RSS.
* Deterministic comparison runs: bot `rnglow 1` (every roll succeeds) makes runs with and
  without the mod identical (private/battle_models_on_map/runde3/).

## Endgame and laguz forms (2026-11-21, evening)

* Endgame save (private/saves/nassaro, slot 4, boot presses of ne2.scn): all units of the
  endgame map draw as battle models. With ~25 battle models Aurora's per-frame buffers ran out
  (abort in push_indices / storage pushes): `port/aurora-patches/0002-larger-vertex-index-buffers.patch`
  (vertex 32 MiB, index 16 MiB, storage 128 MiB since 2026-12-30, before 16/8/32; the Path of
  Radiance port needed 72 MiB of storage in one chapter). When one still runs full,
  `0014-frame-buffers-full.patch` leaves the draw out and logs "Frame buffers full" instead of
  aborting. The shared deps/aurora is untouched; this
  worktree builds against its own copy (build/aurora-src, FE10_AURORA_DIR). Port-plan needs the
  patch applied before merging this branch.
* Laguz: human forms are ordinary folders (tibarn, kainegis, nike, ...). Transforming (Shift)
  switches the map unit to the beast folder (Caineghis bea_li_k, Nailah bea_wo_n, Naesala
  bird_cr_n, Tibarn bird_ha_t). battle_retarget.py maps those onto the battle beast skeletons
  (no hands): BEAST_JOINTS beast/cat/lion (hip/body, Bodyup or chest, front legs
  shoulder/arm/hand -> LeftArm/ForeArm/Hand, hind legs thigh/knee/foot/toe -> UpLeg/Leg/Foot/
  ToeBase, tail -> Tale1/3/5), bird/heron (Body_J, wing chains, tail), dragon (hip, bleast,
  neck, arms, wings, legs). 23 beast folders; 2 left out (egretRA, giffca: too few joints).
  Size: beasts 1.15, wyvern riders 0.8 (two tiles long at 1.15).
* Test: bot `pick Shift` after selecting the royals (wait 90 frames before the pick, the menu
  needs to open). Unit +0xFE is the level (unit.h calls it the gauge; the bot's dump confirms
  level), the gauge is likely +0x100 (save.md).

## Weapons (2026-11-21)

Map models carry the weapon in their mesh, battle models don't: the battle scene loads an
`xwp/<w>/<w>.cmp` model (rG fxWeaponModelLoad: file manager load, actor gActorCreate, .gs/.g/.tpl
setters gActorMaterialsReplaceMode/fn_80009274/fn_800092D4, gActorBuffersAllocate) and follows a node every frame
(fxWeaponPoseUpdate: gActorBoneSocketWorldPlace node matrix x gAnimNodeAncestorRotationInverse). The port does the same for map units
(src/game/rE_800E5DE4/fn_800F7890.cpp `fe10_bm_weapon_draw`, called from the unit draw
unitFigureDraw right after the unit; released in unitModelStop / MU_Release):
* weapon from the unit's equipped item like the battle scene: unitEquippedWeaponSlot(unit) = equipped
  slot (+0 item data, whose +0 is the "IID_..." id), FE10BWeapon record of that id, read by the
  port itself (`fe10_battle_weapon_of`; the game's table lbl_804CB674 / battleWeaponByItemId is only
  loaded for full battle scenes, empty with map-only battles) (FE10Battle.cms, 0x24 bytes:
  +8 model name -> `xwp/<name>/<name>.cmp`, +0x20 weapon type of FE10BWeaponType, +0x22 BE16
  attach scale); hand as rG handEffectsRebuild picks it: type 9 (magic) and 10 (bow) `_l_hand_`,
  else `_r_hand_` (bows also get an ARROW in the right hand in battle: not done). The model is
  reloaded when the equipped item changes. `map.battle_models_weapons` =
  `<ymu>=<xwp>@<node>[*scale],...` overrides per map model (empty model = none); node index
  by name (gActorBoneIndexByName);
* weapon matrix = gActorBoneSocketWorldPlace(unit, node) x gAnimNodeAncestorRotationInverse(node) (for `_r_hand_` the matrix buffer
  entry already is the joint's world matrix: multiplying the bind back in moved it away);
* gActorPoseUpdate(weapon) every frame: an actor without a motion never gets its pose built
  (gAnimClockAdvance returns early), and without it child nodes stay at their local matrix (the blade
  node `cc` of ironsword floated away from the hilt);
* drawn with the unit's main pass (x82 = 0x8E, gModelFlatGreyOverlayQueue + gModelQueueLayers), also from
  unitFigureTintedDraw (the other unit draw), tinted with the unit colour (greyed after moving).
Prologue: Edward IRONSWORD, Leonardo IRONBOW (left hand; rigid: the battle bow's string bones
`BW001`/`BG00` are linked to the archer by fxWeaponPoseUpdate's Link path, not done here), Micaiah
the LIGHT tome (left hand). Equip/unequip in the item menu swaps it. Debug: `FE10_TRACE_BMW=1` prints node/weapon matrices.

## Image quality (2026-11-21)

Battle textures are 256x256 CMPR with mipmaps and already replaced by the HD pack
(1024x1024, keys in `textures/other`). What looks "pixelated" is geometry aliasing: the model
is only ~100 px tall in a 2560x1660 window. Levers: `graphics.msaa = 4` (existing, restart;
Aurora disables FE10_SHOT readback with MSAA, so it can't be shot in tests) and the new
`graphics.resolution = 6 | 8` (supersampling: the EFB is drawn at 6x/8x of 640x456 and filtered
down when presented; 6x = 4692x2688 for a 2560x1660 window, ~1.8x down, which the linear
present filter handles well; 8x on a 1080p screen is >3x down and the linear filter starts to
skip pixels). Comparison images `private/battle_models_on_map/qualitaet/`.

## Next steps

1. Bow string link (fxWeaponPoseUpdate Link, BW001/BG00) and the arrow; weapon offset/flip fields.
2. Pick the battle model from the battle data per class/character + colour variant instead
   of the table; then generic units/enemies too.
3. Retarget in the port at start (C++ port of battle_retarget.py) instead of the offline
   tool, so the mod works for any unit without generated files; check the map-mode battle
   motions (atk, damage, ...) retargeted.
4. Live switching (rebuild the model instances on toggle) and a scale slider in the menu.
5. Measure heap and frame time on a full map (e.g. 1-5) and on iPhone.

## Test

```
python3 tools/port/playtest/playtest.py SCN --fast --gpu-duty '' --out "$PWD/build/bm/X" --env FE10_BATTLE_MODELS=1
```
Scenarios used: `private/battle_models_on_map/raw/bm_move.scn` (prologue_pp1, Edward
selected 3150, walks one tile 3550-3700) and `bm_turn.scn` (attack, three turn ends).
Frames up to the first battle are deterministic, so on/off shots compare 1:1; after the battle
the runs diverge (battle hit/miss).

## Fix: wyvern wings, stretched parts (2026-11-21, night)

Haar's wyvern had no wings and Jill's showed a long stretched green "plank" in the endgame. The
port's CPU skinning was right (FE10_DUMP_SKIN=MINBYTES writes skinned buffers + bone matrices,
rendered offline): two map-side mechanisms address nodes of the MAP skeleton and hit unrelated
battle bones:
1. Motion sub-blocks copied from the map motions: type 0 = node visibility (rA gAnimVisibilityTracksApply: key
   value 0 scales node `id` to 0), types 6/9 = material alpha/UV by material index. On dknSh node
   ids 51/60 are LeftWing_2/RightWing_1. battle_retarget.py now keeps only type-5 event blocks
   (3402 type-0 blocks in the map motions: armours, fighters, lords, wyvern riders...).
2. unitModelHideListedParts hides the map model's other weapons by name pieces ("sw", "ax", "ha", ...,
   unitAnimStateRebuild); on battle skeletons those match hands etc. Skipped for battle-model units
   (`fe10_battle_model_active`).

## Status / next steps (2026-11-21)

Done: battle models for every unit picked from the battle data (FE10AnimData -> FE10BAnimData ->
FE10BUnit/FE10BTex), retargeted map motions (foot, riders, laguz beast/bird/dragon forms), weapons
from the equipped item, per-unit choice in shared folders, sizes per kind, heap overflow region,
6x/8x supersampling. Tested: prologue to turn 3, chapters 1-2/1-3/1-5, endgame with Shift.

Open:
1. **Before merging into port-plan:** apply `port/aurora-patches/0002-larger-vertex-index-buffers.patch`
   to deps/aurora (the endgame with ~25 battle models overflows the default buffers).
2. The transformation moment itself (trans_1 clip on the battle model) not checked frame by frame.
3. Rafiel's heron form (egretRA) keeps its map model (too few matching joints).
4. Bow string bones and the arrow in the right hand are not attached.
5. Frame rate on iPhone not measured; on the Mac ~2.5x CPU with ~20 battle models (CPU skinning).
6. Generated motions/units.txt are game data: they live in `<user dir>/mods/battle-models/`
   (tools/mods/battle_retarget.py OUT rebuilds them, ~1 h for all models).

## Status 2026-11-21 21:20 (polish after play-test feedback)

- battle_retarget.py (099be2cb): riders scaled 1.3 at the rider hips (scale channels on that
  track), winged human forms follow the map wing bones (`wing_joints`, Rafiel/Reyson/bird tribe;
  rest of the wing folded), Tibarn keeps the spread battle idle wings (no map wing bones),
  quadruped laguz sized by skeleton extent (wolves 1.39).
- Installed in the mod folder so far: rafiel, d_knight3_h/j, erincia_p, bea_wo_o/n, tibarn,
  olugh (tested in the endgame: Rafiel folded, Jill's rider bigger). A full regeneration with all
  fixes was running in the scratchpad (motions_v4) and is NOT installed yet: rerun
  `python3 tools/mods/battle_retarget.py "<user dir>/mods/battle-models/motions"` (~1 h).
- Open: check Tibarn spread wings again, Volug's wolf form in chapter 1-5, riders after the
  full regeneration.

## Status 2026-11-22

All fixes from the 2026-11-21 feedback are in the regenerated set (163 map models, installed in
`<user dir>/mods/battle-models/motions`) and checked in game: riders x1.3 (Jill, Haar, Elincia),
Rafiel's wings folded (map wing bones), Tibarn's wings spread (as on the map), wolves/tigers
x1.15 more (`bkind == "beast"`; Volug's tail now reaches into the tile behind like the map model).
Side-by-side shots: `private/battle_models_on_map/aktuell2/`.

## Status 2026-11-22, later

- Wyvern riders (Jill, Haar) at infantry size: rider scale FOOT_SIZE / WYVERN_SIZE = 2.25 on
  wyverns (horses and pegasi keep 1.3).
- Weapons keep their battle size, except the ones listed in settings.ini
  `map.battle_models_weapon_scale = ID:factor,...` (item id without `IID_`; default
  `RAGNELL:1.4,ALONDITE:1.4`, because the map models carry oversized Ragnell / Alondite).
  Env override: `FE10_BATTLE_MODELS_WEAPON_SCALE`.
- Giffca now has his battle model: map joints with `_l`/`_r` slips are renamed by their side
  (`canonical_names`). Tibarn's unnamed map wing chain is found by shape (`wing_chain_by_shape`)
  and spread over the longer battle wing.
- Map battles show no swings when the game option "Battle animations" is "Off" (the nassaro
  endgame save has it): battleScriptedPairFlagsSet sets Battle +0x15EC bit 0x40000000 when unitSideFromFlags returns
  2, and the BtlProc script (battleSeqStateDispatchStep) then jumps past the attack motion (battleSeqHitMotionsChoose /
  battleSeqAttackMotionStart). Same on the Wii. With "Map" (option, or settings.ini `[battle] anims = map`) the
  retargeted atk/tack/avoid motions play on the battle models.
- Merged with port-plan ca37a789 (English UI); the menu entry is "Battle models on map" (Mods page since 2026-12-23).
  Shots `private/battle_models_on_map/aktuell3/`, `aktuell4/`, videos `video/endgame_*`.

## Polish 3 (2026-11-22): bow and footsteps

- **Feet on the map footprints.** Copied leg rotations make steps as long as the battle legs
  times the drawing size; for Ike that is ~1.2x the map step, so the feet slid against the
  ground while the unit moves at the map speed. In walk clips (`move*`, `walk*`)
  `Retarget._foot_ik` puts each battle ankle on the map ankle's ground position / size (x, z;
  the battle FK height) with two-bone IK on thigh and knee (knee kept in its plane, foot
  rotation unchanged). People only (not mounts or beasts).
- **Bow.** Battle archers carry their own bow mesh ("AR", skinned to BW001..BW007 under the
  left hand; Shinon's model also a bowgun on BG001..). The map attack bends the map bow
  (`_bwu_` rx -28, `_bwd_` rx +48 at full draw); the retarget bends BW002/3/5/6 about their
  local x by -0.26 x the mean bend (att1_bw: -9.8 each at full draw). The attached xwp bow
  has the same joints: `BMW_Bow` (rE fn_800F7890.cpp) copies the unit's BW00k node matrices
  into the weapon's matrix buffer (GActor +0x60) after the pose is built. Map archers get the
  "bw" motion set (Shinon's battle model lists "bg" first).
- **Arrow in the right hand.** The map shows `_ar_` (scale 1) while drawing (atk_1 frames
  6..39); the retarget writes that as the scale of the battle camera dummy `_cam_`, and
  `BMW_Arrow` draws xwp/arrow at the right hand pointing at the bow grip (BW001) while it is 1.
- Test: endgame save, bot `act 34 2 2 0 0 1` (Shinon walks 4 tiles and shoots), `act 23 1 1`
  (Ike); battle animations "Map" (`[battle] anims = map`). Images `private/battle_models_on_map/feinschliff3/`.

## Generals, soldiers and every enemy (2026-11-24)

* T-pose of armoured units: generals/knights (armor1, armor2_*, armor3_*), soldiers and a
  few others have rigid-part map skeletons: every node has flags 0x180 (rotate/scale pivot),
  translation 0, and sits at its rotate pivot (channels 12..14). The tool took joint positions
  from the matrix origins (all 0), so no bone directions and the arms kept the battle T-pose.
  `map_world()` puts the joint at W * pivot; rotations are unchanged.
* Joints without the usual names (soldier1: arml4 > arml2 > arml3 for both arms, legl1..4;
  marshals: hidari_ude3/5 > hidari_ude4 > hidarite2; soldier2: L_shoulder ...) are found by
  structure (`structural_names`): hand markers _l_hand_/_r_hand_ hang on hand < arm < shoulder <
  chest, the sole markers _s1_/_s2_ on the foot, the legs meet at the hips. Generals'
  "hip > body" is mapped hip -> Hips, body -> Spine. New: soldier1/2/2_*/3_*, armor3_*, armor1_m.
* Shared folders: The goal now is every enemy as a battle model. A folder shared by a named unit
  and a generic class (armor_2_ta: Tauroneo + generic generals) gets two plans: units.txt key
  `armor_2_ta~` (named unit's textures, virtual folder ymu/armor_2_ta~/, motions in
  motions/armor_2_ta~/) and `armor_2_ta` (all other textures -> the generic class's battle model,
  armU, the real folder). Folders of two named units (Fiona/Geoffrey) keep the named-only plan.
  battlemodels.cpp: plan key = units.txt key; mapModelName returns "<dir>~" for a unit wearing a
  named texture, else "<dir>". Old units.txt "!" lines are read as "<dir>~".
* Still map models: astarte, sworder2_r/w (named swordmasters, battle skeleton without standard
  names), bird_he_ra. Tests: 1-5 (ch1_5_pp1) soldiers, 2-3 (ch2_3_t4) generic generals + Brom.
  Memory: no change needed (heap overflow region + MEM2 +64 MB cover the extra models).

## Shields (2026-11-24, later)

Play-test: the lance soldiers held their shields wrong (face to the camera instead of sideways like
the map model). The bone direction leaves the hand's roll open, the battle idle (held tracks)
turns the shield joint (tate / shield) against the hand, and the map motions turn the shield on
the hand marker _l_hand_ on their own (generals: wait_1 _l_hand_ rotateX 68). Now the battle
LeftHand follows the map _l_hand_, with C taking the battle shield's face onto the map shield's
face (plane normal of the shield vertices in the rest pose with the idle's held shield joints,
pointing away from the hand) and, for tower shields, the long axis onto the long axis (signed by
the pointed end, third moment), else world up (battle_retarget.py map_shield / battle_shield /
align2). Check: build/bm/tools/shcheck.py MAP BATTLE PAK compares both shield normals at wait_1.

## Meshes without texture coordinates (2026-11-28)

* Crash report from the app: battle preparations of Part 1 chapter 7 (bmap0107), scrolling the
  map up to the top-left, then `aurora FATAL ... unmapped vtx attr 13` on the pipeline thread.
  Two battle models have meshes whose material is textured but whose vertex format carries no
  UVs (vtx flags 0x800600 = POS/NRM/envelope only): `zu/knibL` (bow knight, lambert3, 4 meshes)
  and `zu/solUb` (soldier, lambert12, 1 mesh). The Wii (and Dolphin) just keep drawing; Aurora
  aborted building the shader. `port/aurora-patches/0006-missing-texcoord-attr.patch` gives the
  missing TEXn attribute (0, 0) instead, like Dolphin. Found by scanning every zu/ymu .gs for
  meshes with material layers and no 0x4000<<n vtx flag (only these two).
* The broken pipeline config is also written to Aurora's pipeline cache before it is built, so
  after one crash the next start crashes again while it pre-builds cached pipelines (app:
  `<user dir>/cache/pipeline_cache.db*`, dev runs: `~/Library/Application Support/FE10/`).
  With patch 0006 these cached entries build fine.
* Debug recipe that found the draw: Aurora copy with `fifo::ProcessingMode::Inline` and a
  draw batch of 1 (FIFO decoded on the game thread) plus a check in
  `populate_pipeline_config` for TEV stages whose texgen source has no vertex attribute: the
  backtrace then ends in the game's draw (here gModelLayerDraw model mesh pass).

## Fiona and Jarod (2026-11-28)

* **Fiona** stayed a map model: her folder is `ymu/knight1_sp_ｆ` (full-width ｆ, Shift-JIS
  `\x82\x86` in the FST and in her FE10AnimData record). The plan key in units.txt is the UTF-8
  host name, but `fe10_dvd_list` / `fe10_dvd_read_disc` / `fe10_dvd_replace` looked it up with the
  game's Shift-JIS lookup -> "0 files" were replaced. They now fall back to the host path
  (`lookupHost`), and `mapModelName` converts the record's Shift-JIS folder name
  (`fe10_dvd_host_name`) so the size and weapon hooks find the plan too.
* **Jarod** wore generic red Halberdier armour: `AID_SOLDIER_2_J` has no FE10BAnimData record of
  its own (the game takes the generic halberdier class record via his PID's class), and the generic unit's
  FE10BTex lists `PID_JELD -> jeld.tpl`. build_mapping now (a) adds textures of such sets to a
  folder that already maps to the same battle model and (b) picks the FE10BTex row of the AID's
  person (`PID_*`) before the army/suffix colour. Same fix for Rommitana, Rao, Bonard, Goran,
  Zeffren, Kezhda, Isaiya, Tashoria, Wazecaca, Radmim, Marjo and the Crimean rebels (`_re` ->
  battle `_h`), the Daein/Crimea suffixes of the cavalry and Begnion/Daein soldiers.
  Only units.txt changes; the motions stay the same.
* **Tower shields upside down** (generic generals armL, Meg armLm, Brom solSb): the long axis was
  signed by the shape's pointed end, which is the top of the map shield but the bottom of these
  battle shields (torn/spiked foot). `_plane_normal(top=...)` now signs it by the shield's top in
  an upright pose (map rest pose, battle bind pose: world +y), carried over by the third moment.
  Only these four folders change (build/bm/tools/shflip.py); `BM_SHIELD_TOP=0` = old rule.

## 1-8 tent talk: event folders, Izuka keeps his map model (2026-12-10)

* In the 1-8 tent talk Sothe and Tauroneo are drawn from event-only folders, `ymu/thief2_s_no`
  (Sothe without weapons) and `ymu/armor_2_ta_ev`, which no battle record names, so they stayed
  map models. build_mapping now maps such folders to the plan of the unit's regular folder
  (`EVENT_FOLDERS`: thief2_s_no -> thief2_s = thiUs, armor_2_ta_ev -> armor_2_ta~ = armUt; every
  texture of the event folder onto the main battle texture). Micaiah's scene model is the regular
  mikaya1 (already a battle model). Tauroneo's battle mesh carries its shield (the event map model
  has none).
* Izuka's set `AID_SUMMONER` (ymu/summoner) has no FE10BAnimData record of its own; the class
  record for `JID_SUMMONER` (召喚士イズカ -> zu/izka) carries the AID `AID_SHAMAN2`, which names no
  set in FE10Anim. build_mapping now also takes a class record whose AID is unknown to FE10Anim
  (new: archsage folders mage3_c Calill magfSc, mage3_e Ilyana magtSe, mage3_s Soren magwSs,
  mage3_t Tormod magfSt). His map model is preferred, so `KEEP_MAP` drops summoner again.
* Install: `battle_retarget.py OUT --only <folders>`, copy the folders into the installed motions
  and append their units.txt lines, then `tools/macos/update_mods.sh battle-models`.

## Standing and running like in battle, chosen per form (2026-12-26)

All 145 playable forms were reviewed one by one: standing with a weapon, standing without one and running each use
either the map motion on the battle model or the battle motion. `tools/mods/battle_stances.py` holds the result
(`STANCES`: ymu key, one letter group for armed/unarmed/running, rate, `t` = turned to the original's facing).

- `build_battle_models.py` calls it after the map motions. It writes `bat_stand_<w>.ga` and `bat_move_<w>.ga` next to
  the map motions of the key; `<w>` = no, sw, sp, ax, bw, ja, ha, ms, kn, kt, mg, rd, bg, cr, br, or `any`.
- Runtime: `unitWeaponAnimKindId` tells battlemodels.cpp the equipped weapon type, `unitAnimFilePathResolve` asks `fe10_bm_motion` for the
  file. No file for the weapon: `any`, then the map motion. Setting `map.battle_models_stances` (default on).
- Rider scale tracks come from `wait_1.ga`, otherwise riders are drawn too small.
- Footsteps (type 5 events, 0x32) are placed where the feet touch the ground in the battle run.
- Fixes from the review: capes that follow the map cape (`cape_follow`), Lucia's hair follows the map hair in every
  frame (`HAIR`), Reyson's boots are black in the vertex colours where the robe hides them in battle: `loadBattle` makes
  them white, so the texture colour shows everywhere.
- Checks (`tools/port/bmreview/stance/`): `cmpo.py` standing pictures, `cmpr.py` running clips against the reviewed
  ones, `weap.py` other weapon types (115 form/weapon pairs), `play.sh` real map (1-6: walk, attack, enemy phase, unequip).
- Before a release: run `mod_versions.py write` with the Python of the release package (models version 3).

## Attacks on the map (2026-12-26)

Every form was filmed walking to an enemy and attacking it in the running game, original and mod (see
`tools/port/bmreview/stance/README.md`). Faults found and fixed:

- **Swing trail**: the map motions' events 0x50 / 0x51 start and stop the blue trail (`procMuTraceUpdate` -> `trailCreateFromBonePair` ->
  the proc in `fn_80177270.cpp`), drawn between two nodes of the map model (`_sw1_`/`_sw2_`, `_bw1_`/`_bw2_`,
  `_ex1_`..). Battle models have none, so there was no trail at all. `fe10_bm_trail` (fn_800F7890.cpp) gives both ends:
  the weapon's own `_tr1_`/`_tr2_` or `_sw1_`/`_sw2_` (lances: only the tip), the arrow's tip, the hand, paw or claw.
- **Arrow**: the map pose draws about twice as far as the battle pose, the arrow ended before the bow. `BMW_ArrowMtx`
  makes it longer so that it reaches past the grip.
- **Track order**: a `.ga` must list its tracks by node number. While two motions are blended the game merges their
  lists (`gAnimBlendTrackCursorsNext`) and takes a joint that is out of order for missing: shields, capes, hair and fingers jumped to
  the bind pose at every change of motion. `write_ga` and `sort_tracks` sort them.
- **Capes in the lunge**: Meg's and Brom's Marshall cape stayed under the armour. REVIEW `cape_attack` lets it follow the
  map cape in the clips of a fight (`ATTACK_CLIPS`), standing and running are not touched.
- **Rafiel's heron** kept its wings folded while singing: `heron_sing` maps the wings for `mag_*` / `rod_*` only.
- **`battle_motions`** (Ilyana, Danved) now means only the standing clips: the battle scene's own spell motion moves the
  root two tiles back.
- **Size while transforming**: the beast model is loaded before the unit counts as a beast, so it was drawn at the human
  model's size for about a second. The size factor is now kept with the loaded model (`fe10_battle_model_loaded`).

### Attack motions of the battle scene (choice per form)

Reviewed form by form (117): 78 attack like in battle (`ATTACKS` in battle_attacks.py), 39 keep the map motion.

`tools/mods/battle_attacks.py MOTIONS OUT --files DISC` writes `bat_att1_<w>.ga` / `bat_att2_<w>.ga` from the battle paks
(`att1`, `att2`); `fe10_bm_motion` plays them for `atk*`, `mag*` and `tack*` when the file for the weapon in hand exists
(laguz: `any`), else the retargeted map motion. The feet stay
where they stand: the body is only moved while no foot is on the ground, and it ends where it began; riders in the air
fly to the enemy and home again. The second attack starts from the frame of the first one that fits it (event 5).
Events 3 / 4 bound the part the game repeats while a spell burns: the battle motion's own loop or a calm one; sounds and hit timing are the map motion's events moved to the battle motion's hit, trail and steps its own.
Herons and healing have no battle motion.

A map fight fixes the motion set of both units (`effectActorSaveAndSetUnitWeaponAnim`), after that nothing looks the weapon
up: `fe10_bm_weapon_hold` keeps it per unit, else the fight falls back to the map motions without a
word. Check the log (`FE10_TRACE_DVD=1`) for `bat_att*` before believing a film;
`tools/port/bmreview/stance/combx.py` refuses pairs with equal motion files. The guard between the
blows is `bat_ready_<w>.ga`, the battle idle.

- **Arrows fly**: the map motions show an arrow only in the hand and hit three frames after the shot. In the battle
  motions the scale of `_cam_` runs from 2 to 3 while the arrow is on its way (`FLIGHT`), `BMW_ArrowFly` draws it between
  the hand and the enemy (`fe10_bm_aim`, set by `battleSeqKindEffectStepCond`) with the blue trail behind it. Map space: a tile is 1.0,
  up is -z. The arrow is drawn twice as thick as in battle, it was a hair line from the map's camera.
- **Dragons** are drawn at the original's size (REVIEW `size` 0.87).
- **Cloth**: `CLOTH_OFF` and `CLOTH_REST` (Micaiah, Light Sage: the collar covers her right shoulder and the side lock; the
  second table fades out while the arm lifts the collar; `cloth_view.py` draws such spots without the game) and `CLOTH_TILT` (Sothe, Rogue: the scarf
  hangs away from the back in the map's fight motions) in battle_stances.py.
