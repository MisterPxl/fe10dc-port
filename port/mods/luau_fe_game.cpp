// fe10.game bindings and the chapter/turn/phase poll (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

namespace fe10::luau {
unsigned gGameWatchers;

namespace {
int l_game_state(lua_State* L) {
    Fe10GameState state{};
    vm_of(L)->game->state(&state);
    lua_createtable(L, 0, 4);
    lua_pushboolean(L, state.tablesLoaded);
    lua_setfield(L, -2, "tables_loaded");
    lua_pushnumber(L, state.chapter);
    lua_setfield(L, -2, "chapter");
    lua_pushnumber(L, state.phase);
    lua_setfield(L, -2, "phase");
    lua_pushnumber(L, state.turn);
    lua_setfield(L, -2, "turn");
    return 1;
}

int l_on_chapter(lua_State* L) { ++gGameWatchers; return add_callback(L, vm_of(L)->chapters); }
int l_on_turn(lua_State* L) { ++gGameWatchers; return add_callback(L, vm_of(L)->turns); }
int l_on_phase(lua_State* L) { ++gGameWatchers; return add_callback(L, vm_of(L)->phases); }
} // namespace

// Polls chapter, turn and phase of fe10.game and fires on_chapter / on_turn / on_phase on a
// change. The values at the first frame with loaded tables are only remembered.
void poll_game() {
    static const Fe10GameService* svc = reinterpret_cast<const Fe10GameService*>(fe10_service_find(FE10_GAME_SERVICE, 1, 0));
    static bool known;
    static int last[3];
    if (!svc) return;
    Fe10GameState st{};
    svc->state(&st);
    if (!st.tablesLoaded) {
        known = false;
        return;
    }
    const int now[3] = {st.chapter, st.turn, st.phase};
    if (!known) {
        known = true;
        memcpy(last, now, sizeof last);
        return;
    }
    for (int k = 0; k < 3; ++k) {
        if (now[k] == last[k]) continue;
        last[k] = now[k];
        for (auto& vm : gVms) {
            if (!vm->L) continue;
            const std::vector<int>& list = k == 0 ? vm->chapters : k == 1 ? vm->turns : vm->phases;
            if (list.empty()) continue;
            guarded(*vm, [&] { run_with(*vm, list, [&](lua_State* L) { lua_pushnumber(L, now[k]); }); });
        }
    }
}

// The fe10.game module, added to the modules table on top of the stack.
void install_game(Vm& vm) {
    if (!vm.game) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "state", l_game_state);
    add_function(L, "on_chapter", l_on_chapter);
    add_function(L, "on_turn", l_on_turn);
    add_function(L, "on_phase", l_on_phase);
    end_module(L, "fe10.game");
}
} // namespace fe10::luau
