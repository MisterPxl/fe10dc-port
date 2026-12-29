# Battle models for a campaign's characters

State: in campaigns, with two characters (Lyn and Hector of *Rekka no Ken*), 2026-12-28, macOS ARM64, RFEE01 Rev 0.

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
- Seen faults: a raised knee goes through the front of the skirt; in leaps the end of the tail can touch the back.
- Not tried: dodging and dying, a promotion, fliers and riders, the port's [battle models on the map](BATTLE_MODELS.md), Windows, Rev 1.
- Map models (`ymu/`) can be written too, but none was changed. The campaign's [sprites](UNIT_SPRITES.md) cover the map.
