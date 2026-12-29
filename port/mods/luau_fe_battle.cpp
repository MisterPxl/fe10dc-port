// fe10.battle hooks: forecast, damage, EXP and level-up gains (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"
#include "fe_battle_rules.hpp"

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

// Pushes {unit = n|nil, weapon = IID|nil, <stat> = number ...} for one combatant.
void push_combatant(lua_State* L, void* bu) {
    lua_createtable(L, 0, FE10_FORECAST_FIELDS + 2);
    const int unit = fe10_fe_forecast_unit(bu);
    if (unit > 0) {
        lua_pushnumber(L, unit);
        lua_setfield(L, -2, "unit");
    }
    if (const char* weapon = fe10_fe_bu_weapon(bu)) {
        lua_pushstring(L, weapon);
        lua_setfield(L, -2, "weapon");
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

// ---- lot D1: on_strikes, on_follow_up, on_triangle, on_affinity, on_biorhythm ----
// Their callbacks live in hook_list(vm, &key) (luau_internal.hpp); the counters keep the entry
// points at one branch while no handler was ever registered.
namespace {
const char kStrikes = 0, kFollowUp = 0, kTriangle = 0, kAffinity = 0, kBiorhythm = 0;
unsigned gStrikeHandlers, gFollowUpHandlers, gTriangleHandlers, gAffinityHandlers, gBiorhythmHandlers;

template <const char* Key, unsigned* Count> int l_on_d1(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), Key));
    ++*Count;
    return 0;
}

void install_battle_d1(lua_State* L) {
    add_function(L, "on_strikes", l_on_d1<&kStrikes, &gStrikeHandlers>);
    add_function(L, "on_follow_up", l_on_d1<&kFollowUp, &gFollowUpHandlers>);
    add_function(L, "on_triangle", l_on_d1<&kTriangle, &gTriangleHandlers>);
    add_function(L, "on_affinity", l_on_d1<&kAffinity, &gAffinityHandlers>);
    add_function(L, "on_biorhythm", l_on_d1<&kBiorhythm, &gBiorhythmHandlers>);
}

void set_number(lua_State* L, const char* name, double value) {
    lua_pushnumber(L, value);
    lua_setfield(L, -2, name);
}
void set_bool(lua_State* L, const char* name, bool value) {
    lua_pushboolean(L, value);
    lua_setfield(L, -2, name);
}

// One mod's on_follow_up handlers: a boolean result replaces the decision, anything else keeps it.
template <class Push> void run_bool_hook(Vm& vm, const std::vector<int>& list, const char* field, bool& value, Push push) {
    for (size_t i = 0; i < list.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, list[i]);
        lua_createtable(L, 0, 8);
        push(L);
        set_bool(L, field, value);
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TBOOLEAN) value = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
    }
}

// One mod's handlers of a hook that passes named whole numbers and may get some of them back in a
// returned table: a number replaces the field (rounded, clamped to the bonus range), other values
// and unknown keys are ignored. A handler's changes count only when it returns without error.
template <size_t N, class Push>
void run_fields_hook(Vm& vm, const std::vector<int>& list, const char* const (&names)[N], int (&values)[N], Push push) {
    using namespace fe10::battle_rules;
    for (size_t i = 0; i < list.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, list[i]);
        lua_createtable(L, 0, N + 4);
        push(L);
        for (size_t k = 0; k < N; ++k) set_number(L, names[k], values[k]);
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TTABLE)
            for (size_t k = 0; k < N; ++k) {
                lua_getfield(L, -1, names[k]);
                if (lua_type(L, -1) == LUA_TNUMBER) whole(lua_tonumber(L, -1), minBonus, maxBonus, values[k]);
                lua_pop(L, 1);
            }
        lua_pop(L, 1);
    }
}

bool on_script_thread(unsigned handlers) { return handlers && std::this_thread::get_id() == gThread; }
} // namespace

// The fe10.battle module, added to the modules table on top of the stack.
void install_battle(Vm& vm) {
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "on_levelup_gain", l_on_levelup_gain);
    add_function(L, "on_forecast", l_on_forecast);
    add_function(L, "on_damage", l_on_damage);
    add_function(L, "on_exp", l_on_exp);
    install_battle_d1(L);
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

// ---- lot D1 entry points (fe10/scripts.h) ----
extern "C" {
int fe10_scripts_strikes(void* battle, void* attacker, void* defender, int strikes, int forecast) {
    (void)battle;
    if (!on_script_thread(gStrikeHandlers)) return strikes;
    using namespace fe10::battle_rules;
    int value = strikes;
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        const std::vector<int>& list = hook_list(*vm, &kStrikes);
        if (list.empty()) continue;
        guarded(*vm, [&] {
            run_value_hook(*vm, list, "strikes", minStrikes, maxStrikes, value, [&](lua_State* L) {
                set_bu_unit(L, attacker, "attacker");
                set_bu_unit(L, defender, "defender");
                set_bool(L, "forecast", forecast != 0);
            });
        });
    }
    if (value == strikes) return strikes;
    if (value < minStrikes) value = minStrikes;
    return forecast ? value : fit_strikes(value, strikes, fe10_fe_roll_slot());
}

int fe10_scripts_follow_up(void* battle, void* attacker, void* defender, int follow_up, int forecast) {
    (void)battle;
    if (!on_script_thread(gFollowUpHandlers)) return follow_up;
    bool value = follow_up != 0;
    int speeds[2] = {0, 0};
    const bool known = fe10_fe_forecast_get(attacker, 2, &speeds[0]) && fe10_fe_forecast_get(defender, 2, &speeds[1]);
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        const std::vector<int>& list = hook_list(*vm, &kFollowUp);
        if (list.empty()) continue;
        guarded(*vm, [&] {
            run_bool_hook(*vm, list, "follow_up", value, [&](lua_State* L) {
                set_bu_unit(L, attacker, "attacker");
                set_bu_unit(L, defender, "defender");
                if (known) {
                    set_number(L, "attacker_speed", speeds[0]);
                    set_number(L, "defender_speed", speeds[1]);
                }
                set_bool(L, "forecast", forecast != 0);
            });
        });
    }
    return value ? 1 : 0;
}

void fe10_scripts_triangle(void* battle, void* attacker, void* defender, int attacker_type, int defender_type) {
    (void)battle;
    if (!on_script_thread(gTriangleHandlers)) return;
    static const char* const names[4] = {"attacker_damage", "attacker_hit", "defender_damage", "defender_hit"};
    int values[4];
    if (!fe10_fe_bu_triangle(attacker, &values[0], &values[1]) || !fe10_fe_bu_triangle(defender, &values[2], &values[3]))
        return;
    const int before[4] = {values[0], values[1], values[2], values[3]};
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        const std::vector<int>& list = hook_list(*vm, &kTriangle);
        if (list.empty()) continue;
        guarded(*vm, [&] {
            run_fields_hook(*vm, list, names, values, [&](lua_State* L) {
                set_bu_unit(L, attacker, "attacker");
                set_bu_unit(L, defender, "defender");
                set_number(L, "attacker_type", attacker_type);
                set_number(L, "defender_type", defender_type);
            });
        });
    }
    if (values[0] != before[0] || values[1] != before[1]) fe10_fe_bu_set_triangle(attacker, values[0], values[1]);
    if (values[2] != before[2] || values[3] != before[3]) fe10_fe_bu_set_triangle(defender, values[2], values[3]);
}

void fe10_scripts_affinity(void* bu, signed char* bonus, int kind) {
    if (!on_script_thread(gAffinityHandlers) || !bonus) return;
    static const char* const names[6] = {"attack", "defense", "hit", "avoid", "crit", "crit_avoid"};
    int values[6];
    for (int k = 0; k < 6; ++k) values[k] = bonus[k];
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        const std::vector<int>& list = hook_list(*vm, &kAffinity);
        if (list.empty()) continue;
        guarded(*vm, [&] {
            run_fields_hook(*vm, list, names, values, [&](lua_State* L) {
                set_bu_unit(L, bu, "unit");
                lua_pushstring(L, kind == 0 ? "support" : "chapter");
                lua_setfield(L, -2, "kind");
            });
        });
    }
    for (int k = 0; k < 6; ++k) bonus[k] = static_cast<signed char>(values[k]);
}

void fe10_scripts_biorhythm(void* unit, float value, signed char* bonus) {
    if (!on_script_thread(gBiorhythmHandlers) || !bonus) return;
    static const char* const names[4] = {"hit", "avoid", "crit", "skill"};
    int values[4];
    for (int k = 0; k < 4; ++k) values[k] = bonus[2 + k];
    const int number = fe10_fe_unit_number(unit);
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        const std::vector<int>& list = hook_list(*vm, &kBiorhythm);
        if (list.empty()) continue;
        guarded(*vm, [&] {
            run_fields_hook(*vm, list, names, values, [&](lua_State* L) {
                if (number) set_number(L, "unit", number);
                if (std::isfinite(value)) set_number(L, "value", value);
            });
        });
    }
    for (int k = 0; k < 4; ++k) bonus[2 + k] = static_cast<signed char>(values[k]);
}
} // extern "C"
