# Linux x86-64 Native Port

Status (2026-12-17): builds with clang 23 + lld on Garuda Linux (glibc 2.44), runs on Vulkan (Dawn) on
an NVIDIA RTX 4080, sound through SDL3 (PipeWire/PulseAudio/ALSA). Bot runs without a crash or hang:
new game to the prologue map, prologue (10 turns), 1-1 to the start of 1-5, 2-1; with the HD texture
pack, battle models and button icons: prologue and 1-1 onward. Not yet tested by hand with a window,
controller and sound, and no `ppcdiff` / `vtest` run yet.

Build: `tools/linux/build.sh DISC` ([BUILDING.md](BUILDING.md) "Linux"). Package: `tools/linux/package.sh [--appimage] [--mods DIR]`.

## Design: the Windows memory model on ELF

Linux x86-64 can map addresses below 4 GB, so the port uses the Windows layout
(docs/port/WINDOWS.md 3.2), not the macOS one:

- `FE10_WIN_BASE = 0` (`FE10_LOWWIN` in `fe10/host.h` / `fe10/endian.h`): a Wii address is the host address.
- `fe10_host` is a non-PIE ELF linked at `0x40000000` (`-no-pie -Wl,--image-base=0x40000000`,
  lld): its globals are below 4 GB, so `fe10_c32` of a host global is its address (no alias segment).
  `fe10_text_lo/hi` come from `__executable_start` / `etext`.
- Regions (`os_min.cpp`): HOSTMEM and WIDE are anonymous `mmap(MAP_FIXED_NOREPLACE)`; MEM1/MEM2 and their
  uncached mirrors (0xC0000000 / 0xD0000000) map the same `memfd` twice. `heapover.cpp` reserves
  0x50000000.. and the MEM2 extension (PROT_NONE) and makes them writable on first use.
- `host_main.cpp` re-executes itself once with `personality(ADDR_NO_RANDOMIZE)`: with randomisation
  the kernel puts the brk heap up to 1 GB after the executable, which sometimes hit 0x50000000
  (seen in about 1 start in 6). `FE10_ASLR=1` skips that.
- Code is compiled as clang's default (PIE code model); absolute data symbols (`gen_data.py`) are
  reached RIP-relative from 0x40000000, as on Windows.

## Link preparation (ELF)

- `gen_data.py`: `IS_LINUX`/`IS_X86` (no `_` prefix, x86 `jmp` forwarders, vptmf thunks with `this` in
  `rdi`, Itanium x86 PTMF `{fn, delta}`); system symbols from the shared libraries (`nm -D`) plus
  `libc_nonshared.a` (otherwise `atexit` became an abort stub); linker-made symbols (`__start_*`,
  `__stop_*`, `__executable_start`, `etext`) are never stubbed.
- `host_link.py`: an ELF64 symbol reader; duplicate strong definitions become `STB_WEAK` in a copy of
  the object; C++ static initialisers (`.init_array*`) are renamed to `fe10_initfn` with llvm-objcopy,
  run by `host_main.cpp` between `__start_fe10_initfn` and `__stop_fe10_initfn`; `objects.txt` is a
  response file with quoted paths (the checkout path may contain spaces).
- `host_sources.py` applies `win64_abi.py` on Linux too: a shim calls with the callee's own parameter
  types (right under any ABI), and the narrow-return casts are needed on x86-64 SysV as well (`setcc`
  writes only `al`). No `-fgnuc-version` on Linux: with `__GNUC__` but without `__STDC__`
  (`-fms-compatibility` drops it in C) glibc's `<sys/cdefs.h>` refuses to compile.
- `mwcc_compat.h` defines glibc's `__extern_always_inline` for C++ game files (their `<string.h>`
  overloads need it without `__GNUC__`). `fn_800F7890.cpp` gets `-fms-compatibility-version=19`
  (`char16_t` in libstdc++'s `<type_traits>`).

## Faults, threads, crash reports

- `os_min.cpp`: the Windows Zydis emulation (sign-extended Wii pointers, null page, GX pipe and
  hardware registers, misaligned SSE, `div` by 0) runs from a `SIGSEGV`/`SIGBUS`/`SIGFPE` handler: the
  ucontext is copied into a small `CONTEXT` struct with the Win32 field names and back. A `#GP`
  (trap 13: misaligned SSE, non-canonical address) reports no address, so it is handled like the
  Windows `~0` case (address from the decoded instruction).
- `os_rvl.cpp`: pthreads on window stacks as on macOS; preemption by `SIGUSR2`, the handler checks the
  interrupted `rip` (game text between the host_link markers, not this layer's `fe10os` section) and
  `rsp` (the thread's own window stack). `pthread_kill` is only sent to started, living threads (glibc
  dereferences the handle: a thread not started yet crashed the timer thread).
- `crashreport.cpp`: the POSIX version, with x86 registers, `process_vm_readv` for safe reads, and a
  Zydis-based skip (a load into a register gives 0, a store is dropped, a call through a bad pointer
  returns 0). The alert is an SDL message box in a child process (`--fe10-crash-dialog`).

## Platform services

- Sound: `snd_output.cpp` SDL3 audio stream, 32 kHz float stereo, fed from the existing ring.
- Shift-JIS file names (`dvd_rvl.cpp`): glibc `iconv` (CP932).
- Dialogs (first start, texture pack, saves): the desktop's file chooser through xdg-desktop-portal
  (SDL3 file dialog, `fe10/filedialog.h`, driver forced to `portal`); no zenity or kdialog (zenity
  crashed on the AppImage's libpng; KDE's own dialog looks better). Errors: SDL message boxes.
- SHA-1 of `main.dol`: `fe10/sha1.h` (no crypto library). AES for Wii `data.bin` import: OpenSSL's
  libcrypto, loaded with `dlopen` when needed.
- Folders: `$XDG_DATA_HOME/Radiant Dawn` (default `~/.local/share/Radiant Dawn`); portable mode with a
  `Radiant Dawn Data` folder next to the AppImage / executable (settings, mods, game files; the saves
  stay in the user folder's `nand/`); `FE10_USER_DIR` wins.
- Cloud saves (iCloud) are off on Linux.

## Packaging (`tools/linux/package.sh`)

AppDir `dist/Radiant Dawn/`: `AppRun`, `usr/bin/fe10_host`, `usr/lib` (all libraries except the base
system: glibc, GPU driver, Vulkan loader, X11/Wayland, sound servers; also `libnod.so`, which reads
the disc image, [DISC_IMAGE.md](DISC_IMAGE.md)), `usr/lib/compat` (libstdc++,
libgcc_s, used only when the system's are older),
`usr/share/radiant-dawn/mods` (bundled mods: `AppRun` exports `FE10_BUNDLED_MODS`, `host_main.cpp`
links each into the user's mods folder unless a real folder of that name is there). `--appimage`
packs it with appimagetool 1.9.0 (downloaded once into `build/tools`). The package only runs on
distributions whose glibc is at least the build machine's. `tools/linux/container_build.sh` builds in an
Ubuntu 24.04 container (clang 20, SDL3 built from source) into `build/port-u22` and `dist/u22`: that
package needs glibc 2.38 (Ubuntu 24.04+, Debian 13, Fedora 39+, current Arch/SteamOS). Ubuntu 22.04
does not link: the prebuilt Dawn of Aurora uses glibc 2.38 (`__isoc23_*`) and GCC 13's libstdc++; building
Dawn from source would lift that. Found on the way: `llvm-nm -D` prints versioned names
(`SDL_SetHint@@SDL3_0.0.0`); without stripping the version every SDL call became an abort stub, and
`ldd` paths with spaces need care. appimagetool in the container lacks `desktop-file-validate`, so the
AppImage step there runs on the host (same AppDir).

## Enhancement mods (`tools/linux/make_mods.sh`)

The Linux version of `tools/macos/make_mods.sh`: sharp font (TeX Gyre Pagella or URW P052 when
installed, else Pagella from CTAN; Japanese from Noto Sans CJK), button icons, refined props, battle
models, all made from the player's own `files/`. Like the HD pack they are game data: never commit or share them.

## Fixes in shared game code found on Linux

- `statCardPanelsSpawn` (`rG fn_800C1220.cpp`) was defined `void` but `battleSceneNameWindowsStart` uses its result (the new
  process). On the Wii `r3` still held it, arm64 happened to keep it in `x0`; on x86-64 `rax` was
  garbage and 1-1's first battle aborted in `fe10_c32`. It returns the process under `TARGET_PC` now.
- The `FE10_HOST_FILE_DEFS` entries of `sources.cmake` joined several options with `;`, which split
  the entry in CMake's `foreach` (an entry with a define and an include directory broke the configure).
  The parts are separated by `|` now.

## 4K / HiDPI (2026-12-19)

Checked on a 3840x2160 screen at 250 % (KDE, Wayland): Aurora opens the window with
`SDL_WINDOW_HIGH_PIXEL_DENSITY`, so the game renders at physical pixels: fullscreen 3840x2160 (the
16:9 picture 3771x2160), the default window 1280x828 logical = 3200x2070 pixels. `mods.cpp` logs one
line per window size (`fe10: window ...`: logical size, pixels, density, display, mode, video driver).
Fullscreen is the default at start (`graphics.fullscreen`, as on the other systems); F11 (or Alt+Return) writes the
new state to settings.ini, so the next start keeps it. `tools/linux/make_mods.sh --scale 8` draws the
sharp font at 8x for 4K screens (181 MB instead of 90 MB; resident memory of the game unchanged).
