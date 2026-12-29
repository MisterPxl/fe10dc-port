# Mod menu: game style, controller, entries in the game's menus (2026-11-22)

Branch `port-modmenu-controller` (worktree `../fe10-modmenu-pad`). The F1 overlay
(`MODS.md` "Overlay menu") is now drawn like one of the game's own menus and is fully usable with
a controller. The old Dear ImGui window stays available as **Advanced View** (last entry of the
main page; also `settings.ini [menu] style = classic`, and with `FE10_MENU_ONLY` for the old
screenshot tooling).

## Desktop settings in RmlUi (2026-12-14)

On macOS and Windows, **Mod Settings** uses the launcher theme and fonts in an
overlay over the game. The existing shortcuts and menu entries all open it. Arrow
keys move between rows or adjust a value, Confirm opens a page or activates a row,
and Escape goes back or closes the overlay. Mouse users can click rows, click the
arrows beside values, and scroll longer pages. The help text follows the selected row.

The game applies changes immediately where supported and writes them to the same
`settings.ini` as the launcher. Settings that require a restart still display a note.
The Audio page sets master volume and mute for music, effects and movies during the
session. To leave a session started from the launcher, save in the game and choose
**Return to launcher → End session and return**. **Advanced View** opens the ImGui
settings and debug tools. The game-style renderer described below continues to
serve iOS and desktop fallback.

On macOS ARM64 with the packaged build and RFEE01 Rev 0, keyboard navigation opened
Audio, changed volume and mute, closed the overlay, and reopened it with F1. On a
scratch profile, the on-screen arrows changed a saved 55% to 50% and then 60%, and
the Back button returned to Mod Settings. Scrolling exposed the last entries,
including Advanced View, which opened ImGui. A WAV capture contained nonzero samples
before and after a mute interval with zero samples. The confirmed return action
produced the launcher return code (42) in a game session. Windows runtime validation
and controller assignment remain open.

## Opening it

| Where | How |
|---|---|
| anywhere (title, map, cutscenes, movies) | hold **Select+Start** (Wii −/+; Xbox View+Menu, PlayStation Share/Options) for 0.5 s; again to close |
| anywhere | F1 / the controller's guide button (as before) |
| title file menu (and the chapter-end save menus) | the game's help bar shows "⊖ Mod Settings"; **Minus** (pad Select, key 3) opens the menu |
| map menu (player phase) | entry **Mod Settings** between Battle Save / Rewind / Checkpoints / Restart and End |

The game's file menu has six fixed entries filling the screen (Resume Chapter … Extras, six
window slots in its 0x4F0-byte state at `lbl_804CB934`) and the US version has no options menu on
the title, so a seventh row was not practical. Instead the help bar text that
`rF fileMenuSetHelpText` builds (modes 1/2: "Select Cancel Confirm") gets "  #P073Mod Settings" appended
(`fe10_filemenu_help`, gamemenu.cpp): `#P073` is the Wii Remote Minus cell of `window/icon.cms`
(row 0x60.. = sideways remote; `#P063` = 2, `#P062` = 1), so the game draws the glyph itself and
the button-icons mod shows it as View/Share/−. Other controller types (GameCube) have no Minus
and get no hint. `fe10_filemenu_active()` (same file) = `lbl_804CB934 != NULL` and help mode 1/2.
While it is active the game does not see Minus. Minus opens the menu only when it is released
again or held 10 frames alone, so pressing Select as the first half of Select+Start does not
open and then immediately close the menu.

The map menu entry uses the Rewind mechanism (REWIND.md "Map menu entry"): a copy of End's
vtable with name/help/state/select replaced; `rewind_ui.cpp` builds four lists, all with
Mod Settings before End, with and without Rewind and Checkpoints, and switches `lbl_804CB160[0]` with the rewind
setting. Select returns 1|4 (close + the game's select sound); the mod menu opens on the next
frame and the map is back at the free cursor when it closes.

## Select+Start hold (input.cpp)

Any binding of the Menu action with more than one input (default `pad.menu = guide, back+start`)
is a *hold* binding; single bindings (F1, guide) toggle at once as before.

- `evaluate()` (every SDL event) notes when the whole chord becomes held; `chordTick()` (every
  frame in `fe10_input_frame`) toggles the menu once it has been held `input.menu_hold` ms
  (default 500; in fast-forward runs `menu_hold * 60 / 1000` frames). One toggle per hold.
- The game never sees the chord buttons: `chordBlocked()` masks every action bound to a chord
  input in `fe10_input_port_buttons` (a) from the moment the whole chord is held until all its
  buttons are up again (latch) and (b) during a grace time of 150 ms (8 frames when fast) after
  one of them goes down, so Select pressed a moment before Start is not a Minus press. After the
  grace time a single Select or Start reaches the game normally (slightly late).
- While the menu is open the game gets no input, and after it closes nothing until every button
  that was held is released (the Cancel/Confirm that closed it never reaches the game).

## Look (gamemenu.cpp)

Everything is the game's own art, looked up as texture-pack keys first
(`fe10_mods_find_texture`, mods.cpp: enabled mods by priority, honouring the texture category
switches and F2), so the HD pack's 4x images are used:

| piece | source |
|---|---|
| window | `window/always/always.cms` image 4 (120x32 RGB5A3: ornament + corners; mirrored for the bottom; split at x 20/30/89/99 so the straight double line stretches and the centre piece keeps its size), image 5 (8x8 side edge), image 6 (112x8 IA4 dark fill, plus a dark base for bright backgrounds) |
| selected row | image 35 (40x24 I8 highlight bar, mirrored right half) |
| pointer | `window/route.tpl` image 19 (the gauntlet, 40x40, bobbing) |
| text | `Fonts/system.cms` read through the disc layer, so the sharp-font mod's file is used when it is on; glyph sheets HD when available. UTF-8 is mapped to the game's cp1252 codes |
| button hints | `window/icon.cms` image 0, Wii Remote row (CI8; key includes the palette hash), so the button-icons mod's Xbox/PlayStation/Switch glyphs show |
| sounds | `soundSfxStart(name)`: SFX_SYS_WINDOW_OPEN1 / _CLOSE1, _CURSOR_WINDOW_MOVE1, _SELECT1, _CANCEL1, _MISS1 (names copied into game memory) |

Textures are uploaded with `aurora_imgui_add_texture` and drawn on ImGui's foreground draw list;
they reload when a texture/mod switch changes. Sizes are in game pixels: 1 unit = picture
height / 448, the panel is at most 520 x 420 units, centred, so it fits 4:3 and 16:9.

## Pages and navigation

Main page: Graphics ("Shader progress bar", `[graphics] shader_progress`: a bar in the bottom
right corner while shader pipelines compile, on by default), Audio (launcher builds), Textures, Mods (also "Battle models on map", key still `[map]
battle_models_on_map`), Speed, Rewind and Checkpoints, Controls (with Button Bindings), Game Rules, Updates (search and install, [UPDATE.md](UPDATE.md)), Saves (export / import, [SAVE_TRANSFER.md](SAVE_TRANSFER.md); not on iOS), Touch (iOS / when touch is on), Advanced View. Each page
is a list of rows (`fe10/gamemenu.h`: Section, Toggle, Choice, Action, Info, Binding) built every
frame by the file that owns the setting (`fe10_rows_*` in mods.cpp, input.cpp, touch.cpp,
rewind_ui.cpp), so values are always current. Up/Down select (with repeat), Left/Right change a
value, Confirm toggles/steps/enters, Cancel goes back / closes. The selected row's help text and
the button hints sit at the bottom. Mouse: hovering selects (a resting pointer does not), click
activates, clicks on the left/right half of a value step it, wheel moves the selection, right
click = Cancel; the gauntlet stays the mouse pointer.

Button Bindings lists the controls with their inputs, Confirm opens "Change Control" (remove, add,
default; [INPUT.md](INPUT.md), "Keyboard layout and changing controls"), "Reset all controls" asks
once more. Restart notes appear as orange rows.

## Rework (2026-12-20)

| Page | Change |
|---|---|
| all | Opening or leaving a page no longer skips a frame: `drawAndHandle` used to return after the input that changed the page ("drawn next frame"), so the dark backdrop and window vanished for one frame (visible flicker). Now the new page is drawn in the same frame (`redraw`, input off). `FE10_TRACE_MENU=1` logs "frame N without the menu (flicker)": 8 page changes gave 8 such frames before, 0 now. The help area has three lines (was two, longer texts were cut). |
| Textures | **Load HD Textures**: the system folder dialog (`modtools.cpp`: osascript "choose folder" / `winfolder.h`: IFileOpenDialog, a path can be typed / desktop portal), the chosen folder is used in place as mod `hd-folder` (`[textures] hd_folder`, priority 5): a Dolphin pack (`tex1_*`, any subfolders) or a mod-style `textures/` folder; nothing is copied. It is checked for `tex1_*.png/.dds` first; "Remove HD textures folder" forgets it. Texture-only mods of the mods folder (the HD pack) are listed here as toggles. **Sharp fonts** (Off / variants, restart) and **Button icons** moved here from Mods. |
| Mods | Battle models: none installed: only **Generate Battle Models**; installed: **Battle Models** On / Off (`map.battle_models_on_map`, the same switch as on the Graphics page; On also turns the mod on) and **Regenerate Battle Models**. The generator: `tools/mods/build_battle_models.py` runs in the background with Python 3 (`modtools.cpp`, progress in the row, log `<user dir>/battle_models.log`), result = the approved final state (bmreview README), restart to use. |
| Mods (2026-12-22) | A mod with `videos/` is listed here with everything about the movies below it: **Movie language** and **Subtitles** ([HD_MOVIES.md](HD_MOVIES.md)). Its On / Off also works in the middle of a movie. |
| Mods (2026-12-22) | **Generate HD Pack** (**Regenerate HD Pack** once all of it is there) and **Set Mod Folder** (both were "Build Mods from Disc..."): the choices of the first-start page, one window each (`modbuild.cpp`, [RELEASE.md](RELEASE.md)); a new HD pack is used after a restart, new movies at once. |
| Mods (2026-12-22) | **Import HD Movies from Blu-ray**: takes a folder of its own (`mods.movies_folder`) and leaves the HD texture folder alone. Only there while some of the ten movies are missing in `hd-movies/videos`; without any movies it stands alone, without **Movie language** and **Subtitles**. |
| Speed | "EXP and level-up" renamed **EXP and level-up animation**. Turbo button default **Toggle**. |
| Text and Battles | **Danger zone** + colour moved here from Map; the help names the in-game button (Wii B tapped alone: the bound controller button and key, default Y / Triangle and V). |
| Speed, Mods (2026-12-23) | The pages Text and Battles and Map are gone. **Instant text** and **Auto-advance** are on Speed; **Danger zone**, **Danger zone colour**, **Hidden items** and **Always find treasure** are on Mods, and so are **Battle models on map** (now a single row there, with Generate / Regenerate below it) and **Portraits in base menus** from Graphics (was "Portraits in base unit panels"); the danger zone rows are the last ones of the page. The settings keys are the same. The notes under Auto-advance and EXP and level-up animation are gone, the turbo inputs are named in the help text of **Turbo button**. Main page: **Controls** right after Rewind, **Updates** after Game Rules. |
| all (2026-12-23) | No name, value or help text is cut off any more. Shorter names: **Item and skill icons**, **Text labels** (Textures), **Unlock Hard mode** (Game Rules), **Mouse control** (Controls); the save slots say "+ Battle" (the turn is in the help text). Button Bindings shows the first key, the first button and the number of the others ("X, A / Cross +4") when the list is too long, the help text has all. Check: `FE10_TRACE_MENU=1` logs "cut [page] ..." for each text that does not fit and "0 texts do not fit". |
| Textures, Mods, Speed (2026-12-23) | **Load HD Textures** and **Remove HD textures folder** are gone from Textures: **Mods > Set Mod Folder** chooses and removes the folder (also one chosen on Textures before). The On / Off row of each HD texture pack is on Mods now, with the same `[mods]` key; Textures says so when no pack is on. **A changes enemy speed** is gone from Speed together with its function and its "Enemy phase Nx" badge; an old `speed.enemy_button = on` does nothing. |
| Rewind and Checkpoints (2026-12-24) | The page Rewind also holds the checkpoints ([CHECKPOINTS.md](CHECKPOINTS.md)). Options show only while their switch is on; "Random numbers" is one of the Rewind options and stands above Checkpoints. |
| Speed, Mods, Graphics (2026-12-25, this fork) | **Units on the map**, **Battle animations** and **Skip read dialogue** are on Speed, **Add texture pack** is on Mods, **Shader progress bar** is on Graphics. Upstream has no rows for them. Button Bindings keeps the two columns of the launcher; there is no page "Change Control". |
| Rewind | RNG afterwards default **Keep** (`rewind.rng = same`). |
| Game Rules | Level-ups "Random" renamed **Random (original)**. |

Battle model generator (`tools/mods/build_battle_models.py --files DISC --mods MODS`): all map
models from `battle_retarget.py` in N parallel parts (CPU count - 1), then the Black Knight
(`battle_retarget_bk.py`, `BM_RARM_DOWN=0.5`, line `ja*<size x REVIEW 1.1>^1.9`) and Sanaki
(`battle_retarget_r1.py`) over them; old motions kept as `motions.bak_regen`. Check 2026-12-20:
5.5 min on 10 cores, 200 models, every file and `units.txt` identical to the installed motions of
the Mac app (2026-12-19 sync). The game finds the source folder by `FE10_SOURCE_DIR` (env, then
`[mods] source_dir`, then the checkout it was built from, then parent folders of the executable).
Tests: `FE10_BMGEN_ONLY=a,b` limits a run, `FE10_SET_AT="F:textures.hd_folder=PATH"` loads a
folder like the dialog.

## Tests (2026-11-22, windowed, HD pack + sharp font, `FAST=0`)

Screenshots: `../private/modmenu_controller/`.

| Test | Result |
|---|---|
| title file menu (prologue_pp1, `P` twice) | help bar "⊖ Mod Settings" drawn by the game (01) |
| key M (now 3) in the file menu | menu opens, pages Graphics / Controls / Bindings navigated by arrow keys + Return / Escape (02-05) |
| virtual Xbox pad (`FE10_VPAD=xbox`): View+Menu held 40 frames in the file menu | opens (no Minus open/close flicker); bindings page: Confirm, pad press R-stick -> `pad.wii_b = rightstick` saved (06) |
| map menu (prologue map) | "Mod Settings" listed; with rewind on: Battle Save, Rewind (grey), Mod Settings, End (10, 11) |
| map menu entry -> Map page -> Danger zone On -> close | `map.danger_zone = on`, map back at the free cursor with the danger zone drawn, map menu opens again (12-14) |
| Select+Start held on the map | opens; Speed page Turbo 3x -> 4x saved; held again: closes; the map shows no Conditions screen (+ did not leak) (20-22) |
| plain Start tap afterwards | Conditions screen opens as usual (23) |
| Select+Start held during the intro movie | menu over the movie; after closing the movie keeps playing (30, 31); control run: a plain Start tap at the same frame skips to the title (32) |
| `FE10_ASPECT=4:3` | panel fits, value column sized to the page (40) |

Test inputs: `FE10_INPUT_SIM` (keys set the state directly; capture in the bindings page sees them), `FE10_VPAD`/`FE10_VPAD_PRESS` (real SDL gamepad
events), `FE10_TRACE_MENU=1` (page/row changes), `FE10_MENU_PAGE=<title>` (open on a page),
`FE10_MENU=1` (open at start).

## Open points

- Mouse use of the new menu was checked only by code review (hover/click/wheel); no automated
  mouse test.
- Base / preparation menus have no "Mod Settings" entry (Select+Start works there).
- The help text area holds three lines; longer help texts are cut.
- The game's own Options screen (map menu > Options) is unchanged; mod settings are not merged
  into it.
