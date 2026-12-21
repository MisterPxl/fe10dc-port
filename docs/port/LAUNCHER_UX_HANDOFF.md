# Launcher UX handoff: section 2

Handoff for section 2 ("Structure and order") of [LAUNCHER_UX_PLAN.md](LAUNCHER_UX_PLAN.md),
written 2026-12-21. Read the plan first; this file adds the code locations, traps and open
decisions found while preparing the work. Delete it or fold it into the plan once section 2
is done.

## Where things stand

- Branch `feature/launcher`. The stack is `win64` → `feature/launcher` → `feature/modding` →
  `feature/editor`; each branch contains the previous one. Launcher work goes on
  `feature/launcher`, then is merged forward. Do not put launcher commits on `feature/modding`.
- Section 1 is done: discard prompt, clamped values, Back on Home, full extraction bar.
  Only the tests checked it; no visual check, nothing on Windows.
- Item 4.0 (one binding model shared by the launcher and the game) is decided; it does not
  block section 2.

## Build and test (macOS)

A worktree needs its own `deps/aurora` with `port/aurora-patches` applied (see
`.github/workflows/host-objects.yml`) and a `sources.cmake` from `tools/port/host_sources.py`;
both can be copied from another checkout of the same patches. CMake and Ninja come from the
`build/ui-tools` Python environment of the main checkout. Configure as the CI `gfx` variant,
plus Homebrew SQLite: the macOS SDK's SQLite is too old for Aurora (`sqlite3_changes64`).

```sh
cmake -S port -B build/ci-gfx -G Ninja -DCMAKE_BUILD_TYPE=Release -DFE10_HOST=ON \
  -DFE10_HOST_SOURCES_FILE="$PWD/build/ci-gfx/sources.cmake" \
  -DFE10_AURORA_DIR="$PWD/deps/aurora" -DFE10_AURORA_FETCHCONTENT_DIR="$PWD/build/ci-deps" \
  -DSQLite3_INCLUDE_DIR=/opt/homebrew/opt/sqlite/include \
  -DSQLite3_LIBRARY=/opt/homebrew/opt/sqlite/lib/libsqlite3.dylib
ninja -C build/ci-gfx fe10_launcher fe10_launcher_tests fe10_launcher_session_tests fe10_mod_install_tests
```

Run the three test binaries from `build/ci-gfx` after each item. Driving the preview with
`osascript` failed from an agent terminal (System Events could not focus `fe10_launcher`);
a visual check needs a terminal with Accessibility permission, or the user.

## 2.1 Home menu

- Home buttons are `#actions` in `port/ui/prelaunch.rml`; their order on screen is their
  order in the document. Today: Play, Set up game, Settings, Mods, Quit. Target: Play or
  Set up game, Mods, Saves, Settings, Quit.
- Move `<button id="saves">` from `#tools` into `#actions`. `Launcher::show()` decides which
  home buttons are enabled (`launcher.cpp`); add `Action::Saves` there, without depending on
  `ready`. The buttons table at the top of `launcher.cpp` needs no change.
- Focus on return already works: `show()` picks the button whose `screenFor()` matches the
  closed screen.
- Check the Saves screen with no game root: only the Dolphin import needs one.

## 2.2 Settings tabs

- Tabs are built in `Launcher::buildSettings()` (`launcher_settings.cpp`): General, one tab
  per `pages` entry (`setting_pages.hpp`), then Tools. The strip order is the order of
  `tabs.add`. `toolsPage` and `generalPage` are sentinels after `pages.size()` (`launcher.hpp`);
  replace `toolsPage` with a `controlsPage` sentinel.
- Target order: General, Graphics, Audio, Controls, Gameplay, Speed, Map, Rewind, Textures.
  `pages` today is Graphics, Audio, Speed, Gameplay, Map, Rewind, Textures, Cloud: move
  Gameplay before Speed and delete Cloud. Tab ids are `tab<index into pages>`;
  `launcher_session_tests` uses `tab1` as Audio, which stays true.
- `pages` is used only by the launcher (`launcher_settings.cpp`, `settings_draft.hpp`) and
  by `resetRecoveryGraphics()` in `diagnostics.cpp`, which filters on `graphics.*` keys.
  Reordering is safe; the in-game menu has its own rows.
- `openTab()` treats a tab as either option rows or a custom block (`#general`, `#tools`).
  Appearance and Diagnostics become rows at the end of General: add them to the `general`
  table in `buildSettings()` with their existing actions. They then appear in `#general`, so
  the `general && parent == #general` branch of `openTab()` shows them.
- **Open decision, ask the user:** what the Controls tab holds before section 4. Proposal:
  a custom block like `#tools` with one row, "Controllers and bindings", that opens the
  existing Controllers screen; 4.4 later replaces it with the two-column page. The in-game
  toggles (mouse pointing, cursor follows mouse, gauntlet pointer) are not plain settings
  keys: `fe10_rows_controls` (`port/rvl-extra/input.cpp`) sets them through
  `fe10_mouse_set` and `fe10_pointer_set`, which the launcher does not link. Leave them for
  4.0 and 4.4.
- Cloud moves to the Saves panel. Put the row in the launcher's Saves view
  (`launcher_screens.cpp`), not in `SaveManager::rows()`: the in-game menu shares
  `SaveManager` and already has its own Cloud page (`rowsCloud` in `gamemenu.cpp`).
  The row applies at once (2.3). Copy `rowsCloud`'s behaviour: restore the previous value if
  `settings.ini` cannot be written, and keep the row visible while the setting is on even
  when `fe10_cloud_unavailable()` reports a reason, so it can be turned off. Hide it only when
  it is unavailable and off. The help text says changes apply next session.
- Tests to update: `launcher_tests.cpp` finds the Cloud page in `pages` (around line 400)
  and checks every page has 1–7 options; `launcher_session_tests.cpp` opens Appearance
  through `tools-tab` in the first-run case (around line 226) and walks the four tools in
  the installed case (around line 312). Add a Tab-cycle check: every tab opens and none is
  empty.
- Check the strip fits at 860 px wide in the preview.

## 2.3 One save model per screen

Help lines live in `Launcher::view()` (`launcher_screens.cpp`). Appearance already says
"Changes apply immediately to this profile."; give Saves and Controllers the same sentence.
The Settings footer (`#save`, `#reset`, `#cancel`) is in `#preferences`, which `openScreen()`
already hides while a panel is open. Check that nothing shows it again over a panel.

## 2.4 Launcher and in-game names

Renaming only. The launcher Gameplay page is in `setting_pages.hpp`; the in-game "Text and
Battles" and "Game Rules" rows are built in `port/rvl-extra/mods.cpp` (the game-style menu
section, around line 711 and after) and listed in the page table of `gamemenu.cpp`. Pick one
label per key, apply it on both sides, and record the key → label mapping in the plan.

## Docs to update with 2.1 and 2.2

"Settings → Tools → …" and "Settings → Cloud" appear in `README.md`,
`docs/port/SAVE_TRANSFER.md`, `docs/port/CRASH.md`, `docs/port/ROADMAP.md`,
`docs/port/MAC_APP.md`, `docs/port/INPUT.md` and `docs/port/MODS.md`. Search for "Tools" and
"Cloud" after the change.

## Done when

All four items are in, the three test binaries pass on macOS, the plan's status table
lists each item with its commit, and the docs above no longer mention Tools or the Cloud
tab. State what was checked visually and what was not; Windows stays a separate check.
