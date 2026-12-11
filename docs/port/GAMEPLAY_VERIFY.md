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
| level-up roll fn_8006D2C8 | 16,504 calls | identical |
| level-up fn_8006D380 / BEXP fn_8006D790 | ch1_5 7 units x200, endgame 94 units x100 | identical (37,600 calls) |
| auto-level fn_8011F70C | 10,800 calls | identical |
| battle setup (forecast) fn_80026C44 | 330 pairs (1-1, 1-1 weakened, endgame, endgame + added skills) | identical |
| battle simulation fn_8002B2AC | 3,140 battles | identical (endgame after the NOBTL fix) |
| whole attack action (fn_8002DBA0, fn_8006C440, fn_8006DE18: results, EXP, level-up) | 1,320 | identical |
| skills present in those battles | 62 SIDs (endgame units + addskill: Astra, Aether, Sol, Luna, Deadeye, Flare, Stun, Roar, Colossus, Lethality, Bane, Crush, Smash, Vantage, Wrath, Resolve, Adept, Pavis, Miracle, Cancel, Counter, Nihil, Mercy, Tempest, Serenity, Daunt, Insight, Vigilance, Expert, Beast/Bird/Dragonbuster, laguz skills, ...) | identical |
| stat getters (rH fn_80122460.cpp, 55 incl. caps, move, con) | 94 units, 5,170 calls | identical |
| items through the real menu (bot: unit, Items, Use) | 10 stat boosters, Herb/Vulnerary/Concoction/Elixir, Olivi, Seraph Robe | effects and caps as in the data; scrolls/crowns greyed out on the map |
| chapter crash sweep (8 turns incl. enemy phases) | 1-1, 1-2, 1-3, 1-4, 1-5, endgame (nassaro slot [Adv]) | no crash after the fixes below |
| crash sweep Part II-IV (base > prep > Fight > 6 turns) | cb_12, cb_17, cb_21, cb_25, cb_32, cb_38 | no crash |
| real enemy-phase fights (FE10_BHOOK, ppcdiff kind real) | Rebirth 4 eg_r4_pp1, 9 fights; Ena-only btest 154 pairs, 3,234 calls | identical |
| turn-start heal (fn_8005449C) + applied heal (fn_800549F0 path) | 94 units; 564 heal applications | identical |
| staves / map items in game | Heal, Physic, Rescue, Rewarp, Hammerne, Master Seal/Crown, Satori Sign, laguz stone, Chest Key (1-2 chest) | as in the data |
| shop / convoy | buy/sell (unit + convoy items), convoy give/list/trade | works |
| process scripts / word data (round 6 static sweep) | 333 direct + all indirect script refs, 43 word-read byte objects | all native; 2 table bugs fixed |

### Round 3

| Check | Sample | Result |
|---|---|---|
| staves through the real menu (endgame) | Physic (Saint: 5 -> 56 HP, uses 15 -> 14), Rescue (uses 3 -> 2), Heal | effects and uses as expected; the bot's map cursor is unreliable on that map, the other staves were not reached |
| turn-start heal fn_8005449C (terrain, Renewal, Cure, Mantle) | 94 endgame units at 1 HP, Renewal/Cure/Mantle added to 5 | identical to the original |
| Celerity/Provoke/Shade, Paragon/Blossom EXP (fn_801264E8/801267F8/80126934/801204E8/801207B4) | 94 units, skills added | identical (Paragon doubles EXP: 30 -> 60) |
| convoy Give (preparations) | Ike gives Urvan | stock 127 -> 128, Ragnell refused; was an aborting stub (fn_801FA9BC) |
| host stubs | 10 left before round 3 | 0 left (shop Buy/Sell confirm, convoy swap, base conversation draw, AI CP_ROUTEMOVE, menus) |
| event item choice Dialog2/3/4Items | bot `dlg` with 2, 3, 4 items | windows open with the item names, OK closes |
| crash sweep Parts II-IV (crafted base saves cb_12, cb_17, cb_21, cb_25, cb_32, cb_38: base, preparations, Fight, 6 turns) | 6 saves | no crash |

### Round 4

| Check | Result |
|---|---|
| shop Sell (cb_12 base) | was broken: empty host proc-script placeholders (fn_80204348) and lbl_8038E1D0 emitted as big-endian bytes (gen_data script check), then an 8-byte item slot read (fn_801EBCF4). Now: Iron Sword 44/50 sold for 220 G, funds 0 -> 220 |
| convoy List with full inventory (endgame prep) | crash in fn_801F5A44 (sign-extended slot address) fixed; trade/swap Urvan <-> Silver Blade works |
| Master Seal (1-1, bot `tutno`) | Fighter lv 12 -> Warrior: stats + Warrior promotion gains exactly; Myrmidon -> Swordmaster |
| Master Crown | Warrior lv 15 -> Reaver: +4/+2/+4/+2/+2/0/+2/+4 = Reaver promotion gains, class skills updated |
| Satori Sign | no effect on a 2nd-tier unit: in the data it is a stat-type item (mastery skill for 3rd tier), not a promotion item - consistent |
| base room quads | colour passed by value to fn_801BC88C (rN, 6 files) |
| endgame "cursor stuck" | bot problem, not a port bug: the "Fight?" prompt was still open, later the scripts were stuck in item submenus |

Independent end-to-end check by the oracle thread (Dolphin GDB stub, same RNG state): chapter 1-5 first enemy phase 0 differences in 5,020 values, Edward/Leonardo level-ups identical to Dolphin, Laura's support clearing on death confirms the RelianceData fix, biorhythm fix confirmed. Its rngcmp.py/dolphin_gdb.py trace (origin/port-oracle) compares RNG calls one by one; known noise: portrait blinking fn_800C6468 uses RNG in dialogs depending on click timing.

## Bugs fixed
- biorhythm tables (BioParam/BioData) are big-endian file data: every unit got the same band (+10 hit/avoid)
- KiznaData bond pairs and RelianceData support break read big-endian
- AI: unit filter layouts and name slots, signed range test, DOL battle templates as Wii bytes, scan loop, null guard, tile visitors
- battle: fn_800437D0 pointer cast crash, fn_8004564C 8-byte store into 32-bit slot and heal templates, trade-screen item pointer read
- fn_8006B528 prototype (function had become an aborting stub)
- NOBTL no-battle lists big-endian (scripted no-battle pairs fought and countered)
- DOL Spec battle templates emitted as Wii bytes (gen_data.py + wii_data.txt; fn_80157094/fn_80157548 copies were wrong); tools/port/narrowread.py
- rI selection forwarders fn_80200008/fn_80211EA4/fn_802121E8 pass r4; tools/port/forwarders.py
- fn_8014FC6C message window name buffer (stack check abort at the start of 1-2)
- AI commands in fn_801612B4/fn_8015DE48 big-endian + 32-bit PID slot (endgame enemy phase crash, wrong AI heal/move-list decisions)
- event task unit slot (fn_801018F8/fn_80101B80, endgame crash)
- fn_8002C86C: Ike vs Ashera with Ragnell (SID_AURA_YUNE) read the IID as 8 bytes - the final battle would have crashed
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
- Torch not used in game: its check (fn_801C9DCC) needs a fog map (lbl_804CB830 1/2: 2-2, 3-P, 3-1, 3-6, 4-1) and none of the available saves has a staff user on such a map (3-P cb_17: Edward/Leonardo, 2-2 suspend ch2_3_t4: Elincia's group without staves). Its item-use script is covered by the round-6 static sweep.
- Oracle note (Rebirth 4, Ena 33 vs 32): not a port bug - the port's state dump was taken during the phase-start HP-bar animation; wait for the heal process before dumping.
- rF/rI/rN/rS hits of the AST sweep only spot-checked; several rN files pass &colour to fn_801BC88C (by value on the host) - base room quads may get wrong colours.
- not driven through the menu yet: Restore, Unlock, Torch, doors (Warp/Rewarp, Hammerne, chests with Chest Key, laguz stones done in rounds 5-6).
- 3 null-page reads of 0x5000 when Sell opens (upper half of a host pointer read as 32-bit; a text reads as empty).
- staves and map-only items (keys, chests, Warp/Rescue targets) were not driven through the menu; their battle-side calculation is in the identical battle code, the map effects are not separately verified.
- skills outside battle (Canto, Shove, Renewal/turn heal, Paragon EXP, Celerity move) are only covered by the getters (Celerity) and the crash-sweep turns, not by a differential test.
- emulated raw-address accesses (~200k per 8-turn run, fn_80076F54 name lookup, fn_8011B77C skill check): correct results through the fault handler, but slow.
- 85 small char buffers filled by sprintf/strcpy remain (tools: stack canary in the host build turns an overflow into an abort with backtrace).

## Next (round 5, 2026-11-21)
- Done in round 5: laguz stone (Ena transforms), Rewarp (destination select + teleport), shop Sell with convoy items (bfb9341b), null-page emulation from 0x4 (Hammerne NULL+8).
- Hammerne fixed (gen_data proc_script_prefix, in a8076b86): its target-select process script lbl_8038AB9C shares one object with the staff table, gen_data emitted it as big-endian bytes, the interpreter read command 0 (end) and the exec ran without a target. Checked: Silver Blade 5 -> 30 uses, Hammerne 3 -> 2. The same fix covers IID_CHANGEGEM_UFX (lbl_8038AA38, promotion script).
- Chests/keys: chests at bmap0103 (1-2) (10,20)/(10,21)/(23,10) and bmap0105; the bot gets lost in the 1-2 start events (cursor not yet controllable, tutorial demo) - needs a wait for real map control before `unit`.
- Not yet driven: Restore (needs a status on the target), Unlock, Torch (fog map), doors (no door terrain found in the Part 1 maps scanned).

## Round 6 (2026-11-22)
### Static sweep: scripts and word data in byte objects
- `tools/port/scriptrefs.py`: every direct process start (fn_80081050/fn_80081194/fn_800811E4 with r3 = label+offset from the asm): 333 references, all emitted native (kind script, or inside the native prefix of a mixed object: lbl_8038AB9C staff table incl. Hammerne/Unlock/Torch/Restore entries, lbl_8038AA38 IID_CHANGEGEM_UFX).
- `tools/port/scriptscan.py`: every reference into a data object (pointer words in other objects, lis/addi+offset in code) whose target parses as a process script while the object is emitted as big-endian bytes / Wii layout: 0 left (control run without the native check finds the 2 known mixed objects, so the scan works).
- Host-defined scripts in C (FE10_SW arrays: fn_800C9084 fades, fn_80044530 battle scripts, fn_80146BAC, fn_80204348 shop): native words.
- Pointer words: objects with relocations are always kind script/pointers/vtable/wii (native 32-bit window addresses); only relocation-free objects stay bytes.
- Byte objects read with lwz/lhz/lfs in the asm: 43. Spec templates (by design), string pools, already-BE accessors cleared; **2 bugs fixed**: GXFogType table lbl_80378768 (fn_8000F48C fog setup read 0x02000000 as the fog type) and position list lbl_80391940 (fn_8026697C, x/y/d ints read native).
### Chest, keys
- bot `toward X Y [SKIP]` (walking-cost move toward a tile). 1-2 from ch1_2_start: Nolan walks 16,21 -> 16,17 -> 11,17, hand axe kills the guard in the chest room, turn 4 onto the chest (11,20): menu `Chest|Items|Wait`.
- **Crash fixed**: picking Chest crashed (SIGSEGV 0x84005478): menu command objects (rC fn_800512D8 CmdM, fn_80051FF4 CmdV) were called through clang host vtables, the 32-bit Wii vptr was read as 8 bytes. Same fix landed on port-plan (89113cd2) in parallel; merged. After the fix: chest opened, Chest Key 2 -> 1 uses, chest lid open on the map, item added.
### Host virtual calls on Wii objects (audit of all remaining `virtual` under TARGET_PC)
115 files checked against the disassembly. Fixed (fe10_vt + fe10_vcall_vt):
- rD fn_8009A720 PadObj2: pad singleton lbl_804CB5B8 (FE10_SETVT) - movie/event button skip, input masks (fn_8009C574, fn_8009C76C, fn_8009CA68, fn_8009CDF8)
- rD fn_8008D6E8 Object: EffObj deleting destructor wrote the 32-bit vt and then called slot 2 through a host vptr
- rD fn_800A2ACC Item3: "need tutorial?" yes/no list items (fn_800A30AC)
- rI fn_8022E7A0 V38/V382: rI window help-text handlers (fn_8022E9A0, fn_80230410)
Open (reported to the struct thread): rN fn_8026C1C8 / rF fn_801959A0 save-data-inherit stream objects (Reader vt at +0x18, SS constructed by clang with a stubbed vtable) - broken if that menu is reached; rJ fn_8008D058 screen-adjust Spr stores the EffObj vtable as a host 8-byte word under a Wii-layout object. Cleared: font Res objects, LAZY handler tables (8-byte stores), stack functors, sound locks, ProcLock, the rest have no host dispatch in the binary.
### raw wide-area reports (port-plan 7a1ffdd1)
- grep "raw wide-area" over all round-6 logs (1-1, 1-5, endgame 8 turns each, 1-2 chest run, 1-1 battle diff run): **no hits**.
### Regression
- before and after the 4 vcall fixes: 1-1, 1-5, endgame 8 turns each, no crash; chest run OK; battle differential 1-1: setup 50 / sim 500 / full 500 calls, 0 differences.
