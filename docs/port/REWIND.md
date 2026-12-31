# Rewind (branch mod-rewind, 2026-11-22; English UI and allied/fog tests: port-english)

Step back through your own actions in the current chapter, like Divine Pulse / the Turnwheel of
later Fire Emblem games. Code: `port/rvl-extra/rewind.cpp` (snapshots, restore, counter),
`port/rvl-extra/rewind_ui.cpp` (overlay, map menu entry, mod menu section), header
`port/include/fe10/rewind.h`. One game hook: `rT mapMainResumeFromSuspend` (map resumed from a suspend save).

## Use

- Mod menu (F1) page **Rewind and Checkpoints**: "Enable rewind", "Uses per chapter" (1..10 or
  "Unlimited"), "RNG afterwards" ("Reroll" / "Keep"), status line and a button "Rewind now...".
- In the map's player phase, with no unit selected:
  - button **R** (keyboard) or **LB** (controller); input action `rewind`, rebindable on the
    page "Controls" (`settings.ini [input] key.rewind / pad.rewind`);
  - or the map menu entry **Rewind** (between Battle Save and End). The entry is greyed when there
    is nothing to rewind or no use is left, and hidden while rewind is off.
- Both open the rewind window: a list of moments, grouped by turn, beside the map, and **the map itself shows the
  selected moment**, with the cursor on the unit that acted next. An entry has the name of the action it undoes; the
  last one, "Now", is the present.
  - up/down = older/newer moment, left/right = turn; mouse: click selects, second click rewinds, wheel scrolls;
  - Confirm = rewind there, Cancel (or the rewind button) = the present comes back and nothing is spent.
  The window opens on the newest action, so the button and Confirm are a plain undo. The game gets no input while
  it is open and until every button is released afterwards.
- One rewind costs one use, however far back it goes. The uses stand above the list as crystals. Points: start of every
  player phase and after every action (move + wait, attack, item, trade, ...). A rewind can cross phase changes. The
  last action of a phase ends the phase at once; it has an entry of its own all the same, which goes back to before it
  and undoes the enemy phase with it. The enemy phase has no points inside.
- **Game Over:** when a lord falls and uses are left, the window opens by itself. Its last entry, "Game Over", takes the
  defeat; Cancel only selects that entry.

`settings.ini`:

```ini
[rewind]
enabled = on          ; default off
per_chapter = 3       ; 1..10, 0 = unlimited; default 3
rng = same            ; same (default): the RNG goes back too, the same action gives the same result
                      ; new: repeating an attack can turn out differently
```

## How it works

**Snapshot.** The game already has an in-memory copy of the whole chapter state: the tutorial
demo saves the chapter with it before the demo battle and restores it afterwards
(`rD scriptAllPush` / `scriptAllPop`). `rS gameSnapshotWrite` writes the stream, `gameSnapshotRead` reads it.
It is the suspend-save layout without the ID tables (only valid in the same boot) plus the AI
block `MIND`: save header, BMST (game data, flags, turn, gold, play time), UNIP (all 254 units:
tile, HP, EXP, level, stats, items with uses, flags), SOKO (convoy), FGPT, tile table (doors,
chests, villages), RELD/KZND (support and bond points), MIND, event flags. 10-18 KB per point
(prologue / 2-3); up to 256 points per chapter in host memory. The RNG (`lbl_804CB5D0`, 3 x u16)
is not in it and is kept beside each snapshot.

**When.** Every frame (`fe10_mods_frame` -> `fe10_rewind_ui_frame` -> `fe10_rewind_frame`, game
thread, between process-tree runs) it checks for the free map cursor: player phase
(`GameData +0x11 == 0`), the player phase process `E_BMapPlph` (script `0x8037DB60`) waiting at
label 1 (`cur == script + 0x2C`), no move range (`lbl_804CB700 & 0x400`), no conversation, no
tutorial demonstration running (`lbl_804CB618`, see below), none of E_BattleSeq, E_BMapMenuSeq,
E_MoveLimitView, E_CmdPlate, E_BMainSeq2 alive. `FE10_TRACE_REWIND=2` logs why the cursor is not
free (reason codes in `blockReason()`) and which unit bytes keep changing. There a new
snapshot is taken when the units (game part of every record, `+0xEC..+0x3F0`), turn or phase
differ from the newest snapshot and have been stable for 8 frames. Two signatures: the full one,
and a core one that ignores the flag words `+0x108..+0x10F` except the "has acted" bit
(`+0x10C` bit 0). A change only the full one sees refreshes the newest snapshot instead of adding a
step: on fog maps an enemy that comes into sight loses `+0x10C 0x40` at once and gets `0x200`
cleared a few frames later, which made empty extra steps before (found on 3-P, 2026-11-22).

**Scenery.** Doors, roofs and chests are entries of the map object list `lbl_803CB770`
(8 bytes each: x, y, type; 0x21 door open, 0x22 roof open, 0x23 chest open), which the stream
restores, but their 3D objects (door leaf, cell roof, chest lid) and the passability they set
are not part of it. The restore compares the open entries before and after reading the stream
and puts each changed one right with the game's own commands: InstantDoorOpen/Close
(`rK scriptInstantDoorOpen` / `scriptInstantDoorClose`, which also open/close the roof on the door and refresh the
terrain), InstantRoofOpen/Close (`scriptInstantRoofOpen` / `scriptInstantRoofClose`) and, for a chest, the lid
animation set to its start or end (`sceneryEntryApplyAction(obj, 0, 3|4)`, object from `sceneryFindEntryByFlags(map,
x, y, 0x200, 0x410)`). Without it a door opened and rewound stayed open with its cell roof gone.

**Restore** (same place, same conditions), as the demo's restore plus its unit rebuild
(`scriptAllPop`, `scriptUnitsPop`) minus its flag trim: remove all unit map
objects (`unitsStopModelsAllArmies`), read the stream (`gameSnapshotRead`), apply the options
(`optionsApplyAll`), rebuild the map layers (`mapUnitsAndFogRefresh`: unit grid, ranges, danger-zone marks),
create and place the unit map objects (`unitsStartModelsActiveArmies`, `unitsRefreshMapPositionsActiveArmies`) and put the cursor
on its tile (`mapCursorSetTilePos` takes the tile, it adds 0.5 itself). The camera record is kept over the read: the stream
(FGPT) has the zoom of that moment. The save header in memory (`lbl_80429400`, save-slot metadata) is kept as it was.
`E_BMapPlph` stays at its free cursor and simply continues with the older state.

**Named flags.** The stream holds only the value bits of GameData's named-flag set (`+0x144`:
0x80 names, 0x80 hashes, `+0x544` bits); the names are what the chapter script registered when
the map started (event conditions such as the talk flag `ブラッド仲間` of Laura -> Aran in 1-3).
The demo's restore trims the top block of names (`gameDataFlagArraysClear`) because its demo map added
them; on the running chapter that trim removed every chapter flag name, and `nodePairFlagsMatch`
(talk condition: name not in the set -> run it as a script function, none -> no Talk) then hid
every recruit talk until the map was reloaded. The snapshot keeps the 0x400 bytes of names and
hashes and the restore writes them back after reading the stream.

**Uses per chapter.** `$FE10_USER_DIR/rewind_uses.txt`, one line per (playthrough id = save header
`+0x10`, chapter = GameData `+0x10`). A battle map that appears without a suspend having been
resumed counts as a fresh chapter start and sets the count to 0; `mapMainResumeFromSuspend` (resume) calls
`fe10_rewind_map_start(1)`, which keeps it. So reloading a Battle Save does not give uses back;
restarting the chapter from its start save or with Restart (RESTART.md) does reset them (as a new attempt). Snapshots
themselves are not saved: after loading a Battle Save the list starts again at that point.

**Map menu entry.** The map menu definition `lbl_804CB160` points at the 0-terminated entry list
`lbl_80379060` (32-bit addresses of entry objects that hold only a vtable). Rewind adds a copy of
End's vtable (`lbl_803790D0`, 20 host slots) with slot +0x0C name, +0x10 help text, +0x24 state
(0 on, 2 grey) and +0x30 select (returns 1|4: close the menu, select sound) replaced, in a list
of its own allocated in the game window (`fe10_alloc`), and switches the definition between
that list and the original one with the setting.

## Tests (2026-11-22, `FE10_FAST=1 FE10_OFFSCREEN=1`, HD pack + sharp font in the user dir)

Bot commands added for this: `rewind STEPS [TIMEOUT]`, `rewindinfo`, `rewindopen`, `door|instdoor|chest X Y`; `dump` now
also prints the first item's uses/flags and the stat bytes. `FE10_TRACE_REWIND=1` logs every
snapshot, rewind and map start. Scripts: `../private/rewind/tests/`.

| Test | Result |
|---|---|
| prologue_pp1: Edward attacks the bandit, rewind 1 | Edward back on 11,12, HP 19, EXP 0, weapon uses back (0x30 -> 0x32), bandit HP 25 |
| Level-up (`setexp 6 99`), rewind | level 5 -> 4, EXP 17 -> 99, stat gains 1/1/0/0/1/1/1/0 -> 0 |
| Attack again after a rewind, rng = new | different result (bandit killed instead of HP 3, other stat gains) |
| rng = same, rewind twice, same attack 3x | identical result every time (HP 3, EXP 18, same RNG state after) |
| Across the phase change: end turn, enemy phase, rewind from turn 2 | back to turn 1 after action 1; End again plays the enemy phase again; no crash to frame 30000 |
| Move + Wait, rewind | unit back on its tile, not greyed |
| Battle Save after rewinds, load it in a new run | resumes ("map start (resumed)"), uses 2/3 kept, rewind works, 3/3 reached -> refused |
| Fresh chapter start (ch1_1_start) with 3 uses stored | count reset to 0 |
| Part 2, 2-3 turn 4 suspend (ch2_3_t4): actions, rewind 2, end turn, rewind over the phase change, next turn | correct states, no crash to frame 40000 |
| Overlay via keyboard (FE10_INPUT_SIM R, Up, Space held 30 frames) | rewinds, the held Space does not reach the game |
| Map menu entry (bot `pick 0x800 Rewind`) | overlay opens after the menu closes |
| Rewind off | no snapshots, menu without the entry, R shows "Rewind is off (mod menu > Rewind)" |
| playtest.py --fast prologue_pp1 (rewind off by default) | PASS 2/2 |

Second round (2026-11-22, branch rewind-tests):

| Test | Result |
|---|---|
| Fog of war, 3-P (base save `cb_17`, C0301): Edward moves, two enemies come into sight, rewind | light circle and hidden enemies back as at the start (picture equal to the start but for the cursor crystal) |
| Allied army, 3-P (13 green units): end turn, enemy + allied phase (green units move, Edward dies), rewind over it | Edward alive on his tile, green units back on their tiles, enemies hidden again; replay of the turn works, turn 3 reached |
| Door, 1-7 (`ch1_8_prep`, C0108): jail doors 18,14 and 23,12 opened (bot `door`, together with a unit change), rewind | before the fix: doors stayed open, cell roof gone; after: doors and roof closed again |
| Chests, 1-2 (`ch1_2_start`, C0103): chests 10,20 and 10,21 opened (bot `chest`), rewind | lids closed again, chest flags back |
| Extra steps on the free cursor (fog, 1-7 prisoners) | gone: the newest step is refreshed instead |
| Prologue regression (attack, phase change, two rewinds), playtest prologue_pp1 | ok, PASS |

The doors and chests were opened through the script commands (the effect of a key / thief), not
by walking a unit there; the rewind sees the same map object list either way.

Screenshots: `../private/rewind/`: 01 mod menu, 02 map menu with Rewind, 03 overlay,
10-12 fog (start, after the move, rewound), 13-14 allied phase (turn 2, rewound to turn 1),
20-22 door (closed, open, rewound), 30-32 chests (closed, open, rewound).

## Third round: allied armies in Part 1, fog in Part 2, tutorial demo (2026-11-22, port-english)

Same setup (`FE10_FAST=1 FE10_OFFSCREEN=1`, HD pack + sharp font, `rng = same`, unlimited uses).
The bot now logs every phase change (`fe10-bot: phase side S turn T`) and `rewindinfo` prints the
map mode (`lbl_804CB830`, 1 = fog of war). Scripts `ally.bot`, `ally8.bot`, `fogt.bot`, dump
comparison `dumps.py` in `../private/rewind/tests/`. Chapters with allied (army 2) units
from the placement files (`tools/formats/dispos.py`, `*_midori_*` groups): internal maps
bmap0106-0109, 0201/0202, 0301/0304/0305/0308/0311/0314/0315, 0402/0404/0406.

Phase order on these maps: player (0) -> 3 (a few frames, empty) -> enemy (1) -> allied (2) ->
player of the next turn.

| Test | Result |
|---|---|
| ch1_9_prep (6 allied units, they stay put): act, End, enemy + allied phase, rewind 1 from turn 2 start, End again | back to turn 1 after action 2; replayed turn 2 start identical to the first one (only an enemy unit slot renumbered); rewind 3 to turn 1 start: 0 differences in all 38 units |
| ch1_8_prep: turn 2 brings Tormod, Muarim, Vika as allied units that move and fight; rewind 1 from turn 3 start | all 37 units identical to the turn 3 start (allies at 20,25 / 19,25 / 21,25, Tormod HP 24) |
| same, End -> allies move to 13,26 / 13,25 / 14,26; rewind 3 from turn 4 to turn 2 | allies back on 28,25 / 23,24 / 24,26 with HP 34 / 58 / 38; uses 2; no crash |
| Re-run of the 1-8 test after merging round 2 (empty steps refreshed instead of added) | list = turn 1/2/3 starts only, no demo entries; rewind 1 from turn 3 goes to turn 2 start: allies on 28,25 / 23,24 / 24,26, HP 34 / 58 / 38 |
| Fog map ch2_3_t4 (internal chapter 14, map mode 1): 1 action, two enemy phases in fog, rewind from turn 6 to turn 4 after action 1 | units back, the fog flag (0x40) of the enemies next to the moved unit matches the state after that action (visible), the screen shows the fog as before; no crash |

**Bug fixed: tutorial demonstration inside a chapter.** 1-8 (internal chapter 8) offers Anna's
"doors" demonstration at the start of turn 2. The game stores the chapter in memory
(`scriptAllPush`, buffer `lbl_804CB618`), plays a demo map inside the same E_BMapMain (turn 1) and
restores the chapter afterwards. Rewind took snapshots of the demo map and appended them to the
chapter's list ("Turn 1 · after action 4..7" after "Turn 2 · start"); choosing one would have
loaded the demo state into the chapter. Now no snapshot is taken and no rewind is possible while
`lbl_804CB618` is set (block reason 6); it is also set briefly while a chapter starts.

## Open points

- All other map objects of the list (ruins, burnt supplies, pits, light barriers, broken walls) are undone and
  then set by the game's own load function (`sceneryEntriesApplyOnLoad`). Seen in the game: types 6, 0x0C, 0x21, 0x25, 0x26;
  not seen: 0x12, 0x13, 0x24, 0x27, 0x28, 0x29.
- A camera re-centred by the rewind can sit a fraction of a tile off from where it was.
- An army 3 (other) acting on its own was not tested.
- Rewinding during the enemy phase or with a unit selected is not possible by design (the
  snapshot/restore point is the free cursor).
- Snapshots live only in memory: they are lost when the game quits or a save is loaded.
- The test bot's `act` gets stuck when the cursor starts on 12,13 in the prologue (also without
  rewind; route around it).

## Round 4 (2026-11-23, branch rewind-v2): step names, game-style window, Game Over

- **Step names.** Every snapshot stores a compact copy of the unit table (person, side, tile, HP,
  level/EXP, "has acted" bit, 7 item slots). The step label comes from the difference to the
  previous snapshot: the unit whose acted bit went on is the actor, then "X attacked Y" /
  "X defeated Y" (a target lost HP / died), "X healed Y", "X traded with Y", "X used an item",
  "X picked up an item", "X moved", "X waited"; a new turn is "Turn ended, enemy phase". Names
  are the game's own (person +4 MPID -> `messageTextResolve`). `fe10_rewind_what(i)`.
- **Window** (replaced in round 6). `fe10_gamemenu_popup` (gamemenu.cpp) draws a small list in the mod menu's style
  (window frame, font, highlight bar, gauntlet, button glyphs; 300 game pixels wide instead of 520):
  newest step on top with its turn on the right, "Undoes N steps - U of 3 uses left" and "Back
  to: ..." below. Up/Down (or left/right) select with auto-repeat, Confirm rewinds, Cancel closes;
  mouse: click selects, second click rewinds, wheel scrolls. Messages ("Rewind is off", "Game
  Over averted") use `fe10_gamemenu_message`.
- **Game Over** (since round 6 the player chooses the moment). `rD gameEndFlagsDispatch` (the map script's flag check, run after actions and phases)
  asks `fe10_rewind_gameover()` when `gf_gameover` is set. With rewind on, `rewind.gameover = on`
  (default, mod menu "Rewind on Game Over"), a snapshot and a use left, it clears the flag and
  returns; the game goes on (rest of the phase) and at the next free cursor in the player phase the
  port restores the newest snapshot (one use). No snapshots are taken meanwhile. Without uses
  left the normal Game Over happens. Test: prologue_pp1, Edward kills a bandit, bot `setflag
  gf_gameover`, `act 5`: "Game Over caught", enemy + allied phase, "Game Over averted: rewound to
  Turn 1 - Edward defeated Bandit", uses 1/3. The flag alone is not polled every frame (the check
  runs after actions/phases), so a test needs an action after `setflag`.
  2026-12-27: if the lord falls in the last action of the player phase, the phase does not end by
  itself any more (`unitMarkActed` asks `fe10_rewind_pending()`); before, the whole enemy phase came
  first and a win by turns could end the chapter without the lord. Until the rewind the free cursor
  takes no presses, and a win flag set meanwhile is dropped. Bot command `pokegd 0x12 N` sets the turn.
- Not testable offscreen: the window itself (FE10_SHOT reads the EFB before ImGui). Logic, input
  (`FE10_INPUT_SIM="F:Space:4"`) and rewind result were run offscreen.

## Music after a rewind (2026-11-24, branch fix-rewind-music)

Bug: after a unit died (death theme) and the step was rewound, the death theme kept playing over
the map theme. The music players are not part of the state stream. Pool A of the sound manager
holds the music: slot 0 the map theme, slot 1 phase jingles, death themes and event themes, slot 3
the battle theme (held paused until the phase ends). rD chapterVictoryConditionGet plays `BGM_DEAD1` (a lord's
death, it keeps looping into the Game Over) or `BGM_DEAD2` into slot 1 and fades channel fader B 6
to 0 meanwhile.

Slot 0 heals itself: the map music keeper rT mapMusicStep runs every frame, plays the theme the
chapter table gives for the current state and phase side (rO soundMapBgmLookup; table conditions read
GameData, which the rewind restores) and pauses it while the chapter's event theme
(soundMapBgmSlotFind) plays. A label pushed into slot 0 by hand is replaced the next frame.

Fix (rewind.cpp `captureMusic` / `restoreMusic`): each snapshot keeps the labels playing in pool A
and the channel 6 fader target. A restore stops slots 1..3 when they play a label the step did not
have (500 ms fade), starts the chapter's event theme again when the step had it and it is gone, and
fades channel 6 back to the step's value.

Tests (`FE10_SND_OUT=null FE10_TRACE_MUSIC=1`, prints pool A + channel faders on every change):
* prologue_pp1, Edward at 1 HP attacks a 90 HP bandit with `rnglow 1`: Game Over, the automatic
  rewind now logs `music: stop BGM_DEAD1 (slot 1)`, afterwards only `A0=BGM_MAP00` plays
  (before: BGM_DEAD1 stayed in slot 1 for good).
* ch1_5_pp1, Edward dies (BGM_DEAD2), rewind 1 and a later rewind after Leonardo's battle: slot 3
  battle theme stopped, map theme BGM_MAP04 untouched, channel 6 at 1.0.
* Bot command `bgm LABEL` (test shortcut, plays LABEL into slot 0) shows the keeper putting the
  chapter theme back on the next frame.

## Round 6 (2026-12-31): audit, and a window that shows the moments on the map

Audit of the restore: every restored state was written to a stream again and compared with the one it came from. Of about
10,200 bytes none or up to two differ (bytes 4349 and 4350, not looked into). A restore takes 0.5 to 1 ms, which is why
the map can follow the selection.

Found and fixed:

- **The last action of a turn was hidden.** The step was called "Turn ended, enemy phase", but going back also undid the
  action that ended the turn. `watchLastAction` names it the moment the unit has acted.
- **The button did nothing right after an action.** The state has to rest for 8 frames; a press before that gave "Rewind
  works only in the player phase with no unit selected". It now waits up to 60 frames.
- **The list ran against the buttons.** Up went to a newer step, left as well. Oldest first now, up = older.
- **Game Over chose for the player**, always the newest step. Now the player picks, or takes the Game Over.
- The restore also put the camera zoom of that moment back (read in `mapViewSettingsLoad`, not reproduced in a run).
- Names: Sacrifice is healing (upstream d0eae3fa), "recruited" and "changed equipment" are new.

How the window works (`fe10_rewind_view_*`, rewind.h): opening it takes a snapshot of the present (`gPresent`). Selecting an
entry is a restore without its lasting parts: random numbers, mod streams, music and the use counter stay. Confirm adds
those; Cancel restores `gPresent`. No steps are taken meanwhile, and `fe10.units` refuses writes. Without a picture
(offscreen runs) a caught Game Over goes back to the newest step at once, as before; `FE10_REWIND_ASK=1` opens the window.

The mod menu (F1) has the input alone. Before that was handled, the window stood in front of the menu and Confirm in
the menu also rewound behind it. Opening the menu now closes the window (the present comes back), and the restart window
too. After a caught Game Over the window waits below the menu instead, until the button that closed the menu is released.

Check: `tools/port/script_checks/rewind_view/check.sh OUT_DIR SAVE_DIR` (19 lines, 20 seconds; the save comes from
`rewind_save.sh`). Also run: `b2` and `f` (mods and rewind), all PASS. A dump of the whole state before opening the window
and after Cancel differs only in pointers, the AI target of three enemies (+0x3AC) and the cursor tile stored by the last save
(GameData +0x9A). On the maps of the
`doors` and `chests` checks: an opened door and chest are closed in the view, open again after Cancel, closed after
Confirm (pictures). Rev 0, macOS, first maps only. Not tried: fog of war, a controller, the mouse, Windows.
