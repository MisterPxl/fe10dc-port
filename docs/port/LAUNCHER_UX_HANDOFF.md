# Launcher UX handoff: sliders (3.8, 3.5), then the shared binding model (4.0)

Handoff for the next part of [LAUNCHER_UX_PLAN.md](LAUNCHER_UX_PLAN.md), written 2026-12-21.
Read the plan first; this file adds the code locations, traps and open decisions found while
preparing the work. Delete it or fold it into the plan once 3.8, 3.5 and 4.0 are done.

## Where things stand

- Branch `feature/launcher`, last commit `0b0c709`. The stack is `win64` → `feature/launcher` →
  `feature/modding` → `feature/editor`; each branch contains the previous one. Launcher work goes
  on `feature/launcher`, then is merged forward. Do not put launcher commits on `feature/modding`.
- Sections 1 and 2 and items 3.1–3.4, 3.6, 3.7 are done (see the plan's status table). Only the
  tests checked them, plus a user check of the Settings fonts; no full visual pass, nothing on
  Windows.
- Not merged forward yet: `feature/modding` and `feature/editor` do not contain sections 1–3.
  Merge `feature/launcher` into `feature/modding`, then `feature/modding` into
  `feature/editor`, when the user asks. `feature/editor` also holds local, unpushed work by
  someone else; do not push it without asking.
- Still unchecked: the tab strip at 860 px wide, the in-game menus in play after the 2.4 label
  changes, the new "Game files" block and `~/` path in General.

## Build and test (macOS)

The worktree is configured in `build/ci-gfx` (see the previous handoff in git history,
`git show 8515099:docs/port/LAUNCHER_UX_HANDOFF.md`, for a fresh configure). CMake and Ninja
come from the main checkout's `build/ui-tools/bin`:

```sh
export PATH="$(cd ../FE10-Recompiled/build/ui-tools/bin && pwd):$PATH"
ninja -C build/ci-gfx fe10_launcher fe10_launcher_tests fe10_launcher_session_tests \
  fe10_mod_install_tests fe10_save_manager_tests
cd build/ci-gfx && for t in fe10_launcher_tests fe10_launcher_session_tests \
  fe10_mod_install_tests fe10_save_manager_tests; do ./$t || echo "$t failed"; done
```

Preview with `FE10_USER_DIR=/tmp/fe10-ux ./fe10_launcher` from `build/ci-gfx`. Driving it with
`osascript` fails from an agent terminal (System Events error -10006); leave visual checks to
the user.

## 3.8 Sliders for range options

Scope from the plan: sliders for Master volume, Launcher music (with 3.5) and Uses per chapter.
Resolution and speeds stay steppers.

### Launcher side

- `Option` (`port/ui/setting_pages.hpp`) has no slider flag yet. Add `bool slider = false;`
  after `unavailable` so existing aggregate initialisers keep compiling, and set it on
  `audio.volume` and `rewind.per_chapter`.
- The option tabs share one fixed set of rows (`row0`…`rowN`, built once in
  `Launcher::buildSettings()`, `launcher_settings.cpp`), and `openTab()` refills them per page.
  A row is a slider on one tab and a stepper on another, so each row needs both controls in its
  markup, with `openTab()` hiding one of them. Do not rebuild the row markup per tab: focus and
  the button table hold the elements.
- The value text stays next to the slider ("70%", "Unlimited"): keep `#value<i>` and render it
  in `renderValue()` as today, then also set the slider's `value` attribute there.
- Keyboard and pad go through `Launcher::adjust()` (`launcher_input.cpp`), which calls
  `draft.step()`; that already clamps lists longer than two choices, so held Left/Right works
  unchanged. `activate()` sends Confirm to `adjust()` for option rows: skip it for slider rows
  (the plan says Confirm does nothing there).
- Mouse: RmlUi's `<input type="range" min max step value>` sends `change`. No slider exists in
  the port yet, so there is no precedent to copy. The listener must set the draft index
  directly; `SettingsDraft` only has `step()`, so add a `set(page, row, index)` that clamps and
  returns whether the value changed. Ignore the `change` that `renderValue()` itself triggers
  when it writes `value`, or the draft and the slider will loop.
- `SettingsDraft::read()` returns -1 when `settings.ini` holds a value outside the choices
  (for example `audio.volume=35` written by the game, see below). Decide what the slider shows
  then; the least surprising is the nearest choice for display, without writing it until the
  user moves the slider (the draft comment forbids normalising untouched keys).
- Style in `port/ui/theme.rcss`: gold track and bar matching `#fill`, thumb highlighted when
  the row is selected, `sliderarrowdec`/`sliderarrowinc` hidden, hit area the full row height.

### 3.5 Launcher music

- `port/ui/appearance.cpp`: `launcher.music_volume` (0–100, ±5 buttons `music-less` /
  `music-more`) and `launcher.mute` (`audio-toggle`) are separate rows today, rendered with
  `managerButton`, not with `Option` rows. Appearance is a manager screen, so its slider is
  separate markup from the Settings rows; share the slider markup helper and RCSS, not the row.
- Off at 0 replaces the mute toggle. Keep reading `launcher.mute=on` as 0 for existing
  profiles, and decide with the user whether unmuting restores the previous volume.
- `launcher_session_tests.cpp` drives this screen in the first-run case (`music-more`, then
  `audio-toggle`, checking `launcher.music_volume` and `launcher.mute`); update those steps.

### In-game side

- `GRow` (`port/include/fe10/gamemenu.h`) has no slider flag. Add `bool slider = false;` and
  set it in `rowsAudio` (`port/rvl-extra/gamemenu.cpp`) and in the rewind rows
  (`port/rvl-extra/rewind_ui.cpp`, `grow_choice("Uses per chapter", …)`).
- RmlUi in-game page: `port/ui/game_settings.cpp` builds Toggle and Choice rows with
  `adjustmentArrow` + `.settings-value`; add the slider branch there and its style in
  `game_settings.rcss`. The pointer handling for Choice rows is in `gamemenu.cpp` (around the
  `pointer.direction` and `onLeft || onRight` checks).
- ImGui classic view: `rewind_ui.cpp` draws Uses per chapter itself (`kNames`, `idx == 10 ? 0`);
  use `ImGui::SliderInt` on the index with the label as the format string.
- Trap: in-game Master volume inserts the current value as an extra choice when it is not a
  multiple of 10 (`rowsAudio`: `step % 10 == 0 || step == volume`). The index steps are then
  uneven, and the launcher has no such choice. Pick one rule for both sides before adding the
  slider; the plan also proposes step 5.
- Trap: in-game Choice rows step forward and wrap on Confirm (`d == 0` in the row step code in
  `gamemenu.cpp`). Slider rows should ignore Confirm there too.

### Done when

Each slider reaches both ends by keyboard, D-pad and mouse; the saved `settings.ini` value
matches the label; `launcher_tests` covers index mapping, clamping and the out-of-range value;
the in-game page and the ImGui view show the same values. Update the plan's status table.

## 4.0 Shared binding model

Read the plan's 4.0 and 4.1 first. Code map:

- `port/include/fe10/input_bindings.hpp` (header only) is already shared by both sides:
  action table, `inName`, `parseList`, `padBinding`. It is the natural home, or the seed, of
  the model.
- `port/rvl-extra/input.cpp` (1060 lines, in `fe10_gfx` only) holds the game's rules:
  `loadBindings`, `loadPadBindings`, `captureKey` (writes the pad entry only when one already
  exists, which 4.1 replaces), `resetBinding`, `capture`, `bindText`, and the row builders
  `fe10_rows_controls` and `fe10_rows_bindings`. The rules are mixed with SDL device handling
  and ImGui input forwarding; split those before moving anything.
- `port/ui/controllers.cpp` (280 lines, in `fe10_ui`) is the launcher's own copy:
  `finishCapture`, the device list, "Assign to Port 1", the "Custom bindings" layer.
- `fe10_gfx` and `fe10_ui` are separate object libraries (`port/CMakeLists.txt`, around lines
  283 and 301). The model must build into both without pulling in Aurora GX or ImGui, like
  `SaveManager`, which the in-game menu reaches through `rowsRmlSaves` in `gamemenu.cpp`.
- The in-game mouse toggles (mouse pointing, cursor follows mouse, gauntlet pointer) go through
  `fe10_mouse_set` and `fe10_pointer_set`, which the launcher does not link. They are part of
  4.4, not 4.0.
- Risk from the plan: this touches the in-game Controls pages. Ask the user to check them in
  play (keyboard and pad) before and after; the launcher tests do not cover them.
- Suggested order: write the model and its unit tests first; switch the launcher's Controllers
  screen to it; then the in-game rows; behaviour changes (4.1–4.3) only after both screens use
  the model.

## Open decisions to ask the user

- Master volume step: 10 (today) or 5 (proposed), and the rule for an off-step saved value.
- Launcher music: does raising the slider from 0 restore the last volume, or start at 5%?
- 4.0: does the model live in `input_bindings.hpp` or in a new `fe10_input` source shared by
  both libraries?
