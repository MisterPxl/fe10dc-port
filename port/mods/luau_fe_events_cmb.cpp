// fe10.events: host builtins callable from .cmb event scripts (lot E2, docs/port/SCRIPTING.md,
// docs/port/SERVICES.md). `events.register_builtin(name, signature, handler)` puts a "Mod_" name
// into the game's builtin table with a sentinel handle as its function word; the dispatcher
// scriptVmCallNative hands a call of it to fe10_scripts_cmb_call, which runs the handler here.
#include "luau_internal.hpp"
#include "fe_events_cmb_logic.hpp"

#include <cstdio>

namespace fe10::luau {
namespace e2 {
namespace cmb = fe10::fe::cmb;

struct Builtin {
    std::string name, signature;
    Vm* vm = nullptr;
    int ref = 0;           // lua_ref of the handler in vm's state
    bool inserted = false; // in the game's table (its handle is live there)
    bool warned = false;   // a call that could not run was logged once
};
// Every builtin of the session, by handle number. Entries are never removed: a handle the game
// table holds keeps its number for the session (a stopped mod's calls return 0).
std::vector<Builtin> gBuiltins;
unsigned gPending; // registered, not yet in the game's table

bool alive(const Vm* vm) {
    for (auto& v : gVms)
        if (v.get() == vm) return vm->L != nullptr && !vm->mod.failed;
    return false;
}

void warn_once(Builtin& b, const char* why) {
    if (b.warned) return;
    b.warned = true;
    const std::string line = "builtin " + b.name + ": " + why + "; the .cmb call returned 0";
    if (alive(b.vm) && b.vm->log) b.vm->log->write(&b.vm->mod, FE10_LOG_WARN, line.c_str());
    else fprintf(stderr, "fe10: %s\n", line.c_str());
}

const char* insert_error(Fe10Result r) {
    return r == FE10_ERROR ? "the game's builtin table is full or already has this name"
                           : "the game refused the builtin";
}

int l_register_builtin(lua_State* L) {
    Vm* vm = vm_of(L);
    const char* name = check_text(L, 1);
    const char* signature = check_text(L, 2);
    luaL_checktype(L, 3, LUA_TFUNCTION);
    if (std::this_thread::get_id() != gThread) luaL_error(L, "events.register_builtin: not on the game thread");
    if (!cmb::valid_name(name))
        luaL_argerror(L, 1, "a builtin name is \"Mod_\" and 1 to 43 letters, digits or '_'");
    const int argc = cmb::signature_argc(signature);
    if (argc < 0) luaL_argerror(L, 2, "a signature is up to 8 characters 'i' (integer) or 's' (string)");
    for (const Builtin& b : gBuiltins)
        if (cmb::same_key(b.name.c_str(), name))
            luaL_error(L, "events.register_builtin: %s is already registered (%s)", name, b.name.c_str());
    if (gBuiltins.size() >= static_cast<size_t>(cmb::maxBuiltins))
        luaL_error(L, "events.register_builtin: too many builtins (the limit is %d per session)", cmb::maxBuiltins);
    const int id = static_cast<int>(gBuiltins.size());
    bool inserted = false;
    if (fe10_fe_cmb_table_ready()) { // after boot: straight into the game's table
        const Fe10Result r = fe10_fe_cmb_insert(name, argc, cmb::handle(id));
        if (r != FE10_OK) luaL_error(L, "events.register_builtin: %s: %s", name, insert_error(r));
        inserted = true;
    }
    // Never reallocated: a handler may register another builtin while fe10_scripts_cmb_call holds
    // a reference to its own entry.
    gBuiltins.reserve(cmb::maxBuiltins);
    Builtin b;
    b.name = name;
    b.signature = signature;
    b.vm = vm;
    b.ref = lua_ref(L, 3);
    b.inserted = inserted;
    gBuiltins.push_back(std::move(b));
    if (!inserted) ++gPending;
    return 0;
}

// Pushes the handler's arguments; a string argument that is not readable is pushed as nil.
void push_args(lua_State* L, const Builtin& b, const int* args) {
    for (size_t i = 0; i < b.signature.size(); ++i) {
        if (b.signature[i] == 's') {
            const char* s = fe10_fe_cmb_string(args[i]);
            if (s) lua_pushstring(L, s);
            else lua_pushnil(L);
        } else {
            lua_pushnumber(L, args[i]);
        }
    }
}

int run(Builtin& b, const int* args) {
    Vm& vm = *b.vm;
    int result = 0;
    guarded(vm, [&] {
        lua_State* L = vm.L;
        lua_getref(L, b.ref);
        push_args(L, b, args);
        std::string error;
        if (!call(vm, L, static_cast<int>(b.signature.size()), 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, "builtin " + b.name + ": " + error);
            return;
        }
        if (lua_type(L, -1) == LUA_TNUMBER) result = cmb::to_result(lua_tonumber(L, -1));
        else if (lua_type(L, -1) == LUA_TBOOLEAN) result = lua_toboolean(L, -1) ? 1 : 0;
        lua_pop(L, 1);
    });
    return result;
}
} // namespace e2

void install_events_cmb(Vm& vm, lua_State* L) {
    (void)vm;
    add_function(L, "register_builtin", e2::l_register_builtin);
}
} // namespace fe10::luau

using namespace fe10::luau;

extern "C" {
void fe10_scripts_cmb_table(void) {
    if (!e2::gPending || std::this_thread::get_id() != gThread) return;
    for (auto& b : e2::gBuiltins) {
        if (b.inserted) continue;
        b.inserted = true; // tried once: a refused builtin stays out of the table
        --e2::gPending;
        if (!e2::alive(b.vm)) continue;
        const Fe10Result r = fe10_fe_cmb_insert(b.name.c_str(), static_cast<int>(b.signature.size()),
                                                e2::cmb::handle(static_cast<int>(&b - e2::gBuiltins.data())));
        if (r != FE10_OK && b.vm->log)
            b.vm->log->write(&b.vm->mod, FE10_LOG_WARN, ("builtin " + b.name + " not registered: " + e2::insert_error(r)).c_str());
    }
}

int fe10_scripts_cmb_call(unsigned word, int argc, const void* vm, const int* args) {
    if (std::this_thread::get_id() != gThread) return 0;
    const int id = e2::cmb::handle_id(word);
    if (id < 0 || static_cast<size_t>(id) >= e2::gBuiltins.size()) {
        fprintf(stderr, "fe10: .cmb call of an unknown builtin handle %#x returned 0\n", word);
        return 0;
    }
    e2::Builtin& b = e2::gBuiltins[static_cast<size_t>(id)];
    if (argc != static_cast<int>(b.signature.size())) {
        e2::warn_once(b, "argument count differs from the registration");
        return 0;
    }
    if (!fe10_fe_cmb_args(vm, args, argc)) {
        e2::warn_once(b, "arguments outside the VM stack");
        return 0;
    }
    if (!e2::alive(b.vm)) {
        e2::warn_once(b, "its mod has stopped");
        return 0;
    }
    return e2::run(b, args);
}
} // extern "C"
