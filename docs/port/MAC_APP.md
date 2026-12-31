# Radiant Dawn.app (macOS)

`tools/macos/build.sh` builds everything from a fresh checkout and ends with
`tools/macos/make_app.sh`, which wraps the game binary into **Radiant Dawn.app**
(default output `dist/`). See the [build guide](../../README.md#build-and-package)
for prerequisites and [first start](../../README.md#first-start) for setup.

```sh
tools/macos/build.sh <disc image or extracted folder>   # all steps
tools/macos/make_app.sh [-o DIR] [-b BIN]                 # only the app, from build/port-gfx/fe10_host
tools/macos/make_mods.sh [--only font,icons,props,models]  # optional mods into the user folder
```

Open the packaged app in Finder. To check the signature before testing,
run `codesign --verify --deep --strict "dist/Radiant Dawn.app"` from the checkout.
Use the [release checks](RELEASE_CHECKS.md) to record fresh-profile results.

## Bundle layout

```
Radiant Dawn.app/Contents/
  MacOS/fe10_host            the game (main executable)
  Frameworks/libnod.dylib    nod, reads the player's disc image
  Frameworks/*.dylib         SDL3, libpng, zstd, freetype, brotli, abseil (from Homebrew,
                             rewritten to @executable_path/../Frameworks by bundle_dylibs.py)
  Resources/AppIcon.icns     launcher portrait from assets/launcher/AppIcon.png
  Resources/LICENSE.txt, THIRD_PARTY.txt
```

The bundle holds no disc files and no mods. It is signed ad hoc (libraries, then the
whole bundle) and never written at run time. The game binary contains data tables generated from
the builder's `main.dol` (tools/port/gen_data.py), so a built app is for the builder's own use.

## At run time

When `fe10_host` runs from an `.app` bundle without a files argument (host_main.cpp
`appBundleSetup`), it:

- uses its own user folder **`~/Library/Application Support/Radiant Dawn`** (`$FE10_USER_DIR`):
  saves (`nand/`), `settings.ini`, `mods/`, extracted images (`disc-images/`), `cache/` (Aurora pipeline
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

1. The launcher checks the saved `[game] root`. If no root is set, it checks the
   original extraction location `<user dir>/game` for older profiles. **Play** appears
   when a tree passes validation. Play hides the launcher and runs the same executable
   in a child process with the verified files directory. The launcher stays alive.
   In the game, choose **F1 → Return to launcher → End session and return**.
   Unsaved progress is lost. After the game exits, the launcher reloads the profile
   and checks the disc again. Closing the game window quits both processes.
2. On first use, open **Set up game**, then **Choose disc image** or **Use extracted folder**. SDL opens the
   corresponding system picker. Cancellation returns to the menu. Validation errors appear
   below the buttons.
3. For an image, a worker checks `dtk disc info` for `RFEE01` revision 0 or 1 and checks for
   3.2 GB of free space. It runs `dtk disc extract` in a temporary directory under
   `<user dir>/disc-images/` and verifies the result before moving it to a new
   `game-<pid>-<timestamp>` folder there. The worker periodically compares the
   logical file sizes in the new `files/` tree with the sum of file lengths
   in `sys/fst.bin`. The bar stays below 100% until verification finishes. Without a
   readable file table, the launcher shows a status message. Closing during extraction
   stops dtk and removes the temporary directory. Once settings point to a new root,
   the launcher deletes the `game-*` extraction it replaced. It also deletes `game-*`
   and `game.partial-*` folders in `disc-images/` that are more than a day old and
   not in use, such as leftovers from an interrupted import. Folders chosen with
   **Use extracted folder** are never deleted.

Builds without the launcher (Linux, the upstream releases) show the setup page of
[RELEASE.md](RELEASE.md) and play an image from where it is ([DISC_IMAGE.md](DISC_IMAGE.md)). The
launcher cannot do that yet: when `[game] root` is an image, it asks for the disc again.
4. A folder is accepted as it is (or its `DATA/` partition folder, or the parent of a picked
   `files/`/`sys/` folder) and not copied.
5. Every tree must have `sys/boot.bin` starting with `RFEE01`, `sys/fst.bin`, `files/`, and a
   `sys/main.dol` whose [SHA-1 matches the revision byte](DISC_REVISIONS.md). On success
   `[game] root` and `[game] source` are saved.

The launcher uses system fonts: Arial for text and Georgia for titles, then Segoe UI,
Tahoma and Times New Roman on Windows, or Helvetica, Geneva and Times on macOS. If no
font or the document loads, an alert explains why the app closes.

A quit request that reaches the hidden launcher during a session, such as **Quit** in
the Dock, takes effect when the game exits. It does not interrupt the game.

See [desktop controls](INPUT.md#desktop-controls) for the launcher and game shortcuts.

`FE10_DISC=<image or folder>` bypasses prelaunch. Automated runs (`FE10_OFFSCREEN`,
`FE10_BOT`, `FE10_FAST`, etc.) exit with a message when nothing is configured.
`FE10_DTK` overrides the dtk binary, `FE10_NOD` the nod library. With `FE10_DISC` an image is
played from where it is.

The [Mods manager](MODS.md#launcher-mod-manager) accepts folders and ZIP packages.
The [Saves manager](SAVE_TRANSFER.md#desktop-launcher) handles local slots and imports
before Play. Both screens are accessible before disc selection.

### General and direct launch

**Settings → General** shows the installed revision and the active files location.
**Installation → Recheck** repeats the tree checks above. It checks for the file table,
without hashing every data file. If validation fails, Home offers setup. **Change game
image or folder** shows the selected source. A valid choice is saved immediately.
Cancellation, failed validation or a settings write error leaves the previous selection
in place. Previous successful image extracts stay on disk, about 3 GB each. Confirm
which folder is active before removing an old copy.

**Folders → Open** reveals game files, mods, local saves or the profile in Finder or
Explorer. It respects profile, mods and NAND overrides. Missing folders are reported
without creating a save. **Shader cache → Clear** shows the current size of Aurora's
pipeline and Dawn databases, including SQLite sidecar files. Confirmation writes
`clear-shader-cache` to the profile. Close the app and reopen it to clear those
files before Aurora initializes. The launcher keeps its databases open while a child
runs, so Play alone does not consume the request. A failed clear is logged and retried
at the next app startup. Texture dumps, settings and saves are outside the file list.

**Direct launch** defaults to off. Enable it and choose **Save and return** to store
`[launcher] direct_launch = on`. Hold **Shift** while opening the packaged app to
bypass it. The standalone preview always opens Home. The shortcut is sampled before
graphics initialization. A failed child opens [Session recovery](CRASH.md#desktop-diagnostics)
and a confirmed F1 return opens Home. Neither automatically launches a second session.

### Launcher appearance

The launcher looks like the game's own menus and is drawn with its own pictures, so it looks the
same before and after setup. It reads no picture or font from the disc.

- **Pictures:** `assets/launcher/ui/*.png`, drawn by `tools/launcher_art/art.py` and `gauntlet.py`
  (numpy and Pillow; noise, curves and lighting, no game file is read). The map shows an invented
  land. The outline of the menu hand follows the pose of the game's cursor closely; its armour is new.
  Run a script again after changing it and commit the PNGs: the build does not run them.
- **In the program:** CMake lists the PNGs in `launcher_pictures.cpp` and the assembler embeds them
  (`.incbin`, about 8 MB). `port/ui/launcher_art.cpp` decodes each one when the theme first asks
  Aurora for `fe10ui://NAME`, with mipmaps, because most are drawn smaller than they are.
- **Theme:** `port/ui/launcher.rcss`, after the rules shared with the in-game settings
  (`theme.rcss`). Bars, plates and parchments stretch as nine-patches: `@spritesheet` gives their
  parts in pixels, so a picture that changes size changes there too.
- **Fonts:** system fonts (`rml_fonts.hpp`). Menus use Palatino, the ribbons Apple Chancery; Windows
  uses Palatino Linotype, and Monotype Corsiva where it is installed, else the Palatino italic.
- **Size:** one 16:9 stage of 1209x680 dp grows and shrinks as a whole (`launcherScale`). In a window
  of another shape the title stays at the top, the bottom line at the bottom and the rest in the middle.
- **Home** keeps the disc, the last save, the mods and the controller on the parchment; the bottom
  line explains the focused button. An import shows its progress on the parchment. **Settings** lists every value of a row; the chosen
  one is a plate. **Saves** shows the six slots as bars: green for the newest save, red while a battle
  save waits, else blue. Its other buttons, and those of **Mods**, stand in the band under the title.
- **Bottom line:** help on the left, keys on the right. **Back** there is a button; a question keeps
  its way out beside it.

`fe10_launcher_shots OUTDIR [WIDTHxHEIGHT] [GAMEROOT]` writes a PNG of every screen without a window
or a GPU (`port/ui/launcher_shots.cpp`, a CPU renderer for RmlUi with a temporary profile):

```bash
build/ui-tools/bin/ninja -C build/ci-gfx fe10_launcher_shots && build/ci-gfx/fe10_launcher_shots build/launcher-shots 1280x720 orig/RFEE01
```

**Settings → General → Appearance** saves launcher preferences immediately. **Reduce
motion** freezes the map and disables cursor motion, panel fades and the Play
transition. A custom PNG remains still. The F1 overlay also respects reduced motion.
**Launcher volume** is a slider from Off to 100% (the default) for the navigation
cues. The launcher has no music. These settings use `[launcher] reduce_motion` and `volume`,
independently of game audio. A profile without `volume` keeps its older settings: `mute = on`
reads as Off, a `music_volume` above 0 as that volume.
`launcher_audio.cpp` synthesizes the navigation cues, releases
the SDL device before starting a game and reopens it on return. A missing playback
device leaves the launcher usable.

The theme of 2026-12-31 was checked with `fe10_launcher_shots` at 1280x720, 1024x768 and 860x680, with and
without a disc. Home was also captured once from a real macOS window (860x680) and matches. Not yet checked:
the other screens in a real window, Windows, a real import. The session test uses
no game data and checks navigation and draft retention, not GPU rendering.

#### Custom artwork

Open **Settings → General → Appearance** before or after disc setup. Each **Choose PNG**
button saves a private copy under the profile's `appearance/` directory. Changes
are independent of the settings draft. **Restore** removes only that profile copy.
Moving the original source file has no effect. Invalid replacements leave the
current image intact. The size limit is 32 MiB per file.

| Profile file | Recommended image | Display |
| --- | --- | --- |
| `background.png` | Landscape, up to 4096 × 4096 | Centered and cropped to fill the window |
| `logo.png` | Wide transparent PNG, up to 4096 × 4096 | Replaces the title ribbon of Home |
| `icon.png` | Square, up to 1024 × 1024 | SDL window icon for the launcher and game process |

Restart the launcher after restoring the default running icon. The installed
bundle, executable and shortcut icons are unchanged. The operating system
controls which running icons it displays.

### Prelaunch settings

**Settings** is available before and after disc selection. Click a tab, or use Tab
and Shift+Tab. Use Up/Down to move, Left/Right to change a value, or click the
value you want. A gold line marks an edited row. **Reset tab** restores only that
tab's defaults in the draft. **Save and return** writes all changed tabs together.
**Cancel** or Escape discards the entire draft, after a **Discard** / **Keep editing**
question when something changed. Unknown keys and untouched custom values survive a
save. A failed write keeps the draft open for retry.

- **General** ends with **Appearance** and **Diagnostics**; **Controls** opens
  **Controllers and bindings**. **Saves** is on Home. Back returns to the same selection
  and preserves pending edits on other tabs. Panels apply their changes immediately,
  independently of the settings draft.
- Graphics, Gameplay, Speed, Map, Rewind and Textures share keys with the game.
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
cmake --build build/ci-gfx --target fe10_launcher fe10_graphics_tests
ctest --test-dir build/ci-gfx -L '^graphics$' --output-on-failure --no-tests=error
FE10_USER_DIR="$PWD/build/launcher-test" build/ci-gfx/fe10_launcher
```

The five graphics tests run without a disc. To also check desktop folder validation
with your own local extract, run `build/ci-gfx/fe10_desktop_tests orig/RFEE01`.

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

Run `tools/macos/test-package.sh` from the checkout for an interactive test with a
fresh profile and NAND. The script runs the packaged executable in an isolated
working directory with a system-only PATH. Pass an app bundle path to test a
different build. For Finder launch and clean-machine verification, follow the
[release checks](RELEASE_CHECKS.md).

`sandbox-exec` with a profile that denies reading the checkout, the extracted disc and Homebrew
provides a separate offscreen check for runtime dependencies:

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

### Desktop and recovery checks (2026-12-14)

On macOS ARM64 with Metal and RFEE01 Rev 0, the packaged app entered the game
directly from a scratch profile. It consumed the pending cache clear, rebuilt both
databases and left an unrelated file intact. The linked binary imports
`CGEventSourceKeyState` from CoreGraphics. The dummy SDL session test exercised the
bypass flag, invalid installation, failure after direct launch and manual retries.
Physical Shift at startup still needs a manual check.

A local RmlUi test driver checked layout bounds for Home, General, the setup choices
and Appearance, launched the packaged game with Play, simulated F1, confirmed return
and checked restored Play focus after exit 42. The 760 × 540 window used disc artwork.
The 3456 × 2234 fullscreen run used synthetic custom PNGs, mute and reduced motion.
SDL reported fullscreen before Play and after return with
`SDL_VIDEO_MAC_FULLSCREEN_SPACES=0`. The default Spaces run stayed windowed despite
a successful fullscreen request. Native Spaces transitions and visual readability
still need manual inspection. The tests checked geometry and state, without a
pixel-by-pixel comparison. An SDL disk recording contained music at 35%, navigation
at music volume zero, and silence under launcher mute.

With the no-mods session argument, the game skipped a test disc overlay. The next
normal session loaded it from the same profile. The desktop tests checked two
validated roots, a rejected replacement and a forced settings-write failure.
A substitute disc tool exercised image staging and cancellation with local Rev 0
system files. A real replacement image and Rev 1 remain to be tested.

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
