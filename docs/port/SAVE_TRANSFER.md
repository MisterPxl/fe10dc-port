# Save export and import

On Windows and macOS, the launcher and the in-game RmlUi **Saves** page share the transfer
workflow and SDL3 file dialogs. Both use `port/rvl-extra/save_transfer.cpp` to validate and
write the same console-format files.

## Desktop launcher

Open **Saves** on the launcher's Home, before or after selecting the disc.
To find your local save files, use **Settings → General → Open folder → Saves**.

- **Import file** accepts `FE10_US.dat`, `.rdsave`, or Wii SD `data.bin`. **Import folder**
  accepts the directory containing `FE10_US.dat` and, when available, `banner.bin`.
- **Import from Dolphin** appears when the launcher finds the US save in a standard Dolphin
  directory. For a portable installation or a different user directory, right-click the game
  in Dolphin, choose **Open Wii Save Folder**, then select that folder in the launcher with
  Dolphin closed.
- The launcher shows the import scope and the current destination before the confirmation.
  A slot import lists the six available destinations. The player can cancel without changing
  the saves. The game reads the imported saves the next time it starts.
- **Export all saves** creates a dated subfolder inside the chosen folder with `FE10_US.dat`
  and its `banner.bin` when available. **Export .rdsave** writes the selected slot with its
  battle save. The system dialog asks before replacing an existing `.rdsave`. A name typed
  without the extension gets `.rdsave` added and never replaces an existing file.

### Restore an automatic backup

Choose **Saves → Save backups** or **Session recovery → Save
backups**. The launcher lists dated folders from `save_backups/` beside the local
NAND, newest first. Focus an entry for a slot summary. Select it to review all six
slots, battle saves, current local slots and the destination folder. Back cancels.

Restoration replaces the complete `FE10_US.dat` and `banner.bin` pair. The launcher
checks the system block, each occupied slot, and the matching banner checksum. It
rejects linked or changed source files, checks the destination again and makes a
verified safety copy of any current save before writing. A failed backup cancels
the restore. If the second write fails, the launcher attempts to roll back the
first. The safety copy can temporarily take the backup count above 60 until normal
game backup rotation resumes. The next Play reads the restored bytes.

On macOS ARM64, synthetic save tests compared both restored files and the safety
copy byte for byte. They also covered empty destinations, stale previews,
mismatched banners, symlinks and a blocked backup directory. These tests use an
isolated NAND and do not establish cloud synchronization behavior.

## In-game menus

Open **Mod Settings → Saves** to use the launcher’s file and folder import, slot selection,
confirmation and exports from the in-game overlay. The source and destination prompts are
shown in RmlUi. Paths are chosen in native SDL3 dialogs. The Wii save menus remain available
through the game’s usual commands.

Before a successful import, the overlay warns that unsaved progress will be lost. The game
restarts to reread the NAND. A Windows session started with Play returns to the launcher so
the parent keeps track of the active game. Select Play again to load the imported saves.

The legacy game-style fallback and Advanced View still offer the original transfer dialogs.

| Row | What it does |
|---|---|
| Export All Saves... | save panel → a new folder with `FE10_US.dat` + `banner.bin`, i.e. the game's Wii data folder as is. Usable in Dolphin (copy both files into Dolphin's save folder of the game while Dolphin is closed) and importable here. |
| Slot 1..6 | save panel → one `.rdsave` file with that slot and its battle save. Empty slots are grey. |
| Import Saves... | open panel → see "Import" below. |
| Import from Dolphin... | only when `~/Library/Application Support/Dolphin/Wii/title/00010000/52464545/data/FE10_US.dat` exists: the same import from Dolphin's copy (read only). |
| Show Backups in Finder / Show Save Folder in Finder | `save_backups/` next to `nand/`, and the game's data folder. |

On 2026-12-14, the packaged macOS ARM64 build with RFEE01 Rev 0 exported a full save and a
`.rdsave` through native SDL3 dialogs. The exported data matched the scratch NAND. An import
cancelled at confirmation left the local files byte-for-byte identical. The folder picker
loaded the full export and offered its source slots in RmlUi. A confirmed single-slot import
from a scratch Dolphin directory restarted the game and populated slot 4 with a valid checksum.
The other slots, source data and pre-import backup contents were verified. Windows runtime
validation remains open.

## Import formats and writes

Accepted: a `FE10_US.dat` (from an export, Dolphin's save folder, a Wii NAND dump; `banner.bin` next
to it is used when its CRC matches), a folder that contains one, a `.rdsave`, or a Wii SD save export
`data.bin` (Data Management / Dolphin "Export Wii Save"; decrypted with the Wii SD key like
`tools/formats/wiisave.py`, title id must be RFEE). **The SD key and IV are Nintendo's and not
included:** the player puts them into `settings.ini` (`[saves] wii_sd_key = …`, `wii_sd_iv = …`,
32 hex digits each) or sets `FE10_WII_SD_KEY` / `FE10_WII_SD_IV`; without them a data.bin is
refused with a message that says so, everything else works. Other regions (`FE10_EU.dat` ..., other title
ids) and anything else are refused with a message.

Imports can replace the entire local save file or one slot and its battle save.
Outside the launcher and the RmlUi menu, the in-game dialogs of Windows and Linux put the list into an SDL
message box (`listAlert`): every entry is a line of the text and has its own button ("All saves", "Slot 1" ...).

What is written:
- **All saves:** the file as is. Every used block must pass its CRC (else: refused, import the good
  slots one by one). Banner: the imported `banner.bin` when its CRC is the one in the system block
  (+0x3B0), else the local banner stays and +0x3B0 is set to its CRC (system CRC recomputed) — the
  game checks it at boot.
- **One slot:** save slot and battle-save slot of the source go into slot `to` of the local file
  (header +0x30 = `to`, battle save +0x32 = `to`, CRCs recomputed); a missing battle save clears the
  target's battle save (an old one belonged to another game). System block and the other slots are
  unchanged. Needs an existing local save file.

Before replacing existing local save files, `fe10_nand_backup("import")` copies them to
`save_backups/<time>-import` or names the newest backup when its contents match. The importer
checks that the backup succeeded before writing. Each destination is written to a temporary file,
flushed, and renamed into place. If the save file write fails after the banner has been written,
the importer attempts to restore the prior banner. In-game imports run on the game thread
and require that the game have no NAND files open. The RmlUi workflow also rechecks the
local files against the preview before it writes them.

## Launcher transfer tests

The `fe10_save_manager_tests` target uses synthetic save blocks in a temporary NAND profile.
The tests cover whole-save and slot transfers, chapter and battle-save summaries, Unicode export
paths, duplicate export names, CRC errors, backup refusal, banner rollback, and the Wii SD key message. The macOS
test also decrypts a synthetic Wii export created with fixture keys and rejects an oversized Wii
archive entry. These tests exercise the transfer backend independently of the SDL dialogs and
gameplay.

## In-game tests (offscreen, silent, scratch NAND copies, 2026-11-28)

`FE10_SAVES_AT=F:cmd;...` runs `export_all:PATH`, `export:SLOT:PATH`, `import:PATH:FROM:TO`
(FROM 0 = all), `slots` (prints the slot list) or the menu's path `ask_export_all`, `ask_export:SLOT`, `ask_import`,
`ask_import_dolphin` with `FE10_SAVES_PICK` (file dialog answer) and `FE10_SAVES_ANSWER=from,to`
(import choice) instead of dialogs. `FE10_SAVES_NO_RESTART=1` exits instead of restarting.
`FE10_MENU=1 FE10_TRACE_MENU=1` lists the page's rows.

- prologue_pp1 + import main_ok6 slot 6 into slot 1, restart (execv), Resume Chapter presses: the
  4-4 battle save (turn 4) loads on the map. Only +0x18..1B, +0x30 (+0x32) differ from the source;
  system block and other slots unchanged; `savegame.py` CRCs ok.
- export all = byte copy; `.rdsave` holds both blocks; import of a `.rdsave` into slot 4.
- data.bin (GameFAQs 100% save) → identical to `wiisave.py` output; one slot of it into slot 3.
- FE10_US.dat without banner / with another banner CRC → +0x3B0 patched, CRCs ok.
- damaged slot (CRC) → "all" refused, the undamaged slot 6 imports; `FE10_EU.dat` and random files
  refused; Dolphin's own FE10_US.dat imported byte-identical, Dolphin's file untouched.
- Not tested: the real dialogs (osascript panels, CFUserNotification popups) and the restart with a
  window (only offscreen); they need someone at the screen.

`.rdsave` layout: `RDSAVE01`, +0x0B flags (1 save, 2 battle save), +0x0F source slot, +0x10
description (UTF-8, 48 bytes), +0x40 save block 0x18000, +0x18040 battle-save block 0x18000
(0xFF when absent).
