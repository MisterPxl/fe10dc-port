# Fire Emblem: Radiant Dawn – native port

**Playable start to finish**, from the prologue to the ending.

[![Install With Decomp Buddy](https://decompbuddy.com/install-button.svg)](https://decompbuddy.com/games/fire-emblem-radiant-dawn-wii?install)

Radiant Dawn, running natively on Mac, Linux and Windows. No emulator: the game code comes from
the [Radiant Dawn decompilation](https://github.com/Cenzo239/radiant-dawn-decomp) and is compiled
into a regular program, with modern graphics, sound and controller support.

It's the sister project of the Path of Radiance port
([fe9-port](https://github.com/Cenzo239/fe9-port)).

## You need your own copy

There is **no game data** in this repository. You need your own Wii disc of *Fire Emblem:
Radiant Dawn* (US version, `RFEE01`, revision 0 or 1) as a disc image
(`.iso`, `.wbfs`, `.rvz`, `.wia`, `.ciso`, `.gcz`) or as an extracted disc folder. On the first
start the game asks for it. The launcher (Mac and Windows builds of this repository) unpacks an
image once into its own folder; the downloads play straight from it, so leave the file where it is.
Other regions are not supported.

The downloads contain no game data either: the game reads it from your disc files at every start.
Don't share the game files, or mods and local builds made from them.

Not affiliated with Nintendo or Intelligent Systems. *Fire Emblem* is a trademark of Nintendo.

## Getting it

The upstream project publishes downloads on its
[Releases](https://github.com/Cenzo239/fe10dc-port/releases) page. They start with a simpler setup
window instead of the desktop launcher described below.

**Easy setup in two steps:**

1. **Download and open the release** for your system from the [Releases](https://github.com/Cenzo239/fe10dc-port/releases) page.
2. **Choose your disc image** in the window that opens, optionally set your mod folder, and press
   **Start**.

The game plays straight from your disc image. Nothing gets unpacked.

| Download | Opening it the first time |
|---|---|
| **Mac** (Apple Silicon, tested on macOS 26, older versions untested) | `ferd-macOS-arm64.dmg`: drag *Radiant Dawn* to Applications. The first start is blocked because the app isn't signed by Apple: *System Settings* > *Privacy & Security* > *Open Anyway*. |
| **Windows** (x64) | `ferd-windows-x86_64.zip`: unzip it and run `fe10_host.exe`. On an "unknown publisher" warning: *More info* > *Run anyway*. |
| **Linux** (x86-64, Vulkan, Ubuntu 24.04 or newer) | `ferd-linux-x86_64.AppImage`: `chmod +x`, then start it. |

To get the launcher (Mac and Windows), build the game yourself, see [below](#building-it-yourself).


## First start

Mac and Windows builds open the launcher:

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

On Linux one window asks for everything instead: your game, and optionally a mod folder. **Start** does
the rest and makes the HD pack once (**Skip** starts the game right away).

**HD pack and mod folder.** In the game, open the mod menu → **Mods**:

- **Generate HD Pack** makes battle models for the map, sharp fonts, button icons and rounder map
  props from your game. Made only once: this can take up to 5 minutes on slower computers. It needs 300 to 500 MB of disk space.
- **Set Mod Folder** takes a folder with your HD texture pack (Dolphin format) or your
  *Fire Emblem HD Movie Collection* Blu-ray ([formats](docs/port/HD_MOVIES.md#from-the-blu-ray),
  without copy protection). The movies need about 900 MB of extra disk space.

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

## Controls

### Keyboard

| Keys | |
|---|---|
| W A S D | cursor |
| X, Space or Return | confirm |
| Z, Backspace or Escape | back |
| Arrow keys | move the map camera (directions in menus) |
| C / E / M | next unit / unit status and help / map menu |
| V / R / Tab | danger zone / rewind / turbo |
| F5 / F9 | save a checkpoint / load the newest (when checkpoints are on) |
| P / Q | conditions, skip / camera mode |
| J L I K | turn and tilt the camera |
| F11 | window / fullscreen |

Every key and controller button can be changed in the mod menu under **Controls > Button Bindings**.

## What's new compared to the original

Everything is optional and can be switched in the mod menu. A few things are on from the start:
the HD pack made on the first start, mouse control, unit portraits in the base menus, and Hard mode
without a Normal clear. Options that change how the game plays or reveal hidden things (marked hidden
items, always finding buried treasure) are off until you switch them on. With everything off,
the game plays like the original.

Open the mod menu with **F1**, by holding **Select+Start** (Xbox View+Menu, PlayStation
Create/Options), or from **Mod Settings** in the map menu.

- **Checkpoints**: save at any moment of your turn and load it again later, even after closing the game; export and import as files
- **Rewind** a turn or a single action while the map shows the moment you pick, with a choice whether the RNG rerolls
- **Restart** the chapter from the map menu: from its start, the base or the preparations
- **Speed:** turbo, a separate speed for the enemy phase, faster battle animations, instant text
- **Mouse control** on the map and in menus, **keyboard controls** with your own keys
- **Danger zone** for enemy ranges, next unit, hidden items
- **Camera** on the right stick (turn and tilt), unit status on one button
- **Graphics:** widescreen, higher resolution, MSAA, texture filtering, black instead of ornamental side borders (for OLED screens)
- **HD textures** (any Dolphin-format pack), **sharper font**, **button icons** for
  Xbox / PlayStation / Switch, **rounder map props**
- **HD movies** from your own Blu-ray or your own WebM files, with English subtitles
  ([how to](docs/port/HD_MOVIES.md))
- **Battle models on the map** instead of the small map models
- **Game rules:** Casual and Ironman mode, stronger or weaker enemies and bosses, five kinds of level-ups, faster EXP and weapon ranks, unbreakable weapons, no range penalty for
  bows; Hard mode without a Normal clear, with the weapon triangle, affinity or enemy ranges if you like
- **Saves:** import and export Dolphin saves, and bring over your *Path of Radiance* clear data
  (a GameCube save or a save from the Path of Radiance port)
- **Updates** from the mod menu: looks for a new version when you ask it to (or at every start, if
  you switch that on), installs it and restarts
- A crash report window instead of a silent crash, with a button that fills in a GitHub issue for you

## Where your files go

Saves, settings, mods and crash reports all go to one folder, so updating or deleting the game
never deletes them:

- **Mac:** `~/Library/Application Support/Radiant Dawn`
- **Windows:** `%APPDATA%\Radiant Dawn`
- **Linux:** `~/.local/share/Radiant Dawn`, or a `Radiant Dawn Data` folder next to the AppImage
  if you want it portable (your saves still stay in `~/.local/share/Radiant Dawn`)

## Building it yourself

One script per platform builds the game from this repository. It needs your disc image, a few
developer tools and an internet connection the first time:

| | |
|---|---|
| **Mac** | `tools/macos/build.sh <disc>` makes `dist/Radiant Dawn.app`. |
| **Linux** | `tools/linux/build.sh <disc>`, then `tools/linux/package.sh --appimage` makes `dist/Radiant_Dawn-x86_64.AppImage`. |
| **Windows** | `tools\windows\build.ps1 -Disc <disc> …`, then `tools\windows\package.ps1` makes the folder `dist\Radiant Dawn\`; start `fe10_host.exe`. |

Everything else is in [docs/port/BUILDING.md](docs/port/BUILDING.md): requirements, the build on
each platform, the enhancement mods and HD texture packs. Platform notes:
[docs/port/MAC_APP.md](docs/port/MAC_APP.md), [docs/port/LINUX.md](docs/port/LINUX.md),
[docs/port/WINDOWS.md](docs/port/WINDOWS.md).

A guard (`tools/guard/`, hooks and CI) keeps game files out of the repository.

## Known issues

- A few rarely used code paths are not fully decompiled yet; if one is hit, the crash window says
  what happened and lets you report it on GitHub.
- The desktop launcher runs on Apple Silicon and Windows x64. Linux uses the setup window, and the
  [experimental iOS build](docs/port/IOS.md) has its own workflow.
- Intel Macs and Windows on ARM are not supported.

## Credits

- The [Radiant Dawn decompilation](https://github.com/Cenzo239/radiant-dawn-decomp) and
  everything it builds on: decomp-toolkit, dtk-template and objdiff by encounter, and the library
  sources in `lib/` from [doldecomp/ogws](https://github.com/doldecomp/ogws),
  [koopthekoopa/wii-ipl](https://github.com/koopthekoopa/wii-ipl),
  [SMGCommunity/Petari](https://github.com/SMGCommunity/Petari),
  [xbret/xenoblade](https://github.com/xbret/xenoblade),
  [Nikman800/wiiplay-pc](https://github.com/Nikman800/wiiplay-pc) and
  [TeamOrre/xd-decomp](https://github.com/TeamOrre/xd-decomp).
- [Aurora](https://github.com/encounter/aurora) by encounter, with Dawn, SDL3 and Dear ImGui,
  and FFmpeg, libvpx and Opus for the HD movies (licenses in [tools/macos/THIRD_PARTY.txt](tools/macos/THIRD_PARTY.txt),
  [tools/windows/THIRD_PARTY.txt](tools/windows/THIRD_PARTY.txt) and
  [tools/linux/THIRD_PARTY.txt](tools/linux/THIRD_PARTY.txt)).
- Button icons from Kenney's Input Prompts (CC0).
- The Windows port was contributed by [MisterPxl](https://github.com/MisterPxl)
  ([pull request #1](https://github.com/Cenzo239/fe10dc-port/pull/1)).
- A lot of this was written together with AI coding agents and checked against the real game
  in Dolphin.

## License

Our own code is [CC0 1.0](LICENSE). Files under `lib/` and other code from other projects keep
their original license.
