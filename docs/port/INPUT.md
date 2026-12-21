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
   +, −, Home, D-pad, plus Nunchuk stick/Z/C where a menu uses them). Every source maps onto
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
| Move in game | Arrows or WASD | D-pad or left stick |
| Confirm / cancel in game | Space or Enter / Escape or Backspace | Confirm / Cancel |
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
  (Wii 1), Wii A, Wii B, +, -, Home, turbo, menu, texture flip, fullscreen. The screens call
  the first two "Confirm" and "Cancel", with the Wii button as a hint; the others keep their Wii
  names until their roles are checked in play.
- `settings.ini [input]`: `key.<action>` (SDL scancode names, `Mouse Left/Right/Middle`,
  `Wheel Up/Down`), `pad.<action>` (`south east west north back guide start leftstick rightstick
  leftshoulder rightshoulder dpup dpdown dpleft dpright misc1 paddle1-4 touchpad`, axes
  `leftx+ leftx- lefty+ lefty- rightx+ ... lefttrigger righttrigger`, chord `back+start`),
  comma-separated alternatives. `dpad = sideways|upright`, `layer = on|off` (off = Aurora's
  mapping as before).
- Nintendo controllers by label (`[input] pad_labels = label`, default; menu "Controls"):
  on gamepad added, `SDL_GetGamepadButtonLabel` gives each face position its letter; a button
  labelled A/B/X/Y then counts as the Xbox position of that letter (Switch Pro: A on the right =
  "south" = confirm, B at the bottom = cancel). PlayStation labels are left alone. Bindings,
  rebinding capture and ImGui navigation all see the remapped button. `position` = raw SDL
  positions. Test: `FE10_VPAD=switch|xbox` attaches an SDL virtual gamepad with that
  controller's USB ids (also inits SDL's gamepad subsystem, which Aurora skips offscreen),
  `FE10_VPAD_PRESS="F:POS[:N];..."` holds a physical position; `FE10_TRACE_PADEV=1` prints pad
  SDL events. Verified on the prologue map: virtual Switch "east" (A) selects Micaiah, "south"
  (B) and virtual Xbox "east" (B) do not.
- Defaults: keyboard arrows/WASD, Space/Return/left click = confirm, Escape/Backspace/right
  click = cancel, Q = Wii A, E = Wii B, P = +, M = -, H = Home, Tab = turbo, F1 = menu,
  F2 = texture flip, F11 or Cmd+F/Cmd+Return = fullscreen, R = rewind (docs/port/REWIND.md),
  mouse wheel = up/down.
  Controller (Xbox names): stick/d-pad = directions, A = confirm, B = cancel, X = Wii A,
  Y = Wii B, Menu = +, View = -, RB = turbo, LB = rewind, Xbox button or View+Menu held 0.5 s = mod menu (chord buttons never reach the game,
  [MOD_MENU.md](MOD_MENU.md)).
- **Map shortcuts** (free map cursor only, hook in rC2 fn_80052B64): `Next unit` (RT, key N;
  action `next_unit`) feeds the game's own B+2 jump to the next unit that has not moved (game
  pad bit 0x1000, fn_80067880). Wii B alone (Y, key E) does nothing on the map in the original
  (it is the modifier of B+2 next unit, B+1 status, B+d-pad); a tap of it with no other game
  button joining toggles the mod menu's danger zone (`map.danger_zone`, saved, mark/unmark
  sound, badge "Danger zone on/off"). Y+A still works as before. Test:
  `FE10_VPAD=xbox FE10_VPAD_PRESS="3000:righttrigger:6;3600:north:8"` from prologue_pp1.
  Wii->game pad bits on the free cursor: 2 -> 0x400, 1 -> 0x800, A -> 0x10 (map menu),
  + -> 0x4000, - -> 0x100, B+2 -> 0x1000, B+1 -> 0x2000, B+d-pad -> 0x2000000, Home -> 0x10000.
- With the layer on, `fe10_KPADRead` clears Aurora's button bits and ORs the port mask into
  channel 0; `fe10_PADRead` reports no GameCube pads (Aurora would present every controller as
  one too). `fe10_WPADProbe` reports a connected remote.
- Rebinding: page "Controls" → "Button Bindings" (or the classic table), pick a cell, choose
  Replace or Add alternative, press the new key/button (Esc cancels, 8 s timeout), then Swap /
  Move or Keep both if another action uses it. "Default" resets a row in the classic table.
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
- Known limit: a binding is stored as its name list, so a key whose SDL name contains a comma
  (the "," key) does not survive `settings.ini`. Since the model, the game reads a capture
  back from `settings.ini` at once instead of keeping it in memory until the next start.
- Touch (touch.cpp, from the iOS branch): virtual pad, drag = direction, tap = confirm
  (`[touch] tap`), two-finger tap = cancel; page "Touch" (overlay auto/on/off, opacity).
  Pinch zoom and tap-to-tile need the map camera transform (for the mouse: see "Mouse" below).
- Test hook `FE10_INPUT_SIM="F:NAME[:N];..."` holds a binding-syntax input from frame F for N
  frames (e.g. `1500:south;1700:Space;100:Tab:5000`). Verified: controller A / Space drive
  the title screen into the file menu; Tab turbo.

Still open: pinch zoom, haptics (item 15), virtual gamepad layout editor (item 12), tap on a
map tile for touch (the mouse code below has the transform).

## Game pad bits (2026-12-14)

The game's pad object (`lbl_804CB5B8`) does not keep the KPAD core bits. With the sideways flag
(`lbl_804CB5BC & 1`, set at pad init, `fn_8007A868`) the reader `fn_8007D5B8` / `fn_8007CC1C`
(`rJ/fn_8007C4B8.cpp`) remaps them, so a mask such as `0x800` in game code is not Wii A:

| Wii button | game bit | | Wii button | game bit |
|---|---|---|---|---|
| 2 | 0x400 | | A | 0x10 (B held: 0x40) |
| 1 | 0x800 | | + | 0x4000 |
| − | 0x100 | | HOME | 0x10000 |

Skips, read from the code, not tested in game:

- Event scene: `+` (`fn_8009E2C8` tests `0x4000`, unless `lbl_804CB700 & 0x84`), then `fn_8009DF90`.
- Conversation: `fn_8014D220` tests `0x800` (Wii 1).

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
  gauntlet (rO `fn_800712E8` / `fn_800715B0`) at the entry they point at; the file menu draws
  its orb marker (rF `fn_8019AD58`, hooked as a gauntlet too). `fe10_mouse_hand` records each
  gauntlet per frame (2D position through the rJ matrix), `fe10_mouse_pad` then presses the
  d-pad one step at a time (3 frames held, then wait until the gauntlet stops sliding) until it
  points at the row under the mouse; row height and column width are learnt from its own steps.
  A click confirms once it is there. Several gauntlets on screen: the newest is the active one
  (a choice over a list); on its line, beside it, the chase goes left/right. A press that does
  not move the gauntlet (end of a list, a number prompt) stops the chase, swallows that click and
  turns later clicks into plain Confirm until the gauntlet moves. The title screen and dialogs
  without a gauntlet: a click is Confirm. Base menu, base submenus, Buy/Quit, the preparation
  menu are rK menus (above).
- **Target selection** (Attack, staves, Trade partner: an action picked, UnitCmdState
  `lbl_803CA870+0x0C` != 0 with the range flag 0x400): the cursor goes only onto tiles with a
  unit (map unit layer +0x0D); a click elsewhere does nothing, a click on the target confirms
  (forecast -> battle). Map selections run by rK `fn_800CFEC0` (MapSelProc) wrap the cursor
  update in `fe10_mouse_select(1/0)`: then only tiles in the candidate TileList `lbl_803E7320`
  (`fn_800CFCB4`) count, hover elsewhere leaves the cursor, a click there is dropped. Map selections where the cursor hook does not run but the cursor is shown:
  `cycle()` presses the d-pad toward the clicked tile until the cursor is there.
- **Tutorial demonstrations and scripted scenes** (2026-12-13): while the game plays its own button
  presses (flags `lbl_804CB700` 0x20, set by TutPadActor `fn_800A286C`, and 0x800, set by
  `fn_800A307C`), it wipes the pad each frame. The mouse used to set the map cursor and menu rows
  directly, past that lock: in the prologue's first tutorial, moving the mouse led the scripted
  presses into the wrong menus and the game stopped. Now the mouse points at nothing during these
  scenes and a click is a plain Confirm, wiped like the pad's. The port's next-unit and danger-zone
  shortcuts (`fn_80052B64`) wait too. Checked with simulated mouse moves
  (`FE10_MOUSE_SIM`): same cursor path as without a mouse, the demonstration ends, and the mouse
  works again afterwards.
- **rI grid lists** (`fn_801E82D4`, focused widget: Support unit grid, other unit/item lists):
  `fe10_mouse_grid` maps the mouse to a cell (origin +0x1E/+0x20, cell v44() x +0x5E, columns
  +0x5C, top row +0x5A, count +0x70) and the game's own `fn_801E77E8` sets the cursor.
- **Direct pointing (2026-12-10, no d-pad walk, no jumping):** these screens set their cursor
  straight to the entry under the mouse (only when the mouse moved or clicked, so keys and pad
  keep working) and play the game's cursor sound; a click selects and then confirms:
  - Trade (rC2 `fn_80063DFC`, slots `lbl_803CB4D0[2][7]`, enabled slots only, help panel updated).
  - Tabbed item lists, rI DRAWL `fn_801FF6D4/fn_801ED8FC/fn_801EE904/fn_801EF90C` (shop
    buy/sell, convoy, Items): `mouseList` reads the tab's cursor/top/count/visible rows, rows
    of 0x1C at the widget's +0x1E/+0x20; not while the list scrolls or a prompt is over it.
  - Choose Units / unit list (rF `fn_801B8DB4`, 9 rows of 32 at 0x28,0x68, cursor +0x62).
  - Options (rF `fn_8018F4F4`, 9 rows of 32 at 22,96, cursor +0x48/top +0x42); a click on the
    values column (local x > 228) steps the value once to the right (`fe10_mouse_step_right`).
  - rK menus with several entries on one row (Items command menu 2 columns, Yes/No): the
    nearest entry column; centred Yes/No menus (rI `fn_801DF814` reports
    `fe10_mouse_menu_centered`) by nearest x.
  - Confirm dialogs of rN `fn_802836C0` ("Is it OK to save?"): Yes/No split at the middle
    between the two labels, located through the gauntlet drawn at the cursor
    (`fe10_mouse_hand_pos`); before, the gauntlet chase confirmed Yes when No was clicked.
  - File menu slot lists (rF `fn_8019AEA8` NAVL/NAVL39 and the two save NAVW, wrapped as
    `MSLOT`): 6 rows of 0x38 from y 0x3e; a slot the game would skip (empty on load) is not
    taken, a click there is dropped. The top-level file menu windows still use the chase.
  - rI unit/item grids (`fn_801E82D4` draw): the cell is found in the draw and set in the next
    input step `fn_801E8680` (`fe10_mouse_grid_defer/_take`), so the screen notices the move like
    a d-pad step (base Items/Skills/Award Exp unit panel follows the hover, a click picks that
    unit); grids without that input step get it from the draw two frames later (`_stale`).
  - Forge (rI `fn_802135E0` type/material lists, input `fn_80216F84`; tuning `fn_8021991C` with
    input `fn_80219C68`: rows Mt/Hit/Crit/Wt, Color y 0x98, OK 0xc4, Return 0xe5, arrow clicks at
    x 0xb2/0xf2 step the value (`fe10_mouse_step`), a swatch click picks the colour).
  - Skill list (rI `fn_8022333C` draw, input `fn_80223580`), base Info conversations (rS
    `fn_802410C0`, input `fn_802412A8`), top file menu windows (`NAVWW`, x 0x98, 0x38 apart),
    Library Terms list (rN `fn_80261728`, 9 rows of 0x1C at 0x18,0x78) and its tabs (hover = one
    d-pad press, `fe10_mouse_step_v`; a click on the list enters it).
  `fe10_mouse_rows[_at]` is the shared row hit test (2D space, optional rJ matrix).
- **Relation chart** (Library, rN `fn_80262744`): the free chart cursor (+0x2A/+0x2C in chart
  space, screen = chart * zoom - scroll) goes under the mouse; a click there opens the unit.
- **Status screen and other pagers:** when no mouse handler is active, a click on the left/right
  edge of the picture (outer 8 %) presses d-pad left/right (page arrows) instead of Confirm.
- **Wheel:** one notch = one d-pad step up/down in lists, menus, the status screen (next unit);
  not while the map cursor is under player control.
- **Talk scenes on the map:** the cursor walk (`cycle()`) only runs with an action picked
  (UnitCmdState +0x0C), otherwise clicks are plain Confirm (advance the text).
- World map (between chapters): narration only, a click advances it.
- How: the map tile pass (rL `fn_8013F3D8`) draws each tile as a world-space quad
  `[x, x+1] x [y, y+1]` at the grid heights (`fn_801146A8` corners). `fe10_mouse_map_drawn`
  keeps the view matrix (`fn_8000FB88`), `GXGetProjectionv` and `GXGetViewportv` of that pass;
  `fe10_mouse_cursor` (called from the cursor update rH `fn_80131DE4`) projects all tile quads
  and takes the nearest one under the mouse, then sets the cursor target and position
  (GameData `+0x934/+0x938`, `+0x944/+0x948`). The camera target is GameData `+0x93C/+0x940`
  (height `+0x94C`), written by `fn_80062230` and followed by rH `fn_8012FCD8`;
  `fe10_mouse_cursor_after` restores it. Menus: rK `fn_800D4FAC` (menu main) asks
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
  (0..1), `:c` clicks. `FE10_TRACE_MOUSE=1` logs picks, menu hits and every 100 frames where the
  cursor tile lands on the picture. Checked from `prologue_pp1` (16:9, HD pack): hover onto the
  bandit, click Micaiah, click a free tile, hover/click Items and Wait in the command menu,
  click an empty tile, hover over all five map menu entries and both edges, click End.
  Gauntlet chase checked: title (click) -> file menu hover New Game, click Start Chapter
  (prologue_pp1); base_106 Base menu -> Shop -> Armory, hover Steel Sword, click Iron Sword, OK,
  click Quit (no purchase); nassaro prep menu -> Choose Units, hover a unit. Later: base Save ->
  slot -> "Is it OK to save?" Yes; prologue attack Edward -> bandit by clicks only; base
  Support grid; map Options value toggle; Micaiah/Edward trade.
