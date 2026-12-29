# Input layer (item 6)

Goal (plans/mod_menu_features.md 11, 13, 14, 12): touch, controllers (Xbox, PlayStation, MFi)
and mouse/keyboard all drive one shared set of game buttons, freely rebindable, plus gestures
and a virtual gamepad later. Design only; nothing here is built yet.

## What the game reads

FE10 plays with the Wii Remote held sideways, the Remote + Nunchuk, the Classic Controller or a
GameCube controller. The port forwards `KPADRead` (`fe10_KPADRead`, gx_aurora.cpp) and `PADRead`
(`fe10_PADRead`) to Aurora, which fills them from its own input system. So the game only ever
sees Wii/GC button masks; everything below happens in the port.

## What Aurora already provides (deps/aurora, include/aurora/input.hpp, pad.hpp, wpad.hpp)

- **Router with layers**: sources (keyboard, mouse, each touch contact, each controller) emit
  events; layers registered by priority (`kGameLayerPriority` 0, RmlUi 100, ImGui 200) consume
  or pass them on, and a layer can capture a source. Press/release pairs stay consistent when
  a layer takes over (the lower layer gets `Cancelled`).
- **Profiles and bindings**: per keyboard port and per controller (matched by GUID/serial),
  `set_binding`, `rebind` with `capture_next` ("press a button"), conflict policy, defaults,
  JSON persistence (`load_profiles` / `save_profiles`).
- **WPAD channel providers** (`wpad::set_channel_provider`): a port can feed a Wii Remote channel
  (core buttons, pointer, Nunchuk/Classic) from any source.
- SDL3 gamepads: Xbox, PlayStation, Switch Pro and MFi controllers (iOS via GameController).

## Plan

1. **One logical action set** = the sideways-remote/Classic buttons the game knows (A, B, 1, 2,
   +, −, D-pad, plus Nunchuk stick/Z/C where a menu uses them). Every source maps onto
   these actions; the game layer converts them to the KPAD mask once per frame. This is the
   "shared mapping": rebinding happens per source in Aurora's profiles, the game side never
   changes.
2. **Layers** (highest first):
   - Mod menu (ImGui, 200): when `fe10_mods_menu_open()`, capture keyboard/controller/touch
     so the game gets nothing (fixes the current gap that the game still reacts under the menu).
   - Touch gestures (150): tap = move cursor to the tile/menu item + A, swipe = D-pad/scroll,
     two-finger tap = B, pinch = map zoom (needs the camera hook, later). Needs a screen → map
     tile transform from the game's camera (lead: map draw code in rL/rQ, MOD_HOOKS.md grid).
   - Virtual gamepad (140, item 12): on-screen buttons as their own touch source; size and
     position stored in settings.ini `[touch]`.
   - Game (0): keyboard defaults (arrows/WASD = D-pad, Enter/Space = A, Esc/Backspace = B,
     Tab = 1 (map menu), Q/E = L/R pages, F5 = +, mouse click = move cursor + A, right click = B,
     wheel = page). Controller defaults: south face = A, east = B, west = 1, north = 2,
     shoulders = paging, Start = +, Back = −.
3. **Turbo button** (item 5) is a port action, not a game button: held/toggled in the game layer,
   it sets the frame multiplier (MOD_HOOKS.md, item 5/6).
4. **Settings**: Aurora's profile JSON for bindings (lives next to settings.ini), the rest
   (`[input] turbo_mode = hold|toggle`, gesture switches) in settings.ini; the mod menu gets an
   "Eingabe" page with Aurora's `capture_next` rebinding.

Independent of game progress: steps 1, 2 (menu capture, keyboard/controller defaults, virtual
gamepad) and 4 can be built now; touch-to-tile and pinch need the map camera.

## Desktop controls

| Action | Keyboard | Gamepad |
|---|---|---|
| Move launcher focus | Up/Down | D-pad Up/Down or left stick |
| Select in the launcher | Enter or Space | Confirm, usually Xbox A, PlayStation Cross or Switch A |
| Go back in the launcher | Escape | Cancel, usually Xbox B, PlayStation Circle or Switch B |
| Adjust launcher values | Left/Right | D-pad Left/Right |
| Switch Settings tabs | Tab / Shift+Tab | Right / left shoulder |
| Move the cursor in game | WASD (arrows move the camera on the map) | D-pad or left stick |
| Confirm / cancel in game | X, Space or Enter / Z, Escape or Backspace | Confirm / Cancel |
| Open Mod Settings | F1 | Guide, or hold Select+Start for half a second |
| Switch windowed / fullscreen during play | F11 | |

Mouse users can click launcher rows, tabs and adjustment arrows. Back does nothing
on Home. Leaving Settings with unsaved changes asks **Discard** or **Keep editing**
first. Values stop at both ends of their range; only two-state options wrap.
The table shows default game bindings. See the controller screen
below for device-specific bindings and on-screen prompts.

## Desktop controller setup

The RmlUi launcher's **Settings → Controls** tab holds the input options of the in-game
Controls page (custom bindings, mouse pointing, cursor follows mouse, gauntlet pointer,
direction layout, Nintendo labels), saved with the other tabs. Its **Controllers and bindings**
row opens a screen whose changes apply at once. The controllers are listed first: automatic
assignment uses the first connected SDL gamepad, and **Assign to Port 1** keeps the shown one
across sessions. An explicitly assigned pad can disconnect and reconnect without a different
pad taking its place.

Below, each game action has a keyboard and mouse binding and a controller binding. Left and
Right pick the column; without a controller only the keyboard column is shown. Selecting a row
offers **Replace**, **Add alternative** and **Reset to default**, then listens for a key, mouse
button or wheel step (keyboard column) or for a button, stick or trigger on the shown
controller. Esc or **Cancel** stops listening (also the East button while listening for a key),
and it stops by itself after eight seconds. If another action already uses the input, **Swap**
gives that action the bindings being replaced (**Move** when nothing is replaced: it only loses
the input), and **Keep both** leaves it alone. Controller changes go to the shared set, which
every controller follows. **Customize for this controller** gives the device its own bindings:
later changes apply to it only, the other actions keep following the shared set, and rows that
differ are marked `*`. **Use shared bindings** returns the device to the shared set, including
alternatives and chords. **Reset all bindings** asks first, then restores every default.

The launcher's navigation has its own controls, and its prompts follow the most recently used
controller or keyboard and mouse. SDL supplies the physical button labels, with PlayStation
shapes and Switch or Xbox lettering. The existing `input.pad_labels` setting also governs
Nintendo face-button orientation in the launcher.

The desktop game reads the selection from `[input] port1` in `settings.ini`. A blank selection
uses automatic assignment. Entries under `[controller]` are keyed by SDL GUID and serial
number when available, or by GUID and SDL device path. A device with neither a serial number
nor a path shares a profile with devices reporting the same GUID. A changed path on a
controller without a serial number can require a new assignment. A missing or empty
per-device entry inherits `[input] pad.<action>`. A device is customized when
`[controller] <profile>.customized = on` or it has an entry of its own, so entries written by
earlier builds still apply. Recording a binding turns the port's **Custom bindings** input
layer on if it was off, and says so; assigning a controller does not.

On 2026-12-14, the launcher tests passed on macOS ARM64 with SDL virtual Xbox,
PlayStation and Switch controllers. They cover glyph selection, assignment, reconnection,
per-device button and axis bindings, and rollback after a settings write error. A Metal
preview test navigated the controller screen with a virtual Xbox pad and remapped the game
menu to X. In an offscreen RFEE01 Rev 0 game session, pressing X opened the menu with the
saved override. The same replay with shared bindings kept the menu closed. The Windows
package and physical controllers still need verification.

## Implementation (2026-11-16, `port/rvl-extra/input.cpp`)

Built: steps 1, 2 (menu capture, keyboard/controller/mouse defaults, touch), 3 (turbo) and 4.
Not via Aurora's layers/profiles: the port keeps its own small binding table, because FE10 needs
the sideways remote (Aurora's defaults map the arrow keys onto the remote's own UP/DOWN, which the
game reads rotated) and the bindings belong in settings.ini next to the other switches.

- Actions (`FE10_ACT_*`, fe10/input.h): up/down/left/right (screen), confirm (Wii 2), cancel
  (Wii 1), Wii A, Wii B, +, -, turbo, menu, texture flip, fullscreen. The screens call
  the first two "Confirm" and "Cancel", with the Wii button as a hint; the others keep their Wii
  names until their roles are checked in play.
- `settings.ini [input]`: `key.<action>` (SDL scancode names, `Mouse Left/Right/Middle`,
  `Wheel Up/Down`; the comma and semicolon keys are written `Comma`, `Semicolon`, `Keypad Comma`),
  `pad.<action>` (`south east west north back guide start leftstick rightstick
  leftshoulder rightshoulder dpup dpdown dpleft dpright misc1 paddle1-4 touchpad`, axes
  `leftx+ leftx- lefty+ lefty- rightx+ ... lefttrigger righttrigger`, chord `back+start`),
  comma-separated alternatives. `dpad = sideways|upright`, `layer = on|off` (off = Aurora's
  mapping as before).
- Hint line of the game-style menu (Select / Change / Back / Confirm): `fe10_input_hint` gives the
  first binding of the action on the device used last, keyboard at the start (a key before a mouse
  button), a controller after a press on it, with the names of its make (Xbox, PlayStation,
  Nintendo). gamemenu.cpp draws the caps itself, so no mod is needed. Touch keeps the Wii cells.
- Nintendo controllers by label (`[input] pad_labels = label`, default; menu "Controls"):
  on gamepad added, `SDL_GetGamepadButtonLabel` gives each face position its letter; a button
  labelled A/B/X/Y then counts as the Xbox position of that letter (Switch Pro: A on the right =
  "south" = confirm, B at the bottom = cancel). PlayStation labels are left alone. Bindings,
  rebinding capture and ImGui navigation all see the remapped button. `position` = raw SDL
  positions. Test: `FE10_VPAD=switch|xbox|ps` attaches an SDL virtual gamepad with that
  controller's USB ids (also inits SDL's gamepad subsystem, which Aurora skips offscreen),
  `FE10_VPAD_PRESS="F:POS[:N];..."` holds a physical position; `FE10_TRACE_PADEV=1` prints pad
  SDL events. Verified on the prologue map: virtual Switch "east" (A) selects Micaiah, "south"
  (B) and virtual Xbox "east" (B) do not.
- Keyboard and mouse defaults: see "Keyboard layout and changing controls" below.
  Controller (Xbox names): stick/d-pad = directions, A = confirm, B = cancel, X = Wii A,
  Y = Wii B, Menu = +, View = -, RB = turbo, LB = rewind, right stick = map camera, R3 = camera mode, LT = unit status, Xbox button or View+Menu held 0.5 s = mod menu (chord buttons never reach the game,
  [MOD_MENU.md](MOD_MENU.md)).
- **Map shortcuts** (free map cursor only, hook in rC2 inputDispatchForNode): `Next unit` (RT, key C;
  action `next_unit`) feeds the game's own B+2 jump to the next unit that has not moved (game
  pad bit 0x1000, armyNextActionableUnit). Wii B alone (Y, key V) does nothing on the map in the original
  (it is the modifier of B+2 next unit, B+1 status, B+d-pad); a tap of it with no other game
  button joining toggles the mod menu's danger zone (`map.danger_zone`, saved, mark/unmark
  sound, badge "Danger zone on/off"). Y+A still works as before. Test:
  `FE10_VPAD=xbox FE10_VPAD_PRESS="3000:righttrigger:6;3600:north:8"` from prologue_pp1.
  Wii->game pad bits on the free cursor: 2 -> 0x400, 1 -> 0x800, A -> 0x10 (map menu),
  + -> 0x4000, - -> 0x100, B+2 -> 0x1000, B+1 -> 0x2000, B+d-pad -> 0x2000000, Home -> 0x10000.
- **Map camera** (2026-12-20): the original turns and tilts the map camera with the pad's second
  stick: B + d-pad on the sideways remote (rJ nunchukControllerRead writes pad axis[2]/[3]), the right stick
  on the Classic Controller; B + A (raw 0x40) switches the camera mode. Camera updates rH
  todayCameraPadControl (smooth) / gameCameraPadControl (45-degree snaps with sounds). Port actions `cam_left
  cam_right cam_up cam_down cam_mode` (controller right stick / R3, keys J L I K / Q) are written
  into axis[2]/[3] and raw 0x40 at the end of both remote readers (`PORT_CAMERA`,
  fe10_input_camera): analogue on a stick, no Wii B needed, so Y + direction (V + WASD) still
  works as before and the Y tap (danger zone) is not triggered. Test: `FE10_VPAD=xbox
  FE10_VPAD_PRESS="3000:rightx+:30;3300:rightx-:30;3800:righty+:80;4100:rightstick:6"` from
  prologue_pp1 (map ~2700).
- **Unit status in one press** (2026-12-20): action `status` (LT, key E) holds the game's own
  Wii B + 1 (status of the unit under the map cursor, friend or enemy; Help in menus that offer
  B + 1). The map help bar (rF controlHelpLineBuild) then shows the trigger cell `#P048` (Classic ZL,
  drawn as LT / L2 / ZL by the button-icons mod) in place of "B + 1" while `pad.status` is
  `lefttrigger` (fe10_input_status_glyph). Test: `FE10_VPAD_PRESS="3000:lefttrigger:8"` from
  prologue_pp1 -> Micaiah's status screen.
- With the layer on, `fe10_KPADRead` clears Aurora's button bits and ORs the port mask into
  channel 0; `fe10_PADRead` reports no GameCube pads (Aurora would present every controller as
  one too). `fe10_WPADProbe` reports a connected remote.
- Rebinding: see "Keyboard layout and changing controls" below.
- Binding model (2026-12-21, `fe10::input::Bindings`, `port/include/fe10/bindings.hpp`,
  `port/rvl-extra/bindings.cpp`): the launcher's Controllers screen and the game's Controls
  pages read the binding lists and compute their changes through it. It reads `settings.ini`
  and returns the entries to write; it never reads devices or saves the file. Both screens
  follow one capture rule: the shared `key.<action>` / `pad.<action>`, or the controller's own
  entry while it is customized (the launcher's edited device, the game's Port 1 pad). Row reset
  on a customized controller clears its entry; Reset all restores every shared default and ends
  that controller's customization. An action left without a binding is stored as `none`,
  because an empty per-controller value inherits the shared one. `fe10::input::Rebinding` holds
  the steps (choose, listen, conflict) for both screens. While the game listens, and until the
  captured input is released, no menu action fires. The source is built into `fe10_gfx` and into the launcher
  executables, not into `fe10_ui`, which the game links as well.
- A key whose SDL name contains a comma (",") is stored under a name of its own (`Comma`,
  `Semicolon`, `Keypad Comma`), because `settings.ini` separates the inputs of a line by commas.
- Touch (touch.cpp, from the iOS branch): virtual pad, drag = direction, tap = confirm
  (`[touch] tap`), two-finger tap = cancel; page "Touch" (overlay auto/on/off, opacity).
  Pinch zoom and tap-to-tile need the map camera transform (for the mouse: see "Mouse" below).
- Test hook `FE10_INPUT_SIM="F:NAME[:N];..."` holds a binding-syntax input from frame F for N
  frames (e.g. `1500:south;1700:Space;100:Tab:5000`). Verified: controller A / Space drive
  the title screen into the file menu; Tab turbo.

Still open: pinch zoom, haptics (item 15), virtual gamepad layout editor (item 12), tap on a
map tile for touch (the mouse code below has the transform).

## Keyboard layout and changing controls (2026-12-22)

The same layout as the Path of Radiance port. `kActs` in input.cpp is the table.

| Keys | Control | Wii Remote (sideways) |
|---|---|---|
| W A S D | cursor, menus | d-pad |
| X, Space, Return, Keypad Enter, left click | confirm | 2 |
| Z, Backspace, Escape, right click | back | 1 |
| arrow keys | map camera; directions everywhere else | |
| C | next unit | B + 2 |
| E | unit status, help | B + 1 |
| M | map menu | A |
| V | danger zone (tapped alone) | B |
| P | conditions on the map, skip | + |
| 3 | mod menu in the file menu | - |
| Q | camera mode | B + A |
| J L I K | turn / tilt the camera | B + d-pad |
| R / Tab / F1 / F2 / F11 | rewind / turbo / mod menu / HD textures on/off / fullscreen | |
| F5 / F9 | save a checkpoint / load the newest ([CHECKPOINTS.md](CHECKPOINTS.md)); no controller button by default | |

The mouse wheel is up/down as before, the controller defaults did not change.

The Wii Remote's Home button has no action (removed 2026-12-27): its menu belongs to the Wii and does
nothing here. A `key.home` or `pad.home` line in an older settings.ini is ignored.

- **Escape** is only Back. It also closes the Advanced View. Fullscreen: F11, on the Mac also Cmd+F and
  Cmd+Return, on Windows and Linux also Alt+Return. Return pressed with Cmd or Alt never confirms in the
  game, also when Cmd or Alt is let go first (key repeats are ignored, only a new press counts).
- **Camera keys** (`pan_up pan_down pan_left pan_right`): while the player moves the map cursor (free or
  for a move target) they move the camera target (GameData +0x93C/+0x940) by 0.22 tiles per frame,
  turned by the camera's yaw and kept on the map (`fe10_mouse_pan`, mouse.cpp). In menus, target choice
  and everywhere else they are the directions; one held from the map into a menu does nothing there until
  it is pressed again. The cursor stays where it is. The game gets the camera back when the cursor moves
  to another tile or the game moves the camera itself; a game button pressed while the cursor is
  outside the picture brings the view back to it. If the mouse placed the cursor last, the cursor
  follows the tile under the resting pointer. `[input] arrows = camera|cursor` ("Arrow keys (map)" on
  the Controls page): with `cursor` they are always the directions.
- **Changing controls**: Mod menu > Controls > Button Bindings lists every control with its keyboard and
  controller inputs, and the launcher's Controllers screen shows the same rows. Pick a cell, choose Replace or
  Add alternative and press the new key or button (Escape or 8 s cancel). If another control uses it, choose
  Swap / Move or Keep both. In the game "Reset all controls" asks once more (5 s). Keys are shown by the
  player's keyboard layout, settings.ini stores the position (SDL scancode names). The Advanced View has the
  same as a table. Unlike upstream, the last key of Confirm, Back, a direction or Mod menu is not protected:
  the launcher's own keys are fixed, so "Reset" there always works.
- **Settings from before** (no `[input] layout = 2`): if every key line is an old default, the keys become
  the new ones and the old file is kept as `settings.ini.old`; if one is the player's own, all keys stay
  as they were (missing lines get the old defaults) and Escape is added to Back if it is free.
  With `layout = 2`, a missing line means the default without the inputs other lines use, and an empty
  line or `none` means no input. "Keep both" therefore writes the other control's line too.
- Tests: `FE10_INPUT_SIM="2900:Right:60;3050:D:4"` from prologue_pp1 with `FE10_TRACE_MOUSE=1` (camera target,
  cursor, "camera keys from", "camera back to the cursor"). Capture works with `FE10_INPUT_SIM` too:
  `"2900:F1:4;2960:Return:4;3000:Return:4;3040:B:4"` with `FE10_MENU_PAGE="Button Bindings"` replaces the
  keys of Confirm by B.

## Game pad bits (2026-12-14)

The game's pad object (`lbl_804CB5B8`) does not keep the KPAD core bits. With the sideways flag
(`lbl_804CB5BC & 1`, set at pad init, `inputPadUpdate`) the reader `remoteControllerRead` / `nunchukControllerRead`
(`rJ/fn_8007C4B8.cpp`) remaps them, so a mask such as `0x800` in game code is not Wii A:

| Wii button | game bit | | Wii button | game bit |
|---|---|---|---|---|
| 2 | 0x400 | | A | 0x10 (B held: 0x40) |
| 1 | 0x800 | | + | 0x4000 |
| − | 0x100 | | HOME | 0x10000 |

Skips, read from the code, not tested in game:

- Event scene: `+` (`eventSkipProcSpawnOnInput` tests `0x4000`, unless `lbl_804CB700 & 0x84`), then `eventSkipCancelFlagSet`.
- Conversation: `messageSkipReadyUpdate` tests `0x800` (Wii 1).

## Mouse (2026-11-22, `port/rvl-extra/mouse.cpp`)

- **Map:** moving the mouse puts the map cursor on the tile under it; a left click puts it there
  and then presses the button bound to `Mouse Left` (default Confirm = Wii 2) one frame later,
  so selecting a unit, choosing the move target and attacking work by clicking. A click off
  the map (walls the cursor cannot enter, outside the playable area) is ignored. While the
  mouse placed the cursor the camera stays where it is (the game normally centres it on the
  cursor) and only slides when the cursor gets near the edge of the picture; the d-pad or stick
  hands the camera back to the game.
- **Map menus** (rK menu system: unit commands, map menu Unit/Guide/Options/Battle Save/End,
  item lists): hover selects the entry under the mouse, a click selects and confirms it, a
  click beside the entries is ignored. Right click stays Cancel.
- **Other menus (gauntlet chase):** most 2D screens (shops, forge, battle preparation lists such
  as Choose Units, item lists in the base) do not share a layout, but they all draw the menu
  gauntlet (rO `cursorArrowBounceDraw` / `cursorArrowDraw`) at the entry they point at; the file menu draws
  its orb marker (rF `fileMenuArrowDraw`, hooked as a gauntlet too). `fe10_mouse_hand` records each
  gauntlet per frame (2D position through the rJ matrix), `fe10_mouse_pad` then presses the
  d-pad one step at a time (3 frames held, then wait until the gauntlet stops sliding) until it
  points at the row under the mouse; row height and column width are learnt from its own steps.
  A click confirms once it is there. Several gauntlets on screen: the newest is the active one
  (a choice over a list); on its line, beside it, the chase goes left/right. A press that does
  not move the gauntlet (end of a list, a number prompt) stops the chase, swallows that click and
  turns later clicks into plain Confirm until the gauntlet moves. The title screen and dialogs
  without a gauntlet: a click is Confirm. Exception: the new-game difficulty window (rF
  `procRankSeleWinUpdate`) has its own hook: hover moves the frame to Easy / Normal / Hard, a click selects
  the choice under the mouse and then confirms it. Base menu, base submenus, Buy/Quit, the preparation
  menu are rK menus (above).
- **Target selection** (Attack, staves, Trade partner: an action picked, UnitCmdState
  `lbl_803CA870+0x0C` != 0 with the range flag 0x400): the cursor goes only onto tiles with a
  unit (map unit layer +0x0D); a click elsewhere does nothing, a click on the target confirms
  (forecast -> battle). Map selections run by rK `gridSelectorCursorUpdate` (MapSelProc) wrap the cursor
  update in `fe10_mouse_select(1/0)`: then only tiles in the candidate TileList `lbl_803E7320`
  (`recordListFindByPair`) count, hover elsewhere leaves the cursor, a click there is dropped. Map selections where the cursor hook does not run but the cursor is shown:
  `cycle()` presses the d-pad toward the clicked tile until the cursor is there.
- **Tutorial demonstrations and scripted scenes** (2026-12-13): while the game plays its own button
  presses (flags `lbl_804CB700` 0x20, set by TutPadActor `scriptPa`, and 0x800, set by
  `tutorialProcOpenIntroTalk`), it wipes the pad each frame. The mouse used to set the map cursor and menu rows
  directly, past that lock: in the prologue's first tutorial, moving the mouse led the scripted
  presses into the wrong menus and the game stopped. Now the mouse points at nothing during these
  scenes and a click is a plain Confirm, wiped like the pad's. The port's next-unit and danger-zone
  shortcuts (`inputDispatchForNode`) wait too. Checked with simulated mouse moves
  (`FE10_MOUSE_SIM`): same cursor path as without a mouse, the demonstration ends, and the mouse
  works again afterwards.
- **rI grid lists** (`unitListWindowDrawCursor`, focused widget: Support unit grid, other unit/item lists):
  `fe10_mouse_grid` maps the mouse to a cell (origin +0x1E/+0x20, cell v44() x +0x5E, columns
  +0x5C, top row +0x5A, count +0x70) and the game's own `gridCursorToCellScrolling` sets the cursor.
- **Direct pointing (2026-12-10, no d-pad walk, no jumping):** these screens set their cursor
  straight to the entry under the mouse (only when the mouse moved or clicked, so keys and pad
  keep working) and play the game's cursor sound; a click selects and then confirms:
  - Trade (rC2 `tradeScreenDraw`, slots `lbl_803CB4D0[2][7]`, enabled slots only, help panel updated).
  - Tabbed item lists, rI DRAWL `outfitScrollListDrawCursor/fn_801ED8FC/fn_801EE904/fn_801EF90C` (shop
    buy/sell, convoy, Items): `mouseList` reads the tab's cursor/top/count/visible rows, rows
    of 0x1C at the widget's +0x1E/+0x20; not while the list scrolls or a prompt is over it.
  - Choose Units / unit list (rF `unitListInputUpdate`, 9 rows of 32 at 0x28,0x68, cursor +0x62).
  - Options (rF `configMenuUpdate`, 9 rows of 32 at 22,96, cursor +0x48/top +0x42); a click on the
    values column (local x > 228) steps the value once to the right (`fe10_mouse_step_right`).
  - rK menus with several entries on one row (Items command menu 2 columns, Yes/No): the
    nearest entry column; centred Yes/No menus (rI `askWindowDrawCursor` reports
    `fe10_mouse_menu_centered`) by nearest x.
  - Confirm dialogs of rN `sysMessWinInput` ("Is it OK to save?"): Yes/No split at the middle
    between the two labels, located through the gauntlet drawn at the cursor
    (`fe10_mouse_hand_pos`); before, the gauntlet chase confirmed Yes when No was clicked.
  - File menu slot lists (rF `fileMenuUpdate` NAVL/NAVL39 and the two save NAVW, wrapped as
    `MSLOT`): 6 rows of 0x38 from y 0x3e; a slot the game would skip (empty on load) is not
    taken, a click there is dropped. The top-level file menu windows still use the chase.
  - rI unit/item grids (`unitListWindowDrawCursor` draw): the cell is found in the draw and set in the next
    input step `uiGridCursorMove` (`fe10_mouse_grid_defer/_take`), so the screen notices the move like
    a d-pad step (base Items/Skills/Award Exp unit panel follows the hover, a click picks that
    unit); grids without that input step get it from the draw two frames later (`_stale`).
  - Forge (rI `supportUnitRowDraw` type/material lists, input `shopListWindowMoveCursor`; tuning `forgeOptionWindowDrawCursor` with
    input `forgeEditorInput`: rows Mt/Hit/Crit/Wt, Color y 0x98, OK 0xc4, Return 0xe5, arrow clicks at
    x 0xb2/0xf2 step the value (`fe10_mouse_step`), a swatch click picks the colour).
  - Skill list (rI `eduUnitListDrawCursor` draw, input `eduUnitListMoveCursor`), base Info conversations (rS
    `conversationListDrawCursor`, input `conversationListMoveCursor`), top file menu windows (`NAVWW`, x 0x98, 0x38 apart),
    Library Terms list (rN `glossaryEntryListInput`, 9 rows of 0x1C at 0x18,0x78) and its tabs (hover = one
    d-pad press, `fe10_mouse_step_v`; a click on the list enters it).
  `fe10_mouse_rows[_at]` is the shared row hit test (2D space, optional rJ matrix).
  - New-game difficulty window (rF `procRankSeleWinUpdate` input, `fileMenuDrawRankPrompt` draw): three boxes 0x73
    apart from window x+0x55, y+0x5C; hover selects, a click confirms, a click elsewhere is
    ignored. Checked with `FE10_MOUSE_SIM` (hover Hard and Normal, click Hard and Normal).
- **Relation chart** (Library, rN `glossaryRelationUpdate`): the free chart cursor (+0x2A/+0x2C in chart
  space, screen = chart * zoom - scroll) goes under the mouse; a click there opens the unit.
- **Status screen and other pagers:** when no mouse handler is active, a click on the left/right
  edge of the picture (outer 8 %) presses d-pad left/right (page arrows) instead of Confirm.
- **Wheel:** one notch = one d-pad step up/down in lists, menus, the status screen (next unit);
  not while the map cursor is under player control.
- **Talk scenes on the map:** the cursor walk (`cycle()`) only runs with an action picked
  (UnitCmdState +0x0C), otherwise clicks are plain Confirm (advance the text).
- World map (between chapters): narration only, a click advances it.
- How: the map tile pass (rL `mapTerrainOverlayDraw`) draws each tile as a world-space quad
  `[x, x+1] x [y, y+1]` at the grid heights (`mapGridCornerHeightChecked` corners). `fe10_mouse_map_drawn`
  keeps the view matrix (`sharedCameraViewMtx`), `GXGetProjectionv` and `GXGetViewportv` of that pass;
  `fe10_mouse_cursor` (called from the cursor update rH `mapCursorUpdate`) projects all tile quads
  and takes the nearest one under the mouse, then sets the cursor target and position
  (GameData `+0x934/+0x938`, `+0x944/+0x948`). The camera target is GameData `+0x93C/+0x940`
  (height `+0x94C`), written by `mapCameraTargetSet` and followed by rH `cameraFocusIsOffTarget`;
  `fe10_mouse_cursor_after` restores it. Menus: rK `menuNodeUpdate` (menu main) asks
  `fe10_mouse_menu_local` for the mouse in 2D coordinates (608 x 448, rJ ortho; these menus
  are placed in frame buffer coordinates also in 16:9) relative to `MenuProc` x/y and hit-tests
  the entries (`ItemProc` x/y, row height `MenuDef` slot 0x5C, width `MenuProc` w).
  Window -> picture: Aurora's aspect fit (`AuroraGetRenderSize`), logical frame buffer from
  VI (`aurora::vi::configured_fb_size`, 608 x 448 here).
- **Pointer** (`pointer.cpp`): over the game window the system pointer is the gauntlet the game
  points at menu entries with (`window/route.tpl` image 19, 40x40 CMPR), mirrored to point to
  the upper left, 32 pt with a 2x image for Retina; hot spot at the fingertip. Source: the
  replacement PNG of an enabled texture mod (`tex1_40x40_475f6c20a69d2292_14.png`, the HD pack
  has it at 160x160), else the disc texture decoded in place. Over the open mod menu the system
  arrow. `[input] pointer = gauntlet|system`, switch in "Controls". Test:
  `FE10_POINTER_DUMP=file.png` writes the 2x image at frame 10.
- Settings: `[input] mouse = on|off` (off: left click is only the bound button, as before),
  `mouse_hover = on|off` (off: the cursor moves only on click). Mod menu page "Controls".
- Test hook `FE10_MOUSE_SIM="F:U,V[:c];..."`: from frame F the mouse is at picture position U,V
  (0..1), `:c` clicks. `FE10_TRACE_MOUSE=1` logs picks, menu hits and, every 20
  frames, the camera target and where the cursor tile lands on the picture. Checked from `prologue_pp1` (16:9, HD pack): hover onto the
  bandit, click Micaiah, click a free tile, hover/click Items and Wait in the command menu,
  click an empty tile, hover over all five map menu entries and both edges, click End.
  Gauntlet chase checked: title (click) -> file menu hover New Game, click Start Chapter
  (prologue_pp1); base_106 Base menu -> Shop -> Armory, hover Steel Sword, click Iron Sword, OK,
  click Quit (no purchase); nassaro prep menu -> Choose Units, hover a unit. Later: base Save ->
  slot -> "Is it OK to save?" Yes; prologue attack Edward -> bandit by clicks only; base
  Support grid; map Options value toggle; Micaiah/Edward trade.
