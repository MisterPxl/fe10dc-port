# Playing from the disc image

The game reads its files straight from the player's disc image; nothing is unpacked. An extracted
disc (a chosen folder, or `<user folder>/game`, to which versions up to 0.3.0 unpacked the image)
works too.

## How it works

- `port/rvl-extra/disc_image.cpp` (`port/include/fe10/disc_image.h`) opens the image with
  [nod](https://github.com/encounter/nod) v2.0.0-alpha.12, which decrypts the Wii partition.
  Formats: WBFS, ISO, RVZ, WIA, CISO, GCZ (tested: WBFS, ISO, RVZ).
- nod is loaded at run time: `libnod.so`, `libnod.dylib` or `nod.dll` beside the program, in
  `../lib`, `../Frameworks` or, in a checkout, `build/tools/nod`. `FE10_NOD=<file>` names another
  one. Without it the setup says that images cannot be read; an extracted disc still works.
  `tools/port/fetch_nod.py`
  downloads the pinned library (SHA-256 checked).
- `dvd_rvl.cpp` reads boot.bin, fst.bin and every file through it, `os_min.cpp` main.dol. Loading,
  movies and music all go through this layer. Mod files still replace disc files.
- Host code that opens game files itself has to ask `fe10_disc_find` / `fe10_disc_read` first: the
  sound engine (`snd_archive.cpp`: the archive is read whole, music in the background after its
  first 256 KB) and the mouse pointer (`pointer.cpp`). A path below `fe10_files_root()` is no host
  file when playing from an image.
- All reads run on one host thread (the game's own threads have small stacks). It keeps the last
  8 files open and reopens the image once after a read error.

## Setup

The chosen image is checked (RFEE01, the revision the program was built from, SHA-1 of main.dol) and stored as `[game] root`
in settings.ini. It must stay where it is: when it is gone, the setup page comes back and says so.

The mod builder's scripts read files. When playing from an image, only the folders a build needs
are written to `<user folder>/modbuild-disc` (or `battle-models-disc` for **Generate Battle
Models**) and removed afterwards, also when the game is closed in between.

Test hooks: `FE10_DISC=<image>` plays from it without dialogs and `fe10_host <image>` works like `fe10_host <files folder>`.
