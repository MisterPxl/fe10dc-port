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

#ifdef __cplusplus
}
#endif

#endif
