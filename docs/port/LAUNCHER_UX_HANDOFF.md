# Launcher UX handoff: launcher music (3.5), then bindings 4.1–4.3

Handoff for the next part of [LAUNCHER_UX_PLAN.md](LAUNCHER_UX_PLAN.md), written 2026-12-21.
Read the plan first; this file adds the code locations, traps and open decisions found while
preparing the work. Delete it or fold it into the plan once 3.5 and 4.1–4.3 are done.

## Where things stand

- Branch `feature/launcher`. The stack is `win64` → `feature/launcher` → `feature/modding` →
  `feature/editor`; each branch contains the previous one. Launcher work goes on
  `feature/launcher`, then is merged forward. Do not put launcher commits on `feature/modding`.
- Sections 1 and 2, items 3.1–3.4, 3.6, 3.7, 3.8 (Master volume and Uses per chapter) and 4.0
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

## 4.0 Shared binding model (done), then 4.1–4.3

`fe10::input::Bindings` (`port/include/fe10/bindings.hpp`, `port/rvl-extra/bindings.cpp`) holds
the binding lists and computes every change as settings entries; [INPUT.md](INPUT.md) describes
it. The launcher's `Controllers` and the game's `input.cpp` (capture, row Reset, Reset all, the
row and ImGui labels) go through it. Nothing changed in behaviour, on purpose: both capture
rules are still there (`Bindings::capture` for the game, `Bindings::customize` for the
launcher), and 4.1 replaces them with one.

- Build: the source is in `fe10_gfx` and in the launcher executables (`launcher_runtime`,
  `fe10_launcher_tests`), not in `fe10_ui`: the game links `fe10_ui` as well, so a copy there
  would define the symbols twice.
- Tests: `launcher_tests` (`binding_model`) covers loading, the capture rules, reset, Use
  shared bindings and the write round trip; the existing `controllers` test still passes on
  the launcher screen. Nothing ran the game: the in-game Controls pages and the ImGui classic
  Controls table need a check in play (keyboard and pad), as the plan asks.
- Next, 4.1: one `capture` that writes the shared set, or the pad's entry while that pad is
  customized; a "Customize for this controller" switch and "Use shared bindings"
  (`Bindings::useShared`) on both screens. Then 4.2 (Replace or Add alternative) and 4.3
  (conflicts) in the model, so both screens get them at once.
- The in-game mouse toggles (mouse pointing, cursor follows mouse, gauntlet pointer) go through
  `fe10_mouse_set` and `fe10_pointer_set`, which the launcher does not link. They are part of
  4.4.
