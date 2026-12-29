# Runtime state oracle: port vs. Dolphin RAM

`tools/port/oracle/oracle.py` takes the game memory of the native port and of Dolphin at the
same point of play (chapter start, after turn X, ...) and compares the game state field by
field: every unit (person, class, army, position, level, EXP, HP, flag words, stat gains,
skills, the seven items with uses/flags/forge data, weapon EXP, support points and bit-sets,
AI block), the game state `lbl_803CAB38` (chapter, turn, gold, bonus EXP, defeat counters,
event bit-sets, chapter history), the convoy, FGPT, the map phase byte and the MIND block.

It catches the class of bugs that a screenshot does not show until much later: a bit-field in
the wrong bit (MWCC allocates from the top bit, clang from bit 0), a u16 pair read as one u32,
a byte-swapped word, a flag the port sets that the game never sets (or the other way round).

## Why the two memories are comparable

The port keeps the game's memory in a 4 GB window where the offset is the Wii address
(docs/port/P3_BOOT.md 1). Runtime structs keep the Wii layout (unit.h: `static_assert` on
`Unit`), so a field is at the same offset in both. What differs, and what the oracle
normalises:

| Difference | Handling |
|---|---|
| runtime numbers little-endian in the port | read with the image's byte order |
| heap addresses (other allocation sizes) | pointers to records become ID strings (PID_/JID_/IID_/SID_), pointers to units become unit numbers (unit +0xFC); other pointers only "set / null" |
| SkillData is kept in file form (big-endian) | ID-string pointers are tried in both byte orders; the one that gives the prefix wins (listed under `notes`) |
| static objects may live in the widened region (0x84000000..) | the port writes their window addresses into the dump header (`roots`) |
| vtable words | skipped |
| play time | ignored by default |

Bytes that no named field covers are still compared, word by word: equal, equal after a
4-byte or 2-byte swap, or a pointer on both sides counts as a match (`raw words` line in the
report). So an unnamed field that differs still shows up (`units.N.raw[0x3e8]`).

## Getting the two dumps

**Port** (`port/rvl-extra/statedump.cpp`): bot command `statedump PATH [LABEL]`, or
`FE10_STATEDUMP_AT=FRAME:PATH[,FRAME:PATH]` without a bot script. The file (`FE10DUMP`, ~10-40 MB,
zero pages left out) holds MEM1, the widened statics and MEM2. Example, chapter start from a
battle save at the first player phase:

    cat > /tmp/dump.bot <<'EOF'
    wait 3000
    side 0 6000
    statedump /tmp/port_ch1_t1.fe10dump turn1
    nextturn
    side 0
    statedump /tmp/port_ch1_t2.fe10dump turn2
    quit
    EOF
    FE10_BOT=/tmp/dump.bot FE10_NAND_DIR=/tmp/nand FE10_NAND_TEMPLATE=private/saves/<save> FE10_FAST=1 FE10_OFFSCREEN=1 \
      FE10_AUTOPRESS=830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5 build/port-gfx/fe10_host orig/RFEE01/files

(`wait 3000` first: the phase byte is 0 on the title screen too, so a bare `side 0` fires
before the save is loaded.)

**Dolphin**, either way:
- Scripted, no clicks: the GDB stub. `Dolphin.ini` `[General] GDBPort = 55123` in an own user
  directory (`Dolphin -b -u DIR -e game.wbfs`), then `tools/port/oracle/dolphin_gdb.py 55123 cmds.txt`
  right after the start; append `cont` to cmds.txt, play to the point (DSU input, see
  `private/compare_prolog/tools/dsu.py`), then append
  `brk`, `dump 80000000 1800000 mem1.raw`, `dump 90000000 4000000 mem2.raw` (2-5 s). `cont`
  goes on playing, so several points come from one run. The stub accepts one connection per
  Dolphin start. Tested with Dolphin 2609a (JIT on, no slowdown).
- Debug build menu: View > Memory, buttons *Dump MRAM* and *Dump ExRAM*: `User/Dump/mem1.raw`
  and `mem2.raw`. Pass both as `mem1.raw+mem2.raw` (MEM2 holds the heap: units, FE10Data).
- A save state (`Shift+F1` = slot 1, `User/StateSaves/RFEE01.s01`). Dolphin 2023 and later
  (uncompressed or LZ4). `pip install lz4` makes reading it take seconds instead of minutes
  (there is a pure Python fallback).

Same point means: same save loaded, same phase and turn, no unit moved in between. For
"after turn X" both sides need the same inputs and the same random state (a battle save
carries the random seeds; enemy phases are deterministic from there).

## Comparing

    python3 tools/port/oracle/oracle.py compare dolphin/mem1.raw+dolphin/mem2.raw /tmp/port_ch1_t1.fe10dump
    python3 tools/port/oracle/oracle.py compare RFEE01.s01 port.fe10dump --ignore 'gamestate.cursor'
    python3 tools/port/oracle/oracle.py extract port.fe10dump -o port.json   # keep a state as JSON

Exit status 0 = equal, 1 = differences (listed with the unit's PID), 2 = error.
`--ignore` takes fnmatch patterns on the paths in the report (`units.*.raw*`, `convoy*`).

`oracle.py selftest` builds the same synthetic state in Wii and port form (raw dump, FE10DUMP,
uncompressed and LZ4 save state) and checks that the comparison is clean and that planted bugs
(a wrong flag bit, an Inv bit-field in clang order, a swapped u16 pair, an unnamed byte) are
each reported at the right path. No game data is needed or written.

## First real comparison (2026-11-21)

Save `private/saves/prologue_pp1` (battle save, prologue turn 1, made in Dolphin), the same
FE10_US.dat in the port NAND and in the NAND of an own Dolphin 2609a user directory. Two points:

| Point | Port | Dolphin | Result |
|---|---|---|---|
| T1: Resume Chapter, first player phase, nothing moved | bot `wait 3000`, `side 0`, `statedump` | Resume, GDB `brk` + dump | 1362 fields + 917 raw words, **0 differences** |
| T2: End at once, enemy phase (bandit attacks Micaiah: 15 -> 7 hp, bandit 25 -> 15, Micaiah 19 exp), turn 2 player phase | `nextturn`, `side 0`, `statedump` | map menu > End, 2 every 2 s, dump | 1362 fields + 917 raw words, **0 differences** |

Cross-check: Dolphin T1 against port T2 gives 55 differences (positions, hp, weapon uses and
weapon EXP, battle stats, AI words, MIND), so the comparison does see changes.

The first run gave 20 differences at T1 (plus 16 `!noid` / `!badptr` in the port extraction).
None was a port bug; all were oracle problems or noise, fixed on port-oracle:

| What | Cause | Fix |
|---|---|---|
| `convoy_wait.*.iid` = `!noid` / `!badptr:0x10` | lbl_803E9000 is `u32 count (16)`, pointer, then 16 Inv | entries from +8 |
| `gamestate.bits_d8/ec/100` word 0 = heap/data address | vtable at +0xD8/+0xEC/+0x100 (tutorialMenuTablesStaticInit), not 4 bytes earlier | bit words after the vtable; +0xD4/+0xE8/+0xFC compared as raw |
| `units.*.raw[0x0c4]` (Wii `43806400`, port `80436400`) | u16 followed by two bytes: the word matcher knew only whole-word swaps | raw match `mix`: one half equal, the other byte-swapped |
| `units.*.raw[0x01c..0x024]` (`43b41f25` / `43b41f26`) | f32 map positions differ in the last 1-4 bits (clang FMA / evaluation order vs MWCC) | raw match `f32~` (both normal floats, at most 16 ulp apart) |
| `units.*.raw[0x000]` low half, `units.*.raw[0x080]` | map animation state: also change between two Dolphin dumps 3 s apart | named `map_anim_002` / `map_anim_080`, ignored by default |

Things checked on the way:
- PUGO (unit 1, flags 0x80104) and the goon at 21,18 (unit 3, 0x80004) carry flag 0x4 in
  Dolphin too, at both points: the hidden units of the prologue are not a port bug.
- All items (UnitItem, fn_8009167C.c): IID, uses, flags, forge data equal on all six units,
  also after the battle (bronze axe 50 -> 49 on both sides).
- Unit flag words, stat gains, skills (SkillData pointers resolve big-endian on the port as
  expected), weapon EXP, support bit-sets, AI block, MIND block, gamestate, FGPT: equal.

Not covered yet: later chapters (level-ups, supports, the convoy with items, reinforcements
such as Leonardo, base), FE10Data itself, anything outside the roots. Next useful points: a
chapter start with a full army (ch1_5_start in both after the opening events, same presses)
and a level-up in battle.

## Second comparison: full army, enemy phase (2026-11-21)

Save `private/saves/ch1_5_pp1` (1-5, battle save made in Dolphin at the first player phase, 30
units) and `ch1_5_pp1_exp99` (same, Edward and Leonardo EXP 99: two bytes + CRC patched).

- T1 (resume, nothing moved): 5268 values, **0 differences** (the only earlier one, Jill +0x028,
  is map animation state).
- The game RNG (lbl_804CB5D0, now a root `rng`, compared as "n rnd() calls apart") is seeded
  from the clock at boot on both sides. Bot `rngset A B C` and `dolphin_gdb.py write 804CB5D0 ...`
  put both on the same state; `oracle.py compare` prints the RNG distance.
- RNG call traces: port `FE10_TRACE_RNG=1`, Dolphin `trace OUT ADDR...` in the GDB client
  (start Dolphin with `-d`, otherwise the JIT ignores breakpoints). They match call for call
  until the first enemy-phase battle.

### Port bug found (battle formulas, for port-verify)

**Biorhythm reads big-endian FE10Data floats natively.** `BioData` / `BioParam` stay in file
form (big-endian) in the port, but `src/game/rP_80105B04/fn_80106F98.cpp` (biorhythmThresholdsScaled,
unitBiorhythmWaveParams, unitBiorhythmWaveNow, unitBiorhythmWaveAt, unitBiorhythmPeakPhase, ...), `fn_80107864.cpp`, `fn_80107AE0.cpp`,
`fn_80107F24.cpp`, `fn_801080CC.cpp` declare `struct BioRow { f32 a,b,c,d; }` and
`BioParam { f32 v; ... }`. lldb: unitBiorhythmValue (= unitBiorhythmWaveNow) returns 0.0 in the port.
Effect in battleForecastCompute (base battle stats): hit (+0x44E) and avoid (+0x450) get the wrong
biorhythm bonus. First enemy-phase battle of 1-5 (BEGNIONFMAGE vs Jill): Dolphin hit/avoid
mage 117/27, Jill 113/36 after battleForecastCompute; port 122/32 and 123/46; hit rates Dolphin 76/91,
port 71/96. Fix idea: `FE10_BEF32` for those float fields (a local test build with it removes
this difference; not committed, the port thread decides).

### Not a bug (noise)

- portraitMouthUpdate (portrait blink) draws `rnd(8)` while faces are shown, so the RNG after a
  conversation depends on how fast the text is advanced. Runs through dialogues are only
  comparable with the same frame timing; compare battles in the player phase instead (RNG set
  right before) or reset the RNG after the conversation.
- Laura's death zeroes her support points on the other units in Dolphin (unitInitFromSpawnRecord path ->
  unitClearSupportBytes/fn_8012ED88); in the port run she did not die in the same battle, so this needs a
  re-check once the battles match.

### Also seen

- Port crash: selecting a unit in 1-5 turn 1 opens "Watch the Movement Cost tutorial?"
  (Yes/No), then `fe10: unimplemented function dialoguePaneDraw` (stub, called from menuNodeDrawRows).
  Dolphin shows the same prompt. Blocks the planned player-phase level-up test from this save.

Open: the level-up comparison (stat gains +0x119, level, EXP, weapon EXP, item uses). Needs the
biorhythm fix or a battle without enemy-phase dialogue, and the dialoguePaneDraw stub.

## Third comparison: port-verify, enemy phase and level-up (2026-11-21)

Port: a local test merge of origin/port-verify 13cde140 (biorhythm big-endian, support break,
bond pairs, AI fixes, dialoguePaneDraw) with port-oracle. My local FE10_BEF32 patch and port-verify's
6bbf2931 change the same fields (BioRow a..d, BioParam v in the five rP files); port-verify also
makes `BioParam.p[2]` big-endian (unused by the battle code) and keeps MWCC under `#if TARGET_PC`.

Save `ch1_5_pp1_exp99`. Same RNG on both sides (`rngset 0x4671 0xba26 0x65ec` /
`dolphin_gdb.py write 804CB5D0 4671ba2665ec` at the first player phase), End, enemy phase,
turn 2; then `rngset 0x1234 0x5678 0x9abc` on both, End, enemy phase (Edward and Leonardo
level up in battle), turn 3. For this run the portrait blink (portraitMouthUpdate, `rnd(8)` while a
face is shown) was pinned to 3 on both sides (local port patch, Dolphin `write 800C6518
38600003` = `li r3,3`), so text speed cannot move the RNG.

| Point | Values | Differences | RNG |
|---|---|---|---|
| turn 2 player phase (after the turn-1 enemy phase: 5 battles, Laura dies) | 5020 | **0** | same state |
| turn 3 player phase (after the turn-2 enemy phase, 2 level-ups) | 4714 | 37, all from one input difference (below) | same state |

Level-ups (turn 2 enemy phase), equal on both sides:
- Edward Lv 9 -> 10, EXP 99 -> 0, stat gains +0x119 [5,3,0,4,1,1,2,1] -> [6,4,0,5,2,2,3,1],
  weapon EXP sword 103, items 32/8 uses, hp 13.
- Leonardo Lv 9 -> 10, stat gains [2,1,2,4,3,2,4,5] -> [3,1,2,4,3,2,4,6], weapon EXP bow 123,
  items 28/10/1 uses, hp 15.

Laura's supports: she dies in the turn-1 enemy phase on both sides; her own support points and
index 69 on everyone else are 0 on both (fixed on port-verify, 71ea3a18).

Turn 3, the 37 differences: at the start of turn 2 the game asks whether to watch a tutorial
demonstration. In Dolphin my OK presses said Yes, the port bot's cancel presses said No. The
demonstration resets all units (armiesInit: every slot cleared and appended to the free list
`lbl_804CB814[4]`, traced in Dolphin: 3 calls, 762 appends) and restores them afterwards, so
the free list comes back sorted by slot number. Then:
- reinforcements spawn from the free-list head (disposJoinSpawn/fn_8010B964 `Spawn`): slots 11, 12
  in Dolphin, 35, 36 in the port (`units.11/12/35/36`, `units.34.link_e8`);
- Laura's dead record is wiped by the reset in Dolphin, the port keeps the stale map-model
  words (`units.2.raw[...]`);
- tutorial seen bits `gamestate.bits_d8/ec/544`, Micaiah `bits348` bit 18, MIND yell file
  names (`Mess/E_yell_mini_*.m`).
Not a port bug; the next run should answer the prompt the same way on both sides.

### Without the blink pin (for reference)

With the same RNG at the first player phase but free blinking, the RNG calls match until the
first battle of the enemy phase, then the counts drift (portraitMouthUpdate draws while portraits are
shown). On port-plan (before port-verify) the first battle already differed in hit rates
(biorhythm bug, see above); on port-verify the hit rolls match (`randTwoRollCheck(37)` on both).

### New tools

- `dolphin_gdb.py`: `trace OUT ADDR...|RNG` (breakpoints, Dolphin started with `-d`; one line
  'pc lr r3 r4 r5' per hit, the battle stat functions add `mem=` with BattleUnit +0x448),
  `untrace`; `write ADDR HEX`.
- `rngcmp.py DOLPHIN_TRACE PORT_LOG [--from X --to Y]`: first differing random call (port side:
  FE10_TRACE_RNG=1). Skips portraitMouthUpdate by default.
- extract: `units.*.map_pos` (model world position, ignored by default); compare: a byte + u16
  run (unit +0x3BD) counts as swap2.
- DSU input: hold presses 0.3 s (`T BUTTON 0.3`); 0.15 s presses were lost after Dolphin had
  been stopped by the debugger for a while.

## Fourth comparison: level-up in the player phase, turns 1-3 (2026-11-21)

Port: local merge of origin/port-verify (+ port-oracle), portrait blink pinned on both sides as
in the third comparison. Save `ch1_5_pp1_exp99`, RNG `4671 ba26 65ec` at the first player phase.
Same inputs on both sides:
1. turn 1: select Leonardo (1,13), Movement Cost tutorial prompt: No, move to 3,10, Attack,
   Iron Bow, Begnion fighter at 3,8 (bot `act 7 2 2 0 0 0`; Dolphin the same presses, cursor
   checked through the GDB stub); End; enemy phase;
2. turn 2: OK through the turn-start conversation, Micaiah Converse with Sothe, OK through it,
   Micaiah Wait; RNG `2222 3333 4444` on both; End; enemy phase with the reinforcements;
3. dump at the turn 3 player phase.

| Point | Values | Differences | RNG |
|---|---|---|---|
| after Leonardo's attack (turn 1) | 5148 | 0 game fields (MIND AI scratch and camera scroll only: timing) | same |
| turn 2 player phase | 4991 | **0** | same |
| turn 3 player phase (after the reinforcement turn) | 4991 | **0** | same |

Leonardo's level-up from his own attack, equal on both sides: Lv 9 -> 10, EXP 99 -> 17,
stat gains [2,1,2,4,3,2,4,5] -> [3,1,2,4,3,3,4,5], bow weapon EXP 123 -> 127, items 27/10/1,
hp 19. The target (Begnion blade, 11 hp) is equal too.

Notes:
- Turn-2 differences seen in the earlier runs (Micaiah bit-set +0x348 bit 18, MIND yell file
  names, no "Converse" in the menu) came from Dolphin doing the Micaiah-Sothe conversation and
  the port not: +0x34C bit 0x40000 is set by that conversation on both sides now.
- New noise fields (ignored): `units.*.map_model_028` (+0x028 bit 1 flips between two Dolphin
  dumps of the idle map), `units.*.map_anim_0a8` (first byte of +0x0A8).
- Enemy-phase dumps right at the phase change are not comparable (Dolphin's poll caught phase 1
  before the AI ran, the port bot dumps 400 frames in); compare at player phases.
- DSU input: the schedule file is re-read every 0.5 s, so a press scheduled less than ~1 s ahead
  can be missed; press.sh now schedules 1.2 s ahead. On the map menu hold "up" 0.12 s.

## Fifth comparison: endgame, forged weapon, convoy (2026-11-21)

Port: origin/port-plan 0532c4b6 (contains port-verify and the oracle). Saves from a player's
GameFAQs file (`private/saves/nassaro`, slots: 3 Rebirth 5, 4 Rebirth 1, 5 Rebirth 4 [Adv]).

1. **Endgame Rebirth (1), first player phase**: suspend save made in Dolphin
   (`private/saves/eg_r1_pp1`, map menu Suspend). Resume on both sides: 118 units, convoy 230,
   19995 values, **0 differences** (after the oracle fix below).
2. **Forged weapon battle**: RNG `4671 ba26 65ec` on both, Jill (15,22) moves to 15,21 and
   attacks the Lance armor at 13,21 with her forged Hand Axe (Mt +5, Hit +15), canto in place,
   Wait. Same presses on both (port bot `press` list, `/tmp` script in this section's run):
   19995 values, **0 differences**, RNG equal. The forged axe moves to slot 0 (flags 0xA0),
   uses 25 -> 23, forge name/bonus kept; the armor 50 -> 14 hp; Jill EXP 36 -> 40.
3. **Convoy in the preparations** (Rebirth 4 [Adv], slot 5 loaded directly): Outfit > Items >
   Ike > Convoy > Take, Silver Blade. Before: 17816 values, 0 differences; after: 17816 values,
   **0 differences** (convoy 127 -> 126 on both, Ike gets the Silver Blade 27/30).

Oracle fix: `gamestate +0x134` and `+0x13C` are unit pointers in later chapters (0 in Part 1),
now compared as unit numbers (`unit_134`, `unit_13c`, bytes `b138`, `b140`).

### Port bug found

**Convoy Give crashes the port**: Outfit > Items > (unit) > Convoy > Give > item > OK ends with
`fe10: unimplemented function convoyStoreSelectedItem called` (stack nodeOpCallOnce <- nodeRunOpcodes). The
function (convoy "store item" confirm: full check, itemListAddItem, re-sort of the twelve category
lists, cursor) only exists as the round-20 draft `src/game/rI_801DD7D4/wip/r20/fn_801FA9BC.cpp`
(functionally equal per its header), `selection.tsv` lists it as `stub`. Dolphin stores the item
(stock 127 -> 128). The Take path works.

## Sixth comparison: convoy Give, shop, trade (2026-11-21)

Port: local test branch = origin/port-verify 990f14c3 (convoyStoreSelectedItem and the last 9 stubs
implemented) + port-oracle a2906022. Same presses on both sides.

| Test | Save | Values | Result |
|---|---|---|---|
| Convoy Give (Ike's Elixir, stock 127 -> 128) | nassaro slot 5 (Rebirth 4 [Adv], preparations) | 17818 | **0 differences** |
| Shop Buy (Bronze Sword 350 G, to Edward, 5000 -> 4650 G) | `base_106` (Part 1 Ch.6 base) | 895 | **0 differences** |
| Shop Sell (Bronze Sword 175 G) | same | - | port: Sell Items does not open (bug 1) |
| Convoy swap (Micaiah, 7 items: Outfit > Items > List, Dark Matter <-> Elixir) | nassaro slot 5 | - | port crashes when the List screen is used (bug 2) |

In Dolphin the sell gives 4650 -> 4825 G (`gold_gained` 175) and the swap puts the Elixir into
the convoy and the Dark Matter into Micaiah's last slot. With a full inventory Convoy > Take is
greyed out; the swap goes through List.

### Port bugs found

1. **Sell Items does nothing** (base Shop > Sell Items, also on the first visit):
   `fe10: null-page access 0x44 at procBaseSellShopSpawn+0x40`. `src/game/rI_801DD7D4/fn_80204348.cpp`
   creates the shop object from `static u8 s_t0[0x13c]` and selects `s_t1..s_t6[0x44]` - zero
   arrays standing in for the data. The original uses `lbl_8038E1D0` (+0, then +0x13C, +0x180,
   +0x1C4, +0x208, +0x24C, +0x290). With the zero script spriteCreateActive/fn_80081050 return NULL and
   the sell screen never starts. A quick local test with `lbl_8038E1D0 + off` was not enough
   (still NULL, plus null reads at 0x5000 in residentSymbolFind/fn_800CA3DC): the host form of that
   data needs a look (gen_data kind of lbl_8038E1D0).
2. **Convoy List crashes** (`signal 11 at 0xffffffff840785c5`, `isOk` <- `itemTradeListRun`):
   `src/game/rI_801DD7D4/fn_801F5A44.cpp` `fB(int id)` reads `((u8*)id)[5]`, a 32-bit window
   address cast straight to a pointer (sign-extended). Needs `fe10_p32(id)` (as fA does through
   itemSlotAttrsPtr). The swap itself (convoyExchangeSlotApply) could not be reached in the port because of this.

## Seventh comparison: port-verify cdf881bf, regression (2026-11-21)

Port: local test branch = origin/port-verify 9b294d61 (contains cdf881bf: Sell, Convoy List,
gen_data proc-script data as native words) + port-oracle d07ca0e5, build dir removed and rebuilt
(generated data regenerated). Portrait blink pinned locally for the 1-5 runs as before. The
Dolphin side is the dumps of the earlier comparisons (same saves, same presses).

| Case | Values | Differences |
|---|---|---|
| prologue_pp1 T1 / T2 | 1340 / 1340 | **0 / 0** |
| ch1_5_pp1_exp99: after Leonardo's level-up attack | 5150 | 4, MIND AI scratch only (as in the fourth comparison) |
| ch1_5 turn 2 player phase / after Micaiah-Sothe + Wait / turn 3 | 4993 each | **0** / 1 (MIND +0x0C, as before) / **0**, RNG equal |
| Endgame eg_r1_pp1 start / forged Hand Axe battle | 19996 / 19996 | **0 / 0**, RNG equal after the battle |
| Convoy Take (before / after) | 17817 / 17816 | **0 / 0** |
| Convoy Give (before / after) | 17817 / 17818 | **0 / 0** |
| Shop Buy (before / after) | 889 / 895 | **0 / 0** |
| Convoy swap through List (Micaiah, forged Steel Sword "Dark Matter" <-> Elixir) | 17817 / 17817 | **0 / 0** (convoyExchangeSlotApply reached, same result as Dolphin) |
| Shop Sell | - | port crashes (below) |

No regression from the gen_data change in these cases.

### Port bugs still open

1. **Sell Items now opens but crashes** while it lists the convoy:
   `signal 11 at 0xffffffff840776c0` in sellShopSellListBuild
   (`src/game/rI_801DD7D4/wip/r15a/fn_80202344.cpp:160`):
   `(Unit::Item*)((u8*)c[1] + k)` - c = convoyListForCurrentArmy() is the convoy {count, items} block whose
   item array is a 32-bit window address (same class as itemTradeScreenBuild); needs `fe10_p32(c[1])`.
2. **Shop screens read address 0x5000** (`null-page access 0x5000 at residentSymbolFind+0x1c`,
   `textWidthEscaped+0x100`, `__vfprintf+0x164`) when the Shop/Buy screen opens. Already present on
   990f14c3 (sixth comparison), not caused by cdf881bf; the buy itself matches Dolphin. Looks
   like a string pointer taken from data as a small offset (0x5000) instead of an address.

## Eighth comparison: port-verify bfb9341b, selling (2026-11-21)

Port: origin/port-verify bfb9341b (sign-extended convoy slot addresses in sellShopSellListBuild,
convoyCaptionPanelDrawContent, sellShopSellListRun, shopListInputHandle/fn_8020C3CC; 0x5000 reads from shopMessageByKind/lbl_8038CC64)
+ port-oracle 6fa8df38, rebuilt. All runs with FE10_NULLPAGE_BT=1: no null-page access and no
crash in any of them. Dolphin side: the dumps of the earlier comparisons.

| Case | Values | Differences |
|---|---|---|
| Shop before / after Buy / after Sell (base_106, Bronze Sword 350 G, sold for 175 G: 5000 -> 4650 -> 4825) | 889 / 895 / 889 | **0 / 0 / 0** |
| Convoy Take before / after | 17817 / 17816 | **0 / 0** |
| Convoy Give before / after | 17817 / 17818 | **0 / 0** |
| Convoy swap through List before / after | 17817 / 17817 | **0 / 0** |
| Endgame eg_r1_pp1 start / forged Hand Axe battle | 19996 / 19996 | **0 / 0** |

All shop and convoy paths tested so far now match Dolphin.

## Ninth comparison: PR #9 (a8076b86), regression + Hammerne (2026-11-22)

Port: origin/port-verify a8076b86 (gen_data `proc_script_prefix`: script prefix of mixed
objects as native words, e.g. lbl_8038AB9C, lbl_8038AA38) + port-oracle 05482fe2, build
directory removed, everything rebuilt incl. generated data. All runs with FE10_NULLPAGE_BT=1:
no null-page access, no crash. Dolphin side: the dumps of the earlier comparisons.

| Case | Values | Differences |
|---|---|---|
| prologue_pp1 T1 / T2 (RNG set to Dolphin's T1 state) | 1340 / 1340 | **0 / 0** |
| ch1_5: Leonardo level-up attack / turn 2 / after Micaiah-Sothe / turn 3 | 5150 / 4993 / 4993 / 4993 | MIND only (4, 0, 1, 0), RNG equal |
| Endgame start / forged Hand Axe battle | 19996 / 19996 | **0 / 0** |
| Convoy Take / Give / swap (before, after) | ~17817 each | **0** each |
| Shop before / Buy / Sell | 889 / 895 / 889 | **0 / 0 / 0** |
| **Hammerne** (new): Micaiah (17,23) repairs Ike's Hammer, RNG `4671 ba26 65ec` | 19996 / 19996 | **0 / 0** |

Hammerne in both: staff 3 -> 2 uses, Ike's Hammer 2 -> 20, Micaiah EXP 0 -> 40, staff weapon EXP
181 -> 188, unit flag +0x10C bit 0 (moved). Note: the prologue T2 dump of the earlier runs
compared against a port run without `rngset`; with the RNG set to Dolphin's T1 state the enemy
phase battle and T2 match exactly (the plain run differs only in Micaiah's hp / the axe's uses
because the RNG differs).

## Tenth comparison: BEXP, base info, staves, laguz transformation (2026-11-22)

Port: origin/port-verify dce34596 (contains PR #9) + port-oracle a2e02a56, portrait blink pinned
locally. Same presses and RNG on both sides; all port runs with FE10_NULLPAGE_BT=1 (no
null-page access, no crash).

**Base (base_106, Part 1):**

| Step | Values | Differences |
|---|---|---|
| base menu | 889 | **0** |
| Manage > Award Exp: Micaiah +14 BEXP -> level 1 -> 2 (Mag +1, Spd +1, Res +1; BEXP 60 -> 46), RNG set before | 889 | **0**, RNG equal |
| Info: Kurth conversation viewed | 895 | **0** |

**Endgame Rebirth (1)** (`eg_r1_pp1`, Ike's hp set to 30 on both: bot `sethp 23 30`,
Dolphin `write 8088a544 1e`), RNG `4671 ba26 65ec`:

| Step | Values | Differences |
|---|---|---|
| start | 19996 | **0** |
| Micaiah: Physic on Ike (30 -> 61 hp; Physic 13 -> 12 uses, moved to slot 0; EXP +22; staff weapon EXP 181 -> 188) | 19996 | **0** |
| Tibarn: Shift (JID_KINGHAWK -> JID_HAWK_TI, +0x100 gauge 0 -> 30, menu shows Revert), Wait | 19997 | **0** |
| Elincia: Rescue on Jill (15,22 -> 19,23; Rescue 1 use -> item gone), level 8 -> 9 from the staff EXP (Spd +1), canto, Wait | 19991 | **0** |

Not covered yet: chapter starts from Parts 2/3 (no Dolphin save of those chapters yet), status
staves (Sleep/Silence; only in the Rebirth 4/5 preparation saves), a laguz gauge change from a
battle (only the Shift in the map menu).

## Eleventh comparison: Silence, laguz gauge, endgame enemy phase (2026-11-22)

Port: origin/port-plan 13119863 (contains 7a1ffdd1, the "raw wide-area access" trap) +
port-oracle, portrait blink pinned locally. port-verify could not be merged on top
automatically (conflict in fn_80051FF4.cpp), so its newest commits are not in this run.
All runs with FE10_NULLPAGE_BT=1: no null-page access, no crash, no "raw wide-area" line.

Common start: `private/saves/eg_r4_pp1` (Rebirth 4 [Adv] preparations > Fight > first player
phase > Battle Save, made in Dolphin; 94 units). RNG `4671 ba26 65ec` on both sides.

| Step | Values | Differences |
|---|---|---|
| start | 17817 | **0** |
| Oliver (16,15): Silence on the Fire Spirit at 14,17 (status word +0x110 0 -> 0x60, staff used up, Oliver done) | 17811 | **0** |
| End, enemy phase (spirits move and attack; Nailah and Caineghis fall, Kurthnaga 75 -> 63, Ena 70 -> 33), turn 2 | 17717 | **0**, RNG equal |

Laguz gauge (+0x100) at turn 2, equal on both sides: Tibarn 0 -> 8, Rafiel 0 -> 3, Naesala 0 -> 6,
Kurthnaga 0 -> 5, Ena 0 -> 17 (turn gain plus battle gain for the ones attacked). Silence
counter on the spirit 0x60 -> 0x50 at the phase change.

Oracle: unit +0x030 (model tint RGBA, flashes when a unit is hit or dies) named
`map_color_030` and ignored.

Not possible yet: chapter starts of Parts 2/3. `private/saves/incoming` is empty and the player's
GameFAQs file only holds the three Prologue and three Endgame slots; the cb_* saves are
crafted and not used as a reference.

## Twelfth comparison: chapter starts + enemy phases in Part 1 and Part 4 (2026-11-22)

Port: origin/port-plan 1109b7f6 + origin/port-verify 375b5bb0 (merged cleanly), portrait blink
pinned locally. Each case: common battle save made in Dolphin at the first player phase, RNG
`4671 ba26 65ec`, End at once, enemy phase, dump at the turn 2 player phase. All port runs with
FE10_NULLPAGE_BT=1: no null-page access, no crash, no "raw wide-area" line.

| Chapter | Save | Units | Start | After the enemy phase |
|---|---|---|---|---|
| Part 1 Ch.6 "Raise the Standard" (index 7) | `ch1_6_pp1` (from ch1_7_prep [Adv]) | 23 -> 28 | **0** | **0** (reinforcements, support points; same dump time) |
| Rebirth (1) (ch 50) | `eg_r1_pp1` | 118 -> 115 | **0** | **0** |
| Rebirth (4) (ch 53) | `eg_r4_pp1` | 94 | **0** | **1: Ena hp** (below) |
| Rebirth (5) (ch 54) | `eg_r5_pp1` (new, prep > Fight > Battle Save) | 83 | **0** | **0** |

### Open: Ena 1 hp off in Rebirth (4)

`units.64.hp [PID_ENA]` Dolphin 33, port 32 at turn 2 (start 70), RNG equal afterwards.
Traced: the random calls of the enemy phase are identical (1183 calls, `rngcmp.py`), and the
BattleUnit stat block (+0x448, 12 s16) at each of the 16 hit rolls (combatOutcomeCode) is identical
too (port: local fprintf in combatOutcomeCode; Dolphin: `dolphin_gdb.py trace` with `mem=`). So the
attacker side is equal; the difference is in what is applied to Ena (untransformed red dragon,
gauge 0 -> 17): damage taken / defender side (halved laguz stats?) or an hp change outside the
battle roll. In the eleventh comparison (other battles) Ena ended at 33 on both.

### Noise handled

- unit +0x108 bit 0x4 (u64 bit 34, unitFigureGlowBoxAdd): map model off screen, depends on camera and
  16:9 - now `map_offscreen`, ignored.
- turn start order: reinforcement fade-in (flags +0x108 bit 0x20 set in muWalkProcSetup, cleared in
  muWalkFinish), support points and event bits arrive over several frames; dumps must be taken
  at the same point (here: both again after ~15 s).
- the Rebirth (1) map menu has 4 entries (no Guide): bot `phase` (4x down) lands on Unit; use
  0x800, up, OK.

### Ena 33/32 (Rebirth 4) traced to the turn-start heal (2026-11-22)

Same run as above, repeated with battle hooks on both sides: port origin/port-verify 58ea15a6
(+ oracle, blink pinned locally) with `FE10_BHOOK=/tmp/oracle/bhook_port/r`; Dolphin 2609a
`-d` with `dolphin_gdb.py bhook /tmp/oracle/bhook_dolphin 8002B2AC` (entry and return of
battleSequenceRunCommand: 0x803C8E80+0x1648, 0x803C8DA0+0xD0, RNG).

Inputs (both sides): resume `eg_r4_pp1`; at map control (port: bot `wait 3000`, `side 0 6000`,
i.e. ~frame 3091, nothing pressed; Dolphin: after the resume, cursor 21,18) set the RNG to
`4671 ba26 65ec` and pin the portrait blink (port FE10_TEST_FIXED_BLINK, Dolphin
`write 800C6518 38600003`); then map menu (A), End (port: 4x down, Dolphin: 1x up), OK; OK every
2.5 s through the enemy phase. Port bot: `/tmp/oracle/p4e.bot` (`phase 1`, `nextturn`).

The enemy phase has the same 9 battles in the same order on both sides (spirits vs Caineghis,
Nailah, Ena, Kurthnaga). Entry state, RNG at entry and exit state of every battle are equal,
apart from one byte per empty skill slot in the battle copies (BUnit +0x160.., +0x608.., +0xA70..:
Dolphin 0x02, port 0x00; values never read for empty slots). Ena's two battles (5: 70 -> 48,
6: 48 -> 26) end at 26 hp on both sides.

So the 1 hp comes from the heal at the start of the player phase: Dolphin 26 -> 33 (+7), port
26 -> 32 (+6). Ena (max hp 70, untransformed, gauge 17) has SID_RENEWAL; +7 = 10 % of 70, so
the port likely truncates a float product (70 * 0.1f) or uses another rounding in the
turn-start heal (Renewal / laguz untransformed halving).

### Rule: dump only after the phase-start work (2026-11-22)

The Ena 33/32 case was dump timing, not a port bug (verify thread): unitTurnStartHealQueue computes the
turn-start heal (Renewal, +7), the hp bar counts up and roundHpStepWriteBack -> battleResultsWriteBack writes the
final hp only ~100-200 frames after the player phase starts. The port bot dumped 90 frames in
(`side 0`), Dolphin later. Repeated with port origin/port-verify 58ea15a6 and the same inputs:
dump after `settle` (or `wait 900`): Ena 33 on both sides, **0 differences** (17723 values).

New bot command `settle [FRAMES] [TIMEOUT]`: waits until the game part of every unit record
(+0xEC..+0x3F0) and the phase side have not changed for FRAMES frames (default 300). Use it
between `nextturn`/`side 0` and `statedump`. On the Dolphin side dump only once the map is idle
(drive.py waits for 3 stable polls ~6 s; add a few seconds after turn-start conversations).
(The cell list lbl_803E7320 is not a usable signal: its count stays 1 in the player phase.)

## Thirteenth comparison: Part 2 with port saves (2026-11-22)

Port: origin/port-plan db08ed53 (+ port-oracle), blink pinned locally. Saves written by the
port thread's bot (copied, unchanged): `private/saves/p2_1_t2_port` (= ch2_1_t2: battle save
Part 2 Ch.1, chapter index 12, turn 2) and `p2_3_t4_port` (= ch2_3_t4: index 14, turn 4).
Both parse cleanly with savegame.py (system/slot CRCs and banner ok). Note: the port bot's
`weaken` shortcut is saved in them (enemies at 1 hp).

Each: resume on both sides, `settle` (port) / wait (Dolphin), RNG `4671 ba26 65ec`, dump;
End, OK through the enemy phase until the player phase (port bot `until 0 0x100 150`,
Dolphin drive.py), `settle`, dump.

| Case | Values | Load | After the enemy phase |
|---|---|---|---|
| Part 2 Ch.1 (index 12) | 5128 | **0** (the original loads the port-written save identically) | **0**, RNG equal |
| Part 2 Ch.3 (index 14) | 6719 / 6707 | **0** | **2** (below), RNG equal |

### Open (verify thread): Rebellion priest hp in Part 2 Ch.3

`units.17.hp [PID_REBELLIONPRIEST]` Dolphin 23, port 21 at turn 5 (start 1 hp, moved 28,11 ->
30,12, Relive 20 uses on both, battle_stats equal); `units.17.ai_3b4` Dolphin 0x20184, port
0x20185 (bit 0). Stable over a second Dolphin dump. Other weakened enemies went 1 -> 21 hp on
both sides; the priest gets +2 more in the original (heal amount / healer choice).

### Open (struct thread): raw wide-area accesses in Part 2 Ch.3

At the first map menu of `p2_3_t4_port` (A, then End): 5 reports in procCreate (proc start)
at +0x144/+0x14c/+0x17c/+0x218/+0x24c, addresses 0x8405937c/0x8405938b = widened
lbl_803D9A58 + 0xF3C (a proc script or object inside that static read through a host pointer).
Same time: ~3000 faults at residentSymbolFind+0x1c/+0x44. The End itself did not start the enemy phase
in the port at that press (bot `phase 1` timed out; the `until` OK presses went on).

Part 2 Ch.1: the turn counter stays 2 after the enemy phase on both sides (survive map, same
in Dolphin), so wait for "phase 0 again" rather than "turn + 1" there.

### Priest 23/21 (Part 2 Ch.3) traced (2026-11-22)

Same run as in the thirteenth comparison (`p2_3_t4_port`, after resume + settle: RNG
`4671 ba26 65ec`, blink pinned, map menu End, OK every 3 s / port bot `until 0 0x100 150`).
Port origin/port-plan bb3aeaf2 with a local per-frame watch of unit 17 (hp +0x114, +0x3B4,
x/y; not committed); Dolphin `-d` with `dolphin_gdb.py watch` on 0x80888DA4 (hp) and
0x80889047 (low byte of +0x3B4). Files: /tmp/oracle/w23_dolphin.trace, w23_port.watch.

Dolphin (writes in order, value of hp / +0x3B7 after the write):
- aiRecomputeFlagsAll +0x3B7 01 -> 05, aiUpdateStaffFlags -> 85,
- **unitSetHp hp 1 -> 16** (first heal, before the AI step),
- aiRecomputeFlagsAll/fn_80170D64 again, AI procCpSetupOrderRun, aiSeqRunUnitAttack (x4), aiStateRestore,
- **unitSetHp hp 16 -> 23** (= max hp: JID_PRIEST base 16 + person 0 + gain 7),
- aiRecomputeFlagsForUnit +0x3B7 -> 01, aiUpdateLowHpFlag -> 00, aiRecomputeFlagsForUnit -> 04, aiUpdateStaffFlags -> 84,
  aiCantoStartCheck (from nodeOpCallOnce).

Port: hp stays 1 until the priest moves to 30,12 (frame 3939), then **1 -> 21** at frame 3943
(one change, no random call in between); +0x3B4 stays 0x20185 (bit 0 never cleared).

First difference: the heal amount/target in unitSetHp's callers - the original heals the
priest twice (to 16, then to its max 23) and runs the aiRecomputeFlagsForUnit/fn_80163178 path that clears
bit 0 of +0x3B4; the port heals once to 21 (= the max hp of the soldiers next to it) and skips
that path. Likely an AI heal action (healer / target / max-hp lookup on the wrong unit).
Tool: `dolphin_gdb.py watch OUT ADDR...` (write watchpoints).

## Fourteenth comparison: PR #11 (port-plan 03505039), full regression (2026-11-22)

Port origin/port-plan 03505039 (PR #11 merged), clean rebuild in fe10-oracle (blink pin as a
local patch only, reverted afterwards). Fresh Dolphin dumps for every case, `settle` before every
port statedump, RNG `4671 ba26 65ec` and portrait blink pinned on both sides. Dolphin refs in
private/oracle_refs (not committed).

Enemy phase (dump after resume + settle, then End -> enemy phase -> phase 0 again), diffs
start / after, RNG same state in all:

| case | save | values | diffs |
|---|---|---|---|
| p23 | p2_3_t4_port | 6719 / 6707 | 0 / 0 |
| r4 | eg_r4_pp1 | 17723 | 0 / 0 |
| r5 | eg_r5_pp1 | 15897 | 0 / 0 |
| r1 | eg_r1_pp1 | 19878 / 19422 | 0 / 0 |
| c16 | ch1_6_pp1 | 4033 / 4791 | 0 / 0 |
| p21 | p2_1_t2_port | 5128 | 0 / 0 |
| pro | prologue_pp1 | 1334 | 0 / 0 |
| c15 | ch1_5_pp1 | 5120 / 4964 | 0 / 0 |

Priest (p2_3_t4_port, unit 17): hp 23 and +0x3B4 = 0x20184 in the port, same as Dolphin ->
the 23/21 difference from the thirteenth comparison is fixed by PR #11.

Item / staff sequences (same press list on both sides, `tools`: scratch dolseq.sh / portseq.sh):

| case | save | what | values | diffs |
|---|---|---|---|---|
| staff | eg_r1_pp1 (Ike hp set to 30) | Physic (Ike 30 -> 61), Shift, Rescue | 19878 / 19873 | 0 / 0 |
| hammerne | eg_r1_pp1 | Hammerne | 19878 / 19878 | 0 / 0 |
| shop | base_106 | Buy + Sell (5000 -> 4825 G) | 886 / 886 | 0 / 0 |
| give | nassaro prep | Outfit > Items > Convoy Give (Elixir) | 17723 / 17724 | 0 / 0 |
| take | nassaro prep | Outfit > Items > Convoy Take (Silver Blade) | 17723 / 17722 | 0 / 0 |
| forged | eg_r1_pp1 | Jill forged Hand Axe attack | 19878 | battle identical; 12 diffs from input timing |

forged: the last OK (Wait after canto) did not register in Dolphin, so Jill's flags10C bit 0
(done) and battle_stats[3] +1, cursor, MIND and gamestate.raw 0x92c-0x94c differ. Battle result
equal; not a port bug (the same case was 0 diffs in the earlier endgame comparison).

Run notes: the nassaro prep save needs only one OK after the file list in Dolphin (two lands in
Choose Units); the scratch script's gdb write argument must be in double quotes.

Other checks: no "raw wide-area", no null-page report and no crash in any port run of this
round. Base Items screen (base_106) opens without crash; Ike (Vanguard, promoted) shows the
promoted portrait in the prep item screen.

Verdict: no regression against Dolphin, priest fixed -> PR #11 is fine to keep merged.

## Part 3 Ch. 2: chapter end, Mv end vs. heap teardown in the original (2026-11-22)

Dolphin `-d`, save ch3_2_t16 (battle save, turn 16), gf_complete set (flag 2: `write 803CB07C 04`;
flag table lbl_803CAB38, names +0x144, bits +0x544), unit 13 (Brom, 12,32) to 11,33, Wait, then
OK through the retreat event into the next chapter. `trace OUT 800FFC58 800787E4 800785FC`
(trace now logs a hit counter and, for these three functions, the Mv unit/path and the block
header at path-0x20, and the heap that is popped/pushed). Trace in private/oracle_refs.

| # | function | LR | details |
|---|---|---|---|
| 1 | Mv end muWalkFinish | 800863ac | proc 803da558, unit 13 (80887cd0), path 81740580, heap BMAP_FILE |
| 2-8 | Mv end x7 | 800863ac | event units 43, 52, 47, 44, 70, 74, 43 (procs 803daad8..803db318) |
| 9 | Mv end | **80081e7c** (PE end/clear) | proc 803dbaa8, unit 44, path 817b36e0, header heap = 80ceb860 BMAP_FILE |
| 10 | heapDestroyCurrent pop | 800879e4 | BMAP_FILE (80ceb860, size ac8cc0) |
| 11 | heapCreate push | 800896a4 | "BATTLE" at 80ceb860 (same place) |
| 12 | heapDestroyCurrent pop | 800896d4 | BATTLE |
| 13 | heapCreate push | 800448f0 | BMAP_FILE (next chapter) |
| 14 | Mv end | 800863ac | next chapter |

Original: every Mv end of the old map, including the one via PE end/clear (#9), comes before
the BMAP_FILE teardown (#10, 0.1 s later); the freed path blocks still have valid headers
(prev/next, size fffffee0, heap 80ceb860 = BMAP_FILE). Unit 13's Mv ends only once (#1).

## Windows x64 build against Dolphin: all Parts (2026-12-12)

First comparison of the Windows build (`fe10_host.exe`, llvm-mingw) with the original. Both sides load the
same save (Hard, one per chapter), get the same random state, start the map and leave the whole enemy phase to the AI.
Two dumps each: `t1` (turn 1, player phase, after Fight) and `t2` (turn 2, player phase).

### How to run it on Windows

`tools/port/oracle/dolphin_win.py` drives Dolphin without the debugger stub: a DSU pad served by the script
presses the buttons, game memory is read and written in the Dolphin process, the window stays off the desktop and the
Dolphin user directory is the script's own. Its header lists the script commands. Settings that must match, or
the comparison reports noise:

- **Portrait blink.** Conversations draw `rnd(8)` per blink (`portraitMouthUpdate`), so the random state drifts with the
  time spent in them. Port: bot command `blinkpin 1` (first line). Dolphin: `write 800C6518 38600003`, before the
  first conversation (code the JIT has compiled is not replaced). Needed when a map's opening event creates units with
  random stat rolls, i.e. before `rngset` can be used.
- **Battle models on the map** (port option, `[map] battle_models_on_map = off`): it changes the animation fields of units.
- **Cursor**: the last position differs with the way a script reaches the map; ignored (`mind*`, `gamestate.cursor`).

### Port bugs found

1. **Ballista and onager shots took their position from the wrong fields** (id 30, 3-13: the archers on the ballistae
   ended turned toward tile (0,0), 216 and 231 degrees instead of 0). `onagerSceneStart` fills a local view of the event process, `EvZ`,
   with a host pointer at +0x78, so the tiles and heights after it were written 4 bytes late (+0x80..) while
   `onagerAimAndTurnUser` reads them through `EvProc` at +0x7C: start tile (0,0), wrong target and heights. Pattern 1 of PATTERNS.md.
   `EvZ.o` is `FE10_P32` now, in the three files that declare it. Not Windows-specific.
2. **Map icons over units read the skill set 3 bytes early** (`unitStatusIconCycleDraw`, found by `layoutdiff.py`, not by a dump). `MU2` derives
   from `MapUnit`, and clang puts its first member into the base's tail padding (+0x115), MWCC after it (+0x118), so
   the skills were read at +0x129 instead of +0x12C. Concerns the icons for SID_BOSS / SID_FINALBOSS / SID_HERO and the laguz
   gauge icons (SID_ANIMALIZE / SID_HALFBEAST). `alignas(4)` on the first member. Not Windows-specific.
3. **Unit table not cleared** (`unitsInit`): hardening, no visible effect known. The allocator does not clear the block and the constructor
   skips some bytes of a unit, which kept whatever was loaded there before (zeros in Dolphin, file data in the port; ids 6 and 11).
   The port clears the table once, when it is allocated.

4. **Enemy arsonists never set anything on fire** (id 26, 3-9: three `PID_BEGNIONSOLDIER_FIRE`, AI move sequence
   `SEQ_NEARESTTORCHMOVE_ARSON`). AI command 0xE2 (`aiCmdNearestTorchMove`) looks for a tile to burn through a visitor object built by `aiFindNearestTorchTile`,
   `Ar {void* vt; bool k}`: k is at +8 on a 64-bit host, but the visitor `aiTileCallbackAddSceneryEntry` (m2c source, raw offsets) read it at +4, the high half
   of the pointer, always 0. The soldiers therefore looked for torches to light instead of houses to burn, found none and stayed on
   their tiles. No fires, no event flags, and Geoffrey's turn 2 conversation about the burning village never played. Fixed in the reader, as
   `aiTileCallbackAddMapObjects` already does; the object must keep an 8-byte vptr because `neighboursTilesVisitAll` calls it through a native vtable. Not Windows-specific.
5. Found by reading, effect not seen in a run: `mapUnitQuakeUpdate` (sway of a map unit) used 8-byte `PSlot` slots on a Wii-layout process, so it read
   the wrong fields; `reinforceMenuRowDraw` / `reinforceMenuHandleInput` read the menu process through a host-layout `WinA` (`BMapAuxiliaryProc`; no caller of that menu
   was found, it may be unused). Both follow the Wii layout now.

6. **Crash when changing tab in the base's item list** (base, Items, a unit, List, left or right; every time). Found because the bot fell back into the
   base after a game over. The list's header child gets its tab callback, a 12-byte member pointer passed by value, through vtable slot 0x2C
   (`outfitIconPanelCallbackSet`); the drafts of `tradeScreenOpen` and `itemTradeScreenBuild` called the slot without it, having taken the argument for a dead copy. Not Windows-specific.
7. The same kind of mistake in twelve other virtual calls (menu and list drawing: slots 0x94, 0xD0, 0x50 and 0x24 in `rI_801DD7D4`), found by comparing
   the machine code's untouched r4 with the sources. No visible effect was known: the value usually survived in its register. Passed explicitly now.

`layoutdiff.py` silently compared 0 files on Windows (`.obj` names, generated source copies). It now maps the Windows objects
back to the sources: 3,061 files.

### Results

| chapter ids | save | t1 and t2 |
|---|---|---|
| 5 7 8 10 11 14 15 16 20 21 22 23 26 27 29 30 32 35 38 44 47 50 | preparations or base | 0 differences |
| 19 25 41 | preparations / base | only unit +0x58 of 1-3 units, a 3.6e-10 that is 1 ulp off |
| 6 | preparations | only flag 120, set when a unit menu first opens, which the bot did before the dump |
| 17 | base | only bit 0 of the u16 at unit +0x00 of 11 player units: script, see "Differences made by the scripts" |
| 28 | base | only the facing of one unit (PID_ERINCIA) after the opening scene, which the Dolphin script skips: same section |
| 9 | preparations | t1 0 differences; the enemy phase ends in a game over on both sides with one random state, not compared with another |
| 51 52 | preparations | not compared (the script removed units in Choose Units; the save runs on into the next chapter) |

28 chapters are the same over the first full round (56 dumps, 739,786 values; id 26 after fix 4, also with a second random state; the 50 differences are the cosmetic ones above),
with the same random state at the start of turn 2, in all four Parts. Player attacks are not covered.

### Turns 3 and 4 (2026-12-13)

Same method over four turns, the player never acting. Both sides wait for map control before each dump (`ready`: a conversation at the
start of a turn is played first) and Dolphin ends the turn with `endturn`. The random state was never set again after turn 1 and is the same in every
dump that both sides reached, so every attack, critical hit, skill and level-up roll was the same.

| chapter ids | reached on both sides | result |
|---|---|---|
| 16 20 21 22 26 27 29 30 35 44 | turn 4 | 0 differences |
| 15 | turn 4 | only a heap address kept at unit +0x3C4 |
| 19 25 | turn 4 | the 1 ulp of +0x58 |
| 17 38 | turn 4 | bit 0 of unit +0x00, and +0x37E on id 38 from turn 4: made by the script, see below |
| 7 11 47 | turn 3 | 0 differences |
| 6 | turn 3 | flag 120 at turn 1, support points of four units at turn 2 (made by the script, see below), 0 differences at turn 3 |
| 28 | turn 3 | the facing of PID_ERINCIA |
| 5 8 10 14 23 32 50 | turn 2 | 0 differences |
| 41 | turn 2 | the 1 ulp of +0x58 |
| 9 | turn 1 | 0 differences |

The runs that stop early are back at turn 1 in Dolphin, the sign of a reloaded save after a defeat (a passive player loses its leader).

### Pictures of 26 maps (2026-12-13)

The state dumps do not see drawing, so one picture of turn 1 was taken on both sides for 26 chapter ids (same save, same camera) and compared
by eye and by block averages. The bugs below are in the shared code or in the Aurora layer, not Windows-specific.

8. **Fog colour** (seen on id 19: brown bog and red reflections instead of green and white). `sceneryFogApply` read the colour as four
   separate globals; pattern 21. The port picture is the same as Dolphin's now.
9. **Light mask of the fog-of-war maps** (ids 5, 23, 35: lit and dark areas of another shape). Two causes: the mask was packed into words in host byte
   order (`shadeBufferToTexture4bpp`, pattern 23), and Aurora kept the first version of a texture whose pixels the game rewrites in place (pattern 22). Both were
   needed: without the second fix id 35 is all dark on turn 1. Checked on ids 5, 23 and 35 at turn 1 and on id 35 at turn 2.
   The visibility grid itself, which the rules use, was right all along.

The other maps look the same: 6 8 9 10 14 15 16 17 19 20 21 22 25 27 28 29 32 38 41 47 50 (25 has moving smoke, which first looked like a difference).
Not compared: 11 (another camera zoom, not traced) and 44 (a conversation was on screen in Dolphin). The boss shield (id 19) and the
laguz "MAX" gauge (id 21) over units, fix 2 above, were seen and are the same on both sides. SID_HERO and the other gauge were not seen.

### Effects, battle scenes and menus (2026-12-13)

Same save and script on both sides, compared by eye. Same: full battle scenes (sword, light magic, enemy tiger), level-up, yes/no
prompts, a conversation, map and preparations menus, weapon panel, forecast and its effective-weapon blink (id 35), heat wave (ids 25,
41), ripple (id 9), dissolve (world-map narration of chapter 2), ids 11 and 44 (the zoom mismatch of id 11 did not come back).

Three bugs, all fixed, all in shared code:

10. **Gradient rectangles** had R/A and G/B swapped (`rectDrawSolid`, pattern 23): the preparations menu did not darken the map.
11. **Unit list, names of Micaiah and Sothe in teal** (`unitListRowsDraw`): the draft put the flag tests under `default:`; the Wii runs them
    for list mode 4 only (801B70E4), so modes 0, 3 and 5 keep the plain colour. Mode 1 ("Choose Units") was right.
12. **No help bar under the unit list** (`captionPanelDraw`): the long-string flag of the MSL string header was read from a native word, so a
    help text over 10 characters was taken for an empty short string (pattern 24). Same mistake in the destructor in `saveLoadGameStateFromGlobalStream`
    (found by reading).

Not compared: ripple of ids 1, 23, 24 and of battle backgrounds, cinematic bars,
the `P` text command, other users of tinted palettes.

### Player actions replayed (2026-12-13)

The bot command `army` plays every player unit on the port for a turn (attack what is in reach, else walk toward the enemy) and logs
each action as `did UNIT X Y MENU TARGET rng STATE`. A small script (not in the tree) turns that log into `act` commands for `dolphin_win.py`, which plays the same
actions with the pad. Dumps: turn 1, after the player's actions, turn 2, after its actions, turn 3. Nothing is set after turn 1, so a single different
hit, critical, skill or level-up would move the random state apart.

26 chapter ids, 321 actions replayed, 174 of them attacks; 106 pairs of dumps, 1.37 million values. **The random state is the same in all 106**, and no hp, position,
experience, item, weapon level or support value differs.

| last dump reached on both sides | chapter ids |
|---|---|
| turn 3 | 5 9 11 15 16 17 19 20 21 22 25 35 38 44 |
| turn 2, after the actions (then a defeat on both sides) | 10 14 23 47 |
| turn 2 | 8 27 28 29 |
| turn 1, after the actions (then a defeat on both sides) | 6 32 41 50 |

On 10, 15 and 17 the bot found nothing to do, so they only repeat the passive result. 8, 27 and 28 stop where the Dolphin script lost an action of turn 2, 29 on a
defeat. What differs is cosmetic: the pose (+0x38..+0x60, +0xC4) of units that moved, because the path, and so the last
step, follows the cursor (`cursorPathSelectTile`) and the two sides did not move it alike (traced 2026-12-19, GAMEPLAY_VERIFY.md round 10: 0 with the same steps); on id 44 also the drawing position of PID_NIKE at turn 3, one tile off in another direction on each side, with
the same tile; and the known ones: flag 120 (6), bit 0 of +0x00 (17), 1 ulp of +0x58 (19 25 41), facing of PID_ERINCIA (28), a heap address (15).

Not covered in that pass: staves, items, trade, shops, chests, laguz transformation, skills chosen by the player, recruiting by conversation.

### Staves, items, trade, shops, chests, shifting, recruiting (2026-12-13)

One scenario each, Hard, same script on both sides: **same random state at every dump, no unit or item difference**, no crash.

| action | chapter id | what was done |
|---|---|---|
| staff | 5 | healing staff only |
| items | 5, 16 | Vulnerary, Laguz Stone |
| trade | 5 | one swap on the map |
| shops | 5 (base) | armory and item shop purchases, one sale |
| chest | 5 | opened by Sothe over 3 turns |
| shifting | 16 | Shift command and stone, then an enemy phase |
| recruiting | 12 | Marcia talks to Haar at turn 5, Haar joins |
| talk without army change | 6 | flag 120, set when a unit menu first opens: the bot had opened one before the first dump |

Test setups, identical on both sides: refilled hp, set laguz gauge, held enemies, extra movement for one unit. Not covered: skills chosen by the player. Forge,
Revert and the other staves: next section.

### Other staves, Revert, forge (2026-12-13)

Same method, Windows build against Dolphin: same save, same presses, same random state. After the fixes below, **every dump of these
scenarios has 0 differences and the same random state** (no unit, item, convoy or gold difference). The saves are the kit's, with other
items and staff ranks written into the bags by a script; no item was used that the game does not have.

| action | chapter id | what was done | dumps |
|---|---|---|---|
| Sleep, Silence | 21 | on an enemy; one random state where the staff misses, another where it hits (status on the target) | after the staff, turns 2 and 3 (Sleep hit: turn 2, then a defeat on both sides) |
| Elsleep, Elsilence | 21 | same, one target at range | same |
| Physic, Mend, Recover, Fortify | 21 | hurt allies, Fortify heals two | after the staff |
| Restore | 21 | on an ally given the silence status in memory, status gone | after the staff, turn 2 |
| Ward | 21 | neighbour; the bonus goes down each turn | after the staff, turns 2 and 3 |
| Rescue, Rewarp | 21 | the ally lands next to the user; the user moves to a chosen tile | after the staff |
| Hammerne | 21 | 7 uses back to 15 | after the staff |
| Torch | 23 (fog) | used once (then a defeat on both sides) | after the staff |
| Matrona, Ashera Staff | 50 | used by Micaiah (rank `*`); greyed for Rhys on both sides. Matrona on a hurt ally (5 to 39 hp), Ashera Staff with three hurt allies and one status | after the staff |
| Revert | 16 | Shift by command, then Revert by two units; another run lets the gauge run out | after each action, turns 2 and 3 |
| forge | 20 (base) | a weapon with +1 Mt, a colour and a typed name, given to Ike; a lance near the limit of the gold, sent to storage; a price over the gold ("You can't afford that."); leaving at the last question; two coins, one card that gives coins and one that gives +1 Mt | before the payment, after the delivery |
| forged weapon | 20 | forged and saved by the port, the save loaded by the port and by Dolphin, then one attack with it | after loading, after the attack, turn 2 |

**Unlock is not compared.** It needs a door next to the user, and no save of the kit is on a map with one in reach. A save of id 5 with its
chapter id changed to 4 (1-3, where a door was opened on macOS) does not load the map. It needs a real save of 1-3. (2026-12-19: a real 1-3 suspend save now exists for a manual test, `-Kit Unlock` in MANUAL_TESTS.md; Unlock is still not compared with Dolphin.)

Bugs found and fixed, none of them visible in the dumps except the facing after Ward:

1. **No staff animation and units not turned to face each other** after Ward and the Ashera Staff, in shared code. `itemUseMShield` and
   `itemUseGoddessRod` read the item word with `*selectedItemSlotAddress(...)`, declared `unsigned char*` in C files, so one byte instead of
   the 32-bit address. The effect process did not know the item and stopped. `unitKeyItemActionEnter` had the same line.
2. **Forge, coin card drawn too low**, over the text of the bonus, in shared code: `forgeCardListRemoveCard` cleared the card slots of the list as
   8-byte pointers, the object has 32-bit slots.
3. **Forge, the values of Mt, Hit, Crit and Wt missing** on the price screen, Windows only: a virtual call passed a `u8` on the stack to a
   method that takes an `int` (`docs/port/WINDOWS.md` 3.4).

The three were checked on pictures after the fix. Six older scenarios (staff, items, trade, shops, shifting, recruiting) were replayed with the new
build: still 0 differences. Limits: each staff was used on one map only. Several Dolphin runs had to be
repeated because a press was counted twice or lost (seen on the pictures): look at the picture before reading a difference.

### Differences made by the scripts (2026-12-13)

The small differences left open above were traced by running Dolphin again with another script. None comes from the port:

| id | difference | cause | after the change |
|---|---|---|---|
| 12 | rolled stats of the enemies | Dolphin skipped the opening event with `+` and set the random state after the load; the port played the event | 0 differences with `+` on both sides, and with OK on both sides |
| 17 | bit 0 of unit +0x00, 11 units | Dolphin skipped the opening event with `+` (command `fight`) | 0 differences with OK only |
| 28 | facing of PID_ERINCIA | same | 0 differences with OK only |
| 38 | unit +0x37E and bit 0 of +0x00 at turn 4 | the command `ready` pressed keys on the map and opened something that drops the map model (which screen was not identified) | 0 differences at turn 4 without `ready` |
| 6 | support points at turn 2 | `ready` pressed OK on a unit, whose first menu entry is Converse (deduced, not seen); two Dolphin runs differ from each other in the same way | 0 differences against the run without `ready` (flag 120 aside) |

So an event skipped with `+` leaves another state than one that is played, on the Wii too: both sides must do the same. And take the Dolphin dump before
`ready`, or check the picture: it presses OK when the cursor does not answer.

### Second static pass, laguz pictures (2026-12-13)

- **Virtual call with a missing argument**, in shared code: `dropSkillLineSlot28RowCheck` (state of a row in the list of a unit's skills, shown when a unit gets a skill it has no
  room for) calls slot 0x58, `dropSkillLineNthUsableSkillSlot(list, unit, index)`, and the Wii leaves the index in r5. The port passed no index, so the row
  state could be that of another skill or "empty". Fixed from the disassembly; that list was not opened in the game.
- The rest of the pass found nothing: of 7,509 vtable slots, 15 have no game source, all in the sound library and never called by the port; 47 calls whose
  object has an unknown class were read in the disassembly, none wrong.
- Pictures the same on both sides: a player laguz (id 16: Shift, MAX gauge, transformation, full battle scene), ripple of ids 7 (a small corner of
  the river only) and 10 (night map, judged by eye). Id 23 showed no water.

### Still open

- `rN_8025EEF0/fn_8026C1C8.cpp` (reading a *Path of Radiance* save): its `Reader` is smaller than the `MemStream` that `streamInitFile` writes
  into it, and it is passed as a native polymorphic `Buf`. Found by reading; the port has no way to reach that screen with data today.
- A functor is written in one file and read in another, so `layoutdiff.py` cannot see mistakes like fix 4. The vtables of 95 such objects were
  listed and about 70 checked by hand (2026-12-13): fix 4 was the only wrong one that the game uses. A second static pass screened 40 more
  (167 methods, raw offsets and layouts, not every body read): no other wrong offset. Not checked: vtables built without a direct
  `lbl_` reference.
