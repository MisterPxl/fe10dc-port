# Virtual file system (VFS)

For port developers. Source: `port/include/fe10/vfs.hpp` (API), `port/rvl-extra/dvd_rvl.cpp`
(implementation, the RVL DVD API over the extracted disc), `port/rvl-extra/snd_archive.cpp`
and `port/rvl-extra/snd_engine.cpp` (sound). Mod authors: [MOD_FORMAT.md](MOD_FORMAT.md) and
[MODDING_GUIDE.md](MODDING_GUIDE.md). Mod layer: [MODS.md](MODS.md).

Status: M3.1 of [ROADMAP.md](ROADMAP.md). Checks so far
(2026-12-14, macOS ARM64, RFEE01 Rev 0): the six graphics suites pass, including the
catalog tests in `port/ui/launcher_tests.cpp` (`mod_manifests`) and the installer tests.
`FE10_VFS_SELFTEST` passes against the real FST. A 50-second fast-forward session loaded a
`mod.json` mod (a replaced stream file, a replaced `FE10Data.cms` under a differently cased
name, a new file under `overlay/`) and a `mod.ini` mod (a new file under `files/`), and
skipped a mod whose dependency is not installed. Not checked yet: the game itself opening a
mod-added file, a replaced stream being played, the launcher Mods screen with real packages,
and everything on Windows x64.

## Self-test

`FE10_VFS_SELFTEST=1` makes `DVDInit` exercise the API against the loaded disc (buffer over a
disc file, entry number kept, original data, removal, a new file found by the game's lookup
in another letter case and by a relative path, removal and re-use of its entry, refusal of an
empty path and of a directory, a folder shown under a second name with `link_folder`) and print `fe10: VFS self-test passed` or one line per failed
check. With a list instead of `1` (`FE10_VFS_SELFTEST=Sound/strm/x.brstm:zz/new.bin`), it
also prints for each disc path its entry number, length, source (`buffer`, `mod` or `disc`)
and host file, or `missing`. Use it to see which mod's file a path resolves to.

## Resolution order

Every file the game opens through the DVD API, and every file the sound engine opens, is
resolved in this order:

1. an in-memory buffer registered with `fe10::vfs::add_buffer()`;
2. the file of the highest-priority enabled mod that ships `<mod>/files/<disc path>` (or
   `overlay/`, or the same inside the selected variant folder);
3. the file of the extracted disc (`orig/<ver>/files/`, or the folder the launcher chose).

In the code, an entry holds `mem` (buffer), `host` (mod file) and its disc path. `readEntry()`
reads `mem` first, then `host`, else the disc file.

## The entry table

`gFst` is one vector of `Entry`:

| Range | Content |
|---|---|
| `0 .. gDiscCount-1` | The disc's own FST, read from `sys/fst.bin` next to the files folder. Entry numbers, directory order and `DVDConvertPathToEntrynum` behave as on the Wii. |
| `gDiscCount ..` | New files, in creation order. They have no directory entry, offset 0 and disc length 0. |

Capacity is reserved at load (`FST count + 32768`), so the vector never reallocates under
readers. Two indexes sit next to it: `gIndex` (a multimap from the lookup key to the disc's
file entries, fixed after load) and `gVirtual` (key to new file).

`vfs::key(path)` is the lookup key: backslashes become `/`, leading, trailing and repeated `/`
are removed, and ASCII letters are lower-cased. Only ASCII letters fold.

### Loading

`loadFst()` runs once, from `DVDInit` or from the first lookup. After parsing the FST it
calls `applyOverlay()`, then `fe10_battle_models_apply()`.

`applyOverlay()` returns at once when the session runs without mods
(`fe10_session_mods_disabled()`). Otherwise it:

1. calls `fe10::mods::discover()` on the mods folder (manifests, dependencies, port version);
2. orders the mods with `order_by_priority(mods, read_order(), disc = true)`;
3. walks the mods from the lowest priority to the highest, so the highest is applied last and
   wins, and for each one that `enabled()` takes the active root (the selected variant) and
   its `disc_folders()` (`files`, then `overlay`);
4. for each file below those folders (hidden names skipped, linked folders followed): if the key
   matches disc entries, sets their `host` and length (the entry number and offset stay);
   otherwise creates a new file with `setNewFile()`.

It logs one line per file and a total to stderr (`fe10: mod file ... -> ...`). Mod files are
applied once; a change on disk or in the launcher applies at the next game session.

## Lookup rules

Names have two forms.

- **Game form.** The FST stores names in Shift-JIS (for example `ymu/knight1_sp_\x82\x86`).
  `DVDConvertPathToEntrynum` compares path components with `Entry.name` (Shift-JIS)
  case-insensitively (`strncasecmp`), supports `.` and `..`, and treats a leading `/` as the
  root; other paths are relative to the current directory (the game does not call
  `DVDChangeDir`).
- **Host form.** The extracted disc and mod packages use UTF-8 names. `Entry.path` is the
  UTF-8 form of each FST name, made by `hostName()`: CoreFoundation Shift-JIS on macOS,
  `MultiByteToWideChar` with code page 932 on Windows. On another platform a non-ASCII name
  is logged as not convertible and kept as it is.

The `fe10::vfs` functions take host form. `lookupHost()` tries the walk in host form (this
finds ASCII names and new files), and for a path with non-ASCII bytes looks the key up in
`gIndex`.

When the walk does not find a component, `lookupNew()` builds the full path (the directory's
path plus the rest, converted to host form when it came from the game) and looks it up in
`gVirtual`. This is how a new file is found by its full path, in a directory that exists on
the disc or not. A new file whose only data was a removed buffer is `gone` and is not found.

A path containing `~/` is reserved for the virtual battle-model folders
(`battlemodels.cpp`): it calls `fe10_battle_models_touch()` and then `lookupNew()`.

## The buffer API

`port/include/fe10/vfs.hpp`:

| Function | Meaning |
|---|---|
| `bool resolve(path, Source&)` | Where the current data comes from: `memory` (buffer), else `host` (a mod or disc file path), plus `length` and `fromMod`. False for no such file, a directory, or a removed new file. |
| `bool exists(path)` | `resolve()` without the result. |
| `bool read(path, out)` | Current bytes, after buffers and mods. |
| `bool read_original(path, out)` | The disc's own file, ignoring buffers and mods. False for a file the disc lacks. |
| `bool add_buffer(path, bytes&&)` | Replaces a file's data, or adds a new file when the disc has none at this path. False for an empty path, a directory, or a full table. |
| `bool remove_buffer(path)` | Removes the buffer: the file returns to its mod or disc data; a file that only existed as a buffer disappears. False when there is no buffer. |
| `normalize(path)`, `key(path)` | Helpers described above. |

Paths are disc paths with UTF-8 names, with or without a leading `/`. There is no script API
yet (M3.2). `add_buffer` takes the file's bytes by move.

```cpp
#include "fe10/vfs.hpp"

// Patch a message file in memory, without writing a disc file.
std::vector<uint8_t> bytes;
if (fe10::vfs::read_original("Mess/e_common.m", bytes)) {
    patch_messages(bytes);                              // your own edit
    fe10::vfs::add_buffer("Mess/e_common.m", std::move(bytes));
}
// A new file the game can open by its full path:
fe10::vfs::add_buffer("Mods/example/notes.bin", {0x01, 0x02, 0x03});
fe10::vfs::remove_buffer("Mods/example/notes.bin");     // gone again
```

A file the game has already loaded keeps its old data until the game opens it again.
`DVDFastOpen` copies the entry's offset and length into the game's `DVDFileInfo` once, so a
handle opened before a change keeps the length it saw while reads use the current data.
`battlemodels.cpp` is the one current user of buffers (`fe10_dvd_replace`,
`fe10_dvd_add_virtual`).

## Threading

From the comments in `dvd_rvl.cpp`:

- The game calls the DVD API from its main thread and from the file loader thread. The
  battle-models mod replaces entries from whichever thread opens a folder first.
- `gDvdMu` guards the open-file table, the new-file table and each entry's `mem`, `length`
  and `gone`. `readEntry()` copies `mem` and `length` under the lock and reads outside it.
- The strings of an entry (`path`, `name`) never change once created, and `host` changes only
  during load, before the game's threads read entries. That is why `resolve()` reads them
  without the lock.
- `gDvdMu` is never held while calling `fe10_battle_models_touch()`: that takes
  `gPlanMutex` and comes back to the VFS through `lookup` and `fe10_dvd_replace`.
- The `fe10::vfs` functions may be called from any thread once the game has called
  `DVDInit` (header comment). `loadFst()` itself is guarded only by the plain flag `gInit`.

## Sound

The sound engine opens its files through the VFS, so a mod can replace a stream or the archive.

- `fe10_Open__Q34nw4r3snd15DvdSoundArchiveFPCc` (`snd_nw4r.cpp`) strips leading `/` from the
  path the game passes (`Sound/sound_us.brsar`, [formats/sound.md](../formats/sound.md)) and
  calls `snd::init()`, which calls `Archive::open(discPath)` once per process.
- `MappedFile::mapDisc(discPath)` calls `vfs::resolve()`. A buffer is kept alive through a
  `shared_ptr` (`held`); otherwise the mod or disc file is memory-mapped.
- Streams: `Strm::open()` is called with `Archive::dir + extPath`, where `dir` is the
  directory part of the archive's disc path (`Sound/`) and `extPath` is the path in the
  archive's file table (for example `strm/fe10_bgm_btl_boss1_32k.brstm`). It goes through
  `mapDisc()` as well, so a mod file `files/Sound/strm/<name>.brstm` replaces that stream.
- A stream that cannot be opened or does not start with `RSTM` makes the sound fail to start
  (the trace says "stream missing"), as a missing stream does on the console.

Limit, from the code: a stream is reached only through the archive. A sound of type stream
holds a file id; the file id gives `extPath` from the archive's file table. Nothing else
enumerates `Sound/strm/`. A new `.brstm` that the `.brsar` does not name exists in the VFS but
no sound opens it, and the 553 streams that the shipped archive does not reference (sound.md)
are unreachable the same way. To play one, replace an existing referenced stream file with it,
or replace the whole `.brsar` with one whose file table names it. New sound labels need the
archive and the game's label table (`Sound/sound_data_en.cms`) to change too. The archive is
opened once, at the first sound open, and is never reopened in a session.

## One session, one process

Mods, order and buffers are re-read at every Play, because each game session is its own
process.

- `fe10::ui::prelaunch()` (`port/ui/prelaunch.cpp`, called from `host_main.cpp`) runs the
  launcher. On Play (or "Play once without mods") it calls `fe10::disc::runSession()`
  (`port/rvl-extra/gamesetup.cpp`), which starts the same executable with the argument
  `--fe10-game-session <files>` (or `--fe10-game-session-without-mods`) and waits for it.
- In the child, `host_main.cpp` sets `gameSession` and boots the game; the game, the DVD
  layer, the FST and the sound engine are process-global and start empty. "Play once without
  mods" sets `FE10_SESSION_NO_MODS=1` in the child.
- When the player returns to the launcher the child exits (`os_rvl.cpp`,
  `fe10_launcher_requested()`). The launcher then calls `fe10_settings_load()` and resumes (`prelaunch.cpp`); the
  next Play starts a fresh process.

So "clean reload on return to the launcher" is a consequence of this design, not of code that
resets the VFS. `desktop.cpp` only opens folders; it does not start sessions. This applies to
builds with the launcher (`FE10_PRELAUNCH`: macOS and Windows).

## Limits

- New directories are not directory entries. The game cannot `DVDChangeDir` into a folder that
  only a mod creates and cannot enumerate it. `fe10_dvd_list()` lists FST entries only. The
  game code does not call `DVDChangeDir`.
- At most 32768 new files per session (`kNewFiles`). A full table logs `no room for the new
  file` and the file is skipped.
- Paths compare case-insensitively for ASCII letters only (`vfs::key`). The game's FST walk
  uses `strncasecmp`.
- Mod files are applied once, when a game session starts. Buffers can change at any time.
- The length of a mod file is taken at load. A mod file that changes on disk during a session
  is read with the old length.
- A new file has offset 0, so game code that uses the disc offset of an opened file (rather
  than reading through the DVD API) would not work on it. None is known.
- Texture replacement does not use the VFS (see below).

## Open points

- No directory entries for new folders (`DVDChangeDir`, enumeration).
- No script API for the VFS yet; the C++ functions are the only way (M3.2 services).
- Texture replacement still goes through Aurora (`textures/`, `mods.cpp`) and not the VFS:
  `textures/` files are not disc files and buffers cannot replace textures.
- New `.brstm` streams not named by the archive cannot be added without replacing the archive.
- No hot reload of mod files inside a session.
- `loadFst()` is not protected against two threads calling it for the first time.
- Streams opened by the sound engine are memory-mapped and `MappedFile::unmap()` is not
  called anywhere in `snd_*.cpp`. This existed before the VFS change.
