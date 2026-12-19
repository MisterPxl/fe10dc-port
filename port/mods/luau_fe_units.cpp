// fe10.units bindings (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"
#include "fe_units_logic.hpp"

#include <mutex>

namespace fe10::luau {
namespace {
int l_units_count(lua_State* L) {
    lua_pushnumber(L, vm_of(L)->units->count());
    return 1;
}

int l_units_at(lua_State* L) {
    int x = 0, y = 0;
    const bool ok = tile_arg(L, 1, x) & tile_arg(L, 2, y);
    return push_number_or_nil(L, ok ? vm_of(L)->units->at(x, y) : 0, 0);
}

// The unit as a fresh table, or nil for an empty slot or an out-of-range number.
int l_units_get(lua_State* L) {
    const Fe10UnitsService* units = vm_of(L)->units;
    const double wanted = luaL_checknumber(L, 1);
    if (!(wanted >= 1 && wanted <= 2147483647.0) || wanted != std::floor(wanted)) {
        lua_pushnil(L);
        return 1;
    }
    const int n = static_cast<int>(wanted);
    std::vector<std::pair<const char*, double>> numbers;
    std::vector<std::pair<const char*, std::string>> strings;
    std::vector<std::pair<std::string, Fe10UnitItem>> items;
    std::vector<int> itemSlots; // the stored slot of each entry
    for (const char* const* name = units->fields(); name && *name; ++name) {
        double value = 0;
        if (units->number(n, *name, &value) != FE10_OK) {
            lua_pushnil(L);
            return 1;
        }
        numbers.emplace_back(*name, value);
    }
    for (const char* const* name = units->string_fields(); name && *name; ++name) {
        const char* text = nullptr;
        if (units->string(n, *name, &text) == FE10_OK && text) strings.emplace_back(*name, text);
    }
    for (int slot = 1; slot <= 7; ++slot) {
        Fe10UnitItem item{};
        if (units->item(n, slot, &item) == FE10_OK && item.iid) {
            items.emplace_back(item.iid, item);
            itemSlots.push_back(slot);
        }
    }
    lua_createtable(L, 0, static_cast<int>(numbers.size() + strings.size()) + 2);
    for (const auto& field : numbers) {
        lua_pushnumber(L, field.second);
        lua_setfield(L, -2, field.first);
    }
    for (const auto& field : strings) {
        lua_pushlstring(L, field.second.data(), field.second.size());
        lua_setfield(L, -2, field.first);
    }
    lua_pushnumber(L, n);
    lua_setfield(L, -2, "index");
    lua_createtable(L, static_cast<int>(items.size()), 0);
    int at = 1;
    for (const auto& entry : items) {
        lua_createtable(L, 0, 4);
        lua_pushnumber(L, itemSlots[at - 1]);
        lua_setfield(L, -2, "slot");
        lua_pushlstring(L, entry.first.data(), entry.first.size());
        lua_setfield(L, -2, "iid");
        lua_pushnumber(L, entry.second.uses);
        lua_setfield(L, -2, "uses");
        lua_pushnumber(L, entry.second.flags);
        lua_setfield(L, -2, "flags");
        lua_rawseti(L, -2, at++);
    }
    lua_setfield(L, -2, "items");
    return 1;
}

int l_units_set(lua_State* L) {
    const Fe10UnitsService* units = vm_of(L)->units;
    const double n = luaL_checknumber(L, 1);
    const char* field = check_text(L, 2);
    const double value = luaL_checknumber(L, 3);
    if (!(n >= 1 && n <= 2147483647.0) || n != std::floor(n)) luaL_argerror(L, 1, "not a unit number");
    const Fe10Result result = units->set(static_cast<int>(n), field, value);
    if (result != FE10_OK) raise(L, result, "units.set");
    return 0;
}

int l_units_set_item_uses(lua_State* L) {
    const double n = luaL_checknumber(L, 1), slot = luaL_checknumber(L, 2), uses = luaL_checknumber(L, 3);
    if (!(n >= 1 && n <= 2147483647.0) || n != std::floor(n)) luaL_argerror(L, 1, "not a unit number");
    if (!(slot >= 0 && slot <= 1000) || slot != std::floor(slot)) luaL_argerror(L, 2, "not an inventory slot");
    const Fe10Result result = vm_of(L)->units->set_item_uses(static_cast<int>(n), static_cast<int>(slot), uses);
    if (result != FE10_OK) raise(L, result, "units.set_item_uses");
    return 0;
}

int l_units_stats(lua_State* L) {
    const double n = luaL_checknumber(L, 1);
    if (!(n >= 1 && n <= 2147483647.0) || n != std::floor(n)) luaL_argerror(L, 1, "not a unit number");
    int stats[FE10_UNIT_STAT_COUNT];
    if (vm_of(L)->units->stats(static_cast<int>(n), stats) != FE10_OK) {
        lua_pushnil(L);
        return 1;
    }
    static const char* const names[FE10_UNIT_STAT_COUNT] = {"hp_max", "str", "mag", "skl", "spd",
                                                            "lck",    "def", "res", "mov", "con"};
    lua_createtable(L, 0, FE10_UNIT_STAT_COUNT);
    for (int i = 0; i < FE10_UNIT_STAT_COUNT; ++i) {
        lua_pushnumber(L, stats[i]);
        lua_setfield(L, -2, names[i]);
    }
    return 1;
}

/* ---------------------------------------------------------------- 1.4: items, skills, supports */
int unit_arg(lua_State* L, int index) {
    const double n = luaL_checknumber(L, index);
    if (!(n >= 1 && n <= 2147483647.0) || n != std::floor(n)) luaL_argerror(L, index, "not a unit number");
    return static_cast<int>(n);
}
int small_arg(lua_State* L, int index, const char* what) { // an integer slot or index, 0..1000
    const double v = luaL_checknumber(L, index);
    if (!(v >= 0 && v <= 1000) || v != std::floor(v)) luaL_argerror(L, index, what);
    return static_cast<int>(v);
}

// give_item(unit, iid, uses?) -> slot, or nil when the inventory is full
int l_units_give_item(lua_State* L) {
    const int n = unit_arg(L, 1);
    const char* iid = check_text(L, 2);
    int uses = -1;
    if (!lua_isnoneornil(L, 3)) {
        const double v = luaL_checknumber(L, 3);
        if (!(v >= 0 && v <= 255) || v != std::floor(v)) luaL_argerror(L, 3, "uses must be an integer 0..255");
        uses = static_cast<int>(v);
    }
    int slot = 0;
    const Fe10Result result = vm_of(L)->units->give_item(n, iid, uses, &slot);
    if (result == FE10_ERROR) {
        lua_pushnil(L);
        return 1;
    }
    if (result != FE10_OK) raise(L, result, "units.give_item");
    lua_pushnumber(L, slot);
    return 1;
}

int l_units_take_item(lua_State* L) {
    const int n = unit_arg(L, 1), slot = small_arg(L, 2, "not an inventory slot");
    const Fe10Result result = vm_of(L)->units->take_item(n, slot);
    if (result != FE10_OK) raise(L, result, "units.take_item");
    return 0;
}

// equip(unit, slot) -> the item's slot afterwards (1 for a weapon), or nil when the unit cannot use it
int l_units_equip(lua_State* L) {
    const int n = unit_arg(L, 1), slot = small_arg(L, 2, "not an inventory slot");
    int now = 0;
    const Fe10Result result = vm_of(L)->units->equip(n, slot, &now);
    if (result != FE10_OK && result != FE10_ERROR) raise(L, result, "units.equip");
    return push_number_or_nil(L, result == FE10_OK ? now : 0, 0);
}

// skills(unit) -> { {slot, sid, kind, flags, capacity, visible}, ... }, or nil for an empty unit slot
int l_units_skills(lua_State* L) {
    const Fe10UnitsService* units = vm_of(L)->units;
    const int n = unit_arg(L, 1);
    double level = 0;
    if (units->number(n, "level", &level) != FE10_OK) {
        lua_pushnil(L);
        return 1;
    }
    std::vector<std::pair<int, Fe10UnitSkill>> list;
    for (int slot = 1; slot <= 18; ++slot) {
        Fe10UnitSkill skill{};
        if (units->skill(n, slot, &skill) == FE10_OK && skill.sid) list.emplace_back(slot, skill);
    }
    std::vector<std::string> sids;
    for (const auto& entry : list) sids.emplace_back(entry.second.sid);
    lua_createtable(L, static_cast<int>(list.size()), 0);
    for (size_t i = 0; i < list.size(); ++i) {
        const Fe10UnitSkill& skill = list[i].second;
        lua_createtable(L, 0, 6);
        lua_pushnumber(L, list[i].first);
        lua_setfield(L, -2, "slot");
        lua_pushlstring(L, sids[i].data(), sids[i].size());
        lua_setfield(L, -2, "sid");
        lua_pushnumber(L, skill.kind);
        lua_setfield(L, -2, "kind");
        lua_pushnumber(L, skill.flags);
        lua_setfield(L, -2, "flags");
        lua_pushnumber(L, skill.capacity);
        lua_setfield(L, -2, "capacity");
        lua_pushboolean(L, skill.visible != 0);
        lua_setfield(L, -2, "visible");
        lua_rawseti(L, -2, static_cast<int>(i + 1));
    }
    return 1;
}

// skill_capacity(unit) -> capacity, used; or nil
int l_units_skill_capacity(lua_State* L) {
    int capacity = 0, used = 0;
    if (vm_of(L)->units->skill_capacity(unit_arg(L, 1), &capacity, &used) != FE10_OK) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushnumber(L, capacity);
    lua_pushnumber(L, used);
    return 2;
}

// add_skill(unit, sid) -> true, or false and the reason
int l_units_add_skill(lua_State* L) {
    const int n = unit_arg(L, 1);
    const char* sid = check_text(L, 2);
    int reason = 0;
    const Fe10Result result = vm_of(L)->units->add_skill(n, sid, &reason);
    if (result == FE10_ERROR && reason) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, fe10::fe::units_logic::add_skill_reason(reason));
        return 2;
    }
    if (result != FE10_OK) raise(L, result, "units.add_skill");
    lua_pushboolean(L, 1);
    return 1;
}

// remove_skill(unit, sid) -> true, or false when the unit does not have it
int l_units_remove_skill(lua_State* L) {
    const int n = unit_arg(L, 1);
    const char* sid = check_text(L, 2);
    const Fe10Result result = vm_of(L)->units->remove_skill(n, sid);
    if (result != FE10_OK && result != FE10_NOT_FOUND) raise(L, result, "units.remove_skill");
    lua_pushboolean(L, result == FE10_OK);
    return 1;
}

// supports(unit) -> { {index, pid, points, level}, ... }, or nil for an empty unit slot
int l_units_supports(lua_State* L) {
    const Fe10UnitsService* units = vm_of(L)->units;
    const int n = unit_arg(L, 1);
    const int count = units->support_count(n);
    if (count < 0) {
        lua_pushnil(L);
        return 1;
    }
    std::vector<std::pair<std::string, Fe10UnitSupport>> list;
    for (int i = 1; i <= count; ++i) {
        Fe10UnitSupport support{};
        if (units->support(n, i, &support) != FE10_OK) break;
        list.emplace_back(support.pid ? support.pid : "", support);
    }
    lua_createtable(L, static_cast<int>(list.size()), 0);
    for (size_t i = 0; i < list.size(); ++i) {
        lua_createtable(L, 0, 4);
        lua_pushnumber(L, static_cast<double>(i + 1));
        lua_setfield(L, -2, "index");
        if (!list[i].first.empty()) {
            lua_pushlstring(L, list[i].first.data(), list[i].first.size());
            lua_setfield(L, -2, "pid");
        }
        lua_pushnumber(L, list[i].second.points);
        lua_setfield(L, -2, "points");
        lua_pushnumber(L, list[i].second.level);
        lua_setfield(L, -2, "level");
        lua_rawseti(L, -2, static_cast<int>(i + 1));
    }
    return 1;
}

int l_units_set_support_points(lua_State* L) {
    const int n = unit_arg(L, 1), index = small_arg(L, 2, "not a support index");
    const double points = luaL_checknumber(L, 3);
    const Fe10Result result = vm_of(L)->units->set_support_points(n, index, points);
    if (result != FE10_OK) raise(L, result, "units.set_support_points");
    return 0;
}

/* ---------------------------------------------------------------- 1.5: move, spawn, remove */
int coord_arg(lua_State* L, int index) { // a tile coordinate, integer 0..63 (larger maps do not exist)
    const double v = luaL_checknumber(L, index);
    if (!(v >= 0 && v <= 63) || v != std::floor(v)) luaL_argerror(L, index, "not a tile coordinate");
    return static_cast<int>(v);
}

// move(unit, x, y) -> true, or false and the reason
int l_units_move(lua_State* L) {
    const int n = unit_arg(L, 1), x = coord_arg(L, 2), y = coord_arg(L, 3);
    int reason = 0;
    const Fe10Result result = vm_of(L)->units->move(n, x, y, &reason);
    if (result == FE10_ERROR && reason) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, fe10::fe::units_logic::move_reason(reason));
        return 2;
    }
    if (result != FE10_OK) raise(L, result, "units.move");
    lua_pushboolean(L, 1);
    return 1;
}

// spawn(pid, jid?, side, x, y, level?) -> the new unit number, or nil and the reason
int l_units_spawn(lua_State* L) {
    const char* pid = check_text(L, 1);
    const char* jid = lua_isnoneornil(L, 2) ? nullptr : check_text(L, 2);
    const int side = small_arg(L, 3, "not a side"), x = coord_arg(L, 4), y = coord_arg(L, 5);
    const int level = lua_isnoneornil(L, 6) ? 0 : small_arg(L, 6, "not a level");
    int unit = 0, reason = 0;
    const Fe10Result result = vm_of(L)->units->spawn(pid, jid, side, x, y, level, &unit, &reason);
    if (result == FE10_ERROR) {
        lua_pushnil(L);
        const char* why = fe10::fe::units_logic::move_reason(reason);
        lua_pushstring(L, why ? why : side == 0 ? "the person already has a unit, or no free unit"
                                                : "no free unit, or the AI is not loaded");
        return 2;
    }
    if (result != FE10_OK) raise(L, result, "units.spawn");
    lua_pushnumber(L, unit);
    return 1;
}

// remove(unit): takes the unit off the map (UnitEscape)
int l_units_remove(lua_State* L) {
    const Fe10Result result = vm_of(L)->units->remove(unit_arg(L, 1));
    if (result != FE10_OK) raise(L, result, "units.remove");
    return 0;
}

/* ---- on_side ---- */
const char sideKey = 0;
std::atomic<unsigned> gSideHandlers;

int l_units_on_side(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &sideKey));
    ++gSideHandlers;
    return 0;
}

// Moves between lists since the last update: one entry per unit, its first `from` and last `to`.
struct SideMove {
    int unit, from, to;
    bool dead;
    std::string pid; // when the unit left, for a slot that is free again at the update
};
std::mutex gSideLock;
std::vector<SideMove> gSideMoves;
} // namespace

// Called each update (fe10_scripts_frame), so a handler may use every service.
void poll_sides() {
    if (!gSideHandlers) return;
    std::vector<SideMove> moves;
    {
        std::lock_guard<std::mutex> hold(gSideLock);
        moves.swap(gSideMoves);
    }
    for (SideMove& m : moves) {
        if (const char* now = fe10_fe_unit_pid(m.unit)) m.pid = now;
        if (m.from == m.to || m.pid.empty()) continue;
        for (auto& vm : gVms)
            if (vm->L && !hook_list(*vm, &sideKey).empty())
                guarded(*vm, [&] {
                    run_with(*vm, hook_list(*vm, &sideKey), [&](lua_State* L) {
                        lua_createtable(L, 0, 5);
                        const std::pair<const char*, int> numbers[] = {{"unit", m.unit}, {"from", m.from}, {"to", m.to}};
                        for (const auto& n : numbers) {
                            lua_pushnumber(L, n.second);
                            lua_setfield(L, -2, n.first);
                        }
                        lua_pushstring(L, m.pid.c_str());
                        lua_setfield(L, -2, "pid");
                        lua_pushboolean(L, m.dead);
                        lua_setfield(L, -2, "dead");
                    });
                });
    }
}

void queue_side(const void* unit, int from, int to, bool dead) {
    const int n = gSideHandlers ? fe10_fe_unit_number(unit) : 0;
    if (!n) return;
    const char* pid = fe10_fe_unit_pid(n);
    std::lock_guard<std::mutex> hold(gSideLock);
    for (SideMove& m : gSideMoves)
        if (m.unit == n) {
            m.to = to;
            m.dead = m.dead || dead;
            return;
        }
    gSideMoves.push_back({n, from, to, dead, pid ? pid : ""});
}

// The fe10.units module, added to the modules table on top of the stack.
void install_units(Vm& vm) {
    if (!vm.units) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "count", l_units_count);
    add_function(L, "get", l_units_get);
    add_function(L, "at", l_units_at);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, set)) add_function(L, "set", l_units_set);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, set_item_uses))
        add_function(L, "set_item_uses", l_units_set_item_uses);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, stats)) add_function(L, "stats", l_units_stats);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, give_item)) add_function(L, "give_item", l_units_give_item);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, take_item)) add_function(L, "take_item", l_units_take_item);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, equip)) add_function(L, "equip", l_units_equip);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, skill)) add_function(L, "skills", l_units_skills);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, skill_capacity))
        add_function(L, "skill_capacity", l_units_skill_capacity);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, add_skill)) add_function(L, "add_skill", l_units_add_skill);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, remove_skill))
        add_function(L, "remove_skill", l_units_remove_skill);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, support)) add_function(L, "supports", l_units_supports);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, set_support_points))
        add_function(L, "set_support_points", l_units_set_support_points);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, move)) add_function(L, "move", l_units_move);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, spawn)) add_function(L, "spawn", l_units_spawn);
    if (FE10_SERVICE_HAS(vm.units, Fe10UnitsService, remove)) add_function(L, "remove", l_units_remove);
    add_function(L, "on_side", l_units_on_side);
    end_module(L, "fe10.units");
}
} // namespace fe10::luau

extern "C" void fe10_scripts_unit_side(void* unit, int from, int to, int dead) {
    fe10::luau::queue_side(unit, from, to, dead != 0);
}
