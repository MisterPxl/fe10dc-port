# 2.5D sprites: pictures instead of the 3D map units

A mod with a `sprites/` folder replaces the 3D models of the units on the map with flat pictures that
stand up and face the camera, on the game's 3D maps. The rules, the timing and the motions of the game
do not change: a sprite shows the frame that belongs to the moment of the motion the model would play.

| Part | Where |
|---|---|
| Which picture | `port/rvl-extra/unitsprites.cpp`, `port/include/fe10/unitsprites.h` |
| Drawing | `SPR_*`, `fe10_sprite_unit`, `fe10_sprite_actor` in `src/game/rE_800E5DE4/fn_800F7890.cpp` |
| Calls | `fn_800F91B8` (units), `fn_800F93E4` (units in the fog), `fn_800183F0` (queued models) |
| Tool | `tools/mods/sprite_bake.py` |
| Test | `fe10_unit_sprites_tests` (ctest `fe10_unit_sprites`) |

## Make the mod from your disc

The pictures would be game data, so the repository has none. The tool draws them from the disc extract:
each map model, in each of its motions, from 8 sides, at the angle of the map camera, with few pixels,
few colours and an outline. It needs Python 3 and numpy.

```
python3 tools/mods/sprite_bake.py build/unit-sprites
```

Then drop the folder on the launcher's **Mods** screen, or copy it into the mods folder
(MODS.md, "User folder"). Switch it on and off there. **Do not share the folder**: it is made from the
game's models and textures.

Options: `--models mikaya1,archer1_le` for some models, `--ppt 32` pixels for one map tile (24 is
coarser, 48 finer), `--colors 28`, `--pitch 50` angle of the camera, `--jobs` processes (each takes
up to 1 GB of memory).

## Draw your own

```
<mod>/
  mod.json
  sprites/
    mikaya1/                  a folder of ymu/ on the disc
      sprite.json
      wait_1.png              a sheet for each motion (name of the .ga file)
      move_1.png
      mikaya1/wait_1.png      optional: only for this texture (.tpl) of the model, e.g. the army colours
```

A sheet has a column for each frame, spread evenly over the motion, and a row for each direction. PNG
with transparency; the longest side is 4096 pixels at most.

```json
{ "pixels_per_tile": 32, "directions": 8, "mirror": false,
  "frame": [40, 48], "origin": [20, 42],
  "motions": { "atk_1": { "frame": [72, 56], "origin": [36, 48] } } }
```

| Key | Meaning |
|---|---|
| `frame` | Width and height of one frame in pixels. `motions.<name>` overrides it for one sheet |
| `origin` | The point of the frame that stands on the middle of the tile |
| `pixels_per_tile` | Sprite pixels for the width of a map tile (default 32) |
| `directions` | Rows. Row 0 is the front of the unit; the camera then goes around towards the model's +x side, in equal steps over 360° |
| `mirror` | `true`: the rows cover only 0° to 180°, the other side is the flipped picture |
| `texture` | Texture folder used for a texture that has none |

What is missing falls back: a motion without a sheet takes `<name>_1`, then walking for running or the
reverse, then `wait_1`. One `wait_1.png` is therefore enough for a unit. A model without a usable sheet
stays 3D. With two mods, the first in the order of the Mods screen counts, model by model.

The light and the tint of the map apply (night, units that have acted), so draw the pictures in full light.

## Limits

- **The battle scenes stay 3D.** They use other models (`zu/`) and their own cameras. With **Battle
  animations → Map only** in the Mods menu, fights stay on the map and use the sprites.
- A campaign package has its own mods folder (`<user>/campaigns/<id>/saves/<key>/mods`): the mod has to
  be placed there too.
- A sprite stands straight: it does not lean on slopes.
