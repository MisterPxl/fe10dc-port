# Asset browser for Campaign Studio

Plan written on 2026-12-22, asked by the user, and implemented the same day: see [Results](#results). The sections after it are the plan
as it was written. It finishes what [M4.2c](EDITOR_PLAN.md#m42c-3d-scenery) left open (thumbnails, search) and extends it to units.

**Goal.** A designer sees what they are about to place. Units, buildings and other scenery are shown as cards: a picture of
the model with its name below. Everything the engine can place is in one list that can be searched, filtered and sorted.

## Results

macOS ARM64, RFEE01 Rev 0, 2026-12-22. Not built on Windows or Linux, not run with Rev 1.

| Lot | Result |
|---|---|
| 1. Model reader, renderer | `texture.cpp`, `model.cpp`, `thumbnail.cpp`, unit tests without a disc. 428 of 431 scenery models have a picture; `boco01`, `smok01` and `smok02` do not. 5 of the 330 unit models name a texture that the disc lacks and show a symbol. |
| 2. Unit cards | `gallery.cpp`, `studio_assets.cpp`. The 171 classes and 460 persons of the catalogue all lead to a model pack. 17 units compared by eye with the running game: the same models and colours. |
| 3. Scenery catalogue | `scenery.cpp`, read from the 43 packs in about 0.3 s. Our own labels are in `scenery_names.cpp`. |
| 4. Any model | 365 of 431 can be placed. The game took all of them (`--pieces`); 4 were not seen on the pictures: `trsr_sand02`, `hawk01`, `boco01`, `rdtu01`. A format 2 campaign with four pieces was packaged, unzipped and won from New Game to the ending. |
| 5. What was missing | Below. |

| Family | Can be placed | Evidence or reason |
|---|---|---|
| Animated | Yes | The `.ga` is copied with the model. In `--pieces`, 26 or 27 of 103 visibly change in 25 frames; the others move little, slowly or not at all, which was not looked into. |
| Bridges | `brdg02`, `brdg03`, `brdg05`, `brdg_snw01`, `brdg_snw02` | Units walk on them, `--steps`. `brdg_day01` is the size of a map. |
| Stairs | Those that carry units on 80% of their tiles | `--steps`. `strs_day03` and `strs_crm05` carry them on some columns only; `ladd01` and `slpl_day01` are not regular either. |
| Roofs | Yes, as solid objects | They do not open. |
| Chests, doors | Their shape only | No event and no item behind them. |
| Ground of a whole map | No | It is not a piece of scenery. |

Different from the plan:

- **No cache on disk.** All 753 pictures take 2.4 s on an Apple Silicon Mac, on a thread of their own, so they are made again each time and no file holds disc data.
- **No limit on the number of models.** A 62 x 62 map with 282 different models (8.2 MB unpacked, 2.3 MB at most on the disc) loaded and showed them all.
- `closed` in a project overrides the rule on foot for one piece. Without it, the piece follows the disc.
- The four `AID_*` of a person go by class tier, not by gauge ([graphics.md 5.9](../formats/graphics.md#59-map-model-of-a-unit-fe10animcms)).
- 309 models have no animation; the 257 of `EDITOR_PLAN.md` was a miscount.
- A model used for the first time can appear some frames late, while its shaders compile.

## Today

| Part | State |
|---|---|
| Units | `Studio::unit_palette` (`port/editor/studio_units.cpp`): text rows in three tabs (Characters, Classes, Project), search by name or ID, drag onto the map |
| Scenery | A drop-down of 21 models (`sceneries`, `port/editor/radiant.hpp`), no picture, no search, no drag from the list |
| Model on the disc | `props.cpp` copies a model and its textures from a `zmap/bmap*` pack when the map is built |
| Pictures | None. The only GPU picture of the editor is the game's frame (`Viewport`, `port/editor/main.cpp`) |

## Measured on 2026-12-22 (macOS ARM64, RFEE01 Rev 0)

Temporary scripts on top of `tools/formats` and `tools/mods/propview.py`, not kept.

- **A thumbnail does not need the game to run.** A small software renderer reading the disc gave recognisable pictures
  of **431 of 431** scenery models and **367 of 384** unit models in idle pose. In Python that took 36 s and 42 s.
- **The 17 units that failed** have no texture under the expected name. Some folders have a base texture to fall back on
  (`cat`, `child_boy`, `citizenf`), others have none (`amrita_n`, `armor3_t_ev`, `aura`).
- **Unit model lookup is known.** A class or person names an `AID_*`. `FE10AnimHeader` in `FE10Anim.cms` has 390 entries
  of 20 bytes from offset 4: `AID_*` name, Japanese name, 0, texture name, record offset. The record starts with the folder in `ymu/`.
  All 385 `AID_*` in use lead to an existing `pack.cmp`.
- **Scenery:** 431 models in 43 `bmap*` packs. By descriptor flag: 122 animated, 41 roofs, 150 translucent, 2 doors.
  182 have none of these. 282 appear on one map only, and 44 are the ground of a map (`bmap*`), which is not scenery.
- **Terrain under a model:** 302 of the 416 models seen on a grid stand on one terrain at least 80% of the time. The others need a rule.
- **Seen on sample pictures:** leaves and sand edges come out black, because the script ignores transparency and
  uses only the first texture layer. The C++ renderer must handle the alpha test.

Open: `EDITOR_PLAN.md` counts 257 models without animation, the flag alone gives 309. Lot 3 settles it.

## Decisions proposed

1. **Render thumbnails in the editor, in software, without the game.** They then work before a session starts and can be
   tested without a GPU. Rendering them in `fe10_host` would be exact, but slow to fill and tied to a live session. This is for
   pictures of the list only: the Scene view stays the engine's.
2. **Make pictures at first use, on a worker thread, and cache them** in Campaign Studio's own cache folder, keyed by disc revision, model,
   texture and renderer version. They are disc data: never in a project, a package or the repository.
3. **One panel for every kind of asset**, in the place of the unit panel and the scenery drop-down. Same cards, same search, same drag.
4. **Show what cannot be placed yet**, greyed out with the reason, behind a filter that is off by default. The list is
   then complete without promising what the builder refuses.
5. **Scenery keys stay compatible.** The 21 current keys keep working. Any other model is named by its map and model, for example
   `bmap0104/tree_day03`.

## The panel

- **Card:** picture on a dark neutral background, three-quarter view, name below. Badges for footprint, and for mounted, flying
  or laguz units. A tooltip gives the ID, source map, class, HP or terrain effect.
- **Size:** a slider from small cards to large ones; the panel can be widened. The current text rows remain as a compact view.
- **Kinds:** Units (Characters, Classes, Project) and Scenery (Buildings, Nature, Walls and fences, Objects, Interiors, Ruins).
- **Filters:** search by name or ID; weapon type and movement type for units; footprint, source map and animated for scenery; used in
  this chapter; favourites; recent; not placeable yet.
- **Sort:** name, kind, size, how often the disc uses it.
- **Gestures:** drag onto **Scene** or **Layout**, or click a card then click the map. Q and E turn a piece of scenery before it is placed.
- **Inspection:** a larger picture of the selected card that turns with the mouse.

Scenery has only code names on the disc (`house_day05`). A label table of our own names the common ones; the others get their
family and number ("House 5"), and the code stays searchable.

## Lots

Each lot is usable by itself and ends with its check. Order: 1, 2, 3, 4, 5. Lots 2 and 3 can swap.

### Lot 1 · Model reader and thumbnail renderer

New `port/editor/model.cpp` (`.gs`, `.g`, first frame of `.ga`, all texture formats of units and scenery) and `thumbnail.cpp`
(rasteriser with depth, alpha test, vertex colour, simple light). In `fe10_radiant`, without a GPU. A developer tool writes a contact sheet.

**Done when** the same 431 scenery and 367 unit models give a picture, leaves are transparent, a hand-made model passes a unit test without a
disc, corrupted files are refused without a crash (AddressSanitizer), and positions match `gmodel.py` on ten models. Record the time for all pictures.

### Lot 2 · Cards for units

- Texture atlas in the editor, uploaded on the render worker as `Viewport` does (writing from the UI thread crashed on Metal).
- Queue for the visible cards first, cache on disk, neutral card while waiting or when a model has no picture.
- `rd::Catalog` gains the model of each person and class. **To establish first:** which of a person's four `AID_*` the game
  uses. Hypothesis: one per class tier, else that of the class.
- The unit panel becomes a card grid with search, filters and sort.

**Done when** pictures of ten persons and ten classes match the unit that the game then shows in **Scene**, scrolling through all
classes stays smooth with an empty cache, and drag, click and undo work as before (`fe10_editor_ui`, `--units`).

### Lot 3 · Full scenery catalogue, read only

Index the 43 packs once per disc and cache the index: models, footprint, height, flags, maps, use count, usual terrain. Merge the 21 presets
into it. Show all of them as cards, with the reason when one cannot be placed. The 21 presets become draggable.

**Done when** the count matches an independent count by `mapdata.py`, every model is either placeable or has a reason, and the 21 presets are placed by drag.

### Lot 4 · Place any static model

- Format: `model` accepts `map/name`, in reader, writer, schema, checker and package. Old projects do not change.
- Rules under the model: the usual terrain on the disc when it is clear, else the author chooses **Blocks the way** or **Can be crossed**. The choice is saved
  in the project, so a package plays the same on every disc.
- Models from several packs in one map: check that equal textures are shared, and measure the memory and the number of models the
  game accepts. Refuse beyond that with a clear message.
- Start with models without animation, roof or door. Translucent ones follow if their draw pass works on a generated map.

**Done when** `--props` places every model of the new list in batches without a crash, a route closes and opens around ten new models, and a package with new
models is won from New Game.

### Lot 5 · What the engine can place but the editor cannot yet

One spike each, yes or no, then work only on a yes: animated scenery (bushes, reeds, flags, torches); roofs that open; bridges and stairs,
which change the height of the ground; chests and doors, which also need an event and an item.

**Done when** each family is placeable or has a written reason in the list.

## Not in this plan

Importing one's own models, moving models freely off the grid, animated thumbnails, items and terrain as cards (the same panel can take them
later: items have icons on the disc, terrain has its colours).

## Risks

| Risk | Answer |
|---|---|
| Thumbnail differs from the game (materials with several layers, special passes) | Accept small differences; compare ten of each kind with the game; list the wrong ones |
| Rev 0 and Rev 1 name or draw models differently | Not checked. Run the index on both before Lot 4 fixes the names in the format |
| Game memory with many different models | Measured in Lot 4 before the limit is written |
| Laguz classes transform and cannot be packaged | Already hidden in format 2; they join the "not placeable yet" filter |
| Phases 1 to 3 are still open | Same gate as the rest of [Phase 4](PHASE4_NEXT.md) |

## To decide with the user

1. Place of the panel: the right column, wider (proposed), or a strip along the bottom as in Unity or Unreal.
2. Order: units first (proposed, the models are ready) or scenery first (largest gain in choice: 21 models today).
