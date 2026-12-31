# Checkpoints (2026-12-24)

Save at any moment of your own phase and load it again later, also after closing the game or on another computer. The
normal saves are not touched. The feature follows the checkpoints of the Path of Radiance port.

Code: `port/rvl-extra/checkpoints.cpp` (files, save, load), `leave.cpp` (the way out of whatever runs),
`checkpointmenu.cpp` (windows, mod menu rows, shortcuts, export, import), `restart.cpp` (starts the map from the image),
`rewind.cpp` (name of the last action), `gx_aurora.cpp` (pictures); header `port/include/fe10/checkpoints.h`.

## Use

- Mod menu (F1), page **Rewind and Checkpoints**, switch **Checkpoints** (default off). Rewind works as before.
- Map menu, **Checkpoints**: "Save New Checkpoint" and the list, newest first. An entry shows the last action, date,
  chapter and a picture of the map. Selecting one offers Load, Overwrite and Delete; the last two ask first.
- Mod menu page: Save New Checkpoint, Load Checkpoint..., Export Checkpoints... (all of them, into a new folder with the
  date), Import Checkpoints... (several files; known ones are skipped, unusable ones are named), Delete All
  Checkpoints... (asks).
- Shortcuts: **F5** saves, **F9** loads the newest at once without asking. A line at the top says what happened. They
  have a switch of their own and can be changed under Controls; no controller button by default.

| | possible |
|---|---|
| save | in your own phase with the free map cursor |
| load | anywhere in a chapter (other phases, 3D battle, talks, menus, base, preparations, Game Over), on the title screen and in the main list of the file menu |
| not | between two chapters, in the save menu after a chapter, in the ending, in the lower lists of the file menu |

What happened since the last save or checkpoint is lost after loading. The list says so; F9 does not ask.

The random numbers go on as they were saved, unless Rewind is on and its option "Random numbers" is on Reroll.

## Files

`<user folder>/checkpoints/YYYYMMDD-HHMMSS <chapter> Turn <n>.checkpoint`, one per checkpoint, no limit. About 30 KB of
data plus a picture of about 100 KB. All numbers big-endian, so that files work on every system:

| offset | |
|---|---|
| 0x00 | magic, version, header size, size of the image |
| 0x14 | chapter, turn, time (64 bit) |
| 0x28 | random number state (3 x u16) |
| 0x30 | game id `RFEE01` |
| 0x40, 0x80 | chapter title, last action |
| header end | the game's own battle save image, then a CRC-32 of everything before it |
| after it | the picture (PNG), optional |

A damaged file, or one of another game version, is refused. Overwriting writes the new file before the old one goes.

## Loading

With the free cursor the map restarts as it does for "Restart chapter" ([RESTART.md](RESTART.md)). Everywhere else
`leave.cpp` takes the game there first (`fe10_leave_tick`, main loop, before the processes run):

1. Fade to black. A fade of the game that is running is ended, and the wait has an upper limit, so a slow computer
   cannot leave the picture black.
2. A 3D battle or movie is skipped with the game's own buttons, at 8x speed. It has its files in the place of the map's.
3. All processes end except the chapter controller, the faders and the map display. The maps of a narration are deleted
   first, as the game does it. The three event interpreters, the
   open windows' heaps, sound channels and pauses are reset.
4. The controller runs on after the map, and the image starts like a restart.

From the title screen the file menu opens in black and hands over as it does for a chosen save.

## Tests

Bot commands (`FE10_BOT`, bot.cpp): `cpsave`, `cpload N`, `cpwait`, `key F5`, `waitproc SCRIPT`, `procs LABEL`.
`FE10_CHECKPOINTS_AT="F:export:DIR;F:import:FILE;F:list;F:save;F:load;F:deleteall"` works without dialogs.
`FE10_TRACE_CHECKPOINTS=1` logs the way out.
