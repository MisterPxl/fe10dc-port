// Internals shared by the script runtime (luau_runtime.cpp) and its Fire Emblem domain
// modules (luau_fe_<module>.cpp): the per-mod VM, the protected call with its time budget,
// argument checks, and the helpers that build module tables and run hook callbacks.
//
// Every file that includes this one is built with C++ exceptions (port/CMakeLists.txt): the
// VM raises script errors as exceptions. Nothing is thrown out of the fe10_scripts_* entry
// points, and no VM call that can raise is made from inside a service callback.
#pragma once

#include "script_mod.hpp"

#include "fe10/mods.h"
#include "fe10/svc_fe.h"

#include "lua.h"
#include "lualib.h"

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace fe10::luau {
using Clock = std::chrono::steady_clock;
using std::chrono::milliseconds;

constexpr size_t memoryLimit = size_t(64) << 20;
constexpr size_t sourceLimit = size_t(4) << 20;
constexpr milliseconds startBudget{5000}, callbackBudget{250};
constexpr size_t maxCallbacks = 64;
constexpr size_t maxWarned = 32;
constexpr double maxInteger = 9007199254740992.0; // 2^53: every integer below is exact in a number

struct Vm {
    Fe10Mod mod;
    lua_State* L = nullptr;
    size_t used = 0; // bytes the VM holds, for the memory cap
    Clock::time_point deadline{};
    bool timed = false, expired = false;
    unsigned ticks = 0;
    std::vector<int> updates, shutdowns, levelups, chapters, turns, phases, talks, forecasts, damages, exps, events; // lua_ref of the callbacks
    std::set<std::string> warned; // on_forecast keys already reported (at most maxWarned, each cut to 64 bytes)
    const Fe10LogService* log = nullptr;
    const Fe10HostService* host = nullptr;
    const Fe10ConfigService* config = nullptr;
    const Fe10VfsService* vfs = nullptr;
    const Fe10StorageService* storage = nullptr;
    const Fe10DataService* data = nullptr;
    const Fe10GameService* game = nullptr;
    const Fe10UnitsService* units = nullptr;
    const Fe10MapService* map = nullptr;
    const Fe10RngService* rng = nullptr;
    const Fe10TextureService* texture = nullptr;
    const Fe10SaveService* save = nullptr;
    const Fe10UiService* ui = nullptr;
    std::vector<int> saveLoads, saveSaves; // fe10.save on_load / on_save callbacks
    // Callback lists of hooks added after the split into luau_fe_*.cpp: each module keys its
    // lists by the address of one of its own objects (hook_list), so no list is added here.
    std::map<const void*, std::vector<int>> hooks;
};

extern std::vector<std::unique_ptr<Vm>> gVms;
extern std::thread::id gThread; // the script thread: hooks do nothing on any other
// Handlers ever registered, per hook: 0 keeps the matching fe10_scripts_* entry a single branch.
extern unsigned gGameWatchers;     // on_chapter / on_turn / on_phase (luau_fe_game.cpp)
extern unsigned gTalkHandlers;     // on_talk (luau_fe_events.cpp)
extern unsigned gEventHandlers;    // on_event (luau_fe_events.cpp)
extern unsigned gForecastHandlers; // on_forecast (luau_fe_battle.cpp)
extern unsigned gLevelupHandlers;  // on_levelup_gain (luau_fe_battle.cpp)
extern unsigned gDamageHandlers, gExpHandlers; // on_damage, on_exp (luau_fe_battle.cpp)

inline Vm* vm_of(lua_State* L) { return static_cast<Vm*>(lua_getthreaddata(lua_mainthread(L))); }

// Calls the function below `nargs` arguments on T's stack, with a time budget. On failure
// the stack is back to where the function was and `error` says why.
bool call(Vm& vm, lua_State* T, int nargs, int nresults, milliseconds budget, std::string& error);
// A string argument without embedded NUL bytes (the services take C strings).
const char* check_text(lua_State* L, int index);
// Raises "<what>: <reason of result>".
[[noreturn]] void raise(lua_State* L, Fe10Result result, const char* what);
// Registers the function argument 1 in `list` (at most maxCallbacks).
int add_callback(lua_State* L, std::vector<int>& list);
// The callback list of a hook keyed by `key` (the address of an object of the module).
inline std::vector<int>& hook_list(Vm& vm, const void* key) { return vm.hooks[key]; }

void add_function(lua_State* L, const char* name, lua_CFunction function);
void add_function(lua_State* L, const char* name, lua_CFunction function, int upvalue);
void add_string(lua_State* L, const char* name, const char* value);
// Stores the table on top of the stack as module `name`, read-only, and pops it.
void end_module(lua_State* L, const char* name);

// Frees the mod's VM; stop also marks the mod failed with `message`.
void close(Vm& vm);
void stop(Vm& vm, const std::string& message);

// Runs `body`, which may raise outside a protected call (out of memory while preparing a
// call, for instance). Any exception stops the mod.
template <class Body> void guarded(Vm& vm, Body&& body) {
    try {
        body();
    } catch (const std::exception& error) {
        stop(vm, error.what());
    } catch (...) {
        stop(vm, "unexpected error in the script runtime");
    }
    if (vm.mod.failed) close(vm); // fe10.host fail(), or a service stopped the mod
}

// Runs the callbacks of one list with a number (or text) argument; results are ignored.
template <class Push> void run_with(Vm& vm, const std::vector<int>& callbacks, Push push) {
    for (size_t i = 0; i < callbacks.size() && vm.L && !vm.mod.failed; ++i) {
        lua_getref(vm.L, callbacks[i]);
        push(vm.L);
        std::string error;
        if (!call(vm, vm.L, 1, 0, callbackBudget, error)) fe10::script::fail(vm.mod, error);
    }
}

// Runs one mod's handlers of a hook that passes one table and takes back a whole number:
// `push` fills the table, `value` is the running value (each handler sees the previous result),
// a numeric result replaces it (rounded, clamped to lo..hi), nil keeps it.
template <class Push> void run_value_hook(Vm& vm, const std::vector<int>& list, const char* field, int lo, int hi,
                                          int& value, Push push) {
    for (size_t i = 0; i < list.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, list[i]);
        lua_createtable(L, 0, 6);
        push(L);
        lua_pushnumber(L, value);
        lua_setfield(L, -2, field);
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TNUMBER) {
            const double v = lua_tonumber(L, -1);
            if (std::isfinite(v)) value = static_cast<int>(std::fmin(hi, std::fmax(lo, std::floor(v + 0.5))));
        }
        lua_pop(L, 1);
    }
}

// A tile coordinate argument: an integer in int range, else false (the caller answers nil).
inline bool tile_arg(lua_State* L, int index, int& out) {
    const double v = luaL_checknumber(L, index);
    if (!(v >= -2147483648.0 && v <= 2147483647.0) || v != std::floor(v)) return false;
    out = static_cast<int>(v);
    return true;
}

inline int push_number_or_nil(lua_State* L, int value, int none) {
    if (value == none) lua_pushnil(L);
    else lua_pushnumber(L, value);
    return 1;
}

// One installer per domain module (luau_fe_<module>.cpp), called by install_modules in this
// order. Each adds its module to the modules table on top of the stack only when this build
// registered the service; the hook-only modules (fe10.events, fe10.battle) are always added.
void install_data(Vm& vm);
void install_game(Vm& vm);
void install_units(Vm& vm);
void install_rng(Vm& vm);
void install_events(Vm& vm);
void install_battle(Vm& vm);
void install_map(Vm& vm);
// Extension points of lots that share a module table (docs/port/DOMAIN_SERVICES_PLAN.md):
// each adds its functions to the table on top of the stack, before the module is sealed.
void install_data_tables(Vm& vm, lua_State* L); // luau_fe_data_tables.cpp (fe10.data)
void install_battle_resolve(Vm& vm, lua_State* L); // luau_fe_battle_resolve.cpp (fe10.battle)
void install_events_base(Vm& vm, lua_State* L); // luau_fe_events_base.cpp (fe10.events)
void install_events_cmb(Vm& vm, lua_State* L); // luau_fe_events_cmb.cpp (fe10.events)

void poll_game();        // luau_fe_game.cpp: on_chapter / on_turn / on_phase
void poll_sides();       // luau_fe_units.cpp: on_side
void selftest_levelup(); // luau_fe_battle.cpp: FE10_SCRIPT_SELFTEST=1
} // namespace fe10::luau
