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
| title file menu (and the chapter-end save menus) | the game's help bar shows "⊖ Mod Settings"; **Minus** (pad Select, key M) opens the menu |
| map menu (player phase) | entry **Mod Settings** between Battle Save / Rewind and End |

The game's file menu has six fixed entries filling the screen (Resume Chapter … Extras, six
window slots in its 0x4F0-byte state at `lbl_804CB934`) and the US version has no options menu on
the title, so a seventh row was not practical. Instead the help bar text that
`rF fn_80194840` builds (modes 1/2: "Select Cancel Confirm") gets "  #P073Mod Settings" appended
(`fe10_filemenu_help`, gamemenu.cpp): `#P073` is the Wii Remote Minus cell of `window/icon.cms`
(row 0x60.. = sideways remote; `#P063` = 2, `#P062` = 1), so the game draws the glyph itself and
the button-icons mod shows it as View/Share/−. Other controller types (GameCube) have no Minus
and get no hint. `fe10_filemenu_active()` (same file) = `lbl_804CB934 != NULL` and help mode 1/2.
While it is active the game does not see Minus. Minus opens the menu only when it is released
again or held 10 frames alone, so pressing Select as the first half of Select+Start does not
open and then immediately close the menu.

The map menu entry uses the Rewind mechanism (REWIND.md "Map menu entry"): a copy of End's
vtable with name/help/state/select replaced; `rewind_ui.cpp` now builds two lists, both with
Mod Settings before End, one also with Rewind, and switches `lbl_804CB160[0]` with the rewind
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
| sounds | `fn_80253EE4(name)`: SFX_SYS_WINDOW_OPEN1 / _CLOSE1, _CURSOR_WINDOW_MOVE1, _SELECT1, _CANCEL1, _MISS1 (names copied into game memory) |

Textures are uploaded with `aurora_imgui_add_texture` and drawn on ImGui's foreground draw list;
they reload when a texture/mod switch changes. Sizes are in game pixels: 1 unit = picture
height / 448, the panel is at most 520 x 420 units, centred, so it fits 4:3 and 16:9.

## Pages and navigation

Main page: Graphics (also "Battle models on the map", key still `[map]
battle_models_on_map`; "Shader progress bar", `[graphics] shader_progress`, a bar in the bottom
right corner while shader pipelines compile, on by default), Textures, Mods, Speed, Text and Battles, Map, Rewind, Game Rules, Controls (with Button Bindings), Saves (export / import, [SAVE_TRANSFER.md](SAVE_TRANSFER.md); not on iOS), Touch (iOS / when touch is on), Advanced View. Each page
is a list of rows (`fe10/gamemenu.h`: Section, Toggle, Choice, Action, Info, Binding) built every
frame by the file that owns the setting (`fe10_rows_*` in mods.cpp, input.cpp, touch.cpp,
rewind_ui.cpp), so values are always current. Up/Down select (with repeat), Left/Right change a
value, Confirm toggles/steps/enters, Cancel goes back / closes. The selected row's help text and
the button hints sit at the bottom. Mouse: hovering selects (a resting pointer does not), click
activates, clicks on the left/right half of a value step it, wheel moves the selection, right
click = Cancel; the gauntlet stays the mouse pointer.

Button Bindings: Left/Right picks the keyboard or controller column, Confirm waits for the next
key or button (Esc or 6 s cancels), "Reset all bindings". Restart notes appear as orange rows.

## Tests (2026-11-22, windowed, HD pack + sharp font, `FAST=0`)

Screenshots: `../private/modmenu_controller/`.

| Test | Result |
|---|---|
| title file menu (prologue_pp1, `P` twice) | help bar "⊖ Mod Settings" drawn by the game (01) |
| key M in the file menu | menu opens, pages Graphics / Controls / Bindings navigated by arrow keys + Return / Escape (02-05) |
| virtual Xbox pad (`FE10_VPAD=xbox`): View+Menu held 40 frames in the file menu | opens (no Minus open/close flicker); bindings page: Confirm, pad press R-stick -> `pad.wii_b = rightstick` saved (06) |
| map menu (prologue map) | "Mod Settings" listed; with rewind on: Battle Save, Rewind (grey), Mod Settings, End (10, 11) |
| map menu entry -> Map page -> Danger zone On -> close | `map.danger_zone = on`, map back at the free cursor with the danger zone drawn, map menu opens again (12-14) |
| Select+Start held on the map | opens; Speed page Turbo 3x -> 4x saved; held again: closes; the map shows no Conditions screen (+ did not leak) (20-22) |
| plain Start tap afterwards | Conditions screen opens as usual (23) |
| Select+Start held during the intro movie | menu over the movie; after closing the movie keeps playing (30, 31); control run: a plain Start tap at the same frame skips to the title (32) |
| `FE10_ASPECT=4:3` | panel fits, value column sized to the page (40) |

Test inputs: `FE10_INPUT_SIM` (keys set the state directly, so key *capture* in the bindings page
can only be tested with the virtual pad), `FE10_VPAD`/`FE10_VPAD_PRESS` (real SDL gamepad
events), `FE10_TRACE_MENU=1` (page/row changes), `FE10_MENU_PAGE=<title>` (open on a page),
`FE10_MENU=1` (open at start).

## Open points

- Mouse use of the new menu was checked only by code review (hover/click/wheel); no automated
  mouse test.
- Base / preparation menus have no "Mod Settings" entry (Select+Start works there).
- The help text area holds two lines; longer help texts are cut.
- The game's own Options screen (map menu > Options) is unchanged; mod settings are not merged
  into it.
