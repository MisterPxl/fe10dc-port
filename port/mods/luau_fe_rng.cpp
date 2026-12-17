// fe10.rng bindings (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

namespace fe10::luau {
namespace {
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
} // namespace

// The fe10.rng module, added to the modules table on top of the stack.
void install_rng(Vm& vm) {
    if (!vm.rng) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "state", l_rng_state);
    end_module(L, "fe10.rng");
}
} // namespace fe10::luau
