# Radiant Dawn.app (macOS)

`tools/macos/build.sh` builds everything from a fresh checkout and ends with
`tools/macos/make_app.sh`, which wraps the game binary into **Radiant Dawn.app**
(default output `dist/`). See README.md for the user-facing steps.

```sh
tools/macos/build.sh <disc image or extracted folder>   # all steps
tools/macos/make_app.sh [-o DIR] [-b BIN] [-d DTK]       # only the app, from build/port-gfx/fe10_host
tools/macos/make_mods.sh [--only font,icons,props,models]  # optional mods into the user folder
```

## Bundle layout

```
Radiant Dawn.app/Contents/
  MacOS/fe10_host            the game (main executable)
  Helpers/dtk                decomp-toolkit, reads the player's disc image on the first start
  Frameworks/*.dylib         SDL3, libpng, zstd, freetype, brotli, abseil (from Homebrew,
                             rewritten to @executable_path/../Frameworks by bundle_dylibs.py)
  Resources/AppIcon.icns     original icon drawn by make_icon.py (a sword before a rising sun)
  Resources/LICENSE.txt, THIRD_PARTY.txt
```

The bundle holds no disc files and no mods. It is signed ad hoc (libraries and dtk, then the
whole bundle) and never written at run time. The game binary contains data tables generated from
the builder's `main.dol` (tools/port/gen_data.py), so a built app is for the builder's own use.

## At run time

When `fe10_host` runs from an `.app` bundle without a files argument (host_main.cpp
`appBundleSetup`), it:

- uses its own user folder **`~/Library/Application Support/Radiant Dawn`** (`$FE10_USER_DIR`):
  saves (`nand/`), `settings.ini`, `mods/`, the extracted game (`game/`), `cache/` (Aurora pipeline
  caches), `crash_reports/`, `save_backups/`, `read_text.bin`, `rewind_uses.txt`;
- finds the game files with `fe10_game_setup` (gamesetup.cpp, below);
- changes into the user folder, so nothing relative ever lands in the bundle.

A bundle that carries `Contents/Resources/game/files` (+ `sys/`) or `Contents/Resources/mods`
uses those instead (private builds only). Environment variables win over everything
(`FE10_USER_DIR`, `FE10_NAND_DIR`, `FE10_MODS_DIR`), and passing a files folder on the command
line skips the bundle setup, so developer and test runs work unchanged.

## Desktop prelaunch

The macOS bundle and packaged Windows executable run `port/ui/prelaunch.cpp` in the
Aurora window before game input and the first game frame. The RmlUi document and RCSS
are embedded at configure time. The focus and document lifetime follow the CC0
[Dusklight UI](https://github.com/TwilitRealm/dusklight/tree/cc279a3/src/dusk/ui) pattern.

1. The launcher checks the saved `[game] root` and then `<user dir>/game`. **Play** appears
   when a tree passes validation. Play hides the launcher and runs the same executable
   in a child process with the verified files directory. The launcher stays alive.
   In the game, choose **F1 → Return to launcher → End session and return**.
   Unsaved progress is lost. After the game exits, the launcher reloads the profile
   and checks the disc again. Closing the game window quits both processes.
2. On first use, select **Choose disc image** or **Use extracted folder**. SDL opens the
   corresponding system picker. Cancellation returns to the menu. Validation errors appear
   above the buttons.
3. For an image, a worker checks `dtk disc info` for `RFEE01` revision 0 or 1 and checks for
   3.2 GB of free space. It runs `dtk disc extract` into `<user dir>/game.partial` and
   verifies the result before moving it to `<user dir>/game`. The worker periodically
   compares the logical file sizes in `game.partial/files` with the sum of file lengths
   in `sys/fst.bin`. The bar stays below 100% until verification finishes. Without a
   readable file table, the launcher shows a status message. Closing during extraction
   waits for the worker to finish.
4. A folder is accepted as it is (or its `DATA/` partition folder, or the parent of a picked
   `files/`/`sys/` folder) and not copied.
5. Every tree must have `sys/boot.bin` starting with `RFEE01`, `sys/fst.bin`, `files/`, and a
   `sys/main.dol` whose [SHA-1 matches the revision byte](DISC_REVISIONS.md). On success
   `[game] root` and `[game] source` are saved.

Use Up/Down, Tab or Shift+Tab to move, Enter or Space to select, and Escape to focus
**Quit**. The D-pad and left stick move focus. The south button selects and the east button
focuses **Quit**. Mouse hover and click use the same focus.

`FE10_DISC=<image or folder>` bypasses prelaunch. Automated runs (`FE10_OFFSCREEN`,
`FE10_BOT`, `FE10_FAST`, etc.) exit with a message when nothing is configured.
`FE10_DTK` overrides the dtk binary.

The [Mods manager](MODS.md#launcher-mod-manager) accepts folders and ZIP packages.
The [Saves manager](SAVE_TRANSFER.md#desktop-launcher) handles local slots and imports
before Play. Both screens are accessible before disc selection.

### Prelaunch settings

**Settings** is available before and after disc selection. Click a tab, or use Tab
and Shift+Tab. Use Up/Down to move, Left/Right to change a value, or click the
arrows on a row. A gold line marks an edited row. **Reset tab** restores only that
tab's defaults in the draft. **Save and return** writes all changed tabs together.
**Cancel** or Escape discards the entire draft. Unknown keys and untouched custom
values survive a save. A failed write keeps the draft open for retry.

- Graphics, Speed, Gameplay, Map, Rewind and Textures share keys with the game.
  Fullscreen at startup, MSAA and anisotropy are read before prelaunch, so changing
  them applies to the game on the next Play. HD texture switches require installed packs.
- Audio controls the native stereo mix, including movies. `audio.volume` defaults to
  100 percent. `audio.mute` defaults to off and keeps the selected volume.
  `FE10_SND_VOLUME` overrides both controls for diagnostics.
- The pipeline badge shows Aurora's outstanding jobs, including work in progress.
  Aurora restores known pipelines from the local cache during startup. The first
  encounter with new materials can still cause compilation during gameplay.
  Play never waits for the queue to empty.

### Cold pipeline precompilation

Pass `-p path/to/cache/pipeline_cache.db` to `tools/macos/make_app.sh` or
`-PipelineCache path\to\pipeline_cache.db` to `tools/windows/package.ps1` to include
an optional local seed in the app resources or next to the executable on Windows.
Use a trusted cache from the same Aurora build. The exporter reads committed SQLite
rows including WAL updates and writes only the schema version and pipeline descriptors.
Keep the resulting database out of source control. Without a seed the first launch
learns pipelines as they appear. New materials and render settings can still need work.

Set `FE10_TRACE_PIPELINES=1` to log elapsed milliseconds from Aurora initialization,
the queued count and the created count. Frame 0 is the return from initialization.
`tools/port/pipeline_bench.py` runs two packaged builds with separate scratch profiles
and copies the unseeded run's cache into a fresh profile for the warm pass.

```sh
python3 -I tools/port/pipeline_bench.py \
  "build/pipeline-cold/Radiant Dawn.app" "build/pipeline-seeded/Radiant Dawn.app" \
  orig/RFEE01 build/pipeline-results --backend Metal
```

On 2026-12-14, the packaged comparison on macOS ARM64 used Metal, RFEE01 Rev 0,
640×480 offscreen, fast forward and a local Prologue input replay. The seeded package
imported all 15 descriptors. These are game-process timings. The cold profiles began
with an empty application cache while OS and driver caches could already be warm.

| Cache | Init (ms) | Queued at init | Queued at frame 6,600 | Created by frame 6,600 |
|---|---:|---:|---:|---:|
| Empty | 77 | 0 | 10 | 5 |
| Empty with 15 local descriptors | 76 | 15 | 0 | 15 |
| Reused | 58 | 15 | 0 | 15 |

The seed moved compilation earlier for the captured materials. An earlier unseeded
measurement took 3,136 ms to initialize, so elapsed times vary between runs. The
[Windows D3D12 comparison](WINDOWS.md#phase-2-launcher-validation-still-required) remains open.

### Preview without a game build

With an Aurora build directory configured as in the `gfx` job in
`.github/workflows/host-objects.yml`, build the standalone target. It stages `dtk` next
to the executable, using the copy in `build/tools` or downloading the version pinned in
`configure.py`. A macOS preview bundle needs `Contents/Resources/` and `Contents/Helpers/dtk`.
Finder launches use the separate `FE10 Launcher Preview` application support directory.
**Play** prints the selected folder and exits.

```sh
cmake --build build/ci-gfx --target fe10_launcher fe10_launcher_tests fe10_mod_install_tests fe10_save_manager_tests
build/ci-gfx/fe10_launcher_tests
build/ci-gfx/fe10_mod_install_tests
build/ci-gfx/fe10_save_manager_tests
FE10_USER_DIR="$PWD/build/launcher-test" build/ci-gfx/fe10_launcher
```

On 2026-12-14 the macOS ARM64 preview rendered on Metal. Resizing, keyboard navigation,
mouse selection, cancelling the SDL picker, rejecting an incomplete folder and
quitting worked. The preview imported a Rev 0 ISO through the picker, displayed
extraction progress and returned the verified folder. The packaged app launched
via Play with that folder and the preview's 1x resolution setting. Cancelling an
audio edit kept the saved volume. Separate 2,500-frame WAV captures verified
silence with mute on and nonzero samples with mute off.
The packaged game imported a Rev 0 ISO via `FE10_DISC`, created a test save and ran a
prologue battle. See [disc revision checks](DISC_REVISIONS.md) for the limits of this test.

## Saves are never touched by a rebuild

`make_app.sh` only replaces the `.app` itself (it refuses any other path). The game keeps
`save_backups/<date-time>-start|write/` next to `nand/` (nand_host.cpp): a copy of the save files
at every start and before the first save write per 10 minutes, only when they differ from the
newest copy (newest 60 kept). `tools/macos/backup_saves.sh` copies `nand/`, `settings.ini`,
`rewind_uses.txt`, `read_text.bin` to `~/Library/Application Support/Radiant Dawn Backups/`.

## Testing an app build

`sandbox-exec` with a profile that denies reading the checkout, the extracted disc and Homebrew
proves the app is self-contained:

```
(version 1)
(allow default)
(deny file-read* (subpath "/Users/<you>/<checkout>"))
(deny file-read* (subpath "/opt/homebrew"))
```

```sh
HOME=<scratch home> FE10_USER_DIR=<scratch>/user FE10_DISC=<disc image> \
  FE10_OFFSCREEN=1 FE10_SND_OUT=null FE10_FAST=1 FE10_QUIT_FRAME=6000 \
  FE10_SHOT=3600,5800 FE10_SHOT_DIR=<dir> sandbox-exec -f deny.sb "<app>/Contents/MacOS/fe10_host"
```

### Session lifecycle checks (2026-12-14)

The launcher waits for the child to release the user profile. The game signals a
confirmed return through exit status 42. A normal window close ends both programs.
A nonzero failure restores the launcher with an error. Developer runs with an explicit
files directory still start directly, without the return command.

On macOS ARM64, a scratch-profile driver sent an SDL file drop for a deflated ZIP,
confirmed it, toggled the installed mod, visited Saves and launched the packaged Rev 0
game. Simulated Down and Return on the confirmation page produced status 42 and
restored the launcher. A separate RmlUi pointer test dragged the first of two
fixtures onto the second and verified the order in settings.ini. A separate Finder test is described below. Explorer remains untested.

During an earlier windowed test, GX submitted a draw after Aurora rejected a frame.
The log reported vertex and index writes outside a frame before a fault in
`aurora::gfx::get_render_target_layout` from `push_gx_draw` at frame 378.
`gx_aurora.cpp` now waits for a new frame while allowing the main thread to pump
events. With SDL minimize and restore events injected between frame end and begin,
the test observed the unavailable surface, waited, resumed rendering and reached
the confirmed return at frame 115. Native fullscreen transitions still need testing.

### Finder and save dialogs (2026-12-14)

The Metal preview used an isolated user directory, mods folder and synthetic NAND.
Dragging a deflated ZIP from Finder onto Home and a folder onto Mods showed the
installation prompt with Cancel focused. After confirmation, both installed
`mod.ini` files matched their sources byte for byte. `FE10_TRACE_LAUNCHER=1`
logs file drop events and focus changes without logging the dropped paths.

The native Save panel exported slot 2 with its battle save to an accented
`.rdsave` filename. The Open panel selected that file for import into empty
slot 1. Both slots then showed the same chapter and battle save. The folder
picker exported the whole NAND save pair, then restored that export after the
slot change. Both `FE10_US.dat` and `banner.bin` matched the initial fixtures.
The changed pair was backed up before restoration. Canceling the file picker
returned to Saves. The Wii SD test remains a separate backend check.
