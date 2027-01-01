# Battle models for a campaign's characters

State: in campaigns, with Lyn and Hector of *Rekka no Ken* (2026-12-28). Recipes for Eliwood, Matthew, Oswin, Serra, Guy, Raven,
Nino, Jaffar, Erk, Lucius, Dorcas and Rebecca were written and fought with in a test campaign (2026-12-30), Kent, Sain and Lowen,
riders, then Wil, Bartre, Dart, Canas, Legault and Pent (2026-12-31), then Hawkeye, Wallace, Geitz, Louise, Harken and Karel
(2027-01-01), then Nils, Ninian, Karla, Renault, Athos and Marcus, a rider (2027-01-01), then Priscilla, the riders Rath and
Isadora and the pegasus riders Florina, Fiora and Farina (2027-01-01), then the wyvern riders Heath and Vaida (2027-01-01),
macOS ARM64, RFEE01 Rev 0.

A new character is a battle model of the disc with other shapes and colours. The skeleton stays as it is, so every motion of the
disc's model plays without any work. No modelling program and no 3D generator is needed for this.

| Part | Where |
|---|---|
| Writes `.gs` geometry | `tools/formats/gmodel_write.py` |
| Draws a model from several sides | `tools/formats/gmodel_render.py` |
| Changes meshes and pictures, locks of hair, cloth; writes `recipe.model` | `tools/mods/model_kit.py` |
| The bytes of a recipe | `tools/mods/model_recipe.py` |
| Makes the model on the player's computer | `port/editor/recipe.cpp` |
| Gives it to one character | `own_model` in `port/editor/campaign_host.cpp`, called from `battleUnitRecordForUnit` |
| One Python file for each character | with the campaign, not in this repository |

`save()` writes three files. `recipe.model` goes with the campaign: 63 KB for Hector, 75 KB for Lyn, most of it masks of the pictures.
**Do not share the other two**, `pack.cmp` and the `.tpl`: they are the finished model, made from the game's.

## Method

1. Look at candidates: `python3 tools/formats/gmodel_render.py orig/RFEE01/files/zu/swoUw look.png`. Choose by the cut of the clothes and by
   the motions, not by the colours. Many models have a mesh for each part (`hair`, `band`, `face`, `belt1`), as `--ids` shows.
2. Colours: map the brightness of a region to a ramp of the new colour (`tint`), so the painted folds stay. `scale` makes a region
   lighter or darker, `draw` puts a new picture. The pictures themselves are read-only: a recipe has to know each change.
3. Shapes: `drop` a part, `move` its vertices, `add` a `tube` (hair, cord) or a `cloth`. Give new parts the bones that already swing: Lyn's
   tail uses the three `_hair_tale*` bones of Mia's long hair, Hector's cape the eight `*_Cloth*` bones of the cloth that hung behind
   Gatrie's legs.
   A dropped part leaves its picture free for new ones: `add(..., material=n)`. Hector's cape and hair are in the picture of the shield.
   **Take hair from another model of the disc** rather than build it. Hector's locks made of tubes looked like tentacles and a plain cap like
   a helmet; the hair of Zelgius (`adopt` from the `Kit` of the second folder, moved to this head) was right at once.
4. Compare the picture with the portrait, from the front, the side and the back. Then one fight in the game.

More from the six recipes of 2026-12-30:

- A head can borrow hair from one model and a braid or a ponytail from another: Guy has Stefan's hair on Edward, Serra's pigtails are
  Jill's ponytail twice. Raven wears Sothe's whole head on the swordmaster's coat.
- The face mesh is only the front half of the head. A dropped hair mesh leaves it open: press it into the skull instead.
- Several recipes can be written at the same time, one per agent: each only needs its own script and the disc. The kit and the
  renderer were enough; no recipe needed a change to them.
- Each whole drawn picture adds about 25 KB to a recipe. Draws of one colour through masks took Dorcas from 189 KB to 69 KB.

A rider and its horse are one model (`zu/knisL`), so a recipe changes both. From Kent:

- The horse and the rider have bones of the same names (`Neck`, `Spine2`, the shoulders), and in some skeletons the horse's come
  first (`knisL`), in others the rider's (`knilL`). The kit takes the first of a name: a neck added by name may then follow the
  horse. Before adding parts, set `kit.node` of both kits to the bone of each name that shares most of its line with `_head_`.
- A helmeted rider has no painted eyes. Take a whole head from another model: Kent's is Kieran's (`face`, `hair01`, `eye01` of
  `zu/golSk`).
- The render without a motion hides the rider inside the horse. Give it `--anim zu/knisL/sw.pak:pois_sw.ga`.
- A new part uses the picture of the mesh it is added `like`, not the one that was drawn for it.
- The sword rider and the lance rider are nearly the same model with the pictures in another order, so one script makes both
  recipes. A character names them as a list, `"model": ["kent.model", "kent-lance.model"]`, and fights with the first that has
  motions for the weapon in hand.
- Hair of a model on foot fits a rider when it is placed from one `_head_` to the other: Sain's is Edward's (`zu/swoLe`, the hair
  triangles of `head`), Lowen's is Stefan's (`zu/swoSs`) with the points below the head drawn in and the fringe pulled down over
  the eyes. One script for all three riders takes the colours and the hair of each.

A pegasus and its rider are one model too (`zu/pknUm`), and the method holds. From the three sisters:

- The bones have the same names in the pegasus and the rider, and the pegasus's come first: set `kit.node` as for a horse.
- A model with several meshes of one name (`zu/pknUs`) cannot be moved with `kit.move`, which takes them by name.
- The falcon knights (`zu/pknUm`, `pknUs`, `pknUt`) have motions for a lance and a sword and bare heads, so one recipe covers
  a pegasus knight before and after the promotion.
- `kit.fine` drops transparency: do not use it on a picture with holes.

A wyvern and its rider (`zu/dknUh`, `zu/dknUj`) work the same way, with `kit.node` set to the rider's bones. No wyvern of the
disc has motions for a sword, so a wyvern lord with a sword has the usual look.

A picture with fine lines of several colours needs `kit.fine`: the disc's CMPR format has blocks of 4 x 4 pixels between two colours and
turns red next to cream on blue into mauve. RGB565 takes four times the memory.

## In a campaign

Put the recipe in `art/` and name it in the character's record: `"model": "lyn.model"`. The rules are in
[campaign.md](../formats/campaign.md#battle-models). The class and the `base` of the character stay free. Before, a local mod had to replace the
model for everybody who used it, and a person had models only for classes of their own.

How the recipe stays small and clean: `Geo.to_bytes(keep=True)` leaves unchanged arrays, envelope batches and display lists of the disc byte
for byte and puts new vertices at the end. What is new is then 13 KB of Hector's 156 KB and 21 KB of Lyn's 143 KB. A moved vertex, or one
borrowed from another model, is the difference to the disc's.

## Checked and not checked

- In the game: `tools/port/script_checks/models/check.sh`, two fighters out of `zu/armUg` in one fight, and the usual look with a weapon
  without motions. Recipes with data of the disc and for another disc are refused.
- In the game: a fight of Lyn in the prologue and one of Hector in his first chapter, in copies of their campaigns with an enemy put next to
  them. Hector's class there copies `JID_FIGHTER`.
- The C++ code and the Python code make the same `body.gs` and the same pictures from both recipes.
- `python3 tools/formats/tests/test_writers.py` checks the writer without a disc, `fe10_editor_picture_tests` the recipes.
- In the game (2026-12-30): one fight each for Eliwood, Matthew, Guy and Raven (sword), Oswin (lance) and Serra (light magic, as a
  Bishop). Each was packed by `fe10_campaign_pack` and showed its model with the motions of the disc. A staff like Ward plays on the
  map, so Serra's staff motions (`rd`) were not seen.
- In the game too: Nino and Erk (thunder), Lucius (light), Jaffar (sword), Dorcas (axe) and Rebecca (bow, with the enemy two
  squares away).
- In the game (2026-12-31): Kent with both recipes in one character, one fight with a sword (`zu/knisL`) and one with a lance
  (`zu/knilL`). `models/check.sh` passes with the list.
- In the game (2026-12-31): Sain and Lowen the same way, four fights.
- In the game (2026-12-31): Wil (bow), Bartre and Dart (axe), Canas (dark magic), Legault (sword) and Pent (fire), one fight each.
  Not tried: Pent with a staff.
- In the game (2027-01-01): Hawkeye and Geitz (axe), Wallace (lance), Harken and Karel (sword), Louise (bow), one fight each,
  and Geitz with a crossbow. Before 2027-01-01 a model with crossbow motions (`bg`) and none for a bow was also taken for a bow
  and stood in a T: a bow now needs `bw`, a crossbow `bg`.
- In the game (2027-01-01): Karla (sword), Renault and Athos (light), Nils (with a fire tome, as a test only) and Marcus with
  each of his three recipes (sword, lance, axe). Ninian has only the motions of someone unarmed and was not seen in a fight.
- A fight against someone who holds nothing stays on the map, with an own model or without one: seen with the model on the
  attacked unit, as an enemy and as a player's unit. So the models of Nils and Ninian, who carry no weapon in the FE7
  campaigns, are not expected to show in a fight there.
- In the game (2027-01-01): Priscilla (fire), Rath with a bow and with a sword, Isadora with each of her three recipes, and
  Florina, Fiora and Farina, each with a lance and with a sword.
- In the game (2027-01-01): Heath and Vaida, one fight each with a lance. In a critical hit the wyvern leaves the picture, as one
  without an own model does.
- A support staff (Ward of Mshield) is used on the map, without a battle scene, so a character who only has staves may never
  show its model before a promotion. A healing staff was not tried.
- Seen faults: a raised knee goes through the front of the skirt (Lyn, Guy); in leaps the end of the tail can touch the back.
- A model has only the motions of its base: Eliwood's (`ikeU`) has none for a lance, Raven's (`swoU`) none for an axe, Dorcas's and Geitz's
  (`figUb`) and Bartre's (`bandi`) none for a bow, Harken's (`zelgS`) none for an axe, so they have the usual look with those after a promotion. Jaffar's (`ikeU`) has none for a knife.
  A second recipe on a model with those motions closes the gap, as Kent's two do.
- Not tried: dodging and dying, a promotion, the port's [battle models on the map](BATTLE_MODELS.md), Windows, Rev 1.
- Map models (`ymu/`) can be written too, but none was changed. The campaign's [sprites](UNIT_SPRITES.md) cover the map.
