# Game functions for the planned mod switches

Partly stale research notes. The hooks scripts can use today are listed in [SCRIPTING.md](SCRIPTING.md).

Research for the mod menu (plans/mod_menu_features.md, items 5–8, 10, 17). Documentation only:
nothing here is patched yet. Addresses are RFEE01 Rev 1; pseudo-code references are
`build/ghidra_c/<page>.c` of the main checkout, decompiled sources are under `src/game/`.
Confidence: **verified** = read in the code with a consistent picture from several places;
**likely** = strong reading of one function; **lead** = where to look next.

## Common pieces

| what | where | notes | confidence |
|---|---|---|---|
| options record | `gameDataSettingsPtr(lbl_803CAB38)` returns it | layout in `src/game/rP_80105B04/fn_8010940C.cpp` (`Opt`) and `src/game/rF_8017F400/fn_8018EB3C.cpp` (`COpt`, same record seen by the config menu). Saved with the game (save.md, header +0x40) | verified |
| config menu items | table `lbl_803881E8` (0x1D entries × 0x10: id, visibility, name `MCFG_*`, help `MCFG_*_EX`) | menu: read `configMenuReadSettings`, write back `optionsApplyFromConfig`, input `configMenuUpdate`, draw `configMenuRowDraw` (wip) | verified |
| apply options | `optionsApplyAll` (volumes, sound mode, rumble, …) | called after load and after the menu | verified |
| RNG | state `lbl_804CB5D0/D2/D4` (3 × u16) | `scriptGetRnd(n)` = 0..n-1, `randomPercentRoll()` = 0..99, `randomRangeBelow(a,b)` = a..b, `randPercentCheck(p)` = 1 with p % chance (one roll). `DAT_803ca46c & 0x4000` forces rolls (debug/fixed results, see `battleGuardAllyFind`) | verified |
| unit record | table `lbl_804CB810`, 0x3F0 bytes per unit, index from the map's unit layer | +0xEC person, +0xF0 class, +0xF4 army/team (`+8` = side; 1 = enemy side in the checks below), +0x102/+0x103 x/y, +0x10C status bits, +0x114 current HP (s8; level is +0xFE), +0x119..+0x120 stat increments HP..Res, +0x12C skill list | verified (offsets) |
| stat getters | `unitLaguzStrength` (Str), `unitLaguzMagic` (Mag), … `unitEffectiveStrength` (Str incl. bonuses) | person base + unit increment + class base, capped by class cap (+0x105..), doubled when transformed (laguz) | verified |
| map grid | `lbl_803EC898` (0x15867 bytes) | 64×64 layers: 0 units (+0x0D, 1-based unit index), 1–4 byte layers (+0x100D … +0x400D), 6/7 u16 layers (+0x708E, +0x910E), 8–10 u16 layers (+0xB18E, +0xD18E, +0x1318E), 12 = current u16 layer pointer (+0x15190). Clear/fill: `mapPlaneFill(map, layer, value)` | verified |

## 6. Faster animations (map, battle, menus) / 5. Turbo

| what | where | confidence |
|---|---|---|
| Game Speed option (`MCFG_GAMESPEED`) | options word 1 bits 24–25: 0 Normal, 1 Manual (fast while a button is held: pad vtable +0x34 & 0xFFF0), 2 Fast | verified |
| users of Game Speed | `muWalkNudgeUnitAhead`, `procMuWalkInit`, `procMuWalkUpdate`, `procMuWalkClimbStart`, `transformEffectFlashStart`, `transformEffectModelSwap`, `procMuTransformUpdate` (map unit movement / map phase steps) | likely |

Plan: the cheapest "faster animations" switch is to force the Fast branch in those seven readers
(or make the option getter report 2). A real turbo (2×–4× everything, item 5) is better done in
the port's main loop: run the game's frame function N times per presented frame (skip
`aurora_end_frame` for the extra iterations, mute or pitch the sound). That needs no game patch.

## 7. Skip battle animations

| what | where | confidence |
|---|---|---|
| Attack Animations option (`MCFG_ANIM`) | options word 0 bits 30–31: 0 All On, 1 Map Only, 2 Off, 3 By Unit | verified |
| per-unit setting ("By Unit") | unit +0x10C bits 30–31: 0 on, 1 map, 2 off | verified |
| effective mode for a battle | `unitSideFromFlags(unit)`: reads the option, applies By Unit, forces 2 (off) in some chapter states (`lbl_804CB830` 1/2 and the map layer +0x200D), returns 0 full / 1 map / 2 off | verified |
| other readers | `scriptGetConfig(flag)` (returns the raw option when flag == 0) | verified |

Plan: a "skip" switch makes `unitSideFromFlags` return 1 (map animation) or 2 when set; skipping an
animation that already started needs the battle scene's input handler (lead: callers of
`unitSideFromFlags` in 8002C000.c, 80100000.c).

## 8. Instant text / auto-advance

| what | where | confidence |
|---|---|---|
| Message Speed option (`MCFG_MESSSPEED`) | options word 0 bits 27–28: 0 Slow, 1 Normal, 2 Fast, 3 Max | verified |
| message printer step | `talkMessageUpdate` (per frame): characters per step = 1, or 0xFFFF (whole page) when the option is 3 or flag `lbl_804CB878 & 0x20000`; `procMessWaitSpawn` also reads it | verified |
| conversation interpreter | `messageRunControlCode` (text control codes, docs/formats/text.md) | verified |

Plan: instant text = report Max from the option for `talkMessageUpdate`. Auto-advance = in the same
state machine, treat the page-end wait as confirmed after a delay (lead: the `lbl_804CB878`
flags and `DAT_804183a0` countdown in `talkMessageUpdate`).

## 10. Danger zone (combined enemy range)

| what | where | confidence |
|---|---|---|
| movement flood fill | `mapMoveRangeFloodFill(map, x, y, maxCost)`: breadth-first fill with two frontier queues (map +0x2562C/+0x25C2C), costs from layer +0x508E, result in the current u16 layer (+0x15190) | likely |
| per-turn layer rebuild | `mapUnitsAndFogRefresh(map)`: clears layers 0/2/3/4, re-enters all units | likely |
| range layers in use | 6 (+0x708E… `DAT_803f39a6` 1 = reachable), 10 (`DAT_803f9a26` u16 costs); writers `previewHurtOrStatusSlot1CMarkTargets` and its 4 siblings (special-tile marking) | likely |
| unit range display | lead: AI/map code reading layers 6/7 in 80164000.c–80174000.c (`aiMoveToHealingTileAnywhere`, `aiUseItemReserve`, `aiDoCheckInvade`) | lead |

Plan: build the danger zone in port code, not in the game: for every enemy unit (side check
unit+0xF4 → +8), call `mapMoveRangeFloodFill` with its move, then widen by its weapon range, OR the result
into a host-side 64×64 mask and draw it as an overlay quad per tile. Re-run when a unit moves
(cheap: 64×64 BFS per enemy).

## 17. Custom difficulty / fixed level-ups

| what | where | confidence |
|---|---|---|
| growth rates | person +0x2A..0x31 (HP Str Mag Skl Spd Lck Def Res), class +0x10C..0x113 (formats/fe10data.md) | verified |
| auto-level (enemies, recruits joining at higher level) | `unitAutoLevelRandomStats(unit)`: for each stat, levels × growth × (90..109 %) / 10000 added to unit +0x119.. (generic units use the class growths) | verified |
| unit creation from dispos | `unitInitFromSpawnRecord` (called 7× from `fn_8010C000` area) | verified |
| battle flow | `battleBlowResolve` (simulate + apply), `skillsResolveAndAmendDamage` (combat rounds, 27 rolls), `battleResolveHit` (applies damage: subtracts HP and logs, rT `fn_80026950.cpp:92-116`; EXP is CalcExp in rO `fn_8006C2D0.cpp`), `blowCountDecide` (post-battle) | likely |
| player level-up roll | `statGrowthRollCount(growth, blossom)` per stat, from `levelUpGainsRoll` (8 stats, caps, at least one) and `levelUpGainsApply` (BEXP: three stats); growths = person +0x2A.. plus unit +0x121.. (GrowOf). Hooked: MODS.md "Level-ups" | verified |

Enemy stat scaling for custom difficulty can hook `unitAutoLevelRandomStats` (auto-level) and the base stat
getters; fixed level-ups use the roll site above (done, settings.ini rules.levelups).
