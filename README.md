# Fire Emblem: Radiant Dawn – native port

An unofficial native PC port of *Fire Emblem: Radiant Dawn* (Wii, US release `RFEE01`,
revision 0 or 1). The game code comes from the
[Radiant Dawn decompilation](https://github.com/Cenzo239/radiant-dawn-decomp), compiled with
clang and linked into one native program. Graphics go through
[Aurora](https://github.com/encounter/aurora) (the Wii's GX on WebGPU), sound through a native
mixer, input through SDL3 (keyboard, mouse, Xbox/PlayStation/Switch controllers).

Build and package locally on **macOS 13 or later on Apple Silicon** (Metal) or
**Windows 10/11 x64** (D3D12). Track interactive Windows and macOS package verification in
the [release checks](docs/port/RELEASE_CHECKS.md). Linux is planned.

On top of the original game there is an in-game mod menu with optional extras: rewind, turbo
and enemy-phase speed, mouse control, sharper fonts, controller button icons, battle models on
the map and more (see [Features](#features)).

## Bring your own game – no game data included

This repository contains **source code only**: no disc image, no `main.dol`, no textures,
models, audio, video, text or saves, and no prebuilt app. To build and play it you need **your
own, legally obtained copy** of *Fire Emblem: Radiant Dawn* for the Wii (US version, game ID
`RFEE01`, revision 0 or 1), dumped from your disc (e.g. with CleanRip on a Wii, as `.iso` or
`.wbfs`). The build and launcher verify the US game ID, revision byte and matching
[`main.dol` SHA-1](docs/port/DISC_REVISIONS.md). Both revisions run the same native
game code based on Rev 1. Other regions (`RFEP01`, `RFEJ01`) are unsupported.

The build generates data tables from your `main.dol`, so **a built app is for your own use:
do not share it**, and do not share game files or mods made from them.

This project is not affiliated with, endorsed or sponsored by Nintendo or Intelligent Systems.
*Fire Emblem* is a trademark of Nintendo.

## Build and package

Run the build and packaging commands from your checkout of the desktop launcher source.

### macOS on Apple Silicon

- Xcode Command Line Tools (`xcode-select --install`) and [Homebrew](https://brew.sh):

  ```sh
  brew install cmake ninja pkg-config python sdl3 libpng freetype zstd abseil cairo
  ```

  (`cairo` is only needed for the optional controller button icons.)
- About 6 GB of free disk space (extracted disc in the checkout, the build, and the game files
  the app extracts on its first start).
- An internet connection for the first build: it downloads
  [decomp-toolkit](https://github.com/encounter/decomp-toolkit), clones Aurora at a pinned
  commit, and Aurora's CMake configure fetches its dependencies (Dawn, imgui, fmt, ...; about
  250 MB).

```sh
tools/macos/build.sh "/path/to/Fire Emblem - Radiant Dawn (USA) (Rev 1).wbfs"
```

`build.sh` takes a disc image (`.wbfs`, `.iso`, `.rvz`, ...) or a folder with an already
extracted disc (`files/` and `sys/`). It runs these steps, each skipped when already done:

1. extracts the disc to `orig/RFEE01/` (a folder is linked instead) and checks `main.dol`;
2. `tools/port/rfee01.py` splits `main.dol` with decomp-toolkit for the detected revision
   (no CodeWarrior compiler is needed for the port);
3. clones Aurora into `deps/aurora` at the pinned commit and applies `port/aurora-patches/`;
4. `tools/port/host_build.sh --aurora deps/aurora`: compiles the game (`build/port-gfx/fe10_host`,
   a few minutes on the first run);
5. `tools/macos/make_app.sh`: creates `dist/Radiant Dawn.app`.

Double-click `dist/Radiant Dawn.app` in Finder. You can move it to `/Applications`.
The app bundles the required Homebrew libraries and is signed ad hoc for your Mac.
After pulling updates, rerun `tools/macos/build.sh`. To package an existing build,
run `tools/macos/make_app.sh`. [macOS packaging](docs/port/MAC_APP.md)

### Windows x64

Install the build tools listed in [Windows requirements](docs/port/WINDOWS.md#1-requirements).
From PowerShell in the checkout, build with your local disc image or extracted folder and
stage the package with the same disc tool.

```powershell
.\tools\windows\build.ps1 -Disc 'D:\Wii\Radiant Dawn.iso' -LlvmBin 'C:\llvm-mingw\bin' -Dtk 'C:\tools\dtk.exe'
.\tools\windows\package.ps1 -LlvmBin 'C:\llvm-mingw\bin' -DtkExe 'C:\tools\dtk.exe'
```

Open `dist\Radiant Dawn\fe10_host.exe` from Explorer. If you move the game, move the
entire `Radiant Dawn` folder so the executable can find its DLLs and disc tool.
[Windows packaging](docs/port/WINDOWS.md#packaging-and-first-launch)

## First start

1. Select **Set up game → Choose disc image** for an ISO, WBFS or RVZ. Image import
   requires 3.2 GB of free space and extracts under `disc-images/` in your profile.
   Choose **Use extracted folder** to use an existing folder with `files/` and `sys/`
   in place, such as `orig/RFEE01` from the build.
2. Connect a controller, if using one. Open **Settings → Controls → Controllers and bindings** to check
   the Port 1 assignment, choose a specific device or remap a button or axis.
   [Controller setup and default controls](docs/port/INPUT.md#desktop-controls)
3. Select **Play** when disc verification completes. To end the game and return, save
   your progress in-game first, then choose **F1 → Return to launcher → End session and return**.

The profile holds `settings.ini`, saves, mods, artwork, caches and reports. The defaults are
`~/Library/Application Support/Radiant Dawn/` on macOS and `%APPDATA%\Radiant Dawn\` on
Windows. **Settings → General → Open folder** opens the active profile and related folders.

## Customize the launcher and game

- **Settings** covers graphics, game audio, speed, rules, map aids, rewind and textures.
  Tab switches pages and Left/Right changes a value. Escape asks before it discards pending edits.
  Choose **Save and return** to apply the draft. Startup fullscreen, anti-aliasing and
  anisotropy apply the next time the game starts.
- **Settings → General** lets you change or recheck the installation and queue a shader-cache
  clear for the next app startup. Enable **Direct launch** there to go straight to the game.
  Hold **Shift** while opening the app to show the launcher.
- **Settings → General → Appearance** adjusts launcher music, mute and motion. Use **Choose PNG**
  to set a background, title logo or running window icon, and **Restore** to return to the
  default for that item. [Artwork dimensions and behavior](docs/port/MAC_APP.md#custom-artwork)
- Drop a mod folder or ZIP containing `mod.ini` on Home or **Mods**, then confirm **Install**.
- Drop a [campaign](docs/formats/campaign.md#install-and-play) ZIP the same way, then start it from **Campaigns**. It has its own saves.
  Use the mod list to toggle mods, choose variants and set priority.
  [Package requirements and priority rules](docs/port/MODS.md#launcher-mod-manager)
- Open **Saves** on Home to import Wii or Dolphin saves, export all saves or a single slot,
  and turn cloud saves on or off. [Save transfer](docs/port/SAVE_TRANSFER.md#desktop-launcher)

## Recover a session

After a game failure, **Session recovery** offers a retry, one session without mods, a
graphics reset and diagnostics. Use **Save backups** in recovery or in **Saves** to review
and restore a previous save. **Settings → General → Diagnostics**
opens reports and the last game log and can save a redacted report locally.
[Session recovery and diagnostics](docs/port/CRASH.md#desktop-diagnostics) ·
[Restore a save backup](docs/port/SAVE_TRANSFER.md#restore-an-automatic-backup)

## Features

Open the **mod menu** with **Select+Start** held for half a second (Wii −/+, Xbox View+Menu,
PlayStation Create/Options), **F1**, the **Mod Settings** entry of the map menu, or **Minus** in
the title's file menu. Everything below is off or set to the original behaviour unless noted.

- **Graphics**: window or fullscreen, 16:9 widescreen mode (default), 4:3, MSAA, texture filter,
  internal resolution, battle models on the map; HD texture packs (see below).
- **Speed**: turbo (Tab / RB, hold or toggle, 1.5x–4x), a separate speed for the enemy phase,
  instant text, skipping already read conversations, battle animation options.
- **Rewind**: undo actions in the player phase (R / LB or the map menu entry), with a number of
  uses per chapter and a choice whether the RNG rerolls.
- **Map**: danger zone of all enemies (Y), next unit (N / RT), hidden items, always find buried
  treasure.
- **Game rules**: fixed or maximum level-ups, unlock Hard without a Normal clear.
- **Controls**: keyboard and controller bindings, mouse control of the map and menus, Nintendo
  controllers by label or position, touch input.
- **Saves**: export all saves (a folder usable in Dolphin) or one slot (`.rdsave`), and import
  saves from an export, from Dolphin (`FE10_US.dat`) or from a Wii SD export (`data.bin`); the
  current saves are backed up first. Importing a `data.bin` needs the Wii SD key and IV, which are
  Nintendo's and not included: add them to `settings.ini` as `[saves] wii_sd_key = …` and
  `wii_sd_iv = …` (32 hex digits each).
- **Battle saves** and a crash report dialog (a crash writes a report folder and can keep the
  game running when it is safe to continue).

### Enhancement mods (made from your game files)

Some extras need files generated from your own copy. On macOS, build them with:

```sh
tools/macos/make_mods.sh               # all; or --only font,icons,props,models
```

On Windows, run `.\tools\windows\make_mods.ps1`. Both scripts install into the default
profile's `mods` folder. Switch the enhancements on in the launcher or in the mod menu.

| mod | what it does | time |
|---|---|---|
| `sharp-font` | the game's fonts redrawn at 4x from a vector font | ~4 min |
| `button-icons` | Xbox / PlayStation / Switch button glyphs instead of the Wii Remote's | ~10 s |
| `refined-props` | round barrels, wheels and columns on the maps | ~10 min |
| `battle-models` | map animations for "Battle models on the map" | ~1 h |

The script installs Pillow, numpy and cairosvg into `build/venv`.

**Font.** The sharp font is drawn from **Palatino as installed with macOS**
(`/System/Library/Fonts/Palatino.ttc`); no font file is shipped. To use another font, pass
`--font /path/Regular.otf[,/path/Bold.otf]` or put `.ttf`/`.otf` files in
`~/Library/Application Support/Radiant Dawn/mods/fonts/` (a file with "bold" in its name is
used for the bold variant). If Palatino is missing, the script downloads
[TeX Gyre Pagella](https://www.gust.org.pl/projects/e-foundry/tex-gyre/pagella), a free
Palatino-like font (GUST Font License, ~0.4 MB), from CTAN. Japanese glyphs use Hiragino Sans.

### HD texture packs

**No texture pack comes with this project** – but you can add your own. The port reads
replacement textures in **Dolphin's format** (`tex1_<w>x<h>_<hash>_<fmt>.png` or `.dds`, also
`tex1_<w>x<h>_<hash>_$_<fmt>` palette wildcards and `_mip<n>` mipmaps), so a Dolphin HD pack for
*Radiant Dawn* (`RFEE01`) works as it is.

- **In the game:** mod menu → **Mods** → **Add texture pack…**, then choose the pack's folder or
  `.zip` file. It is copied into the mods folder (an APFS clone when it is on the same disk, so a
  big pack costs no extra space) and turned on.
- **By hand:** put the pack folder into the profile's `mods/` directory
  (**Settings → General → Open folder → Mods** opens it),
  then **Mods** → **Rescan mods folder** or restart. Any layout works: a Dolphin `RFEE01/` folder
  with subfolders, or a mod folder with `textures/portraits|illustrations|fonts|other/` and an
  optional `mod.ini` (name, description, `default = on|off`).
- **Switching:** each pack is a row on the **Mods** page (on/off); the **Textures** page switches
  HD/original per category (portraits, illustrations, fonts, other), and **F2** flips everything
  between HD and original at once to compare.

Packs made from the game are game data: keep them to yourself and never commit them (the
game-data guard refuses them).

#### Make your own pack

From your own copy (the disc in `orig/RFEE01`, set up by `build.sh`):

```sh
build/venv/bin/python3 tools/mods/texkeys.py build/mods/texkeys.tsv          # texture keys
build/venv/bin/python3 tools/mods/extract_textures.py build/textures/src     # decode all textures (~20,000 PNGs)
# upscale build/textures/src/*.png 4x with the tool of your choice into build/textures/up/
# keeping the file names (e.g. Upscayl / Real-ESRGAN, or tools/upscale/up_pt.py below)
build/venv/bin/python3 tools/mods/build_pack.py --keys build/mods/texkeys.tsv --copy \
    --out ~/Library/Application\ Support/Radiant\ Dawn/mods --id hd-textures \
    --name "HD textures" build/textures/up
```

`tools/upscale/up_pt.py MODEL.safetensors IN_DIR OUT_DIR` upscales with any
[spandrel](https://github.com/chaiNNer-org/spandrel)-supported model on the Mac's GPU (needs
`pip install torch spandrel numpy pillow`); it fills colour under transparent pixels and
upscales the alpha channel separately, which avoids dark fringes. A full pack of the whole disc
takes many hours. Packs made from the game are game data: keep them to yourself.

## Known issues

- Closing the window while a map is running can crash on exit (the game state is fine; the
  crash happens during shutdown).
- Movies (THP) play at their original resolution.
- Some rarely used code paths still run from functions that are not fully decompiled yet; if
  one is hit, the crash dialog explains what happened and where the report is.
- The desktop build scripts target Apple Silicon and Windows x64. The
  [experimental iOS build](docs/port/IOS.md) uses a separate workflow.

## Repository layout

- `port/`: the native layer (`port/rvl-extra/`: OS, DVD, NAND, sound, input, graphics glue,
  mods, first-start setup), CMake build, Aurora patches
- `src/game/`: decompiled game functions (from the decompilation project; one file per
  function), `src/tu/`: generated translation units
- `lib/`: SDK, NW4R, HOME Button menu and MSL sources from other public decompilations
- `config/RFEE01/`: decomp-toolkit config and symbols
- `tools/macos/`: build, app and mod scripts; `tools/port/`: build generators and test tools
  (playtest, bot, oracle); `tools/mods/`: mod generators; `tools/formats/`: file format readers
- `docs/port/`: technical notes on the port (boot, graphics, sound, input, mods, rewind, save
  format, app); `docs/`: notes from the decompilation

Developer runs without the app: `build/port-gfx/fe10_host orig/RFEE01/files` (user folder
`~/Library/Application Support/fe10_host`). The game-data guard (`tools/guard/`) checks every
commit and push for game data; install its hooks with `sh tools/guard/install.sh`.

## Credits

- The [Radiant Dawn decompilation](https://github.com/Cenzo239/radiant-dawn-decomp).
- [Aurora](https://github.com/encounter/aurora) (MIT), [decomp-toolkit](https://github.com/encounter/decomp-toolkit),
  [dtk-template](https://github.com/encounter/dtk-template) and [objdiff](https://github.com/encounter/objdiff)
  by encounter and contributors.
- Library sources in `lib/` from [doldecomp/ogws](https://github.com/doldecomp/ogws),
  [koopthekoopa/wii-ipl](https://github.com/koopthekoopa/wii-ipl),
  [SMGCommunity/Petari](https://github.com/SMGCommunity/Petari),
  [xbret/xenoblade](https://github.com/xbret/xenoblade),
  [Nikman800/wiiplay-pc](https://github.com/Nikman800/wiiplay-pc),
  [TeamOrre/xd-decomp](https://github.com/TeamOrre/xd-decomp); their license files are kept
  where they have one.
- Controller button glyphs: "Input Prompts" by [Kenney](https://kenney.nl) (CC0 1.0), see
  `tools/mods/button_icons/kenney/License.txt` and `tools/mods/button_icons/LICENSE.txt`.
- Third-party components of the built app: `tools/macos/THIRD_PARTY.txt`.
- Much of the work was done with the help of AI coding agents and checked against the original
  game.

## License

The project's own code is released under [CC0 1.0](LICENSE). Files under `lib/` keep the
license of the project they come from; Aurora and the other dependencies keep theirs.
