# Launcher UX plan

Implementation plan for the fixes found in the launcher UX audit of 2026-12-15. The audit
read `port/ui/` and `port/rvl-extra/input.cpp`, then checked the macOS launcher preview
(`build/ci-gfx/fe10_launcher`) with RFEE01 Rev 0. Nothing here was checked on Windows.

Each item lists the files it touches and how to check it. Work through the sections in
order; within a section the items are independent unless noted. Mark an item done with
its commit.

## Status

| Item | State |
|---|---|
| 1.1 Smooth disc extraction bar | Done, `ec3dc7a`; full bar before Home in `77704dc` |
| 1.2 Background misplaced while drifting | Done, `23c02f1` |
| 1.3–1.5 Discard prompt, clamped values, Esc on Home | Done, `77704dc` (tests only, no visual check) |
| 2.1–2.3 Home order, Settings tabs, save model per screen | Done, `5e37de2` (tests only, no visual check) |
| 2.4 Launcher and in-game labels | Done in the commit after `5e37de2`; mapping below |
| 3.1–3.4, 3.6, 3.7 Copy and layout fixes | Done (tests only, no visual check); notes under section 3 |
| 3.8 Sliders for Master volume and Uses per chapter | Done in the commit after `eae2072` (tests only; no visual check, no in-game check); notes under 3.8 |
| 3.5 Launcher volume slider | Done in the commit after `dba677b` (tests only, no visual or listening check); notes under 3.8 |
| 4.0 Shared binding model | Done in the commit after `b22024d` (launcher tests only; in-game Controls not checked in play); see [INPUT.md](INPUT.md) |
| 4.1 One binding model | Done in the commit after `543f342` (launcher tests only, no visual or in-game check); notes under 4.1 |
| 4.2 Replace or Add alternative, 4.3 Conflict warning | Done in the commit after `f43f336` (launcher tests; in-game logic driven without rendering, no visual check); notes under 4.3 |
| 4.4 Controls tab, 4.5 Action names, 4.6 Keyboard users | Done in the commit after `3a4947c` (launcher tests only, no visual or in-game check); notes under 4.6 |
| 5.1–5.3, 5.5–5.7 Accessibility | Done in the commit after the 4.4 one (launcher tests only, no visual check); notes under section 5 |
| 5.4 UI scale | Dropped (decided 2026-12-21), see section 5 |
| 6.1 Cancel a disc import, 6.2 Shader bar | Done in the commit after the accessibility one (launcher tests only; no real import cancelled, no visual check, in-game bar not run); notes under 6.2 |

Since 2026-12-31 the launcher has a new theme ([MAC_APP.md](MAC_APP.md#launcher-appearance)): layout and
style notes below describe the earlier one. Its rules are in `port/ui/launcher.rcss`, and
`fe10_launcher_shots` renders every screen without a window.

## 1. Bugs and data-loss risks

### 1.1 Disc extraction bar (done)
Byte sampler in file table order, 100 ms polling, per-frame easing, stage text.
Measured on a real extraction: 89 frames over 17 s, at most 8 px per frame, never backwards.
Follow-up (done): the bar stopped near 98 % because the eased value trails the last sample.
After a successful extraction, `ExtractionBar::complete` fills it at once with "Game files
ready." and `choose` keeps it for 300 ms before Home. Not yet checked on a real extraction
(burst capture of the last frames before Home).

### 1.2 Home background (done)
The animated `translate(-51%, -50%)` resolved to zero in RmlUi. The image is now centred
statically inside a `.drift` layer that pans in dp and scales.

### 1.3 Esc discards Settings changes without asking (done)
`takeAction(Cancel)` returned home and dropped the draft. When `draft` has any changed row or
Direct launch differs, Esc and Cancel now open a confirmation in the manager panel:
"Discard changes?" with **Discard** and **Keep editing** (focus on Keep editing, which returns
to the same tab and row). `launcher_session_tests` walks Cancel, Keep editing, Cancel, Discard
and checks that `settings.ini` kept its values.

### 1.4 Values wrap around (done)
`SettingsDraft::step` wraps with modulo, so Right at 100 % volume gives 0 % and Left at
1 rewind use gives Unlimited. Clamp numeric and ordered options at both ends; keep wrapping
only for two-state toggles. Done without a per-option flag: options with two choices wrap,
longer lists clamp, so a new option needs no extra field. `step` reports whether the value
moved, and the launcher plays the move sound only then.
Files: `port/ui/setting_pages.hpp`, `port/ui/settings_draft.hpp`, `port/ui/launcher_tests.cpp`.
Check: Right at 100 % stays at 100 %; an On/Off row still flips both ways.

### 1.5 Esc on home focuses Quit (done)
Esc then Enter closed the app. Back on Home now does nothing; `docs/port/INPUT.md` says so.

## 2. Structure and order

### 2.1 Home menu
Order: Play (or Set up game) · Mods · Saves · Settings · Quit. Saves moves up from
Settings → Tools; it needs a game root only for Dolphin import, so keep it visible always.
Files: `port/ui/prelaunch.rml`, `port/ui/launcher.cpp` (`show()`, buttons list).

### 2.2 Settings tabs
New order: General · Graphics · Audio · Controls · Gameplay · Speed · Map · Rewind · Textures.
- Remove the **Tools** tab. Controllers moves into a real **Controls** tab (2.3, section 4).
  Appearance and Diagnostics become rows at the end of General that open their panels.
- Remove the **Cloud** tab. Cloud saves becomes a row in the Saves panel; hide it where
  `fe10_cloud_unavailable()` reports the platform cannot sync (Windows today).
Files: `port/ui/setting_pages.hpp`, `port/ui/launcher_settings.cpp` (`openTab`, `toolsPage`,
`generalPage`), `port/ui/save_manager.cpp`.
Check: tab strip fits at 860 px; Tab cycles without dead tabs.

Done (`5e37de2`). Until 4.4, Controls holds one row, **Controllers and bindings**, that opens
the existing Controllers screen; the in-game mouse toggles wait for 4.0 because they go through
game functions (`fe10_mouse_set`, `fe10_pointer_set`) the launcher does not link. The Cloud
row lives in the launcher's Saves view, not in `SaveManager`, which the in-game menu shares and
which already has its own Cloud page; it stays visible while on, even where the platform cannot
sync, so it can be turned off. Tab cycling is covered by `launcher_session_tests`; the 860 px
width is not checked visually yet.

### 2.3 One save model per screen
Settings tabs stage changes until **Save and return**; panels opened from Settings (Controls
bindings, Appearance, Saves) apply at once. State it in each panel's help line
("Changes apply immediately.") and keep the footer hidden while a panel is open.

### 2.4 Align launcher and in-game settings
The launcher's Gameplay tab and the in-game "Text and Battles" + "Game Rules" pages show the
same keys under different names. Pick one grouping and one label per key, shared by
`setting_pages.hpp` and `gamemenu.cpp` rows. Long term, generate both from one table.
Out of scope for this pass beyond renaming; record the mapping in this file when done.

Done: one label per key in the launcher (`setting_pages.hpp`), the in-game RmlUi rows and the
ImGui classic view (`port/rvl-extra/mods.cpp`). Grouping is unchanged.

| Key | Label | Launcher tab | In-game page |
|---|---|---|---|
| `battle.anims` | Battle animations | Gameplay | Text and Battles |
| `text.instant` | Instant text | Gameplay | Text and Battles |
| `text.auto` | Auto-advance dialogue (was "Auto-advance" in game) | Gameplay | Text and Battles |
| `text.skip_read` | Skip read dialogue | Gameplay | Text and Battles |
| `rules.levelups` | Level-up growth: Random, Average, Maximum (was "Level-ups" in game, "Fixed" in the launcher) | Gameplay | Game Rules |
| `rules.unlock_hard` | Unlock Hard on new game | Gameplay | Game Rules |
| `ui.prep_portraits` | Portraits in base panels (was "… base unit panels" in game) | Gameplay | Graphics |

"Average" replaces "Fixed" because the mode removes randomness and gives each stat its growth
rate on average (`fe10_levelup_gain`, `docs/port/MODS.md` "Level-ups").

## 3. Information and display

| # | Change | Files |
|---|---|---|
| 3.1 | Home status: show "Controller: <name>" only when a pad is connected; drop "Port 1" wording | `controllers.cpp` (`status()`), `launcher.cpp` (`updateControllers`) |
| 3.2 | Set up game: one revision sentence. Notice says what to use; help says what is checked, in plain words; SHA-1 detail moves to Diagnostics | `launcher.hpp` (`validationHelp`), `launcher_screens.cpp` (`setupView`) |
| 3.3 | General: label the location block ("Game files"), shorten the home path to `~/…`, use the same display font as other tabs | `launcher_settings.cpp` (`refreshGeneral`), `theme.rcss` |
| 3.4 | Diagnostics: show "Use Left and Right to turn pages" only when a document has pages | `diagnostics.cpp` |
| 3.5 | Appearance: merge "Launcher music" and "Mute launcher" into one volume slider (3.8) with Off at 0 | `appearance.cpp` |
| 3.6 | Toast: 4 s instead of 2.6 s; errors stay until the next action | `launcher.cpp` (`toast`) |
| 3.7 | Saves: list order Import file · Import folder · Import from Dolphin, then slots, then Save backups | `save_manager.cpp` |

Notes on the done items:

- 3.1: the Home footer uses `Controllers::footerStatus()` and is empty without a pad in use.
  `status()` keeps the "Port 1 · …" detail, including a disconnected assigned pad, for the
  Controllers screen notice.
- 3.2: the help no longer names the SHA-1. The Diagnostics report does not show it yet; the
  expected hashes stay in [DISC_REVISIONS.md](DISC_REVISIONS.md).
- 3.3: General and Controls row labels are drawn with the disc artwork font in `openTab`, like
  the option rows. The home prefix comes from `SDL_GetUserFolder(SDL_FOLDER_HOME)`.
- 3.6: no launcher toast reports an error today, so the "errors stay" half has nothing to apply
  to. Errors show in screen notices instead.
- 3.7: Save backups is a launcher-only row (`AfterImport::Stay`); the in-game Saves menu order
  is unchanged.

### 3.8 Sliders for range options
Options whose values form a numeric range show a slider instead of `< value >`. The slider
drives the option's choice index (`min 0`, `max count − 1`, `step 1`), so `SettingsDraft`,
`settings.ini` values and the in-game rows keep their meaning. The value stays printed next
to the slider ("70 %", "5", "Unlimited").

| Option | Values | Control |
|---|---|---|
| Master volume (`audio.volume`) | 0–100 %, step 1 (decided 2026-12-21) | Slider |
| Launcher volume (`launcher.volume`, with 3.5) | Off, 1–100 %, step 1, default 100 % (decided 2026-12-21) | Slider |
| Uses per chapter (`rewind.per_chapter`) | 1–10, then Unlimited as the last notch | Slider |
| Internal resolution (`graphics.resolution`) | Window, 1x–8x (uneven) | Stepper (decided 2026-12-15) |
| Battle, enemy, EXP, turbo speeds (`speed.*`) | 3–5 uneven multipliers | Stepper (decided 2026-12-15) |
| On/Off and named choices | — | Stepper (unchanged) |

- Input: Left/Right and the D-pad move one step (held: repeat); mouse drag and click on the
  track set the value through RmlUi's `change` event; Confirm does nothing on a slider row.
  Values clamp at both ends, which also covers 1.4 for these rows.
- Style: gold track and bar matching `#fill`, thumb highlighted when the row is selected,
  arrows (`sliderarrowdec` / `sliderarrowinc`) hidden; the hit area is the full row height.
- In game: add a slider flag to `GRow` choices; `game_settings.rml` renders the same input,
  the ImGui classic view uses `SliderInt` on the index.
Files: `port/ui/setting_pages.hpp` (`Option::slider`), `port/ui/launcher_settings.cpp` (row markup,
`adjust`, change listener), `port/ui/theme.rcss`, `port/ui/appearance.cpp`,
`port/include/fe10/gamemenu.h`, `port/ui/game_settings.{cpp,rcss}`, `port/rvl-extra/gamemenu.cpp`,
`port/rvl-extra/rewind_ui.cpp`.
Check: each slider reaches both ends by keyboard, D-pad and mouse; the saved value in
`settings.ini` matches the label; `launcher_tests` covers index mapping and clamping.

Notes on the done part:

- With step 1, every whole percent is a choice, so the in-game extra choice for an off-step
  volume is gone. Keyboard and pad move 1 % per press; about 100 repeats from end to end.
- A saved value outside the choices (`rewind.per_chapter=15`, `audio.volume=loud`) shows
  "Custom" with the slider at the nearest numeric choice, or the default when the value is not
  a number. Nothing is written until the user moves the slider.
- RmlUi sends `change` when `max` or `value` is written. `SliderSync` (`rml_controls.hpp`)
  marks those writes so the launcher and the in-game view ignore them.
- In game, the slider value is kept out of the row markup: the view rebuilds the rows when
  the markup changes, which would drop a slider being dragged. The game-style fallback menu
  (no RmlUi) keeps `< value >` for these rows; Confirm does nothing there either.
- In game, a mouse drag saves `settings.ini` at each step, like held Left/Right already did.
- 3.5 (decided 2026-12-21): one Launcher volume for the music and the navigation cues, Off at 0,
  100 % by default, no remembered volume when raised from Off. It is stored in
  `launcher.volume`; a profile without it reads `launcher.mute = on` as Off and a
  `launcher.music_volume` above 0 as that volume. The row is updated in place, not
  re-rendered, so a drag keeps its slider; each step saves `settings.ini`.
- Tests: `launcher_tests` (`sliders`) covers the mapping, clamping and out-of-range values;
  `launcher_session_tests` clicks the volume slider, checks that Confirm leaves it and that
  Left/Right move it. Nothing checks the in-game page or the look.

## 4. Controls and bindings

Today three screens edit bindings with different rules (launcher Controllers, in-game
Controls + Button Bindings, ImGui classic Controls) plus `settings.ini` by hand.

### 4.0 One binding model shared by the launcher and the game (decided 2026-12-21)
Do this first; 4.1–4.6 are then built once, in the model.
- The in-game RmlUi page and the ImGui classic view already render one row list
  (`GRows`, `GRow::Binding`, built by `fe10_rows_bindings` and `fe10_rows_controls` in
  `port/rvl-extra/input.cpp`). Only the launcher's Controllers screen (`port/ui/controllers.cpp`)
  has its own rules and markup.
- Move the binding rules (rows, capture, replace or add, conflicts, per-pad customization)
  into a model with no game dependency that both `fe10_ui` and `fe10_gfx` link. Today
  `input.cpp` is in `fe10_gfx` only, so the launcher cannot reuse its rows as they are.
- Each screen keeps its own layout: the launcher's two columns, device list and
  "Assign to Port 1" (4.4); the in-game one-column page; ImGui as a debug view. They read
  and write through the model only.
- Capture goes through the caller's input path (launcher layer or game input) and hands the
  result to the model; the model never reads devices itself.
- Precedent: `SaveManager` is shared the same way (`rowsRmlSaves` in `gamemenu.cpp`).
- Risk: this touches the in-game Controls pages. Check them in play (keyboard and pad)
  before and after, not only the launcher tests.

### 4.1 One binding model (decided 2026-12-15)
One keyboard set (`[input] key.*`) and one controller set shared by every pad
(`[input] pad.*`). A pad can opt in to its own bindings with "Customize for this
controller"; its entries go to `[controller] <profile>.*`, and any action it does not
redefine keeps the shared binding (as `padBinding` already resolves it).
- Every screen writes the same key for the same gesture: the shared set by default, the
  pad's entry only while that pad is customized. This replaces `captureKey`'s rule, which
  writes the pad entry only when one already exists for that action.
- The UI shows when a pad is customized and which rows differ from the shared set, with
  **Use shared bindings** to clear the pad's entries.
- Assigning a pad to Port 1 does not customize it.
Chosen over one full set per controller: custom bindings follow the player to a new pad,
and the storage already works this way.

Done: the switch is one row that reads **Customize for this controller**, then **Use shared
bindings** (launcher device view, in-game Button Bindings, ImGui classic Controls). It is stored
as `[controller] <profile>.customized = on`; a profile with entries of its own counts as
customized without it. A `*` marks the rows that differ from the shared set. Row reset on a
customized controller clears its entry and leaves the shared set; Reset all restores the shared
defaults and ends the customization.

### 4.2 Capture appends or replaces explicitly
Capturing replaces the whole list today, so rebinding Up drops the stick and rebinding the
mod menu drops the View + Menu chord. Offer **Replace** (default) and **Add alternative**;
show every alternative in the row. Files: `port/rvl-extra/input.cpp` (`capture`),
`port/ui/controllers.cpp` (`finishCapture`).

### 4.3 Conflict warning
When the captured input is already bound to another game action, show
"Already used by Cancel. Swap?" with Swap and Keep both. Files: same as 4.2,
`port/include/fe10/input_bindings.hpp` (lookup helper).

Done (4.2 and 4.3). Selecting a row asks **Replace** (preselected) or **Add alternative**
(decided 2026-12-21). `fe10::input::Rebinding` (`bindings.hpp`) holds the steps for the
launcher, the in-game Button Bindings page and the classic table. In game the question stands in
for the list (`GRow::focus`, `GRow::dismiss`). **Swap** gives the other action the bindings
being replaced; when there are none (Add, or an unbound row) the button reads **Move**. The
input is compared as a single input, so `back` does not conflict with the chord `back+start`.
An action left without a binding is stored as `none`.

### 4.4 Launcher Controls tab
Two columns (Keyboard, Controller), one row per action, per-row Reset, Reset all. The
device list and "Assign to Port 1" move to the top of the tab. Same capture timeout as in
game (pick 8 s for both). Toggles from the in-game Controls page (mouse pointing, cursor
follows mouse, gauntlet pointer, D-pad orientation, Nintendo labels) appear here too.
The "Custom bindings" layer switch stays, and assigning a pad no longer turns it on silently.
Files: `port/ui/controllers.{hpp,cpp}`, `port/ui/launcher_screens.cpp`, `port/ui/launcher_input.cpp`, `port/ui/theme.rcss`.

### 4.5 Action names
Rows show the game role, with the Wii button as a hint: "Confirm (Wii 2)" becomes
"Confirm", hint "Wii Remote 2". Roles of A, + and − are only read from the code
(`docs/port/INPUT.md`, game pad bits) or unknown; keep the Wii name for those until they are
checked in play. Files: `port/include/fe10/input_bindings.hpp` (labels and hints),
`docs/port/INPUT.md`.

### 4.6 Keyboard and mouse users
With no controller connected, the Controls tab still shows the keyboard column instead of
an empty list.

Done (4.4 to 4.6). The Controls tab holds the six input toggles, staged and saved like the
other tabs, and the **Controllers and bindings** row. The two-column list is the screen that row
opens, not the tab itself, so that its changes keep applying at once (2.3). Row Reset is the
third choice of the Replace / Add menu rather than a button in the row; Reset all asks first.
Recording a binding while custom bindings are off turns them on and says so. The launcher now
captures keys, mouse buttons and the wheel. Only Confirm and Cancel were renamed (4.5).

## 5. Accessibility

| # | Change | Files |
|---|---|---|
| 5.1 | Changed rows get a text marker ("•" before the value) besides the orange bar, still visible when the row is selected | `launcher_settings.cpp` (`renderValue`), `theme.rcss` |
| 5.2 | Errors get an icon or "Couldn't…" wording, not only a colour shift | `theme.rcss`, `rml_controls.hpp` (`setHelp`) |
| 5.3 | Minimum text size 15 dp (shortcuts, status, pipelines badge) | `theme.rcss` |
| 5.4 | UI scale setting in Appearance (90–150 %), multiplied into `set_ui_scale` | `appearance.cpp`, `prelaunch.cpp` (`presentLauncher`) |
| 5.5 | One focus style: manager buttons use the settings row highlight instead of the beige fill | `theme.rcss` |
| 5.6 | Mouse hover moves the highlight only after the mouse actually moved, so it does not steal keyboard or pad focus | `launcher_input.cpp` (`ProcessEvent`) |
| 5.7 | Mods: an **Install mod…** button opens a file dialog, so keyboard and controller users can install | `launcher_screens.cpp`, `mod_manager.cpp` |

Done, except 5.4. The error mark is a drawn "!" badge in help text and on the Home status.
The focus style (5.5) is blue fill and gold text; boxed buttons keep a gold frame on all sides, rows without one
fade at the ends. It lives in `theme.rcss`, which the in-game menu also loads, so its Close
button follows. The highlight follows the mouse's own movement (5.6); RmlUi hover events no
longer move it. 5.7 has two buttons, ZIP and folder, because a native dialog picks one or
the other; the dialogs themselves are not covered by tests.

5.4 is dropped (decided 2026-12-21). The launcher already scales its 1100 × 680 layout to
fill the window (`presentLauncher`), so a larger window enlarges everything, and the Settings
panel is 1000 dp wide: a factor above about 110 % would cut it off whenever the width limits
the scale.

## 6. Progress feedback

### 6.1 Cancel during disc import
Show a **Cancel** button under the extraction bar; it calls `disc::cancelPrepare()`.
Files: `port/ui/prelaunch.cpp` (`choose`), `port/ui/launcher.cpp` (`show`).

### 6.2 Shader compilation bar
Today the launcher shows a text badge, "Compiling N pipelines" (`Launcher::pipelines`).
Aurora exposes `queuedPipelines` and `createdPipelines` (`aurora/gfx.h`, `AuroraStats`), so a
bar needs no Aurora change:
- When `queued` goes from 0 to more than 0, record `base = created`. Then
  `done = created − base`, `total = done + queued`. The total can grow while compiling; the
  bar eases like the disc bar and never moves backwards. When `queued` returns to 0, show
  100 % for about 300 ms, then hide.
- Launcher: replace the badge with a small labelled bar ("Preparing shaders · 12 of 40") in
  the same corner. Play stays available; the game does not wait for the queue.
- In game (the game is a separate process): the same bar as a small overlay in a corner
  while the queue is not empty, behind a setting (`graphics.shader_progress = on|off`,
  default on). Files: `port/rvl-extra/` overlay code next to the existing badges.
- Seeded caches (`docs/port/MAC_APP.md`, cold pipeline precompilation) fill the queue at
  start-up, which is where the launcher bar matters most.
Files: `port/ui/launcher.cpp` (`pipelines`), `port/ui/prelaunch.rml`, `port/ui/theme.rcss`.
Check: start with an empty profile cache and a seeded cache; the bar appears, grows and
hides; `FE10_TRACE_PIPELINES=1` counts match the bar.

Done (6.1 and 6.2). The import's **Cancel** button also has the focus, so a pad can use it;
a cancelled import returns to the screen it started from with a toast, not an error. A folder
selection is only checked, so it has no button. The two bars share `fe10::ShaderProgress`
(`port/include/fe10/shader_progress.hpp`). The in-game setting `graphics.shader_progress` is on
the in-game Graphics page and the classic view only: the launcher's Graphics tab is full
(seven rows), and the launcher always shows its own bar. No real import was cancelled, and
neither bar was watched on an empty or seeded cache.

## Verification

- Build on macOS: `build/ci-gfx` is configured; CMake and Ninja come from the main checkout's
  `build/ui-tools/bin`. `ninja -C build/ci-gfx fe10_gfx fe10_launcher fe10_launcher_tests
  fe10_launcher_session_tests fe10_mod_install_tests fe10_save_manager_tests`, then run the four
  test binaries. `fe10_host` also needs `orig/RFEE01` and `build/RFEE01-rev0` in the worktree.
  Offscreen runs have no ImGui or RmlUi context, so the mod menu ignores input there.
- Not checked by eye or in play: sections 1–3 apart from the Settings fonts (tab strip at
  860 px, the "Game files" block and `~/` path, the sliders' look and mouse drag, the Rewind
  slider in the classic view, the volume by ear and from the keyboard, in-game menus after the
  2.4 labels); section 4 on the launcher screen, the in-game Button Bindings page and the
  classic table, including the length of rows with several alternatives.
- `fe10_launcher_tests` and `fe10_launcher_session_tests` after each section.
- Visual check in the macOS preview: drive it with `osascript` key codes, capture its window
  with `screencapture -l <window id>` (select the window named "Radiant Dawn", not the file
  dialog sheet), and burst-capture animations to measure them.
- Windows: build and run the launcher once per section that touches `prelaunch.cpp`, `launcher*.cpp` or
  `disc_progress.cpp`; the NTFS size read in `disc_progress.cpp` is not yet checked there.
- Update `docs/port/INPUT.md` and `docs/port/MAC_APP.md` when behaviour they describe changes.
