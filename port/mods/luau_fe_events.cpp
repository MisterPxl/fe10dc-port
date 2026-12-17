// fe10.events hooks: talks and event script functions (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"

namespace fe10::luau {
unsigned gTalkHandlers, gEventHandlers;

namespace {
int l_on_talk(lua_State* L) { ++gTalkHandlers; return add_callback(L, vm_of(L)->talks); }
int l_on_event(lua_State* L) { ++gEventHandlers; return add_callback(L, vm_of(L)->events); }
} // namespace

// The fe10.events module, added to the modules table on top of the stack.
void install_events(Vm& vm) {
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "on_talk", l_on_talk);
    add_function(L, "on_event", l_on_event);
    install_events_base(vm, L);
    install_events_cmb(vm, L);
    end_module(L, "fe10.events");
}
} // namespace fe10::luau

using namespace fe10::luau;

extern "C" {
void fe10_scripts_talk(const char* text) {
    if (!gTalkHandlers || !text || std::this_thread::get_id() != gThread) return;
    const void* end = memchr(text, 0, 4096);
    const size_t length = end ? static_cast<const char*>(end) - text : 4096;
    for (auto& vm : gVms)
        if (vm->L && !vm->talks.empty())
            guarded(*vm, [&] { run_with(*vm, vm->talks, [&](lua_State* L) { lua_pushlstring(L, text, length); }); });
}

namespace {
void report_event(const void* header, bool ended, int result) {
    if (!gEventHandlers || std::this_thread::get_id() != gThread) return;
    Fe10EventInfo info;
    if (!fe10_fe_event_info(header, &info) || info.kind == 0) return;
    for (auto& vm : gVms)
        if (vm->L && !vm->events.empty())
            guarded(*vm, [&] {
                run_with(*vm, vm->events, [&](lua_State* L) {
                    lua_createtable(L, 0, 5);
                    lua_pushnumber(L, info.kind);
                    lua_setfield(L, -2, "kind");
                    lua_pushnumber(L, info.index);
                    lua_setfield(L, -2, "index");
                    lua_pushstring(L, info.script);
                    lua_setfield(L, -2, "script");
                    lua_pushboolean(L, ended);
                    lua_setfield(L, -2, "ended");
                    if (ended) {
                        lua_pushnumber(L, result);
                        lua_setfield(L, -2, "result");
                    }
                });
            });
}
} // namespace

void fe10_scripts_event_begin(const void* header) { report_event(header, false, 0); }
void fe10_scripts_event_end(const void* header, int result) { report_event(header, true, result); }
} // extern "C"
