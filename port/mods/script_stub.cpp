// Build without the Luau runtime (FE10_LUAU=OFF): script mods do not load. The mod catalog
// reports them as needing a runtime this build does not have (fe10::mods::script_runtime).
#include "fe10/scripts.h"
#ifdef FE10_PRELAUNCH
#include "../editor/host.hpp"
#endif

extern "C" {
void fe10_scripts_init(void) {}
void fe10_scripts_frame(void) {}
void fe10_scripts_shutdown(int) {}
int fe10_scripts_running(void) { return 0; }
const char* fe10_scripts_failure(void) { return nullptr; }
int fe10_scripts_levelup_gain(int, int, int, int, int gain) { return gain; }
void fe10_scripts_talk(const char*) {}
void fe10_scripts_forecast(void*, void*, void*) {}
int fe10_scripts_damage(void*, void*, void*, int damage, int) { return damage; }
int fe10_scripts_exp(void*, void*, int exp) { return exp; }
void fe10_scripts_event_begin(const void*) {}
#ifdef FE10_PRELAUNCH
void fe10_scripts_event_end(const void* header, int result) { fe10::editor::host::event_end(header, result); }
#else
void fe10_scripts_event_end(const void*, int) {}
#endif
// lot D2: fe10.battle resolution side
int fe10_scripts_strike(void*, void*, void*, int damage, int) { return damage; }
int fe10_scripts_counter(void*, void*, void*, int damage, int) { return damage; }
int fe10_scripts_staff_exp(void*, void*, int exp) { return exp; }
int fe10_scripts_proc(void*, void*, void*, int, int proc) { return proc; }
int fe10_scripts_action_exp(void*, int, int exp) { return exp; }
void fe10_scripts_deploy(void*) {}
void fe10_scripts_unit_side(void*, int, int, int) {}
/* lot E1 */
int fe10_scripts_event_skip(const void*) { return 0; }
void fe10_scripts_chapter_start(int, const char*) {}
void fe10_scripts_chapter_end(void) {}
}

// Lot D1 (fe10.battle forecast side).
extern "C" {
int fe10_scripts_strikes(void*, void*, void*, int strikes, int) { return strikes; }
int fe10_scripts_follow_up(void*, void*, void*, int follow_up, int) { return follow_up; }
void fe10_scripts_triangle(void*, void*, void*, int, int) {}
void fe10_scripts_affinity(void*, signed char*, int) {}
void fe10_scripts_biorhythm(void*, float, signed char*) {}
// lot F: fe10.rng draw hook
void fe10_scripts_rng_draw(int, int, int) {}
}

// Lot E2 (.cmb host builtins): no mod can register one, so the game never meets a handle.
extern "C" {
void fe10_scripts_cmb_table(void) {}
int fe10_scripts_cmb_call(unsigned, int, const void*, const int*) { return 0; }
}

// Lot E3 (fe10.events base, preparations and shop screens).
extern "C" {
void fe10_scripts_screen(int, int, const char*) {}
}
