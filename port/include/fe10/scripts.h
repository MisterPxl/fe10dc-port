/* Script mods (docs/port/SCRIPTING.md). Implementation: port/mods/luau_runtime.cpp, or
   port/mods/script_stub.cpp in a build without the Luau runtime. All calls are made on the
   game thread. */
#ifndef FE10_SCRIPTS_H
#define FE10_SCRIPTS_H

#ifdef __cplusplus
extern "C" {
#endif

/* After the disc and the mod files are in place, before the game reads its first file:
   start every enabled mod whose manifest names the script runtime, lowest priority first. */
void fe10_scripts_init(void);
/* Once per frame: the scripts' update callbacks, then pending setting writes. */
void fe10_scripts_frame(void);
/* Session end: pending setting writes; with `parked` (no game thread is running, so the
   VMs can be entered from this thread) also the shutdown callbacks, and the VMs are closed. */
void fe10_scripts_shutdown(int parked);
/* Number of script mods running (not stopped by an error). */
int fe10_scripts_running(void);
/* why the first stopped script mod stopped, or NULL; game thread */
const char* fe10_scripts_failure(void);
/* The level-up rule hook (fe10_levelup_gain in gameplay.cpp): `gain` is the host's result for
   one stat (0..7 HP..Res); the registered fe10.battle callbacks may replace it. Returns the
   final gain, clamped to 0..3 (the game's own range). One branch when no script registered a
   handler; `gain` unchanged from any thread but the script thread. */
int fe10_scripts_levelup_gain(int growth, int blossom, int level, int stat, int gain);
/* A conversation text starts (fe10_talk_begin): the fe10.events on_talk handlers see it. `text` is
   the game's message body (NUL-terminated, read up to 4096 bytes), read-only. One branch when no
   handler is registered; nothing from any thread but the script thread. */
void fe10_scripts_talk(const char* text);
/* The battle stats of two combatants are final (the tail of battleStatsPrepare in game code: forecast
   preview, battle start and every exchange). `battle`, `attacker` and `defender` are the Battle
   and two of its BU structs. fe10.battle on_forecast handlers may change the stats; one branch
   when none is registered, no-op from any thread but the script thread. */
void fe10_scripts_forecast(void* battle, void* attacker, void* defender);
/* The damage of one strike that hit (result 0x6E) or crit (0x6F), after the crit multiplier and
   the skill procs, before the 0 HP log, drain, Miracle-type caps and the HP subtraction (game
   code: skillsResolveAndAmendDamage in rB). fe10.battle on_damage handlers may replace it; returns the final
   damage clamped to 0..127. `damage` unchanged with no handler or from another thread. */
int fe10_scripts_damage(void* battle, void* attacker, void* defender, int damage, int result);
/* The EXP a unit gains after a battle (CalcExp in rO fn_8006C2D0.cpp), after the game's formula,
   multiplier and cap. fe10.battle on_exp handlers may replace it; returns 0..100 (the game caps
   it again). `unit` and `opponent` are Battle BU structs. */
int fe10_scripts_exp(void* unit, void* opponent, int exp);
/* Event scripts: a .cmb function with a trigger kind starts at the top level of a VM
   (scriptVmPushFrame), and a top-level function returns (scriptVmRun, `result` is its return value).
   fe10.events on_event handlers observe both; nothing can be changed. Plain functions (kind 0)
   are not reported. */
void fe10_scripts_event_begin(const void* header);
void fe10_scripts_event_end(const void* header, int result);
/* ---- lot D1: fe10.battle forecast side (docs/port/SCRIPTING.md). One branch when no handler is
   registered; arguments unchanged / nothing written from any thread but the script thread. ----
   Strikes of one round before Astra, Adept and the doubling skill (1, or 2 with a brave weapon):
   rB blowCountDecide (forecast 0) and the preview count battleBlowCountForSide (forecast 1). on_strikes handlers
   may replace it; returns 1..4 (a resolved round's increase is fitted to the battle's roll slots). */
int fe10_scripts_strikes(void* battle, void* attacker, void* defender, int strikes, int forecast);
/* The speed rule of a follow-up round (battleExchangeRun, forecast 0; battleBlowCountForSide, forecast 1): `follow_up`
   is the game's 0/1. on_follow_up handlers may replace it; the battle-only stops apply after it. */
int fe10_scripts_follow_up(void* battle, void* attacker, void* defender, int follow_up, int forecast);
/* Weapon triangle bonuses of both BUs are set (end of weaponTriangleBonus): on_triangle handlers may change
   the damage and hit bonus (+0x474 / +0x476) of either side. Types are the game's weapon types. */
void fe10_scripts_triangle(void* battle, void* attacker, void* defender, int attacker_type, int defender_type);
/* An affinity bonus block is filled (kind 0 support, unitSupportBonusApply; kind 1 chapter, battleStatsAffinityBonusFill):
   six s8 (attack, defense, hit, avoid, crit, crit_avoid); on_affinity handlers may change them. */
void fe10_scripts_affinity(void* bu, signed char* bonus, int kind);
/* A unit's biorhythm bonus (unitBiorhythmBonus): `bonus` is the s8[7] result, of which [2] hit, [3] avoid,
   [4] crit, [5] skill activation; on_biorhythm handlers may change those four. */
void fe10_scripts_biorhythm(void* unit, float value, signed char* bonus);

/* ---- lot D2: fe10.battle resolution side (port/mods/luau_fe_battle_resolve.cpp) ---- */
/* One strike is resolved (rB battleBlowResolve, after skillsResolveAndAmendDamage and the Resolve/Wrath logs, before
   battleResolveHit subtracts the HP): `result` is BU +0x445 (0x6E hit, 0x6F crit, 0x70 miss) and
   `damage` BU +0x45A, after on_damage and the game's Miracle-type caps. fe10.battle on_skill
   handlers see the skills the strike's log group names; on_strike handlers may replace the
   damage, also of a miss or a nullified strike. Returns 0..127; `damage` unchanged with no
   handler or from another thread. */
int fe10_scripts_strike(void* battle, void* attacker, void* defender, int damage, int result);
/* A counter-type skill answers a strike (rB battleCounterBlowResolve: Counter, Aura, Howl, Sonic, Call,
   Vortex; `kind` is the striker's BU +0x486 = the log code). `attacker` deals `damage` (the
   struck unit's BU +0x488 after the game's 0..127 clamp, before Mercy's cap) to `defender`.
   on_skill and on_counter handlers; returns 0..127, `damage` unchanged as above. */
int fe10_scripts_counter(void* battle, void* attacker, void* defender, int damage, int kind);
/* The EXP of a staff use (rO battleStaffExpAward: weapon EXP field / 20 + 10, multiplier, cap), for
   `unit` (Battle BU a); `target` is BU b. on_staff_exp handlers may replace it; returns 0..100
   (the game caps it again). */
int fe10_scripts_staff_exp(void* unit, void* target, int exp);

/* One skill activation roll (rB skillsResolveAndAmendDamage: every offensive and defensive proc; blowCountDecide:
   Astra, Aether, Adept): `unit` is the BU whose skill it is, `skill` the skill's ID string, `rate`
   the chance in percent, `proc` the game's result (already drawn). fe10.battle on_proc handlers may
   replace it; returns 0 or 1, `proc` unchanged with no handler or from another thread. */
int fe10_scripts_proc(void* battle, void* unit, void* skill, int rate, int proc);
/* The EXP of an action that is neither a battle nor a staff (rO battleExpPushEventForDuel and unitExperienceAwardWithGrowth:
   `base` the action's value, `exp` after the multiplier and the cap; `unit` a Battle BU or a map
   unit). Not the base's bonus EXP. fe10.battle on_action_exp handlers may replace it; returns
   0..100 (the game caps it again). */
int fe10_scripts_action_exp(void* unit, int base, int exp);

/* ---- fe10.map on_deploy, fe10.units on_side ---- */
/* A unit's deployment record was read (end of rP spawnRecordRead, 0x68 bytes in memory form): the
   fe10.map on_deploy handlers may change it before the loader uses it. The game reads a record
   several times (planning, spawning, models), so it is called as often. */
void fe10_scripts_deploy(void* rec);
/* A unit moves to another list (rH unitMoveToStateList, unitChangeArmy, unitLeaveField that takes it off the map,
   unitHandleZeroHp that defeats it, at entry): `unit` a map unit, `from` and `to` the list numbers
   (0 player, 1 enemy, 2 ally, 3 other, 4 free, 5 and up: not on the map), `dead` from the last one.
   Queued from any thread; fe10_scripts_frame runs the fe10.units on_side handlers. */
void fe10_scripts_unit_side(void* unit, int from, int to, int dead);

/* ---- lot E1: event skip and chapter transitions (fe10.events) ---- */
/* An event function's trigger matched in the event runner (eventCallerStep: the kinds of
   docs/formats/maps_events.md 4.2 that are scanned there), just before it would run. The
   fe10.events on_trigger handlers may ask to skip it; returns 1 to skip, which the game treats as
   a trigger that did not match. Never 1 for a mandatory event (fe10_fe_event_mandatory). 0 with
   no handler or from any thread but the script thread. */
int fe10_scripts_event_skip(const void* header);
/* A chapter's event script was loaded (chapterScriptAndMessageLoad, before its messages): `chapter` is the
   chapter id given to the loader, `script` the chapter's script name ("C0101"). */
void fe10_scripts_chapter_start(int chapter, const char* script);
/* The chapter's event scripts and messages are about to be unloaded (displayCloseReleaseResources). */
void fe10_scripts_chapter_end(void);

/* ---- lot F: fe10.rng draw hook ----
   One of the game's five draw functions (rD fn_80089AA8.cpp) has drawn: `kind` 1 percent
   (randomPercentRoll), 2 below (scriptGetRnd, x = n), 3 between (randomRangeBelow, x = lo, y = hi),
   4 chance (randPercentCheck, x = rate), 5 chance2 (randTwoRollCheck, x = rate). Called after the
   function's result is computed; the drawn words are read back from the state. fe10.rng
   on_draw handlers observe it. One branch when none is registered; nothing from any thread
   but the script thread, nor while a mod's script is already running (draws its code caused). */
void fe10_scripts_rng_draw(int kind, int x, int y);

/* ---- lot E2: .cmb host builtins (fe10.events register_builtin, docs/port/SERVICES.md) ---- */
/* The game allocated its builtin table (end of scriptPoolsCreate, before it registers its own natives):
   the builtins mods registered so far go into it. One branch when none is pending; nothing from
   any thread but the script thread. */
void fe10_scripts_cmb_table(void);
/* scriptVmCallNative met a mod builtin: `word` is the table slot's function word (a sentinel handle,
   fe_events_cmb_logic.hpp), `argc` its registered argument count, `vm` the game VM and `args`
   its `argc` stack words. Runs the mod's Luau handler and returns the int the VM pushes: 0 when
   the handler is gone (stopped mod), raised an error, returned nil, when the arguments are not
   inside the VM stack, or from any thread but the script thread. */
int fe10_scripts_cmb_call(unsigned word, int argc, const void* vm, const int* args);

/* ---- lot E3: base, preparations and shop screens (fe10.events) ---- */
enum { FE10_SCREEN_BASE = 0, FE10_SCREEN_PREPARATIONS = 1, FE10_SCREEN_WEAPON_SHOP = 2, FE10_SCREEN_ITEM_SHOP = 3 };
/* A screen opens (`open` 1) or closes (0): the base process is created (rR basesProcCreate) or
   destroyed (procBaseDtor); the preparations process preloads its files (rC2 basesShopTablesLoad) or is
   destroyed (prepProcDtor); a base shop is about to read its stock list `label`
   ("WSHOP_ITEMS_C0105", basesWeaponShopOpen / basesItemShopOpen) or has closed (procBaseItemShopLeaveRelease / procBaseSellShopLeaveRelease,
   `label` NULL). Runs the on_base / on_preparations / on_shop handlers; nothing with no handler or
   from any thread but the script thread. */
void fe10_scripts_screen(int screen, int open, const char* label);

#ifdef __cplusplus
}
#endif

#endif
