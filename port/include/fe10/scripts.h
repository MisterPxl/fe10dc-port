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
/* The level-up rule hook (fe10_levelup_gain in gameplay.cpp): `gain` is the host's result for
   one stat (0..7 HP..Res); the registered fe10.battle callbacks may replace it. Returns the
   final gain, clamped to 0..3 (the game's own range). One branch when no script registered a
   handler; `gain` unchanged from any thread but the script thread. */
int fe10_scripts_levelup_gain(int growth, int blossom, int level, int stat, int gain);
/* A conversation text starts (fe10_talk_begin): the fe10.events on_talk handlers see it. `text` is
   the game's message body (NUL-terminated, read up to 4096 bytes), read-only. One branch when no
   handler is registered; nothing from any thread but the script thread. */
void fe10_scripts_talk(const char* text);
/* The battle stats of two combatants are final (the tail of fn_800282A0 in game code: forecast
   preview, battle start and every exchange). `battle`, `attacker` and `defender` are the Battle
   and two of its BU structs. fe10.battle on_forecast handlers may change the stats; one branch
   when none is registered, no-op from any thread but the script thread. */
void fe10_scripts_forecast(void* battle, void* attacker, void* defender);
/* The damage of one strike that hit (result 0x6E) or crit (0x6F), after the crit multiplier and
   the skill procs, before the 0 HP log, drain, Miracle-type caps and the HP subtraction (game
   code: fn_80028A68 in rB). fe10.battle on_damage handlers may replace it; returns the final
   damage clamped to 0..127. `damage` unchanged with no handler or from another thread. */
int fe10_scripts_damage(void* battle, void* attacker, void* defender, int damage, int result);
/* The EXP a unit gains after a battle (CalcExp in rO fn_8006C2D0.cpp), after the game's formula,
   multiplier and cap. fe10.battle on_exp handlers may replace it; returns 0..100 (the game caps
   it again). `unit` and `opponent` are Battle BU structs. */
int fe10_scripts_exp(void* unit, void* opponent, int exp);
/* Event scripts: a .cmb function with a trigger kind starts at the top level of a VM
   (fn_801D0D58), and a top-level function returns (fn_801D0EC0, `result` is its return value).
   fe10.events on_event handlers observe both; nothing can be changed. Plain functions (kind 0)
   are not reported. */
void fe10_scripts_event_begin(const void* header);
void fe10_scripts_event_end(const void* header, int result);

/* ---- lot F: fe10.rng draw hook ----
   One of the game's five draw functions (rD fn_80089AA8.cpp) has drawn: `kind` 1 percent
   (fn_80089C1C), 2 below (fn_80089C88, x = n), 3 between (fn_80089CF4, x = lo, y = hi),
   4 chance (fn_80089D68, x = rate), 5 chance2 (fn_80089DE8, x = rate). Called after the
   function's result is computed; the drawn words are read back from the state. fe10.rng
   on_draw handlers observe it. One branch when none is registered; nothing from any thread
   but the script thread, nor while a mod's script is already running (draws its code caused). */
void fe10_scripts_rng_draw(int kind, int x, int y);

#ifdef __cplusplus
}
#endif

#endif
