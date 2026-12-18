// fe10.data bindings (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

#include "fe_data_tables.hpp"

namespace fe10::luau {
namespace {
// A table name as a table number of the data service: "person", "job", "item" or one of the
// extra tables of lot A1 (fe_data_tables.hpp, table_by_name).
int check_table(lua_State* L, int index) {
    const std::string name = check_text(L, index);
    if (name == "person") return FE10_DATA_PERSON;
    if (name == "job") return FE10_DATA_JOB;
    if (name == "item") return FE10_DATA_ITEM;
    const int extra = fe10::fe::tbl::table_by_name(name.c_str());
    if (extra >= 0) return extra;
    luaL_argerror(L, index,
                  "table must be \"person\", \"job\", \"item\", \"skill\", \"terrain\", \"reliance\", "
                  "\"reliance_partner\", \"reliance_param\", \"kizna\", \"triangle\", \"bio\" or \"bio_param\"");
}

int l_data_count(lua_State* L) {
    lua_pushnumber(L, vm_of(L)->data->count(check_table(L, 1)));
    return 1;
}

int l_data_find(lua_State* L) {
    Vm* vm = vm_of(L);
    const int table = check_table(L, 1);
    const int found = vm->data->find(table, check_text(L, 2));
    if (found > 0) lua_pushnumber(L, found);
    else lua_pushnil(L);
    return 1;
}

// The record as a fresh table, or nil. The values are collected before the table is built.
int l_data_get(lua_State* L) {
    const Fe10DataService* data = vm_of(L)->data;
    const int table = check_table(L, 1);
    const double wanted = luaL_checknumber(L, 2);
    if (!(wanted >= 1 && wanted <= 2147483647.0) || wanted != std::floor(wanted)) {
        lua_pushnil(L);
        return 1;
    }
    const int index = static_cast<int>(wanted);
    std::vector<std::pair<const char*, double>> numbers;
    std::vector<std::pair<const char*, std::string>> strings;
    for (const char* const* name = data->fields(table); name && *name; ++name) {
        double value = 0;
        if (data->number(table, index, *name, &value) != FE10_OK) {
            lua_pushnil(L); // out of range, or the tables are not loaded
            return 1;
        }
        numbers.emplace_back(*name, value);
    }
    for (const char* const* name = data->string_fields(table); name && *name; ++name) {
        const char* text = nullptr;
        if (data->string(table, index, *name, &text) == FE10_OK && text) strings.emplace_back(*name, text);
    }
    lua_createtable(L, 0, static_cast<int>(numbers.size() + strings.size()) + 1);
    for (const auto& field : numbers) {
        lua_pushnumber(L, field.second);
        lua_setfield(L, -2, field.first);
    }
    for (const auto& field : strings) {
        lua_pushlstring(L, field.second.data(), field.second.size());
        lua_setfield(L, -2, field.first);
    }
    lua_pushnumber(L, index);
    lua_setfield(L, -2, "index");
    return 1;
}

int l_data_set(lua_State* L) {
    const int table = check_table(L, 1);
    const double index = luaL_checknumber(L, 2);
    const char* field = check_text(L, 3);
    const double value = luaL_checknumber(L, 4);
    if (!(index >= 0 && index <= 2147483647.0) || index != std::floor(index)) luaL_argerror(L, 2, "not a record index");
    const Fe10Result result = vm_of(L)->data->set(table, static_cast<int>(index), field, value);
    if (result != FE10_OK) raise(L, result, "data.set");
    return 0;
}

/* 1.3 (lot A2): flags, references, texts */
int check_index(lua_State* L, int arg) {
    const double index = luaL_checknumber(L, arg);
    if (!(index >= 0 && index <= 2147483647.0) || index != std::floor(index)) luaL_argerror(L, arg, "not a record index");
    return static_cast<int>(index);
}

uint32_t check_bits(lua_State* L, int arg) {
    const double v = luaL_checknumber(L, arg);
    if (!(v >= 0 && v <= 4294967295.0) || v != std::floor(v)) luaL_argerror(L, arg, "not a whole number 0 to 0xFFFFFFFF");
    return static_cast<uint32_t>(v);
}

int l_data_flag_mask(lua_State* L) {
    const int table = check_table(L, 1);
    uint32_t mask = 0;
    if (vm_of(L)->data->flag_mask(table, check_text(L, 2), &mask) == FE10_OK) lua_pushnumber(L, mask);
    else lua_pushnil(L);
    return 1;
}

int l_data_set_flags(lua_State* L) {
    const int table = check_table(L, 1);
    const int index = check_index(L, 2);
    const char* field = check_text(L, 3);
    const uint32_t set = check_bits(L, 4);
    const uint32_t clear = lua_isnoneornil(L, 5) ? 0 : check_bits(L, 5);
    const Fe10Result result = vm_of(L)->data->set_flags(table, index, field, set, clear);
    if (result != FE10_OK) raise(L, result, "data.set_flags");
    return 0;
}

int l_data_set_ref(lua_State* L) {
    const int table = check_table(L, 1);
    const int index = check_index(L, 2);
    const char* field = check_text(L, 3);
    const char* id = lua_isnoneornil(L, 4) ? nullptr : check_text(L, 4);
    const Fe10Result result = vm_of(L)->data->set_ref(table, index, field, id);
    if (result != FE10_OK) raise(L, result, "data.set_ref");
    return 0;
}

int l_data_set_text(lua_State* L) {
    const int table = check_table(L, 1);
    const int index = check_index(L, 2);
    const char* field = check_text(L, 3);
    const char* text = check_text(L, 4);
    const Fe10Result result = vm_of(L)->data->set_text(table, index, field, text);
    if (result != FE10_OK) raise(L, result, "data.set_text");
    return 0;
}
} // namespace

// The fe10.data module, added to the modules table on top of the stack.
void install_data(Vm& vm) {
    if (!vm.data) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "count", l_data_count);
    add_function(L, "find", l_data_find);
    add_function(L, "get", l_data_get);
    if (FE10_SERVICE_HAS(vm.data, Fe10DataService, set)) add_function(L, "set", l_data_set);
    if (FE10_SERVICE_HAS(vm.data, Fe10DataService, flag_mask)) add_function(L, "flag_mask", l_data_flag_mask);
    if (FE10_SERVICE_HAS(vm.data, Fe10DataService, set_flags)) add_function(L, "set_flags", l_data_set_flags);
    if (FE10_SERVICE_HAS(vm.data, Fe10DataService, set_ref)) add_function(L, "set_ref", l_data_set_ref);
    if (FE10_SERVICE_HAS(vm.data, Fe10DataService, set_text)) add_function(L, "set_text", l_data_set_text);
    install_data_tables(vm, L);
    end_module(L, "fe10.data");
}
} // namespace fe10::luau
