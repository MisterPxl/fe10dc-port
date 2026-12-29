// fe10.rng bindings (docs/port/SCRIPTING.md): the game's state, the mod stream (seed, random),
// advance on the game stream, and the on_draw hook (fe10_scripts_rng_draw).
// Shared runtime internals: luau_internal.hpp; pure logic: fe_rng_logic.hpp.
#include "luau_internal.hpp"

#include "fe_rng_logic.hpp"

#include "fe10/scripts.h"

#include "lualib.h"

#include <atomic>

extern "C" {
extern uint16_t lbl_804CB5D0[3]; // game RNG state (rD fn_80089AA8.cpp)
extern int fe10_rng_force;       // FE10_BOT rnglow: the game's rnd() returns 0 (bot.cpp)
}

namespace fe10::luau {
namespace {
unsigned gDrawHandlers; // on_draw handlers ever registered: 0 keeps fe10_scripts_rng_draw one branch
const int kDrawKey = 0; // hook_list key of on_draw
bool gInDraw;           // on_draw handlers are running
std::atomic<uint64_t> gDrawIndex{0}; // game draws on any thread since the first on_draw was registered

int l_rng_state(lua_State* L) {
    Fe10RngState state{};
    vm_of(L)->rng->state(&state);
    lua_createtable(L, 0, 3);
    lua_pushnumber(L, state.a);
    lua_setfield(L, -2, "a");
    lua_pushnumber(L, state.b);
    lua_setfield(L, -2, "b");
    lua_pushnumber(L, state.c);
    lua_setfield(L, -2, "c");
    return 1;
}

int l_rng_seed(lua_State* L) {
    Vm* vm = vm_of(L);
    uint64_t seed = 0;
    if (lua_type(L, 1) == LUA_TNUMBER) {
        if (!fe10::fe::rng::number_seed(lua_tonumber(L, 1), seed))
            luaL_error(L, "rng.seed: a number seed must be a whole number from 0 to 2^53 - 1");
    } else if (lua_type(L, 1) == LUA_TSTRING) {
        size_t size = 0;
        const char* text = lua_tolstring(L, 1, &size);
        seed = fe10::fe::rng::fnv1a(text, size);
    } else {
        luaL_error(L, "rng.seed: the seed must be a number or a string");
    }
    const Fe10Result result = vm->rng->seed(&vm->mod, seed);
    if (result != FE10_OK) raise(L, result, "rng.seed");
    return 0;
}

uint64_t draw(lua_State* L) {
    Vm* vm = vm_of(L);
    uint64_t z = 0;
    const Fe10Result result = vm->rng->next(&vm->mod, &z);
    if (result != FE10_OK) raise(L, result, "rng.random");
    return z;
}

int l_rng_random(lua_State* L) {
    const int n = lua_gettop(L);
    if (n == 0) {
        lua_pushnumber(L, fe10::fe::rng::unit(draw(L)));
        return 1;
    }
    const double lo = n >= 2 ? luaL_checknumber(L, 1) : 1.0;
    const double hi = luaL_checknumber(L, n >= 2 ? 2 : 1);
    if (n > 2) luaL_error(L, "rng.random: at most two arguments");
    if (!fe10::fe::rng::range_ok(lo, hi))
        luaL_error(L, "rng.random: the bounds must be whole numbers with m <= n and n - m < 2^53");
    const int64_t v = fe10::fe::rng::range(static_cast<int64_t>(lo), static_cast<int64_t>(hi), [&] { return draw(L); });
    lua_pushnumber(L, static_cast<double>(v));
    return 1;
}

int l_rng_advance(lua_State* L) {
    Vm* vm = vm_of(L);
    const double n = luaL_optnumber(L, 1, 100);
    if (!(n >= 1 && n <= 32767) || n != static_cast<double>(static_cast<int>(n)))
        luaL_error(L, "rng.advance: n must be a whole number from 1 to 32767");
    if (gInDraw) luaL_error(L, "rng.advance cannot be called from an on_draw handler");
    int out = 0;
    const Fe10Result result = vm->rng->advance(&vm->mod, static_cast<int>(n), &out);
    if (result != FE10_OK) raise(L, result, "rng.advance");
    lua_pushnumber(L, out);
    return 1;
}

int l_rng_on_draw(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &kDrawKey));
    ++gDrawHandlers;
    return 0;
}

void set_number(lua_State* L, const char* name, double v) {
    lua_pushnumber(L, v);
    lua_setfield(L, -2, name);
}

// The info table of one draw (docs/port/SCRIPTING.md "fe10.rng").
void push_draw(lua_State* L, int kind, int x, int y, uint16_t raw, uint16_t raw2, double index) {
    namespace rng = fe10::fe::rng;
    lua_createtable(L, 0, 8);
    lua_pushstring(L, rng::kind_name(kind));
    lua_setfield(L, -2, "kind");
    if (kind == rng::Below) set_number(L, "n", x);
    if (kind == rng::Between) {
        set_number(L, "lo", x);
        set_number(L, "hi", y);
    }
    set_number(L, "raw", raw);
    if (kind == rng::Chance2) set_number(L, "raw2", raw2);
    const int result = rng::result(kind, x, y, raw, raw2);
    if (kind == rng::Chance || kind == rng::Chance2) {
        set_number(L, "rate", x);
        set_number(L, "roll", rng::roll(kind, raw, raw2));
        lua_pushboolean(L, result);
    } else {
        lua_pushnumber(L, result);
    }
    lua_setfield(L, -2, "result");
    set_number(L, "index", index);
}
} // namespace

// The fe10.rng module, added to the modules table on top of the stack.
void install_rng(Vm& vm) {
    if (!vm.rng) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "state", l_rng_state);
    if (FE10_SERVICE_HAS(vm.rng, Fe10RngService, advance)) {
        vm.rng->attach(&vm.mod);
        add_function(L, "seed", l_rng_seed);
        add_function(L, "random", l_rng_random);
        add_function(L, "advance", l_rng_advance);
        add_function(L, "on_draw", l_rng_on_draw);
    }
    end_module(L, "fe10.rng");
}
} // namespace fe10::luau

using namespace fe10::luau;

extern "C" void fe10_scripts_rng_draw(int kind, int x, int y) {
    if (!gDrawHandlers) return;
    // Counted on every thread, so a handler sees the draws it was not shown (the enemy AI draws on
    // another thread) as a jump of `index`.
    const double index = static_cast<double>(gDrawIndex.fetch_add(1, std::memory_order_relaxed));
    if (std::this_thread::get_id() != gThread || !fe10::fe::rng::kind_name(kind)) return;
    if (gInDraw) return;
    for (auto& vm : gVms)
        if (vm->timed) return; // a script is running: its own code caused this draw
    // After the draw, `a` is the last word drawn and `b` the one before (randTwoRollCheck draws two).
    const bool two = kind == fe10::fe::rng::Chance2;
    const uint16_t raw = fe10_rng_force ? 0 : (two ? lbl_804CB5D0[1] : lbl_804CB5D0[0]);
    const uint16_t raw2 = fe10_rng_force ? 0 : (two ? lbl_804CB5D0[0] : 0);
    gInDraw = true;
    for (auto& vm : gVms) {
        if (!vm->L || vm->mod.failed) continue;
        const auto found = vm->hooks.find(&kDrawKey);
        if (found == vm->hooks.end() || found->second.empty()) continue;
        guarded(*vm, [&] {
            run_with(*vm, found->second, [&](lua_State* L) { push_draw(L, kind, x, y, raw, raw2, index); });
        });
    }
    gInDraw = false;
}
