# Releases without game data

A release (Mac app, Linux AppImage, Windows zip) must hold no bytes of the game. The data
generator (`tools/port/gen_data.py`, host mode) used to compile every data object of `main.dol`
(strings, tables, event and process scripts, floats) into the program as templates. Now the
program holds only how to rebuild them (the same method as the Path of Radiance port):

* **Generator.** For every generated object, each piece of the template that is main.dol bytes
  (as on disc, or in host byte order of 2-, 4- or 8-byte units: `u16`, `u32`, `float`,
  `double`, process-script words, and pointer words whose window address equals the word on
  disc) is checked against main.dol at the object's address, zeroed in the template and listed
  as a copy op (window address, Wii address, length, swap width). Contiguous ops are merged
  (about 8,900). Template bytes that differ from main.dol stay (`data_report.txt`:
  `data from disc: N template byte(s) differ`), as do host pointers (pointer tables, vtables,
  pointers to member functions, mixed objects).
* **Program.** `fe10_data_from_disc` (`port/rvl-extra/os_min.cpp`), called right after
  `fe10_host_init`, reads `sys/main.dol` next to the game's `files/` folder, checks the FNV-1a
  hash of every byte the ops read against the build's (`fe10_dol_ops_hash`) and runs the ops.
  A wrong or missing main.dol stops the start with a message (exit code 2); the first-start
  setup (`gamesetup.cpp`) already checks the SHA-1 of main.dol.
* `FE10_DATA_EMBED=1` in the environment of the build gives the old full templates (for
  comparisons; such a build must never be released). `FE10_DUMP_DATA=F` writes every static
  data object as the game sees it at start; an embed build and a disc build differ only in host
  pointers (checked 2026-12-20, Mac arm64: 7,395 objects, 0 bytes outside host-pointer slots).

Check a package before it goes anywhere:

```sh
python3 -I tools/port/check_release.py "dist/Radiant Dawn.app"
```

It looks for every 32-byte run of main.dol's data sections (as on disc and byte-swapped) in
every file. Counted apart, not failing:

* text runs: string literals that the decompiled C itself contains;
* counting sequences (0, 1, 2, ... in 1-, 2- or 4-byte units);
* tables listed in `tools/port/release_allow.txt` by the SHA-1 of the run: standard tables of
  the libraries the port links (Abseil ASCII tables, JPEG zigzag order, GX register ids of
  Aurora, a Dawn default) and tables that the source spells out (NW4R sound envelope and AXFX
  reverb tables in `lib/ogws` / `rvl-extra/snd_*.cpp`, small tables of the decompiled C such as
  `sTev`, `sTexMtx`, `kDef`). `LIB_TABLES` in check_release.py names the symbols; regenerate with
  `python3 -I tools/port/check_release.py --make-allowlist build/port-gfx/fe10_host` on a
  data-from-disc build with symbols and review what changed. The NW4R dB table `kDbSquare` has
  no symbol (clang puts it in `__ustring`): its runs are listed by hand.

  A run is listed only when all its 32 bytes lie in LIB_TABLES symbols (one, or several back
  to back), so a run reaching into any other object is never allowed. Windows: the .exe has
  no symbol table; link with `/MAP` and pass the map,
  `check_release.py --make-allowlist fe10_host.exe --map fe10_host.map`. The MSVC-name
  patterns in LIB_TABLES also cover the float/double literal constants (`__real@...`) of the
  compiled code: the decompiled functions use the game's constants, so a few of them can lie
  back to back in the game's order. Library tables in Windows layout (Dear ImGui, libpng,
  FreeType, Aurora's THP decoder, ...) get their own patterns when a Windows build shows them.

Any other run fails the check. Result 2026-12-20 (Mac, arm64): data-from-disc build 0 binary
runs (227 text, 21 sequences, 317 library-table runs); before (templates with game data) 1,295.

Not in a release either: the mods made from the player's disc (sharp font, button icons,
refined props, battle models), the HD texture pack, the Wii SD key, a local app icon.

## Version

`port/version.txt` is the version of the release: raise it before building, the tag is `v` + that
number. The packaging scripts refuse a program that says another one. Rules for release notes and
file names, which the updater in the mod menu relies on: [UPDATE.md](UPDATE.md#rules-for-a-release).

## First start (all platforms)

`port/rvl-extra/setupui.cpp` shows one page in the game's window, before the game starts, the same
on Mac, Windows and Linux. Everything is chosen there, **Start** does the rest:

- **Your game**: Choose Disc Image... (ISO, WBFS, RVZ, WIA, CISO, GCZ: what the bundled nod library reads) or
  Choose Extracted Folder... (Dolphin's Extract Entire Disc). The checks of `gamesetup.cpp` run at
  once (RFEE01 revision 1, SHA-1 of main.dol). The button of a disc that fits turns green ("Disc found",
  "Folder found"); pressed again it chooses another one.
- **Mod folder** (optional): one folder for the HD texture pack (Dolphin format, used in place) and the
  Blu-ray "Fire Emblem HD Movie Collection" in any form `tools/mods/hd_movies.py` reads
  ([HD_MOVIES.md](HD_MOVIES.md#from-the-blu-ray)). The page shows what it found in it. Its button is blue without a choice and turns green ("Folder found") once
  something for the game is in the folder.

The HD pack is always built then, without a question: the sharp font with the runes, controller button icons, rounder
map props and battle models on the map (single mods are switched in the mod menu). About 7 CPU minutes: 60 seconds
on a laptop with 8 threads. The page shows a progress bar for each of these parts and for the HD movies
(`port/rvl-extra/modbuild.cpp` runs the bundled `tools/mods/build_all.py`, output in
`<user folder>/mods/.new`, from where the finished mods move into `mods` before the game reads them: a build out
of the mod menu is used from the next start, never under the running game; the movies go straight into `mods`),
and the game starts; it plays from the disc image where it is
([DISC_IMAGE.md](DISC_IMAGE.md)). While only movies are left,
**Play Now** starts the game and they go on in the background; a conversion that was broken off
goes on at the next start (`mods.movies_pending`). `mods.setup=done` in settings.ini keeps the page from
coming back. **Skip** stops the build and starts the game at once with the mods that are finished; what was
not finished is not left behind and not built at the next start. After a failure the page offers **Start Game**
and **Back**. Closing the window stops the build too, and the setup page is shown again at the next start. The mod menu has **Generate HD Pack** and **Set Mod Folder** for later.

After an update that makes a mod differently, "Rebuild Your Mods?" comes once in the same way, with
**Rebuild Now** and **Later** ([MODS.md](MODS.md), "Versions of the built mods").

Test hooks: `FE10_SETUP_PICK=<path>` and `FE10_SETUP_PICK_MODS=<folder>` instead of the file dialogs,
`FE10_SETUP_AUTO=disc,mods,start` (also folder, nopack, play, skip, go, rebuild, later; in the game's window cancel, again) presses buttons
after `FE10_SETUP_AUTO_DELAY` frames (300), `FE10_SETUP_PAGES=1` shows the pages in an automated run
(`FE10_FAST` and so on) too (with `FE10_OFFSCREEN` they need an Aurora patched to draw ImGui without a window), `FE10_NO_MODS_SETUP=1` skips the mods. `FE10_DISC` and the other automated-run
variables keep the old path without pages.

The mod builder is found next to the program: `Contents/Resources/modbuilder` (Mac),
`$APPDIR/usr/share/radiant-dawn/modbuilder` (AppImage), `<exe dir>/modbuilder` (Windows, Linux
folder) or a checkout's `tools/mods/build_all.py` (developer builds; `FE10_MODBUILDER`,
`FE10_MODBUILDER_PY` override). Its layout: `python/` (python-build-standalone CPython 3.11 with
Pillow and numpy in site-packages), `tools/mods`, `tools/mods/button_icons`, `tools/formats`,
`glyphs/` (Kenney input prompts, CC0, pre-rendered to PNG by
`tools/mods/button_icons/prerender.py`: no SVG renderer is needed on the player's machine),
the prebuilt XXH64 helper next to `texkeys.py` (`libxxh64.dylib` / `.so` / `xxh64.dll`) and the C functions of
`lz10.py` and `mathfast.py` in `tools/formats` (`libfast.dylib` / `.so` / `fast.dll`; without them the scripts
make the same files, only much slower). The
scripts run with `-B -E -s -X utf8` (no `-I`: build_all.py imports its sibling scripts).

`ffmpeg/` in it holds a small ffmpeg (about 9 MB) for the Blu-ray movies, built by `tools/ffmpeg/build.sh` from
pinned sources: only the parts `hd_movies.py` needs, LGPL without GPL parts, run as a separate
program (`FE10_FFMPEG` overrides it). The packaging scripts take it from `build/ffmpeg` (Mac),
`build/ffmpeg-linux` (Linux; both are built when missing) and `build\ffmpeg-windows` (Windows;
built beforehand). `tools/ffmpeg/container_build.sh` makes the Linux and Windows ones with docker. For the LGPL, add
the source archive `build/dl/ffmpeg-9.0.3.tar.xz` to the files of a release.

## macOS package

```sh
tools/port/host_build.sh --aurora deps/aurora        # data-from-disc build (no FE10_DATA_EMBED)
tools/macos/make_app.sh -r                           # dist/Radiant Dawn.app + dist/ferd-macOS-arm64.dmg
```

`-r` refuses a build without data-from-disc ops or with embedded data, strips the debug map
(`strip -S`), bundles the mod builder (pinned python-build-standalone 3.11.16 20260901 with its
SHA-256, Pillow 13.0.0, numpy 2.4.6; or `FE10_RELEASE_PYTHON` / `FE10_RELEASE_SITE`), removes
`__pycache__`, pip and console scripts, signs every Mach-O ad hoc, runs `check_release.py`
(Frameworks dylibs, the bundled Python counted as third party) and
`check_paths.py` (no folder of the build machine, its home or the CMake dependency folders in
any file) and makes the DMG (app + Applications link). The glyph pre-render needs a Python with
cairosvg on the build machine (`build/venv`, `brew install cairo`).
