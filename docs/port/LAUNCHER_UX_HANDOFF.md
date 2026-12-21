# Launcher UX handoff: launcher music (3.5), then the shared binding model (4.0)

Handoff for the next part of [LAUNCHER_UX_PLAN.md](LAUNCHER_UX_PLAN.md), written 2026-12-21.
Read the plan first; this file adds the code locations, traps and open decisions found while
preparing the work. Delete it or fold it into the plan once 3.5 and 4.0 are done.

## Where things stand

- Branch `feature/launcher`. The stack is `win64` → `feature/launcher` → `feature/modding` →
  `feature/editor`; each branch contains the previous one. Launcher work goes on
  `feature/launcher`, then is merged forward. Do not put launcher commits on `feature/modding`.
- Sections 1 and 2 and items 3.1–3.4, 3.6, 3.7 and 3.8 (Master volume and Uses per chapter)
  are done (see the plan's status table). Only the tests checked them, plus a user check of
  the Settings fonts; no full visual pass, nothing on Windows.
- Not merged forward yet: `feature/modding` and `feature/editor` do not contain sections 1–3.
  Merge `feature/launcher` into `feature/modding`, then `feature/modding` into
  `feature/editor`, when the user asks. `feature/editor` also holds local, unpushed work by
  someone else; do not push it without asking.
- Still unchecked: the tab strip at 860 px wide, the in-game menus in play after the 2.4 label
  changes, the new "Game files" block and `~/` path in General, and every slider from 3.8:
  look (track, thumb, selected row), mouse drag in the launcher and in game, the ImGui classic
  Rewind slider.

## Build and test (macOS)

The worktree is configured in `build/ci-gfx` (see the previous handoff in git history,
`git show 8515099:docs/port/LAUNCHER_UX_HANDOFF.md`, for a fresh configure). CMake and Ninja
come from the main checkout's `build/ui-tools/bin`:

```sh
export PATH="$(cd ../FE10-Recompiled/build/ui-tools/bin && pwd):$PATH"
ninja -C build/ci-gfx fe10_gfx fe10_launcher fe10_launcher_tests fe10_launcher_session_tests \
  fe10_mod_install_tests fe10_save_manager_tests
cd build/ci-gfx && for t in fe10_launcher_tests fe10_launcher_session_tests \
  fe10_mod_install_tests fe10_save_manager_tests; do ./$t || echo "$t failed"; done
```

`fe10_gfx` holds the in-game menu sources (`gamemenu.cpp`, `rewind_ui.cpp`,
`game_settings.cpp`); building it checks that they compile, not that they work in play.

Preview with `FE10_USER_DIR=/tmp/fe10-ux ./fe10_launcher` from `build/ci-gfx`. Driving it with
`osascript` fails from an agent terminal (System Events error -10006); leave visual checks to
the user.

## 3.5 Launcher music

Decided 2026-12-21: step 1, Off at 0, and raising the slider from 0 starts from 0 (no
remembered volume). Still open: today "Mute launcher" also silences the navigation sounds;
ask the user whether the merged slider drives the music only, all launcher audio, or the music
plus a separate navigation sounds toggle.

- `port/ui/appearance.cpp`: `launcher.music_volume` (0–100, ±5 buttons `music-less` /
  `music-more`) and `launcher.mute` (`audio-toggle`) are separate rows today, rendered with
  `managerButton`, not with `Option` rows. Appearance is a manager screen, so its slider is
  separate markup from the Settings rows.
- Reuse what 3.8 added: `sliderMarkup()` (`ui_markup.hpp`), the `input.slider` RCSS in
  `theme.rcss`, and `SliderSync` (`rml_controls.hpp`) for writes that must not loop.
  `Launcher` already listens for `change` on `#manager`; `ProcessEvent` sends every `change`
  to `slide()`, which only knows Settings rows (`data-row`). Route the Appearance slider
  before it.
- Keyboard and pad: `Launcher::adjust()` returns early unless the focused button is an
  `Action::Option` row or Direct; the Appearance slider needs its own branch there. Confirm
  must do nothing on it (`activate()`, `onSlider()`).
- Keep reading `launcher.mute=on` as 0 for existing profiles. `LauncherAudio`
  (`launcher_audio.cpp`) uses `muted` for both streams; adjust it to the decision above.
- `launcher_session_tests.cpp` drives this screen in the first-run case (`music-more`, then
  `audio-toggle`, checking `launcher.music_volume` and `launcher.mute`), and the installed
  case checks the values survive a restart; update those steps.

## 4.0 Shared binding model

Read the plan's 4.0 and 4.1 first. Code map:

- `port/include/fe10/input_bindings.hpp` (header only) is already shared by both sides:
  action table, `inName`, `parseList`, `padBinding`. It is the natural seed of the model.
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
- Proposed to the user 2026-12-21, not confirmed: the model goes in a new `.cpp` source built
  into both libraries, with `input_bindings.hpp` keeping the shared tables.
- The in-game mouse toggles (mouse pointing, cursor follows mouse, gauntlet pointer) go through
  `fe10_mouse_set` and `fe10_pointer_set`, which the launcher does not link. They are part of
  4.4, not 4.0.
- Risk from the plan: this touches the in-game Controls pages. Ask the user to check them in
  play (keyboard and pad) before and after; the launcher tests do not cover them.
- Suggested order: write the model and its unit tests first; switch the launcher's Controllers
  screen to it; then the in-game rows; behaviour changes (4.1–4.3) only after both screens use
  the model.
