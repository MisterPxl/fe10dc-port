# Restart the running chapter

Map menu entry **Restart** (player phase, no unit selected; also "Restart chapter" on the mod menu's
Rewind page). The window offers the places this chapter had:

| Place | Restores |
|---|---|
| Preparations | the battle preparations as the player left them (units, items, positions) |
| Base | the base as the player left it (items, bonus experience, supports) |
| Chapter start | everything as it was when the chapter began, with its opening |

Then No / Yes (starts on No). The battle's progress is lost, the save files stay as they are.

Code: `port/rvl-extra/restart.cpp` (core), `restart_ui.cpp` (window), `rewind_ui.cpp` (map menu entry),
header `port/include/fe10/restart.h`, hooks under `#if TARGET_PC` in `gameDataChapterHasBonusFlag` (chapter start),
`gameControllerModeSwitch` (dispatch after a load), `saveJobWriteSlotA` (save written) and `saveJobCopySlotA` (slot copied).

## How it works

A restart is the load of a save that was made at that place.

- **Checkpoints.** While a chapter runs, the game's own serializer `saveGameStateToStream` writes a slot image into
  memory: at the chapter start, whenever the base menu or the preparations menu waits (base script
  `0x8038B160` at +0x94, preparations script `0x8037E248` at +0x8C, and +0x150 for the free cursor on the
  map, where the fight can be started too) and again after a change there. The save header's stage byte
  (+0x37) says where the image goes back to: 1 base, 2 preparations, 3 / 4 / 9 chapter start.
- **Restart.** The map is left like the game's way to the title (`menuSelectMapReset`), with main script label
  0x1F (dispatch after a load) as target. The hook in `gameControllerModeSwitch` puts the image into the load buffer
  `lbl_804CBFD0`, reads it with `saveLoadGameStateFromGlobalStream`, and the game enters the chapter as after a load. Options,
  slot number and save counter are kept from the running game.
- **Picture.** From the restart to the dispatch the last map picture stays (`fe10_restart_leaving`,
  `gx_aurora.cpp`). The map's processes are gone by then, but the pass of the water height map
  (`mapWaterReflectionRender`) still runs and cleared half the picture to the map's background colour: an orange block
  for two frames in 1-9 (2026-12-22).
  The frame that stays open meanwhile starts black: it began with the map's background colour and showed it
  for one frame (1-3 grey, 1-6 blue).
- **Files.** The feature never writes `FE10_US.dat`. The checkpoints of a chapter are stored next to the
  settings, `restart/slot<N>.rst` and `restart/battle<N>.rst`, when the game writes the slot or Battle
  Save N, so that Restart also works after loading it. A Battle Save without such a file (made by an older
  version) uses the save slot of the same playthrough and chapter, if there is one.
- Not offered: trial maps, tutorial demonstrations, places the chapter did not have, and saves without
  any checkpoint (the entry is grey).
- Enemies' random growths are rolled when the map is set up, so they differ after Base and Chapter start,
  as after a normal load. Preparations keeps them.

## Tests

Bot commands: `restart POINT [TIMEOUT]` (0 preparations, 1 base, 2 chapter start), `restartopen`,
`restartinfo`. `FE10_TRACE_RESTART=1` logs checkpoints with a state hash, `=2` also keeps every image in
the user folder. Checked on Windows only (2026-12-21):

| Test | Result |
|---|---|
| Prologue, 2-1: chapter start | opening plays, first player phase reached |
| 1-6, chapters 21, 32, 38: base, then preparations | menu opens, battle can be started again |
| Chapter 17: base (no preparations) | same; Preparations is not offered |
| 1-7: preparations | same |
| Image before / after a restart | equal except play time, save counter and random numbers |
| Battle Save, quit, resume, restart | works; `FE10_US.dat` byte-identical before and after |
| Save in the base after a restart, load it | works; the other slots are unchanged |
| Rewind before and after a restart | works; history and uses start over |

macOS (2026-12-22): preparations in 1-9, base in 1-6 and chapter start in 1-3, every frame of the change looked at.

Not checked: Linux, and playing a restarted chapter to its end.
