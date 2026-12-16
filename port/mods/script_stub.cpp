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
}
