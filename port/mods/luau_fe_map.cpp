// fe10.map bindings (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

namespace fe10::luau {
namespace {
int l_map_size(lua_State* L) {
    int w = 0, h = 0;
    vm_of(L)->map->size(&w, &h);
    lua_createtable(L, 0, 2);
    lua_pushnumber(L, w);
    lua_setfield(L, -2, "w");
    lua_pushnumber(L, h);
    lua_setfield(L, -2, "h");
    return 1;
}

int l_map_terrain(lua_State* L) {
    int x = 0, y = 0;
    const bool ok = tile_arg(L, 1, x) & tile_arg(L, 2, y);
    return push_number_or_nil(L, ok ? vm_of(L)->map->terrain(x, y) : -1, -1);
}

int l_map_unit(lua_State* L) {
    int x = 0, y = 0;
    const bool ok = tile_arg(L, 1, x) & tile_arg(L, 2, y);
    return push_number_or_nil(L, ok ? vm_of(L)->map->unit(x, y) : 0, 0);
}
} // namespace

// The fe10.map module, added to the modules table on top of the stack.
void install_map(Vm& vm) {
    if (!vm.map) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "size", l_map_size);
    add_function(L, "terrain", l_map_terrain);
    add_function(L, "unit", l_map_unit);
    end_module(L, "fe10.map");
}
} // namespace fe10::luau
