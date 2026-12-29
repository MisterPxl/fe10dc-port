# Path of Radiance clear data (GameCube memory card)

When a new game starts, the Wii game looks for Path of Radiance's save on a GameCube memory card in
slot A. If the save holds clear data, it asks "Load Fire Emblem: Path of Radiance clear data from the
GameCube Memory Card?", lists the clear data, and copies the chosen file's units into the new game
(stronger allies, Path of Radiance supports in the library). Everything after the card read is the
game's own code.

## Use

Mod menu, page **Saves**, section "Path of Radiance (GameCube) clear data":

* **Import Path of Radiance Save...**: a `.gci` file (Dolphin's Memory Card Manager export, a file
  from Dolphin's GCI folder `GC/USA/Card A`, or the Path of Radiance port's `card_a` folder) or a
  memory card image (`.raw`, e.g. Dolphin's `GC/MemoryCardA.USA.raw`); `.gcs` (GameShark) works too.
* **Import from Path of Radiance port / Dolphin memory card A**: shown when such a save is found on
  this computer.
* **Remove Path of Radiance Save**: new games start without it (no card, as before).

The save is copied to `<user folder>/por_save/01-GFEE-FIREEMBLEM8J.gci`; that file is the card.
A save without clear data (no finished game) is read but the game does not ask (as on the Wii).

## Implementation

* `port/rvl-extra/card_host.cpp`: the CARD functions the game calls (probe, mount, check,
  `CARDGetStatus` to find `GFEE`/`01`/`FIREEMBLEM8J`, `CARDFastOpen`, one `CARDReadAsync` of
  0x26000 bytes, close, unmount; rJ cardFileFindAndOpen..cardReadFinish). Read-only, callbacks run
  synchronously. `CARDGetSerialNo` stays NOCARD (the game only uses it once as a seed, before any
  mount). Env: `FE10_POR_SAVE=path|off` (use this file/card/folder instead), `FE10_TRACE_CARD=1`.
* Host fixes in the transfer path (it never ran in the port before):
  * the card data is big-endian: PoR slot headers (rP `FHdr`/`SFile`/`TimeS`, saveFileHeaderCheck, the
    validation pass saveCardImageValidate) read as big-endian;
  * the transfer stream (fe8DataImportFile) and the file menu's stream object (fileMenuInheritUpdate state 0x96) use
    the host MemStream layout (vtable at +0x20) and call the generated vtable; the stream's counts
    are big-endian words (inheritEntryStatsBuild, fe8DataReadSupports);
  * the runtime ally pair array lbl_803EC418 has native slots in bondRecordsWrite / bondRecordsRead
    (saving crashed as soon as the array was not empty).

## Check

Dolphin (GCI folder in slot A, same `.gci`, same choices) and the port write the same slot: the
PoR block (slot header +0x3C flag, 0x1000 bytes) is byte-identical over its used part (c1, c2 and
the 44 unit records); the rest of the 0x1000 bytes is leftover scratch memory in both. System block
equal except times and CRCs. Raw card import: blocks gathered through the FAT give the same file.

## Clear data check

The Saves page reads the imported file the way the file menu does (newest chapter slot per save
number, kind 0x20 = cleared) and says when it has no clear data: the game then never asks at a
New Game. Test knob: `FE10_MENU_OPEN_AT=N` opens the mod menu at the N-th file-menu frame
(with `FE10_MENU_PAGE=Saves FE10_TRACE_MENU=1` the rows are printed to stderr).
