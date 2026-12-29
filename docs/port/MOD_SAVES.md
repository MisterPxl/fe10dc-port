# Mod data tied to save slots (`fe10.save`)

For port developers. Source: `port/mods/save_service.cpp` (service and sidecar files),
`port/include/fe10/nand_observer.h` and `port/rvl-extra/nand_host.cpp` (the hook on the
game's NAND calls), `port/mods/fe_services.cpp` (installs the hook and the load probe),
`port/mods/luau_runtime.cpp` (`fe10.save` module, `poll_saves`). Mod authors:
[SCRIPTING.md](SCRIPTING.md), "fe10.save".

## Rule

The console save stays the console's: `FE10_US.dat` and `banner.bin` are never written by
this code, so saves still move between the port, Dolphin and a Wii
([SAVE_TRANSFER.md](SAVE_TRANSFER.md)). Mod data lives in host files beside the user
profile:

```
<user dir>/mod-saves/<mod folder>/save<1-6>.bin      one per save slot
<user dir>/mod-saves/<mod folder>/suspend<1-6>.bin   one per battle save
```

## What the game does on the NAND (evidence)

`FE10_TRACE_NAND=1` (now with the file offset of each read and write), New Game, prologue,
map menu > Battle Save, 2026-12-15, macOS ARM64, Rev 0:

| Game action | NAND traffic |
|---|---|
| Boot, file menu | 12 reads of 0x18000 bytes, one per block (`0x4000 + i*0x18000`, `0x94000 + i*0x18000`), each into a fresh buffer (`saveJobReadSlotHeaderA`, `saveJobReadSuspendHeader`) |
| New Game (slot 1) | one safe open: write 0x4000 at 0 (system block), write 0x18000 at 0x4000, close |
| Right after it | a read of slot 1 into `lbl_804CBFD0` (the game loads the slot it created) |
| Battle Save | one safe open: system block, then 0x18000 at 0x94000 (suspend 1), close |
| Resume Chapter | a read of suspend 1 into `lbl_804CBFD0` (`saveJobLoadSuspend`) |

From the source: erasing a slot rewrites its block with 0xFF bytes (`CLEAR_SLOT`,
`saveJobEraseSlotA` / `saveJobEraseSuspend`); copying slot a to b reads block a into a buffer and writes
that buffer to block b in one safe open (`saveJobCopySlotA`). A slot block starts with
`FE10ADAT`, its playthrough ID is at +0x10 (8 bytes) and its CRC at +0x18 (4 bytes)
([save.md](../formats/save.md)).

## How the service follows the slots

`nand_host.cpp` calls an observer after each read and write (with the file offset before the
call and the bytes) and after each close (`committed` when a file opened for writing was
replaced). Only `fe10_fe_services_init` installs it, so the launcher, which also links
`nand_host.cpp`, has none, and neither does a session with mods turned off.

- **Load:** a whole slot block read into the game's save buffer (`lbl_804CBFD0`, through the
  probe that `fe_services.cpp` installs). The file menu's reads go to other buffers and are
  ignored. Every mod's data is replaced by the sidecars of that slot whose stamp (playthrough
  ID and CRC, raw) equals the block's; a sidecar with another stamp is ignored with a log
  line.
- **Save:** a whole block starting with `FE10ADAT` written at a slot position, applied when
  the close commits (an aborted safe write changes nothing). Every mod's data is written to
  that slot's sidecar with the new stamp; mods without data lose that slot's old sidecar.
- **New playthrough:** when the written block's playthrough ID differs from the one of the
  last loaded or written slot, the data of every mod is emptied first and the event carries
  `new_playthrough`.
- **Copy:** a block read and the same buffer written to another block in one open: every
  mod's sidecar of the source is copied to the target with the target's stamp.
- **Erase:** a block written without the magic (0xFF): the slot's sidecars are removed.
- Everything else (the system block, `banner.bin`, partial writes) is ignored.

The data of mods that are switched off or failed stays in memory and follows the saves like
the others; their sidecars are not lost by a save in a session where they did not run.
Events are queued (16 at most) and handed to scripts at the next frame by `next_event`
(`poll_saves` in the runtime), because the save code runs on the game's save thread.

Sidecar format (host byte order is irrelevant: little-endian, written and read only here):
`"FE10MSV1"`, 12 stamp bytes, u32 count, then per value u8 name length, name, u32 size, bytes.
Limits: 64 names and 1 MiB (names and data) per mod; a file that does not parse within those
limits is ignored; at most 64 MiB of sidecars are loaded at one load.

## Checks (2026-12-15, macOS ARM64, Rev 0)

- `fe10_services` unit tests: load, file-menu reads, uncommitted writes, stamp mismatch, new
  playthrough, copy, erase, ignored offsets and files, a damaged sidecar, the name and size
  limits, a stopped mod, a mod that does not touch its data keeping it through load and save.
- Game session 1 (New Game, prologue, Battle Save) with a check mod that set a value at boot:
  `save1.bin` written by the New Game save, the game's own reload of slot 1 gave the value
  back through `on_load`, `suspend1.bin` written by Battle Save, `on_save` and
  `save.current()` agreed each time. `FE10_US.dat` parsed with `tools/formats/savegame.py`,
  CRCs valid.
- Game session 2, a new profile with that NAND as `FE10_NAND_TEMPLATE` and the sidecars of
  session 1, Resume Chapter: `on_load suspend 1`, and `save.get` gave the value saved in
  session 1 (the mod did not set it in this session).

Not checked: copying and erasing in the real file menu (only from the source and the unit
tests), loading a normal save from the file menu (the game's reload after New Game takes the
same path, `saveJobLoadSlotA`), several mods.

## Limits

- Rewind snapshots do not include the data; a rewind keeps the current values. One exception:
  the value `fe10.rng` (a mod's own random stream, `fe10.rng` 1.1) is kept in each snapshot and
  restored by a rewind, so a mod's draws repeat after it (see SCRIPTING.md, `fe10.rng`).
- A save written in a session with mods turned off (or a build without scripts) does not
  update the sidecars, so that slot has no mod data at its next load.
- Replacing `FE10_US.dat` by hand or with the save transfer tools leaves sidecars that no
  longer match; they are ignored, not removed.
- Nothing removes the sidecars of an uninstalled mod.
