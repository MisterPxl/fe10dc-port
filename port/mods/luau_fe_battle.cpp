// fe10.battle hooks: forecast, damage, EXP and level-up gains (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

#include <cstdio>
#include <cstdlib>

namespace fe10::luau {
unsigned gForecastHandlers, gLevelupHandlers, gDamageHandlers, gExpHandlers;

namespace {
int l_on_forecast(lua_State* L) {
    add_callback(L, vm_of(L)->forecasts);
    ++gForecastHandlers;
    return 0;
}
int l_on_damage(lua_State* L) {
    add_callback(L, vm_of(L)->damages);
    ++gDamageHandlers;
    return 0;
}
int l_on_exp(lua_State* L) {
    add_callback(L, vm_of(L)->exps);
    ++gExpHandlers;
    return 0;
}
int l_on_levelup_gain(lua_State* L) {
    add_callback(L, vm_of(L)->levelups);
    ++gLevelupHandlers;
    return 0;
}

// Pushes {unit = n|nil, <stat> = number ...} for one combatant.
void push_combatant(lua_State* L, void* bu) {
    lua_createtable(L, 0, FE10_FORECAST_FIELDS + 1);
    const int unit = fe10_fe_forecast_unit(bu);
    if (unit > 0) {
        lua_pushnumber(L, unit);
        lua_setfield(L, -2, "unit");
    }
    for (int f = 0; f < FE10_FORECAST_FIELDS; ++f) {
        int value = 0;
        if (!fe10_fe_forecast_get(bu, f, &value)) continue;
        lua_pushnumber(L, value);
        lua_setfield(L, -2, fe10_fe_forecast_name(f));
    }
}

// The returned table of a forecast handler (on top of the stack): applies the known fields.
void apply_forecast(Vm& vm, lua_State* L, void* bus[2]) {
    static const char* const sides[2] = {"attacker", "defender"};
    for (int side = 0; side < 2; ++side) {
        lua_getfield(L, -1, sides[side]);
        if (lua_type(L, -1) == LUA_TTABLE) {
            lua_pushnil(L);
            while (lua_next(L, -2)) {
                int field = -1;
                std::string key = lua_type(L, -2) == LUA_TSTRING ? lua_tostring(L, -2) : "<key>";
                if (lua_type(L, -2) == LUA_TSTRING)
                    for (int f = 0; f < FE10_FORECAST_FIELDS; ++f)
                        if (key == fe10_fe_forecast_name(f)) field = f;
                const bool ok = field >= 0 && lua_type(L, -1) == LUA_TNUMBER &&
                                fe10_fe_forecast_set(bus[side], field, lua_tonumber(L, -1));
                // This set lives outside the VM's memory cap: bound what a script can put in it.
                if (key.size() > 64) key.resize(64);
                if (!ok && vm.log && vm.warned.size() < maxWarned && vm.warned.insert(key).second)
                    vm.log->write(&vm.mod, FE10_LOG_WARN, ("on_forecast: ignored '" + key + "' (unknown field, or not an integer in range)").c_str());
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);
    }
}

// One mod's forecast handlers in registration order; a handler's changes count when it returns.
void run_forecast(Vm& vm, void* attacker, void* defender) {
    void* bus[2] = {attacker, defender};
    for (size_t i = 0; i < vm.forecasts.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, vm.forecasts[i]);
        lua_createtable(L, 0, 2);
        push_combatant(L, attacker);
        lua_setfield(L, -2, "attacker");
        push_combatant(L, defender);
        lua_setfield(L, -2, "defender");
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TTABLE) apply_forecast(vm, L, bus);
        lua_pop(L, 1);
    }
}

// Unit number of a Battle BU into field `name` of the table on top (absent when unknown).
void set_bu_unit(lua_State* L, const void* bu, const char* name) {
    const int unit = fe10_fe_forecast_unit(bu);
    if (!unit) return;
    lua_pushnumber(L, unit);
    lua_setfield(L, -2, name);
}


// Runs one mod's level-up handlers in registration order; each sees the gain so far.
void run_levelup(Vm& vm, int growth, int blossom, int level, int stat, int& gain) {
    for (size_t i = 0; i < vm.levelups.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, vm.levelups[i]);
        lua_createtable(L, 0, 5);
        const int values[] = {growth, blossom, level, stat, gain};
        const char* const names[] = {"growth", "blossom", "level", "stat", "gain"};
        for (int k = 0; k < 5; ++k) {
            lua_pushnumber(L, values[k]);
            lua_setfield(L, -2, names[k]);
        }
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TNUMBER) {
            const double v = lua_tonumber(L, -1);
            if (std::isfinite(v)) gain = static_cast<int>(std::fmin(3.0, std::fmax(0.0, std::floor(v + 0.5))));
        }
        lua_pop(L, 1);
    }
}

// FE10_SCRIPT_SELFTEST=1: once, calls the host's level-up hook with fixed arguments (the game's
// RNG state is put back after each call) and logs the results.
extern "C" int fe10_levelup_gain(int growth, int blossom, int level, int stat);
extern "C" uint16_t lbl_804CB5D0[3];
} // namespace

void selftest_levelup() {
    static bool done;
    static const char* on = getenv("FE10_SCRIPT_SELFTEST");
    if (done || !on || !*on || *on == '0') return;
    done = true;
    static const int tuples[][4] = {{0, 0, 1, 0}, {150, 0, 5, 1}, {150, 0, 5, 2}, {150, 0, 5, 3}, {150, 0, 5, 5},
                                    {150, 0, 5, 6}, {50, 0, 9, 7}, {50, 1, 9, 7}, {150, 0, 5, 4}, {150, 0, 5, 0}};
    uint16_t saved[3];
    memcpy(saved, lbl_804CB5D0, sizeof saved);
    for (const auto& t : tuples) {
        memcpy(lbl_804CB5D0, saved, sizeof saved);
        const int result = fe10_levelup_gain(t[0], t[1], t[2], t[3]);
        fprintf(stderr, "fe10: script self-test levelup growth=%d blossom=%d level=%d stat=%d -> %d\n", t[0], t[1], t[2],
                t[3], result);
    }
    memcpy(lbl_804CB5D0, saved, sizeof saved);
}

// The fe10.battle module, added to the modules table on top of the stack.
void install_battle(Vm& vm) {
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "on_levelup_gain", l_on_levelup_gain);
    add_function(L, "on_forecast", l_on_forecast);
    add_function(L, "on_damage", l_on_damage);
    add_function(L, "on_exp", l_on_exp);
    install_battle_resolve(vm, L);
    end_module(L, "fe10.battle");
}
} // namespace fe10::luau

using namespace fe10::luau;

extern "C" {
void fe10_scripts_forecast(void* battle, void* attacker, void* defender) {
    (void)battle;
    if (!gForecastHandlers || std::this_thread::get_id() != gThread) return;
    for (auto& vm : gVms)
        if (vm->L && !vm->forecasts.empty()) guarded(*vm, [&] { run_forecast(*vm, attacker, defender); });
}

int fe10_scripts_damage(void* battle, void* attacker, void* defender, int damage, int result) {
    (void)battle;
    if (!gDamageHandlers || std::this_thread::get_id() != gThread) return damage;
    int hp = 0;
    const bool hpKnown = fe10_fe_bu_hp(defender, &hp) != 0;
    for (auto& vm : gVms)
        if (vm->L && !vm->damages.empty())
            guarded(*vm, [&] {
                run_value_hook(*vm, vm->damages, "damage", 0, 127, damage, [&](lua_State* L) {
                    set_bu_unit(L, attacker, "attacker");
                    set_bu_unit(L, defender, "defender");
                    lua_pushboolean(L, result == 0x6F);
                    lua_setfield(L, -2, "crit");
                    if (hpKnown) {
                        lua_pushnumber(L, hp);
                        lua_setfield(L, -2, "defender_hp");
                    }
                });
            });
    return damage;
}

int fe10_scripts_exp(void* unit, void* opponent, int exp) {
    if (!gExpHandlers || std::this_thread::get_id() != gThread) return exp;
    int hp = 1;
    const bool hpKnown = fe10_fe_bu_hp(opponent, &hp) != 0;
    for (auto& vm : gVms)
        if (vm->L && !vm->exps.empty())
            guarded(*vm, [&] {
                run_value_hook(*vm, vm->exps, "exp", 0, 100, exp, [&](lua_State* L) {
                    set_bu_unit(L, unit, "unit");
                    set_bu_unit(L, opponent, "opponent");
                    if (hpKnown) {
                        lua_pushboolean(L, hp <= 0);
                        lua_setfield(L, -2, "killed");
                    }
                });
            });
    return exp;
}

int fe10_scripts_levelup_gain(int growth, int blossom, int level, int stat, int gain) {
    if (!gLevelupHandlers || std::this_thread::get_id() != gThread) return gain;
    for (auto& vm : gVms)
        if (vm->L && !vm->levelups.empty()) guarded(*vm, [&] { run_levelup(*vm, growth, blossom, level, stat, gain); });
    return gain;
}
} // extern "C"
