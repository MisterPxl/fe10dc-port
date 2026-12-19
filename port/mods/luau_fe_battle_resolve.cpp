// fe10.battle hooks of the resolution side (lot D2, docs/port/SCRIPTING.md): on_strike (the
// final damage of every strike, also a miss or a nullified one), on_counter (counter-type
// skills), on_skill (skills a strike or counter logs, observation only), on_staff_exp,
// on_action_exp, and on_proc (each skill activation roll).
// Shared runtime internals: luau_internal.hpp. Helpers: fe_battle_resolve.cpp.
#include "luau_internal.hpp"
#include "fe_battle_resolve_logic.hpp"

namespace br = fe10::battle_resolve;

namespace fe10::luau {
namespace {
// Keys of the callback lists (hook_list) and the handlers ever registered, per hook.
const char strikeKey = 0, counterKey = 0, skillKey = 0, staffKey = 0, actionKey = 0, procKey = 0;
unsigned gStrikeHandlers, gCounterHandlers, gSkillHandlers, gStaffHandlers, gActionHandlers, gProcHandlers;

int l_on_strike(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &strikeKey));
    ++gStrikeHandlers;
    return 0;
}
int l_on_counter(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &counterKey));
    ++gCounterHandlers;
    return 0;
}
int l_on_skill(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &skillKey));
    ++gSkillHandlers;
    return 0;
}
int l_on_staff_exp(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &staffKey));
    ++gStaffHandlers;
    return 0;
}
int l_on_action_exp(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &actionKey));
    ++gActionHandlers;
    return 0;
}
int l_on_proc(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &procKey));
    ++gProcHandlers;
    return 0;
}

// The on_proc handlers of one mod: a boolean result replaces `proc`.
void run_procs(Vm& vm, const void* battle, const void* bu, const char* skill, int rate, int& proc) {
    const std::vector<int>& list = hook_list(vm, &procKey);
    for (size_t i = 0; i < list.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, list[i]);
        lua_createtable(L, 0, 5);
        const std::pair<const char*, int> units[] = {{"unit", fe10_fe_forecast_unit(bu)},
                                                     {"opponent", fe10_fe_forecast_unit(fe10_fe_battle_other(battle, bu))}};
        for (const auto& u : units)
            if (u.second) {
                lua_pushnumber(L, u.second);
                lua_setfield(L, -2, u.first);
            }
        lua_pushstring(L, skill);
        lua_setfield(L, -2, "skill");
        lua_pushnumber(L, rate);
        lua_setfield(L, -2, "rate");
        lua_pushboolean(L, proc);
        lua_setfield(L, -2, "proc");
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_isboolean(L, -1)) proc = lua_toboolean(L, -1);
        lua_pop(L, 1);
    }
}

void set_unit(lua_State* L, const void* bu, const char* name) {
    const int unit = fe10_fe_forecast_unit(bu);
    if (!unit) return;
    lua_pushnumber(L, unit);
    lua_setfield(L, -2, name);
}
void set_hp(lua_State* L, const void* bu, const char* name) {
    int hp = 0;
    if (!fe10_fe_bu_hp(bu, &hp)) return;
    lua_pushnumber(L, hp);
    lua_setfield(L, -2, name);
}

// The skill codes of the open battle log group (count -1: unreadable).
struct Group {
    int codes[FE10_STRIKE_LOG_MAX];
    int count = -1;
};

// Pushes the array {{skill = "SID_..", code = n, by = "attacker"|"defender"}, ...} of a group.
void push_skills(lua_State* L, const Group& g) {
    lua_createtable(L, 4, 0);
    int k = 0;
    for (int i = 0; i < g.count; ++i) {
        const char* sid = fe10_fe_battle_skill(g.codes[i]);
        if (!sid) continue;
        lua_createtable(L, 0, 3);
        lua_pushstring(L, sid);
        lua_setfield(L, -2, "skill");
        lua_pushnumber(L, g.codes[i]);
        lua_setfield(L, -2, "code");
        lua_pushstring(L, br::by_defender(g.codes[i]) ? "defender" : "attacker");
        lua_setfield(L, -2, "by");
        lua_rawseti(L, -2, ++k);
    }
}

// on_skill: one call per skill code of the group, in log order; results ignored.
void run_skills(Vm& vm, const Group& g, const void* attacker, const void* defender, const char* during) {
    const std::vector<int>& list = hook_list(vm, &skillKey);
    for (int i = 0; i < g.count && vm.L && !vm.mod.failed; ++i) {
        const char* sid = fe10_fe_battle_skill(g.codes[i]);
        if (!sid) continue;
        const bool def = br::by_defender(g.codes[i]);
        run_with(vm, list, [&](lua_State* L) {
            lua_createtable(L, 0, 6);
            lua_pushstring(L, sid);
            lua_setfield(L, -2, "skill");
            lua_pushnumber(L, g.codes[i]);
            lua_setfield(L, -2, "code");
            set_unit(L, def ? defender : attacker, "unit");
            set_unit(L, attacker, "attacker");
            set_unit(L, defender, "defender");
            lua_pushstring(L, during);
            lua_setfield(L, -2, "during");
        });
    }
}

Group read_group(void* battle) {
    Group g;
    g.count = fe10_fe_battle_log_group(battle, g.codes, FE10_STRIKE_LOG_MAX);
    return g;
}
} // namespace

void install_battle_resolve(Vm& vm, lua_State* L) {
    (void)vm;
    add_function(L, "on_strike", l_on_strike);
    add_function(L, "on_counter", l_on_counter);
    add_function(L, "on_skill", l_on_skill);
    add_function(L, "on_staff_exp", l_on_staff_exp);
    add_function(L, "on_action_exp", l_on_action_exp);
    add_function(L, "on_proc", l_on_proc);
}
} // namespace fe10::luau

using namespace fe10::luau;

extern "C" {
int fe10_scripts_strike(void* battle, void* attacker, void* defender, int damage, int result) {
    if (!(gStrikeHandlers | gSkillHandlers) || std::this_thread::get_id() != gThread) return damage;
    const Group g = read_group(battle);
    bool nullified = false;
    for (int i = 0; i < g.count; ++i) nullified = nullified || br::nullifies(g.codes[i]);
    const char* name = br::result_name(result);
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        if (!hook_list(*vm, &skillKey).empty()) guarded(*vm, [&] { run_skills(*vm, g, attacker, defender, "strike"); });
        if (!vm->L || hook_list(*vm, &strikeKey).empty()) continue;
        guarded(*vm, [&] {
            run_value_hook(*vm, hook_list(*vm, &strikeKey), "damage", br::damage_lo, br::damage_hi, damage,
                           [&](lua_State* L) {
                               set_unit(L, attacker, "attacker");
                               set_unit(L, defender, "defender");
                               set_hp(L, defender, "defender_hp");
                               if (name) {
                                   lua_pushstring(L, name);
                                   lua_setfield(L, -2, "result");
                               }
                               lua_pushboolean(L, nullified);
                               lua_setfield(L, -2, "nullified");
                               if (g.count >= 0) {
                                   push_skills(L, g);
                                   lua_setfield(L, -2, "skills");
                               }
                           });
        });
    }
    return damage;
}

int fe10_scripts_counter(void* battle, void* attacker, void* defender, int damage, int kind) {
    if (!(gCounterHandlers | gSkillHandlers) || std::this_thread::get_id() != gThread) return damage;
    (void)battle;
    // The counter's own skill is the struck unit's x486 code; it is the countering unit's skill.
    Group g;
    g.count = 1;
    g.codes[0] = kind;
    const char* sid = fe10_fe_battle_skill(kind);
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        if (!hook_list(*vm, &skillKey).empty()) guarded(*vm, [&] { run_skills(*vm, g, attacker, defender, "counter"); });
        if (!vm->L || hook_list(*vm, &counterKey).empty()) continue;
        guarded(*vm, [&] {
            run_value_hook(*vm, hook_list(*vm, &counterKey), "damage", br::damage_lo, br::damage_hi, damage,
                           [&](lua_State* L) {
                               set_unit(L, attacker, "attacker");
                               set_unit(L, defender, "defender");
                               set_hp(L, defender, "defender_hp");
                               lua_pushnumber(L, kind);
                               lua_setfield(L, -2, "code");
                               if (sid) {
                                   lua_pushstring(L, sid);
                                   lua_setfield(L, -2, "skill");
                               }
                           });
        });
    }
    return damage;
}

int fe10_scripts_staff_exp(void* unit, void* target, int exp) {
    if (!gStaffHandlers || std::this_thread::get_id() != gThread) return exp;
    const char* item = fe10_fe_bu_item2(unit);
    for (auto& vm : gVms)
        if (vm->L && !hook_list(*vm, &staffKey).empty())
            guarded(*vm, [&] {
                run_value_hook(*vm, hook_list(*vm, &staffKey), "exp", br::exp_lo, br::exp_hi, exp, [&](lua_State* L) {
                    set_unit(L, unit, "unit");
                    set_unit(L, target, "target");
                    if (item) {
                        lua_pushstring(L, item);
                        lua_setfield(L, -2, "item");
                    }
                });
            });
    return exp;
}

int fe10_scripts_action_exp(void* unit, int base, int exp) {
    if (!gActionHandlers || std::this_thread::get_id() != gThread) return exp;
    const int n = fe10_fe_unit_number(unit); // a Battle BU or a map unit
    for (auto& vm : gVms)
        if (vm->L && !hook_list(*vm, &actionKey).empty())
            guarded(*vm, [&] {
                run_value_hook(*vm, hook_list(*vm, &actionKey), "exp", br::exp_lo, br::exp_hi, exp, [&](lua_State* L) {
                    if (n) {
                        lua_pushnumber(L, n);
                        lua_setfield(L, -2, "unit");
                    }
                    lua_pushnumber(L, base);
                    lua_setfield(L, -2, "base");
                });
            });
    return exp;
}

int fe10_scripts_proc(void* battle, void* unit, void* skill, int rate, int proc) {
    if (!gProcHandlers || std::this_thread::get_id() != gThread) return proc;
    const char* sid = static_cast<const char*>(skill);
    if (!sid || strncmp(sid, "SID_", 4) != 0) return proc;
    for (auto& vm : gVms)
        if (vm->L && !hook_list(*vm, &procKey).empty())
            guarded(*vm, [&] { run_procs(*vm, battle, unit, sid, rate, proc); });
    return proc;
}
} // extern "C"
