# Gameplay verification (port vs. original)

Branch port-verify. Goal: the native port plays exactly like the Wii original.

## Method
- **Provenance audit**: 139 wip/equiv/non-matching functions in gameplay regions (rT, rB, rC2, rO, rP, rH, rM, rQ) compared against the asm (build/audit_*_report.md, not committed).
- **Tables**: bot `tabledump PATH` (port/rvl-extra/verify_tables.cpp) + `tools/port/verify/tables.py` (FE10Data.cms decoded on its own, runtime offsets from docs/formats/fe10data.md).
- **Differential test**: bot `vtest PREFIX SEEDS` / `btest PREFIX SEEDS PAIRS` (port/rvl-extra/verify.cpp) write the window memory and the port's results; `tools/port/verify/ppcdiff.py` (venv with unicorn) runs the ORIGINAL main.dol code on that memory from the same RNG state and compares bit for bit. Lazy byte-order conversion by access width, Unit field-width map, loaded IS files stay big-endian, heap/lock/pad stand-ins, psq stack saves nop'd, MSL string functions byte-wise.
- `tools/port/verify/lvstats.py`: mean gains vs growth rates.

## Results
| Check | Sample | Result |
|---|---|---|
| FE10Data persons/classes/items/skills | 461/171/296/142 records, 31,701 fields (2026-12-11, JP names with a space now dumped) | equal |
| level-up roll statGrowthRollCount | 16,504 calls | identical |
| level-up levelUpGainsRoll / BEXP levelUpGainsApply | ch1_5 7 units x200, endgame 94 units x100 | identical (37,600 calls) |
| auto-level unitAutoLevelRandomStats | 10,800 calls | identical |
| battle setup (forecast) battleInitDuelFromTemplates | 330 pairs (1-1, 1-1 weakened, endgame, endgame + added skills) | identical |
| battle simulation battleSequenceRunCommand | 3,140 battles | identical (endgame after the NOBTL fix) |
| whole attack action (battleGuardAllyReplay, battleExpAwardForUnit, battleTransformGaugeAdvanceBoth: results, EXP, level-up) | 1,320 | identical |
| skills present in those battles | 62 SIDs (endgame units + addskill: Astra, Aether, Sol, Luna, Deadeye, Flare, Stun, Roar, Colossus, Lethality, Bane, Crush, Smash, Vantage, Wrath, Resolve, Adept, Pavis, Miracle, Cancel, Counter, Nihil, Mercy, Tempest, Serenity, Daunt, Insight, Vigilance, Expert, Beast/Bird/Dragonbuster, laguz skills, ...) | identical |
| stat getters (rH fn_80122460.cpp, 55 incl. caps, move, con) | 94 units, 5,170 calls | identical |
| items through the real menu (bot: unit, Items, Use) | 10 stat boosters, Herb/Vulnerary/Concoction/Elixir, Olivi, Seraph Robe | effects and caps as in the data; scrolls/crowns greyed out on the map |
| chapter crash sweep (8 turns incl. enemy phases) | 1-1, 1-2, 1-3, 1-4, 1-5, endgame (nassaro slot [Adv]) | no crash after the fixes below |
| crash sweep Part II-IV (base > prep > Fight > 6 turns) | cb_12, cb_17, cb_21, cb_25, cb_32, cb_38 | no crash |
| real enemy-phase fights (FE10_BHOOK, ppcdiff kind real) | Rebirth 4 eg_r4_pp1, 9 fights; Ena-only btest 154 pairs, 3,234 calls | identical |
| turn-start heal (unitTurnStartHealQueue) + applied heal (roundHPStep path) | 94 units; 564 heal applications | identical |
| staves / map items in game | Heal, Physic, Rescue, Rewarp, Hammerne, Master Seal/Crown, Satori Sign, laguz stone, Chest Key (1-2 chest) | as in the data |
| shop / convoy | buy/sell (unit + convoy items), convoy give/list/trade | works |
| process scripts / word data (round 6 static sweep) | 333 direct + all indirect script refs, 43 word-read byte objects | all native; 2 table bugs fixed |

### Round 3

| Check | Sample | Result |
|---|---|---|
| staves through the real menu (endgame) | Physic (Saint: 5 -> 56 HP, uses 15 -> 14), Rescue (uses 3 -> 2), Heal | effects and uses as expected; the bot's map cursor is unreliable on that map, the other staves were not reached |
| turn-start heal unitTurnStartHealQueue (terrain, Renewal, Cure, Mantle) | 94 endgame units at 1 HP, Renewal/Cure/Mantle added to 5 | identical to the original |
| Celerity/Provoke/Shade, Paragon/Blossom EXP (unitItemModifierResistance/801267F8/80126934/801204E8/801207B4) | 94 units, skills added | identical (Paragon doubles EXP: 30 -> 60) |
| convoy Give (preparations) | Ike gives Urvan | stock 127 -> 128, Ragnell refused; was an aborting stub (convoyStoreSelectedItem) |
| host stubs | 10 left before round 3 | 0 left (shop Buy/Sell confirm, convoy swap, base conversation draw, AI CP_ROUTEMOVE, menus) |
| event item choice Dialog2/3/4Items | bot `dlg` with 2, 3, 4 items | windows open with the item names, OK closes |
| crash sweep Parts II-IV (crafted base saves cb_12, cb_17, cb_21, cb_25, cb_32, cb_38: base, preparations, Fight, 6 turns) | 6 saves | no crash |

### Round 4

| Check | Result |
|---|---|
| shop Sell (cb_12 base) | was broken: empty host proc-script placeholders (procBaseSellShopSpawn) and lbl_8038E1D0 emitted as big-endian bytes (gen_data script check), then an 8-byte item slot read (scrollListRowDraw). Now: Iron Sword 44/50 sold for 220 G, funds 0 -> 220 |
| convoy List with full inventory (endgame prep) | crash in itemTradeListRun (sign-extended slot address) fixed; trade/swap Urvan <-> Silver Blade works |
| Master Seal (1-1, bot `tutno`) | Fighter lv 12 -> Warrior: stats + Warrior promotion gains exactly; Myrmidon -> Swordmaster |
| Master Crown | Warrior lv 15 -> Reaver: +4/+2/+4/+2/+2/0/+2/+4 = Reaver promotion gains, class skills updated |
| Satori Sign | no effect on a 2nd-tier unit: in the data it is a stat-type item (mastery skill for 3rd tier), not a promotion item - consistent |
| base room quads | colour passed by value to tplEntryQuadDraw (rN, 6 files) |
| endgame "cursor stuck" | bot problem, not a port bug: the "Fight?" prompt was still open, later the scripts were stuck in item submenus |

Independent end-to-end check by the oracle thread (Dolphin GDB stub, same RNG state): chapter 1-5 first enemy phase 0 differences in 5,020 values, Edward/Leonardo level-ups identical to Dolphin, Laura's support clearing on death confirms the RelianceData fix, biorhythm fix confirmed. Its rngcmp.py/dolphin_gdb.py trace (origin/port-oracle) compares RNG calls one by one; known noise: portrait blinking portraitMouthUpdate uses RNG in dialogs depending on click timing.

## Bugs fixed
- biorhythm tables (BioParam/BioData) are big-endian file data: every unit got the same band (+10 hit/avoid)
- KiznaData bond pairs and RelianceData support break read big-endian
- AI: unit filter layouts and name slots, signed range test, DOL battle templates as Wii bytes, scan loop, null guard, tile visitors
- battle: chapterAdvance pointer cast crash, actionExecuteMain 8-byte store into 32-bit slot and heal templates, trade-screen item pointer read
- dialoguePaneDraw prototype (function had become an aborting stub)
- NOBTL no-battle lists big-endian (scripted no-battle pairs fought and countered)
- DOL Spec battle templates emitted as Wii bytes (gen_data.py + wii_data.txt; aiScoreActionOnTile/fn_80157548 copies were wrong); tools/port/narrowread.py
- rI selection forwarders outfitIconPanelUpdate/fn_80211EA4/fn_802121E8 pass r4; tools/port/forwarders.py
- messageLogDrawLines message window name buffer (stack check abort at the start of 1-2)
- AI commands in aiSpecialAstartePrtHeal/fn_8015DE48 big-endian + 32-bit PID slot (endgame enemy phase crash, wrong AI heal/move-list decisions)
- event task unit slot (warpSourceFlashStart/fn_80101B80, endgame crash)
- battleScriptedPairFlagsSet: Ike vs Ashera with Ragnell (SID_AURA_YUNE) read the IID as 8 bytes - the final battle would have crashed
- 17 more host-width accesses of 32-bit Wii slots (clang AST sweep of 2,737 host-active 8-byte pointer accesses): skill learning from events/skill items, event commands (Disp*WholeForce, CheckAttackable, ChapterMoviePlay, KillVMCThread, SetMapLamp, Dialog2/3/4Items), battle help window partner, unit cycler wrap, proc script cursor, intro model list

## Round 7 (2026-11-22): remaining map items in game
| Item / command | Save, situation | Result |
|---|---|---|
| Silence staff (Oliver on the Fire Spirit) | eg_r4_pp1 | status +0x110 0 -> 0x60, staff used up |
| Restore (IID_REST, Elincia on an ally with that status) | eg_r4_pp1 | status 0x60 -> 0, uses 10 -> 9 |
| Door Key (Nolan, 2 turns to the door 18,12) | ch1_3_start (1-3, C0104 door) | menu Door/Break Door, door tile 0xB6 -> floor, key 2 -> 1 |
| thief Door (Sothe, no key) | ch1_3_start | door opened |
| Unlock staff (Laura, 4 turns) | ch1_3_start | door opened, uses 10 -> 9, +17 EXP |
No crash, no port bug found in these paths.

## Open
- Torch not used in game: its check (itemCanUseTorch) needs a fog map (lbl_804CB830 1/2: 2-2, 3-P, 3-1, 3-6, 4-1) and none of the available saves has a staff user on such a map (3-P cb_17: Edward/Leonardo, 2-2 suspend ch2_3_t4: Elincia's group without staves). Its item-use script is covered by the round-6 static sweep.
- Oracle note (Rebirth 4, Ena 33 vs 32): not a port bug - the port's state dump was taken during the phase-start HP-bar animation; wait for the heal process before dumping.
- rF/rI/rN/rS hits of the AST sweep only spot-checked; several rN files pass &colour to tplEntryQuadDraw (by value on the host) - base room quads may get wrong colours.
- not driven through the menu yet: Restore, Unlock, Torch, doors (Warp/Rewarp, Hammerne, chests with Chest Key, laguz stones done in rounds 5-6).
- 3 null-page reads of 0x5000 when Sell opens (upper half of a host pointer read as 32-bit; a text reads as empty).
- staves and map-only items (keys, chests, Warp/Rescue targets) were not driven through the menu; their battle-side calculation is in the identical battle code, the map effects are not separately verified.
- skills outside battle (Canto, Shove, Renewal/turn heal, Paragon EXP, Celerity move) are only covered by the getters (Celerity) and the crash-sweep turns, not by a differential test.
- emulated raw-address accesses (~200k per 8-turn run, residentSymbolFind name lookup, skillTableHasName skill check): correct results through the fault handler, but slow.
- 85 small char buffers filled by sprintf/strcpy remain (tools: stack canary in the host build turns an overflow into an abort with backtrace).

## Next (round 5, 2026-11-21)
- Done in round 5: laguz stone (Ena transforms), Rewarp (destination select + teleport), shop Sell with convoy items (bfb9341b), null-page emulation from 0x4 (Hammerne NULL+8).
- Hammerne fixed (gen_data proc_script_prefix, in a8076b86): its target-select process script lbl_8038AB9C shares one object with the staff table, gen_data emitted it as big-endian bytes, the interpreter read command 0 (end) and the exec ran without a target. Checked: Silver Blade 5 -> 30 uses, Hammerne 3 -> 2. The same fix covers IID_CHANGEGEM_UFX (lbl_8038AA38, promotion script).
- Chests/keys: chests at bmap0103 (1-2) (10,20)/(10,21)/(23,10) and bmap0105; the bot gets lost in the 1-2 start events (cursor not yet controllable, tutorial demo) - needs a wait for real map control before `unit`.
- Not yet driven: Restore (needs a status on the target), Unlock, Torch (fog map), doors (no door terrain found in the Part 1 maps scanned).

## Round 6 (2026-11-22)
### Static sweep: scripts and word data in byte objects
- `tools/port/scriptrefs.py`: every direct process start (procCreate/fn_80081194/fn_800811E4 with r3 = label+offset from the asm): 333 references, all emitted native (kind script, or inside the native prefix of a mixed object: lbl_8038AB9C staff table incl. Hammerne/Unlock/Torch/Restore entries, lbl_8038AA38 IID_CHANGEGEM_UFX).
- `tools/port/scriptscan.py`: every reference into a data object (pointer words in other objects, lis/addi+offset in code) whose target parses as a process script while the object is emitted as big-endian bytes / Wii layout: 0 left (control run without the native check finds the 2 known mixed objects, so the scan works).
- Host-defined scripts in C (FE10_SW arrays: screenFadeNodesCreate fades, mapMainSpawn battle scripts, weatherNodeSetKind, procBaseSellShopSpawn shop): native words.
- Pointer words: objects with relocations are always kind script/pointers/vtable/wii (native 32-bit window addresses); only relocation-free objects stay bytes.
- Byte objects read with lwz/lhz/lfs in the asm: 43. Spec templates (by design), string pools, already-BE accessors cleared; **2 bugs fixed**: GXFogType table lbl_80378768 (gCameraReset fog setup read 0x02000000 as the fog type) and position list lbl_80391940 (relationChartPersonCardDraw, x/y/d ints read native).
### Chest, keys
- bot `toward X Y [SKIP]` (walking-cost move toward a tile). 1-2 from ch1_2_start: Nolan walks 16,21 -> 16,17 -> 11,17, hand axe kills the guard in the chest room, turn 4 onto the chest (11,20): menu `Chest|Items|Wait`.
- **Crash fixed**: picking Chest crashed (SIGSEGV 0x84005478): menu command objects (rC menuSelectDoorOrChest CmdM, ordersMenuOpen CmdV) were called through clang host vtables, the 32-bit Wii vptr was read as 8 bytes. Same fix landed on port-plan (89113cd2) in parallel; merged. After the fix: chest opened, Chest Key 2 -> 1 uses, chest lid open on the map, item added.
### Host virtual calls on Wii objects (audit of all remaining `virtual` under TARGET_PC)
115 files checked against the disassembly. Fixed (fe10_vt + fe10_vcall_vt):
- rD scriptCreateVMCThread2 PadObj2: pad singleton lbl_804CB5B8 (FE10_SETVT) - movie/event button skip, input masks (nodeWaitButtonPressAlt, sceneModelUpdate, scriptScriptMovieStart, scriptScriptMovieEnd)
- rD arrowSpriteBaseDtor Object: EffObj deleting destructor wrote the 32-bit vt and then called slot 2 through a host vptr
- rD scriptTutMapLoad Item3: "need tutorial?" yes/no list items (tutorialNeedCaption)
- rI forgeShopKindListShow V38/V382: rI window help-text handlers (forgeShopKindListSlideIn, forgeShopConfirmAnswer)
Open (reported to the struct thread): rN fe8DataImportFile / rF fileMenuInheritUpdate save-data-inherit stream objects (Reader vt at +0x18, SS constructed by clang with a stubbed vtable) - broken if that menu is reached; rJ screenAdjustSpawn screen-adjust Spr stores the EffObj vtable as a host 8-byte word under a Wii-layout object. Cleared: font Res objects, LAZY handler tables (8-byte stores), stack functors, sound locks, ProcLock, the rest have no host dispatch in the binary.
### raw wide-area reports (port-plan 7a1ffdd1)
- grep "raw wide-area" over all round-6 logs (1-1, 1-5, endgame 8 turns each, 1-2 chest run, 1-1 battle diff run): **no hits**.
### Regression
- before and after the 4 vcall fixes: 1-1, 1-5, endgame 8 turns each, no crash; chest run OK; battle differential 1-1: setup 50 / sim 500 / full 500 calls, 0 differences.

## Round 8 (2026-12-13): the drafts never compared
The port compiles 163 functions from drafts (`src/game/*/wip/`, C written from the assembly that does not give the same bytes). 45 are in the gameplay regions
of the first audit above. The other 118 (about 44,000 instructions) were read against the original code of `main.dol`, branch by branch, by review
agents; each difference they reported was then checked again on the assembly before any change. No function called by the game lacks C any more.

Fixed under `TARGET_PC` (so for macOS too; the Wii side of the sources is unchanged, the drafts keep these errors there):
- **Level-up screen** (`numberReadoutDraw`): the pulsing `+1` beside a raised stat used 127, 4 and 10 where the original has 24, 2 and 13: white instead of green, and
  a few pixels off. Checked on pictures before and after.
- **Path of Radiance transfer** (`fe8DataApplySupportsToSave`): each support pair is written once, in the alphabetical order of the names, compared as one 32-bit number. On a little-endian
  host that order was wrong for 1,153 of the 2,415 possible pairs; of the five flags the map scripts test, three (`FLG_8_CHAP_ZIHARK_A`,
  `FLG_8_ELAICE_ZIHARK_A`, `FLG_8_JILL_LETHE_A`) were written the other way round, so their scenes could not start. Not played: no transfer data here.
- **Camera after a map scene** (`scriptPastMapCamera`, `scriptInstantPastMapCamera`): the saved look-at target was not restored (the drafts said so in their header). Not seen on pictures.
- **Skills screen** (`eduSkillDropSelectEnter`, `eduSkillDropPanelsOpen`): a window flag not cleared, and one window not moved when removing a skill. Same pictures before and after.
- **Item lists with tabs** (`itemTradeScreenBuild`, `tradeScreenOpen`, `sellShopSellListBuild`): drawing depth 0.5 instead of 2.0. Pictures differ by some 30 pixels on the hand.
- **`#F01` lines** (`procSandDtor`, `messageLogWindowDraw`, not drafts): a text starting with `#F01` is drawn 4 pixels higher; the test compared the characters as a host number and never matched.
  A search of every compiled source for other four-character constants found only file and heap magics.

Float constants of the 163 drafts and the 268 "equivalent" functions were also compared by script with those of the original (420 functions; the few from `.c` files were only read): after
the fixes, what is left is arithmetic the compiler folded.

Left as is, without effect in the game: `saveJobVerifyBanner` (banner check reads the save header in memory as big-endian; its result is always overwritten, and nothing calls
the boot-time version) and `fileTableWorkerThread` (file thread, idle on PC: writes through the Wii's uncached mirror).

After the changes seven oracle scenarios (shops, trade, forge, staves, Revert, recruitment) were replayed: 0 differences with Dolphin.

## Round 9 (2026-12-14): float widths
Found by the user playing: no camera shake when a blow lands in the map animations. `mapQuakeCameraShakeStep` declared `sin` as `f64 (f32)`; on a host register the
float read as a double is about 0, so the shake had amplitude 0 (macOS too). `tools/port/fltwidth.py` lists every function declared with two float widths.

| what | function | effect before the fix |
|---|---|---|
| map camera shake | `mapQuakeCameraShakeStep` (`sin`) | none. Now offset 0.037 for amplitude 15; the picture moves 2 to 6 pixels per drawn frame (1280 wide) for 12 frames per blow |
| HP window shake | `namePlateDraw` (`sin`, `cos`) | horizontal part 0, vertical part stuck at its maximum |
| door falling apart | `procBuildDestUpdate` (`sin`, `cos`) | no wobble |
| battle effect ribbon | `lensFlareDraw` (`acos`) | angle always 90 degrees |
| random sound pitch | `soundBgmStartInSlot`, `soundObjKindAFrameUpdate` (`pow`) | always 1 |
| list jump from one end to the other | `tutorialMenuHighlightMove`, `tutorialMenuUpdate` (`mathSqrtOfUnsigned`, square root) | duration 0, or a meaningless number when the length is not a perfect square |
| time-based pulses | `scrollBarDraw`, `panelPairRuleBarDraw` (`__cvt_sll_flt`) | phase 0, no pulse |

Only the map camera shake was checked in a run (values and pictures). The other effects are deduced from the declarations (upper half of the register at 0) and were not looked at on screen.

## Round 10 (2026-12-18): full rerun on Windows x64
Build `e223a145` (branch `feature/launcher`), `build/port-gfx/fe10_host.exe`, against Dolphin and the Rev 1 disc. Same saves, scripts and
random state (`0x4671 0xba26 0x65ec`) as the sweeps of 2026-12-13 (WINDOWS.md section 5, ORACLE.md), so each result can be set beside the earlier one.

| Check | Sample | Result |
|---|---|---|
| `tabledump` vs. `FE10Data.cms` | 461/171/296/142 records, 31,701 fields | 0 differences |
| `ppcdiff` `vtest`/`btest`, turn 1 and turn 2 | 49 saves from 31 chapters (all Parts), 196 dumps, 6,216,651 calls | 0 differences; 49 runs exit 0, no crash |
| `oracle.py` enemy phases, turns 1-4 (`turns4.sh`) | 26 chapters, 81 dump pairs | same random state in all 81; 90 differing values, all explained (below) |
| `oracle.py` player actions replayed in Dolphin (`act.sh`) | 26 chapters, 346 actions, 107 dump pairs | same random state in all 107; 498 differing values, mostly unit facing, made by the scripts (below) |

What differs (every difference line read by field; none is in hp, tile, experience, items, weapon levels or supports):
- Explained, nothing to fix: bit 0 of unit +0x00 (id 17, made by the script), 1 ulp of +0x58 (ids 19 25 41), a heap address at +0x3C4 (id 15),
  flag 120 (id 6, the bot opens a unit menu before the first dump), facing of `PID_ERINCIA` (id 28, the Dolphin script skips the opening scene). See ORACLE.md.
- Traced 2026-12-19, **made by the test scripts, not by the port**: the facing (+0x38..+0x60, +0xC4) of units in the action replay, and the drawing position of
  `PID_NIKE` (id 44, turn 3). The walked path is built tile by tile from the cursor's moves (`cursorPathSelectTile`), and a unit that walked and was put back keeps its new
  facing. The bot takes one test step to the right after selecting a unit and tries tiles it then cancels; the Dolphin replay went straight to the last tile.
  With the port's exact steps repeated in Dolphin (`FE10_BOT_PRESSLOG=1`; `act ... via=` and `try` in `dolphin_win.py`):

  | chapter ids | compared with the same steps | differences before -> now |
  |---|---|---|
  | 9 11 16 35 44 | all 5 dumps, through turn 3 | 57, 14, 7, 35, 17 -> 0 |
  | 38 | through turn 2 (3 dumps) | 49 -> 0 |
  | 29 32 41 | turn 1 after the actions (41: the known 1 ulp stays) | 7, 14, 14 -> 0 |
  | 20 | all 5 dumps | 14 -> 14, `PID_IKE` only: the bot selected him by mistake, walked him and cancelled (port log); not repeated in Dolphin |

  Not shown this way: ids 14, 19, 23, 25, 27, 47 and 50, whose facing differences have the same fields; their new Dolphin runs lost a press or never reached the
  map. One run of id 19 started from other enemy stats in Dolphin (167 differences at turn 1; 1 in the two earlier runs) and was not used.
- Against the files of 2026-12-13 (x4 / y), the content is the same except id 8 (one more Dolphin dump, 0 differences) and id 38 (turn 4: 123 differences
  made by the script then, 0 now).

Limits:
- 23 + 23 dumps are missing on the Dolphin side. Most of these runs are back at turn 1, which ORACLE.md reads as a save reloaded after a defeat; on ids 27 and 28 the
  action replay stops on an action that failed. Whether the port was defeated on the same turn was not checked again in this round.
- The Prologue `vtest`/`btest` of WINDOWS.md was not repeated: without `FE10_AUTOPRESS` the bot's `ready` timed out on the title menu (0 units). The 49 saves cover
  the same calls.
- Same scope as before: `ppcdiff` has no hook for menus, map, AI or graphics, and the oracle compares memory, not pictures. Not covered: the interactive playthrough of
  roadmap phase 1, Torch on a fog map, the open items above.
