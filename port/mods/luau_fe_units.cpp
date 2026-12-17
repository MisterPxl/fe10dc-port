// fe10.units bindings (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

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
} // namespace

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
    end_module(L, "fe10.units");
}
} // namespace fe10::luau
