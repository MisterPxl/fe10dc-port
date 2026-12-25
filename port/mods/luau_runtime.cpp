// Script runtime: one sandboxed Luau VM per script mod (docs/port/SCRIPTING.md).
//
// A mod whose manifest has "runtime": "fe10.luau@1" starts at <active root>/res/main.luau.
// Scripts are untrusted. They get the safe part of the Luau standard library, `require`, and
// the services of fe10/svc.h as modules ("fe10.log", "fe10.host", "fe10.config", "fe10.vfs",
// "fe10.storage", "fe10.data", "fe10.game", "fe10.units", "fe10.map", "fe10.rng", "fe10.battle", "fe10.events"); they reach the port through those service structs only.
// The Fire Emblem domain modules live in luau_fe_<module>.cpp, on the internals of luau_internal.hpp. Each VM has a
// memory cap and every call into it has a time budget.
//
// This file is the only one built with C++ exceptions: the VM raises script errors as
// exceptions, and binding functions here may hold RAII objects while raising one. Nothing is
// thrown out of the fe10_scripts_* entry points, and no VM call that can raise is made from
// inside a service callback (the services are built without exceptions).
#include "fe10/scripts.h"

#include "luau_internal.hpp"
#include "script_mod.hpp"

#include "fe10/mods.h"
#include "fe10/svc_fe.h"

#include "lua.h"
#include "luacode.h"
#include "lualib.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace fe10::luau {
std::vector<std::unique_ptr<Vm>> gVms;
std::thread::id gThread;
unsigned gSaveHandlers; // fe10.save on_load / on_save handlers ever registered
unsigned gFrame;



void* allocate(void* ud, void* ptr, size_t osize, size_t nsize) {
    Vm* vm = static_cast<Vm*>(ud);
    if (nsize == 0) {
        free(ptr);
        vm->used -= osize;
        return nullptr;
    }
    if (nsize > osize && vm->used - osize + nsize > memoryLimit) return nullptr; // the VM raises "not enough memory"
    void* block = realloc(ptr, nsize);
    if (block) vm->used = vm->used - osize + nsize;
    return block;
}

// Runs at the VM's safepoints (loop back-edges, calls). Once the budget of the current call
// is spent it raises on every safepoint, so a pcall inside the script cannot swallow it.
void interrupt(lua_State* L, int gc) {
    if (gc >= 0) return;
    Vm* vm = vm_of(L);
    if (!vm || !vm->timed) return;
    if (!vm->expired) {
        if (++vm->ticks & 0x3FF) return;
        if (Clock::now() < vm->deadline) return;
        vm->expired = true;
    }
    luaL_error(L, "the script ran for too long");
}

std::string error_text(lua_State* L, int status) {
    if (status == LUA_ERRMEM) return "not enough memory (the limit is 64 MiB per mod)";
    if (lua_type(L, -1) == LUA_TSTRING) return lua_tostring(L, -1);
    return std::string("error value of type ") + luaL_typename(L, -1);
}

int traceback(lua_State* L) {
    if (lua_type(L, 1) != LUA_TSTRING) return 1;
    luaL_traceback(L, L, lua_tostring(L, 1), 1);
    return 1;
}

// Calls the function below `nargs` arguments on T's stack, with a time budget. On failure
// the stack is back to where the function was and `error` says why.
bool call(Vm& vm, lua_State* T, int nargs, int nresults, milliseconds budget, std::string& error) {
    const int base = lua_gettop(T) - nargs;
    lua_pushcfunction(T, traceback, "traceback");
    lua_insert(T, base);
    vm.deadline = Clock::now() + budget;
    vm.timed = true;
    vm.expired = false;
    vm.ticks = 0;
    const int status = lua_pcall(T, nargs, nresults, base);
    vm.timed = false;
    if (status != 0) {
        error = error_text(T, status);
        lua_pop(T, 1);
    }
    lua_remove(T, base);
    return status == 0;
}

// Compiles `source` and leaves the chunk function on T's stack. `path` is relative to res/.
bool load_chunk(lua_State* T, const std::string& path, const std::vector<uint8_t>& source, std::string& error) {
    if (source.size() > sourceLimit) {
        error = path + " is larger than 4 MiB";
        return false;
    }
    size_t size = 0;
    char* bytecode = luau_compile(reinterpret_cast<const char*>(source.data()), source.size(), nullptr, &size);
    if (!bytecode) {
        error = "out of memory while compiling " + path;
        return false;
    }
    // "@path": error messages and require() see the path below res/. A compile error is
    // carried inside the bytecode and reported by luau_load.
    const int status = luau_load(T, ("@" + path).c_str(), bytecode, size, 0);
    free(bytecode);
    if (status != 0) {
        error = error_text(T, status);
        lua_pop(T, 1);
        return false;
    }
    return true;
}

void collect(void* user, const uint8_t* data, size_t size) {
    static_cast<std::vector<uint8_t>*>(user)->assign(data, data + size);
}

void push_buffer(lua_State* L, const std::vector<uint8_t>& data) {
    void* out = lua_newbuffer(L, data.size());
    if (!data.empty()) memcpy(out, data.data(), data.size());
}

// A buffer or a string argument as bytes.
const uint8_t* check_bytes(lua_State* L, int index, size_t& size) {
    if (lua_isbuffer(L, index)) return static_cast<const uint8_t*>(lua_tobuffer(L, index, &size));
    if (lua_type(L, index) == LUA_TSTRING) return reinterpret_cast<const uint8_t*>(lua_tolstring(L, index, &size));
    luaL_typeerror(L, index, "buffer or string");
}

// A string argument without embedded NUL bytes (the services take C strings).
const char* check_text(lua_State* L, int index) {
    size_t size = 0;
    const char* text = luaL_checklstring(L, index, &size);
    if (strlen(text) != size) luaL_argerror(L, index, "the string contains a NUL byte");
    return text;
}

[[noreturn]] void raise(lua_State* L, Fe10Result result, const char* what) {
    const char* reason = result == FE10_INVALID_ARGUMENT ? "invalid name, path, type or size"
                         : result == FE10_NOT_FOUND      ? "not found"
                         : result == FE10_UNAVAILABLE    ? "not available for this mod"
                                                         : "the operation failed";
    luaL_error(L, "%s: %s", what, reason);
}

/* ---------------------------------------------------------------- fe10.log, print */
int l_log(lua_State* L) {
    Vm* vm = vm_of(L);
    vm->log->write(&vm->mod, static_cast<int>(lua_tointeger(L, lua_upvalueindex(1))), luaL_checkstring(L, 1));
    return 0;
}

int l_print(lua_State* L) {
    Vm* vm = vm_of(L);
    std::string line;
    for (int i = 1, n = lua_gettop(L); i <= n; ++i) {
        size_t size = 0;
        const char* text = luaL_tolstring(L, i, &size);
        if (i > 1) line += '\t';
        line.append(text, size);
        lua_pop(L, 1);
    }
    if (vm->log) vm->log->write(&vm->mod, FE10_LOG_INFO, line.c_str());
    return 0;
}

/* ---------------------------------------------------------------- fe10.host */
int add_callback(lua_State* L, std::vector<int>& list) {
    luaL_checktype(L, 1, LUA_TFUNCTION);
    if (list.size() >= maxCallbacks) luaL_error(L, "too many callbacks (the limit is %d)", static_cast<int>(maxCallbacks));
    list.push_back(lua_ref(L, 1));
    return 0;
}
int l_on_update(lua_State* L) { return add_callback(L, vm_of(L)->updates); }
int l_on_shutdown(lua_State* L) { return add_callback(L, vm_of(L)->shutdowns); }


int l_fail(lua_State* L) {
    Vm* vm = vm_of(L);
    const std::string message = luaL_optstring(L, 1, "the mod stopped itself");
    vm->host->fail(&vm->mod, message.c_str());
    luaL_error(L, "%s", message.c_str());
}

/* ---------------------------------------------------------------- fe10.config */
int config_type(lua_State* L, const char* name) {
    static const char* const names[] = {"bool", "int", "float", "string"};
    for (int type = 0; type < 4; ++type)
        if (!strcmp(name, names[type])) return type;
    luaL_error(L, "config: unknown type '%s' (bool, int, float or string)", name);
}

// The Luau value at `index` as a config value of `type`.
Fe10ConfigValue config_value(lua_State* L, int index, int type) {
    Fe10ConfigValue value{};
    value.type = type;
    switch (type) {
    case FE10_CONFIG_BOOL:
        luaL_checktype(L, index, LUA_TBOOLEAN);
        value.boolean = lua_toboolean(L, index);
        break;
    case FE10_CONFIG_INT: {
        luaL_checktype(L, index, LUA_TNUMBER);
        const double number = lua_tonumber(L, index);
        if (!(std::fabs(number) <= maxInteger) || number != std::floor(number))
            luaL_error(L, "config: an int setting needs a whole number");
        value.integer = static_cast<int64_t>(number);
        break;
    }
    case FE10_CONFIG_FLOAT:
        luaL_checktype(L, index, LUA_TNUMBER);
        value.number = lua_tonumber(L, index);
        break;
    default:
        luaL_checktype(L, index, LUA_TSTRING);
        value.string = check_text(L, index);
        break;
    }
    return value;
}

int push_config(lua_State* L, const Fe10ConfigValue& value) {
    switch (value.type) {
    case FE10_CONFIG_BOOL: lua_pushboolean(L, value.boolean); break;
    case FE10_CONFIG_INT: lua_pushnumber(L, static_cast<double>(value.integer)); break;
    case FE10_CONFIG_FLOAT: lua_pushnumber(L, value.number); break;
    default: lua_pushstring(L, value.string ? value.string : ""); break;
    }
    return 1;
}

// config.declare({name = "speed", type = "int", default = 3}) -> the current value
int l_config_declare(lua_State* L) {
    Vm* vm = vm_of(L);
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_getfield(L, 1, "name");
    lua_getfield(L, 1, "type");
    lua_getfield(L, 1, "default");
    if (lua_type(L, 2) != LUA_TSTRING || lua_type(L, 3) != LUA_TSTRING)
        luaL_error(L, "config.declare: 'name' and 'type' must be strings");
    const std::string name = check_text(L, 2);
    const int type = config_type(L, lua_tostring(L, 3));
    Fe10ConfigValue fallback{};
    fallback.type = type;
    fallback.string = "";
    if (!lua_isnil(L, 4)) fallback = config_value(L, 4, type);
    Fe10Result result = vm->config->declare(&vm->mod, name.c_str(), &fallback);
    if (result != FE10_OK) raise(L, result, "config.declare");
    Fe10ConfigValue value{};
    result = vm->config->get(&vm->mod, name.c_str(), &value);
    if (result != FE10_OK) raise(L, result, "config.declare");
    return push_config(L, value);
}

int l_config_get(lua_State* L) {
    Vm* vm = vm_of(L);
    Fe10ConfigValue value{};
    const Fe10Result result = vm->config->get(&vm->mod, check_text(L, 1), &value);
    if (result != FE10_OK) raise(L, result, "config.get");
    return push_config(L, value);
}

int l_config_set(lua_State* L) {
    Vm* vm = vm_of(L);
    const std::string name = check_text(L, 1);
    Fe10ConfigValue current{};
    Fe10Result result = vm->config->get(&vm->mod, name.c_str(), &current);
    if (result != FE10_OK) raise(L, result, "config.set");
    const Fe10ConfigValue value = config_value(L, 2, current.type);
    result = vm->config->set(&vm->mod, name.c_str(), &value);
    if (result != FE10_OK) raise(L, result, "config.set");
    return 0;
}

/* ---------------------------------------------------------------- fe10.vfs */
int l_vfs_exists(lua_State* L) {
    Vm* vm = vm_of(L);
    lua_pushboolean(L, vm->vfs->exists(&vm->mod, check_text(L, 1)));
    return 1;
}

// A read that yields a buffer, or nil when the file does not exist.
int finish_read(lua_State* L, Fe10Result result, const std::vector<uint8_t>& data, const char* what) {
    if (result == FE10_NOT_FOUND) {
        lua_pushnil(L);
        return 1;
    }
    if (result != FE10_OK) raise(L, result, what);
    push_buffer(L, data);
    return 1;
}

int l_vfs_read(lua_State* L) {
    Vm* vm = vm_of(L);
    const int original = static_cast<int>(lua_tointeger(L, lua_upvalueindex(1)));
    std::vector<uint8_t> data;
    const Fe10Result result = vm->vfs->read(&vm->mod, check_text(L, 1), original, collect, &data);
    return finish_read(L, result, data, original ? "vfs.read_original" : "vfs.read");
}

int l_vfs_add_buffer(lua_State* L) {
    Vm* vm = vm_of(L);
    const char* path = check_text(L, 1);
    size_t size = 0;
    const uint8_t* data = check_bytes(L, 2, size);
    const Fe10Result result = vm->vfs->add_buffer(&vm->mod, path, data, size);
    if (result != FE10_OK) raise(L, result, "vfs.add_buffer");
    return 0;
}

int l_vfs_remove_buffer(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->vfs->remove_buffer(&vm->mod, check_text(L, 1));
    if (result != FE10_OK && result != FE10_NOT_FOUND) raise(L, result, "vfs.remove_buffer");
    lua_pushboolean(L, result == FE10_OK);
    return 1;
}

int l_vfs_resource(lua_State* L) {
    Vm* vm = vm_of(L);
    std::vector<uint8_t> data;
    const Fe10Result result = vm->vfs->read_resource(&vm->mod, check_text(L, 1), collect, &data);
    return finish_read(L, result, data, "vfs.resource");
}

/* ---------------------------------------------------------------- fe10.texture */
int l_texture_replace(lua_State* L) {
    Vm* vm = vm_of(L);
    const char* name = check_text(L, 1);
    size_t size = 0;
    const uint8_t* data = check_bytes(L, 2, size);
    const Fe10Result result = vm->texture->replace(&vm->mod, name, data, size);
    if (result != FE10_OK) raise(L, result, "texture.replace");
    return 0;
}

int l_texture_remove(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->texture->remove(&vm->mod, check_text(L, 1));
    if (result != FE10_OK && result != FE10_NOT_FOUND) raise(L, result, "texture.remove");
    lua_pushboolean(L, result == FE10_OK);
    return 1;
}

int l_texture_clear(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->texture->clear(&vm->mod);
    if (result != FE10_OK) raise(L, result, "texture.clear");
    return 0;
}

/* ---------------------------------------------------------------- fe10.save */
void push_slot(lua_State* L, const Fe10SaveSlot& slot) {
    lua_createtable(L, 0, 2);
    lua_pushstring(L, slot.kind == FE10_SAVE_SUSPEND ? "suspend" : "save");
    lua_setfield(L, -2, "kind");
    lua_pushnumber(L, slot.index);
    lua_setfield(L, -2, "slot");
}

int l_save_current(lua_State* L) {
    Vm* vm = vm_of(L);
    Fe10SaveSlot slot{};
    const Fe10Result result = vm->save->current(&vm->mod, &slot);
    if (result == FE10_NOT_FOUND) {
        lua_pushnil(L);
        return 1;
    }
    if (result != FE10_OK) raise(L, result, "save.current");
    push_slot(L, slot);
    return 1;
}

int l_save_get(lua_State* L) {
    Vm* vm = vm_of(L);
    std::vector<uint8_t> data;
    const Fe10Result result = vm->save->get(&vm->mod, check_text(L, 1), collect, &data);
    return finish_read(L, result, data, "save.get");
}

int l_save_set(lua_State* L) {
    Vm* vm = vm_of(L);
    const char* name = check_text(L, 1);
    size_t size = 0;
    const uint8_t* data = check_bytes(L, 2, size);
    const Fe10Result result = vm->save->set(&vm->mod, name, data, size);
    if (result != FE10_OK) raise(L, result, "save.set");
    return 0;
}

int l_save_remove(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->save->remove(&vm->mod, check_text(L, 1));
    if (result != FE10_OK && result != FE10_NOT_FOUND) raise(L, result, "save.remove");
    lua_pushboolean(L, result == FE10_OK);
    return 1;
}

int l_save_clear(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->save->clear(&vm->mod);
    if (result != FE10_OK) raise(L, result, "save.clear");
    return 0;
}

int l_save_on_load(lua_State* L) { ++gSaveHandlers; return add_callback(L, vm_of(L)->saveLoads); }
int l_save_on_save(lua_State* L) { ++gSaveHandlers; return add_callback(L, vm_of(L)->saveSaves); }

/* ---------------------------------------------------------------- fe10.ui */
int l_ui_set_status(lua_State* L) {
    Vm* vm = vm_of(L);
    const char* key = check_text(L, 1);
    const Fe10Result result = vm->ui->set_status(&vm->mod, key, check_text(L, 2));
    if (result != FE10_OK) raise(L, result, "ui.set_status");
    return 0;
}

int l_ui_clear_status(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->ui->clear_status(&vm->mod, check_text(L, 1));
    if (result != FE10_OK && result != FE10_NOT_FOUND) raise(L, result, "ui.clear_status");
    lua_pushboolean(L, result == FE10_OK);
    return 1;
}

/* ---------------------------------------------------------------- fe10.storage */
int l_storage_read(lua_State* L) {
    Vm* vm = vm_of(L);
    std::vector<uint8_t> data;
    const Fe10Result result = vm->storage->read(&vm->mod, check_text(L, 1), collect, &data);
    return finish_read(L, result, data, "storage.read");
}

int l_storage_write(lua_State* L) {
    Vm* vm = vm_of(L);
    const char* name = check_text(L, 1);
    size_t size = 0;
    const uint8_t* data = check_bytes(L, 2, size);
    const Fe10Result result = vm->storage->write(&vm->mod, name, data, size);
    if (result != FE10_OK) raise(L, result, "storage.write");
    return 0;
}

int l_storage_remove(lua_State* L) {
    Vm* vm = vm_of(L);
    const Fe10Result result = vm->storage->remove(&vm->mod, check_text(L, 1));
    if (result != FE10_OK && result != FE10_NOT_FOUND) raise(L, result, "storage.remove");
    lua_pushboolean(L, result == FE10_OK);
    return 1;
}

/* ---------------------------------------------------------------- require */
const char loadingMark = 0; // its address marks a module that is being loaded (cycle)

// "./x" or "../x" relative to the folder of the requiring file, as a path below res/ without
// extension. False when it does not start with ./ or ../ or leaves res/.
bool module_path(const std::string& from, const std::string& name, std::string& out) {
    if (name.rfind("./", 0) != 0 && name.rfind("../", 0) != 0) return false;
    std::vector<std::string> parts;
    const auto add = [&](const std::string& path, bool dropLast) {
        size_t start = 0;
        std::vector<std::string> own;
        while (start <= path.size()) {
            size_t end = path.find('/', start);
            if (end == std::string::npos) end = path.size();
            own.push_back(path.substr(start, end - start));
            start = end + 1;
        }
        if (dropLast && !own.empty()) own.pop_back();
        for (auto& part : own) {
            if (part.empty() || part == ".") continue;
            if (part == "..") {
                if (parts.empty()) return false;
                parts.pop_back();
            } else {
                parts.push_back(std::move(part));
            }
        }
        return true;
    };
    if (!add(from, true) || !add(name, false) || parts.empty()) return false;
    out.clear();
    for (const auto& part : parts) out += (out.empty() ? "" : "/") + part;
    return true;
}

int l_require(lua_State* L) {
    Vm* vm = vm_of(L);
    const std::string name = check_text(L, 1);
    if (name.rfind("fe10.", 0) == 0) {
        lua_getfield(L, LUA_REGISTRYINDEX, "fe10.modules");
        lua_getfield(L, -1, name.c_str());
        if (lua_isnil(L, -1)) luaL_error(L, "require: this version of the port has no module '%s'", name.c_str());
        return 1;
    }
    // The requiring file, from its chunk name ("@" + path below res/).
    lua_Debug caller{};
    std::string from;
    if (lua_getinfo(L, 1, "s", &caller) && caller.source && caller.source[0] == '@') from = caller.source + 1;
    std::string base;
    if (!module_path(from, name, base))
        luaL_error(L, "require: '%s' must start with ./ or ../ and stay inside the mod's res folder", name.c_str());

    lua_getfield(L, LUA_REGISTRYINDEX, "fe10.loaded");
    const int loaded = lua_gettop(L);
    std::string path;
    std::vector<uint8_t> source;
    for (const char* suffix : {".luau", "/init.luau"}) {
        path = base + suffix;
        lua_getfield(L, loaded, path.c_str());
        if (lua_islightuserdata(L, -1) && lua_tolightuserdata(L, -1) == &loadingMark)
            luaL_error(L, "require: '%s' requires itself through other modules", path.c_str());
        if (!lua_isnil(L, -1)) return 1;
        lua_pop(L, 1);
        const Fe10Result result = vm->vfs ? vm->vfs->read_resource(&vm->mod, path.c_str(), collect, &source) : FE10_NOT_FOUND;
        if (result == FE10_OK) break;
        if (result != FE10_NOT_FOUND) raise(L, result, "require");
        path.clear();
    }
    if (path.empty()) luaL_error(L, "require: no res/%s.luau or res/%s/init.luau in this mod", base.c_str(), base.c_str());

    // Run the module on a thread of its own, with its own sandboxed globals. The thread stays
    // on this stack until the function returns, which keeps it alive.
    lua_State* T = lua_newthread(L);
    luaL_sandboxthread(T);
    std::string error;
    if (!load_chunk(T, path, source, error)) luaL_error(L, "%s", error.c_str());
    lua_pushlightuserdata(L, const_cast<char*>(&loadingMark));
    lua_setfield(L, loaded, path.c_str());
    const int status = lua_resume(T, L, 0);
    if (status != 0 || lua_gettop(T) != 1 || lua_isnil(T, -1)) {
        error = status == LUA_YIELD ? "a module cannot yield"
                : status != 0       ? error_text(T, status)
                                    : "the module must return exactly one value";
        lua_pushnil(L);
        lua_setfield(L, loaded, path.c_str());
        luaL_error(L, "require '%s': %s", path.c_str(), error.c_str());
    }
    lua_xmove(T, L, 1);
    lua_pushvalue(L, -1);
    lua_setfield(L, loaded, path.c_str());
    return 1;
}

/* ---------------------------------------------------------------- VM setup */
void add_function(lua_State* L, const char* name, lua_CFunction function) {
    lua_pushcfunction(L, function, name);
    lua_setfield(L, -2, name);
}

void add_function(lua_State* L, const char* name, lua_CFunction function, int upvalue) {
    lua_pushinteger(L, upvalue);
    lua_pushcclosure(L, function, name, 1);
    lua_setfield(L, -2, name);
}

void add_string(lua_State* L, const char* name, const char* value) {
    lua_pushstring(L, value);
    lua_setfield(L, -2, name);
}

// Stores the table on top of the stack as module `name`, read-only, and pops it.
void end_module(lua_State* L, const char* name) {
    lua_setreadonly(L, -1, 1);
    lua_setfield(L, -2, name);
}

// Leaves nothing on the stack. Each service becomes a module only when this build has it.
void install_modules(Vm& vm) {
    lua_State* L = vm.L;
    lua_newtable(L);
    if (vm.log) {
        lua_newtable(L);
        add_function(L, "debug", l_log, FE10_LOG_DEBUG);
        add_function(L, "info", l_log, FE10_LOG_INFO);
        add_function(L, "warn", l_log, FE10_LOG_WARN);
        add_function(L, "error", l_log, FE10_LOG_ERROR);
        end_module(L, "fe10.log");
    }
    if (vm.host) {
        lua_newtable(L);
        add_string(L, "port_version", vm.host->port_version());
        add_string(L, "mod_folder", vm.host->mod_folder(&vm.mod));
        add_string(L, "mod_id", vm.host->mod_id(&vm.mod));
        add_string(L, "mod_name", vm.host->mod_name(&vm.mod));
        add_string(L, "mod_version", vm.host->mod_version(&vm.mod));
        add_function(L, "on_update", l_on_update);
        add_function(L, "on_shutdown", l_on_shutdown);
        add_function(L, "fail", l_fail);
        end_module(L, "fe10.host");
    }
    if (vm.config) {
        lua_newtable(L);
        add_function(L, "declare", l_config_declare);
        add_function(L, "get", l_config_get);
        add_function(L, "set", l_config_set);
        end_module(L, "fe10.config");
    }
    if (vm.vfs) {
        lua_newtable(L);
        add_function(L, "exists", l_vfs_exists);
        add_function(L, "read", l_vfs_read, 0);
        add_function(L, "read_original", l_vfs_read, 1);
        add_function(L, "add_buffer", l_vfs_add_buffer);
        add_function(L, "remove_buffer", l_vfs_remove_buffer);
        add_function(L, "resource", l_vfs_resource);
        end_module(L, "fe10.vfs");
    }
    if (vm.storage) {
        lua_newtable(L);
        add_function(L, "read", l_storage_read);
        add_function(L, "write", l_storage_write);
        add_function(L, "remove", l_storage_remove);
        end_module(L, "fe10.storage");
    }
    if (vm.texture) {
        lua_newtable(L);
        add_function(L, "replace", l_texture_replace);
        add_function(L, "remove", l_texture_remove);
        add_function(L, "clear", l_texture_clear);
        end_module(L, "fe10.texture");
    }
    if (vm.save) {
        lua_newtable(L);
        add_function(L, "current", l_save_current);
        add_function(L, "get", l_save_get);
        add_function(L, "set", l_save_set);
        add_function(L, "remove", l_save_remove);
        add_function(L, "clear", l_save_clear);
        add_function(L, "on_load", l_save_on_load);
        add_function(L, "on_save", l_save_on_save);
        end_module(L, "fe10.save");
    }
    if (vm.ui) {
        lua_newtable(L);
        add_function(L, "set_status", l_ui_set_status);
        add_function(L, "clear_status", l_ui_clear_status);
        end_module(L, "fe10.ui");
    }
    install_data(vm);
    install_game(vm);
    install_units(vm);
    install_rng(vm);
    install_events(vm);
    install_battle(vm);
    install_map(vm);
    lua_setfield(L, LUA_REGISTRYINDEX, "fe10.modules");
    lua_newtable(L);
    lua_setfield(L, LUA_REGISTRYINDEX, "fe10.loaded");
}

template <class Service> const Service* service(const char* id) {
    return reinterpret_cast<const Service*>(fe10_service_find(id, 1, 0));
}

void close(Vm& vm) {
    if (!vm.L) return;
    vm.timed = false;
    lua_close(vm.L);
    vm.L = nullptr;
    vm.updates.clear();
    vm.shutdowns.clear();
    vm.levelups.clear();
    vm.chapters.clear();
    vm.turns.clear();
    vm.phases.clear();
    vm.talks.clear();
    vm.forecasts.clear();
    vm.damages.clear();
    vm.exps.clear();
    vm.events.clear();
    vm.saveLoads.clear();
    vm.saveSaves.clear();
}

// Stops the mod and frees its VM. Only called between calls into the VM.
void stop(Vm& vm, const std::string& message) {
    fe10::script::fail(vm.mod, message);
    close(vm);
}


void start(Vm& vm) {
    vm.log = service<Fe10LogService>(FE10_LOG_SERVICE);
    vm.host = service<Fe10HostService>(FE10_HOST_SERVICE);
    vm.config = service<Fe10ConfigService>(FE10_CONFIG_SERVICE);
    vm.vfs = service<Fe10VfsService>(FE10_VFS_SERVICE);
    vm.storage = service<Fe10StorageService>(FE10_STORAGE_SERVICE);
    vm.data = service<Fe10DataService>(FE10_DATA_SERVICE);
    vm.game = service<Fe10GameService>(FE10_GAME_SERVICE);
    vm.units = service<Fe10UnitsService>(FE10_UNITS_SERVICE);
    vm.map = service<Fe10MapService>(FE10_MAP_SERVICE);
    vm.rng = service<Fe10RngService>(FE10_RNG_SERVICE);
    vm.texture = service<Fe10TextureService>(FE10_TEXTURE_SERVICE);
    vm.save = service<Fe10SaveService>(FE10_SAVE_SERVICE);
    vm.ui = service<Fe10UiService>(FE10_UI_SERVICE);
    if (!vm.vfs) {
        stop(vm, "the file service is missing");
        return;
    }
    std::vector<uint8_t> source;
    const Fe10Result found = vm.vfs->read_resource(&vm.mod, "main.luau", collect, &source);
    if (found != FE10_OK) {
        stop(vm, found == FE10_NOT_FOUND ? "the mod has no res/main.luau" : "res/main.luau cannot be read");
        return;
    }
    vm.L = lua_newstate(allocate, &vm);
    if (!vm.L) {
        stop(vm, "the script VM cannot be created");
        return;
    }
    guarded(vm, [&] {
        lua_State* L = vm.L;
        lua_setthreaddata(L, &vm);
        lua_callbacks(L)->interrupt = interrupt;
        luaL_openlibs(L);
        // getfenv/setfenv reach the globals of other functions on the call stack.
        for (const char* name : {"getfenv", "setfenv"}) {
            lua_pushnil(L);
            lua_setglobal(L, name);
        }
        lua_pushcfunction(L, l_print, "print");
        lua_setglobal(L, "print");
        lua_pushcfunction(L, l_require, "require");
        lua_setglobal(L, "require");
        install_modules(vm);
        luaL_sandbox(L); // from here the globals and the standard library are read-only

        lua_State* T = lua_newthread(L); // stays on L's stack: main.luau's own globals
        luaL_sandboxthread(T);
        std::string error;
        if (!load_chunk(T, "main.luau", source, error) || !call(vm, T, 0, 0, startBudget, error))
            fe10::script::fail(vm.mod, error);
    });
}

void run_callbacks(Vm& vm, const std::vector<int>& callbacks) {
    // By index: a callback may register another one, which grows the list.
    for (size_t i = 0; i < callbacks.size() && vm.L && !vm.mod.failed; ++i) {
        lua_getref(vm.L, callbacks[i]);
        std::string error;
        if (!call(vm, vm.L, 0, 0, callbackBudget, error)) fe10::script::fail(vm.mod, error);
    }
}



// fe10.save events (the game loaded or wrote a slot, on its save thread): delivered here, on
// the game thread, at the next frame. {kind, slot} for on_load; also new_playthrough for on_save.
void poll_saves() {
    for (auto& vm : gVms) {
        if (!vm->L || !vm->save || (vm->saveLoads.empty() && vm->saveSaves.empty())) continue;
        Fe10SaveEvent ev{};
        for (int n = 0; n < 16 && vm->L && vm->save->next_event(&vm->mod, &ev) == FE10_OK; ++n) {
            const std::vector<int>& list = ev.type == FE10_SAVE_EVENT_LOAD ? vm->saveLoads : vm->saveSaves;
            if (list.empty()) continue;
            guarded(*vm, [&] {
                run_with(*vm, list, [&](lua_State* L) {
                    push_slot(L, ev.slot);
                    if (ev.type == FE10_SAVE_EVENT_SAVE) {
                        lua_pushboolean(L, ev.newPlaythrough);
                        lua_setfield(L, -2, "new_playthrough");
                    }
                });
            });
        }
    }
}


} // namespace fe10::luau

using namespace fe10::luau;

extern "C" {

void fe10_scripts_init(void) {
    static bool done;
    if (done || fe10_session_mods_disabled()) return;
    done = true;
    gThread = std::this_thread::get_id();
    fe10_services_init();
    fe10_fe_services_init();
    const std::string directory = fe10_mods_dir();
    auto mods = fe10::mods::discover(directory);
    fe10::mods::order_by_priority(mods, fe10::mods::read_order(), true);
    // Lowest priority first, as the mod files: a later buffer on the same path wins.
    for (auto mod = mods.rbegin(); mod != mods.rend(); ++mod) {
        if (!fe10::mods::enabled(*mod) || !fe10::mods::script_runtime(mod->runtime)) continue;
        auto vm = std::make_unique<Vm>();
        vm->mod.root = fe10::mods::active_root(directory, *mod, fe10::mods::selected_variant(*mod));
        vm->mod.manifest = std::move(*mod);
        Vm& started = *vm;
        fe10::script::declare_manifest_settings(started.mod);
        gVms.push_back(std::move(vm));
        start(started);
        fprintf(stderr, "fe10: script mod '%s' %s\n", started.mod.manifest.id.c_str(),
                started.mod.failed ? "failed to start" : "started");
    }
    fe10::script::flush_settings();
}

void fe10_scripts_frame(void) {
    if (std::this_thread::get_id() == gThread) selftest_levelup();
    if (gVms.empty() || std::this_thread::get_id() != gThread) return;
    if (gGameWatchers) poll_game();
    if (gSaveHandlers) poll_saves();
    poll_sides();
    for (auto& vm : gVms)
        if (vm->L) guarded(*vm, [&] { run_callbacks(*vm, vm->updates); });
    if (++gFrame % 120 == 0) fe10::script::flush_settings();
}

void fe10_scripts_shutdown(int parked) {
    // Without `parked` the game thread may be inside a VM: leave the VMs alone.
    if (parked) {
        for (auto vm = gVms.rbegin(); vm != gVms.rend(); ++vm) {
            if ((*vm)->L) guarded(**vm, [&] { run_callbacks(**vm, (*vm)->shutdowns); });
            fe10::script::release((*vm)->mod);
            close(**vm);
        }
        gVms.clear();
    }
    fe10::script::flush_settings();
}

const char* fe10_scripts_failure(void) {
    for (const auto& vm : gVms)
        if (vm->mod.failed) return vm->mod.error.c_str();
    return nullptr;
}

int fe10_scripts_running(void) {
    int count = 0;
    for (const auto& vm : gVms) count += vm->L != nullptr;
    return count;
}

} // extern "C"

