// Script runtime: one sandboxed Luau VM per script mod (docs/port/SCRIPTING.md).
//
// A mod whose manifest has "runtime": "fe10.luau@1" starts at <active root>/res/main.luau.
// Scripts are untrusted. They get the safe part of the Luau standard library, `require`, and
// the services of fe10/svc.h as modules ("fe10.log", "fe10.host", "fe10.config", "fe10.vfs",
// "fe10.storage", "fe10.data", "fe10.game", "fe10.units", "fe10.map", "fe10.rng", "fe10.battle", "fe10.events"); they reach the port through those service structs only. Each VM has a
// memory cap and every call into it has a time budget.
//
// This file is the only one built with C++ exceptions: the VM raises script errors as
// exceptions, and binding functions here may hold RAII objects while raising one. Nothing is
// thrown out of the fe10_scripts_* entry points, and no VM call that can raise is made from
// inside a service callback (the services are built without exceptions).
#include "fe10/scripts.h"
#ifdef FE10_PRELAUNCH
#include "../editor/host.hpp"
#endif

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

namespace {
using Clock = std::chrono::steady_clock;
using std::chrono::milliseconds;

constexpr size_t memoryLimit = size_t(64) << 20;
constexpr size_t sourceLimit = size_t(4) << 20;
constexpr milliseconds startBudget{5000}, callbackBudget{250};
constexpr size_t maxCallbacks = 64;
constexpr size_t maxWarned = 32;
constexpr double maxInteger = 9007199254740992.0; // 2^53: every integer below is exact in a number

struct Vm {
    Fe10Mod mod;
    lua_State* L = nullptr;
    size_t used = 0; // bytes the VM holds, for the memory cap
    Clock::time_point deadline{};
    bool timed = false, expired = false;
    unsigned ticks = 0;
    std::vector<int> updates, shutdowns, levelups, chapters, turns, phases, talks, forecasts, damages, exps, events; // lua_ref of the callbacks
    std::set<std::string> warned; // on_forecast keys already reported (at most maxWarned, each cut to 64 bytes)
    const Fe10LogService* log = nullptr;
    const Fe10HostService* host = nullptr;
    const Fe10ConfigService* config = nullptr;
    const Fe10VfsService* vfs = nullptr;
    const Fe10StorageService* storage = nullptr;
    const Fe10DataService* data = nullptr;
    const Fe10GameService* game = nullptr;
    const Fe10UnitsService* units = nullptr;
    const Fe10MapService* map = nullptr;
    const Fe10RngService* rng = nullptr;
    const Fe10TextureService* texture = nullptr;
    const Fe10SaveService* save = nullptr;
    const Fe10UiService* ui = nullptr;
    std::vector<int> saveLoads, saveSaves; // fe10.save on_load / on_save callbacks
};

std::vector<std::unique_ptr<Vm>> gVms;
std::thread::id gThread;
unsigned gGameWatchers, gTalkHandlers, gForecastHandlers; // registered on_chapter/on_turn/on_phase and on_talk handlers
unsigned gSaveHandlers; // fe10.save on_load / on_save handlers ever registered
unsigned gLevelupHandlers; // handlers ever registered: 0 keeps fe10_scripts_levelup_gain a single branch
unsigned gDamageHandlers, gExpHandlers; // the same for fe10_scripts_damage and fe10_scripts_exp
unsigned gEventHandlers; // registered on_event handlers
unsigned gFrame;

Vm* vm_of(lua_State* L) { return static_cast<Vm*>(lua_getthreaddata(lua_mainthread(L))); }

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
int l_on_chapter(lua_State* L) { ++gGameWatchers; return add_callback(L, vm_of(L)->chapters); }
int l_on_turn(lua_State* L) { ++gGameWatchers; return add_callback(L, vm_of(L)->turns); }
int l_on_phase(lua_State* L) { ++gGameWatchers; return add_callback(L, vm_of(L)->phases); }
int l_on_talk(lua_State* L) { ++gTalkHandlers; return add_callback(L, vm_of(L)->talks); }
int l_on_event(lua_State* L) { ++gEventHandlers; return add_callback(L, vm_of(L)->events); }
int l_on_forecast(lua_State* L) {
    add_callback(L, vm_of(L)->forecasts);
    ++gForecastHandlers;
    return 0;
}
int l_on_damage(lua_State* L) {
    add_callback(L, vm_of(L)->damages);
    ++gDamageHandlers;
    return 0;
}
int l_on_exp(lua_State* L) {
    add_callback(L, vm_of(L)->exps);
    ++gExpHandlers;
    return 0;
}
int l_on_levelup_gain(lua_State* L) {
    add_callback(L, vm_of(L)->levelups);
    ++gLevelupHandlers;
    return 0;
}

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

/* ---------------------------------------------------------------- fe10.data, fe10.game */
// "person", "job" or "item" as a table number of the data service.
int check_table(lua_State* L, int index) {
    const std::string name = check_text(L, index);
    if (name == "person") return FE10_DATA_PERSON;
    if (name == "job") return FE10_DATA_JOB;
    if (name == "item") return FE10_DATA_ITEM;
    luaL_argerror(L, index, "table must be \"person\", \"job\" or \"item\"");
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

// A tile coordinate argument: an integer in int range, else false (the caller answers nil).
bool tile_arg(lua_State* L, int index, int& out) {
    const double v = luaL_checknumber(L, index);
    if (!(v >= -2147483648.0 && v <= 2147483647.0) || v != std::floor(v)) return false;
    out = static_cast<int>(v);
    return true;
}

int push_number_or_nil(lua_State* L, int value, int none) {
    if (value == none) lua_pushnil(L);
    else lua_pushnumber(L, value);
    return 1;
}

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
    if (vm.data) {
        lua_newtable(L);
        add_function(L, "count", l_data_count);
        add_function(L, "find", l_data_find);
        add_function(L, "get", l_data_get);
        if (FE10_SERVICE_HAS(vm.data, Fe10DataService, set)) add_function(L, "set", l_data_set);
        end_module(L, "fe10.data");
    }
    if (vm.game) {
        lua_newtable(L);
        add_function(L, "state", l_game_state);
        add_function(L, "on_chapter", l_on_chapter);
        add_function(L, "on_turn", l_on_turn);
        add_function(L, "on_phase", l_on_phase);
        end_module(L, "fe10.game");
    }
    if (vm.units) {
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
    if (vm.rng) {
        lua_newtable(L);
        add_function(L, "state", l_rng_state);
        end_module(L, "fe10.rng");
    }
    lua_newtable(L);
    add_function(L, "on_talk", l_on_talk);
    add_function(L, "on_event", l_on_event);
    end_module(L, "fe10.events");
    lua_newtable(L);
    add_function(L, "on_levelup_gain", l_on_levelup_gain);
    add_function(L, "on_forecast", l_on_forecast);
    add_function(L, "on_damage", l_on_damage);
    add_function(L, "on_exp", l_on_exp);
    end_module(L, "fe10.battle");
    if (vm.map) {
        lua_newtable(L);
        add_function(L, "size", l_map_size);
        add_function(L, "terrain", l_map_terrain);
        add_function(L, "unit", l_map_unit);
        end_module(L, "fe10.map");
    }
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

// Runs `body`, which may raise outside a protected call (out of memory while preparing a
// call, for instance). Any exception stops the mod.
template <class Body> void guarded(Vm& vm, Body&& body) {
    try {
        body();
    } catch (const std::exception& error) {
        stop(vm, error.what());
    } catch (...) {
        stop(vm, "unexpected error in the script runtime");
    }
    if (vm.mod.failed) close(vm); // fe10.host fail(), or a service stopped the mod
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

// Runs the callbacks of one list with a number (or text) argument; results are ignored.
template <class Push> void run_with(Vm& vm, const std::vector<int>& callbacks, Push push) {
    for (size_t i = 0; i < callbacks.size() && vm.L && !vm.mod.failed; ++i) {
        lua_getref(vm.L, callbacks[i]);
        push(vm.L);
        std::string error;
        if (!call(vm, vm.L, 1, 0, callbackBudget, error)) fe10::script::fail(vm.mod, error);
    }
}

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

// Pushes {unit = n|nil, <stat> = number ...} for one combatant.
void push_combatant(lua_State* L, void* bu) {
    lua_createtable(L, 0, FE10_FORECAST_FIELDS + 1);
    const int unit = fe10_fe_forecast_unit(bu);
    if (unit > 0) {
        lua_pushnumber(L, unit);
        lua_setfield(L, -2, "unit");
    }
    for (int f = 0; f < FE10_FORECAST_FIELDS; ++f) {
        int value = 0;
        if (!fe10_fe_forecast_get(bu, f, &value)) continue;
        lua_pushnumber(L, value);
        lua_setfield(L, -2, fe10_fe_forecast_name(f));
    }
}

// The returned table of a forecast handler (on top of the stack): applies the known fields.
void apply_forecast(Vm& vm, lua_State* L, void* bus[2]) {
    static const char* const sides[2] = {"attacker", "defender"};
    for (int side = 0; side < 2; ++side) {
        lua_getfield(L, -1, sides[side]);
        if (lua_type(L, -1) == LUA_TTABLE) {
            lua_pushnil(L);
            while (lua_next(L, -2)) {
                int field = -1;
                std::string key = lua_type(L, -2) == LUA_TSTRING ? lua_tostring(L, -2) : "<key>";
                if (lua_type(L, -2) == LUA_TSTRING)
                    for (int f = 0; f < FE10_FORECAST_FIELDS; ++f)
                        if (key == fe10_fe_forecast_name(f)) field = f;
                const bool ok = field >= 0 && lua_type(L, -1) == LUA_TNUMBER &&
                                fe10_fe_forecast_set(bus[side], field, lua_tonumber(L, -1));
                // This set lives outside the VM's memory cap: bound what a script can put in it.
                if (key.size() > 64) key.resize(64);
                if (!ok && vm.log && vm.warned.size() < maxWarned && vm.warned.insert(key).second)
                    vm.log->write(&vm.mod, FE10_LOG_WARN, ("on_forecast: ignored '" + key + "' (unknown field, or not an integer in range)").c_str());
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 1);
    }
}

// One mod's forecast handlers in registration order; a handler's changes count when it returns.
void run_forecast(Vm& vm, void* attacker, void* defender) {
    void* bus[2] = {attacker, defender};
    for (size_t i = 0; i < vm.forecasts.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, vm.forecasts[i]);
        lua_createtable(L, 0, 2);
        push_combatant(L, attacker);
        lua_setfield(L, -2, "attacker");
        push_combatant(L, defender);
        lua_setfield(L, -2, "defender");
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TTABLE) apply_forecast(vm, L, bus);
        lua_pop(L, 1);
    }
}

// Unit number of a Battle BU into field `name` of the table on top (absent when unknown).
void set_bu_unit(lua_State* L, const void* bu, const char* name) {
    const int unit = fe10_fe_forecast_unit(bu);
    if (!unit) return;
    lua_pushnumber(L, unit);
    lua_setfield(L, -2, name);
}

// Runs one mod's handlers of a hook that passes one table and takes back a whole number:
// `push` fills the table, `value` is the running value (each handler sees the previous result),
// a numeric result replaces it (rounded, clamped to lo..hi), nil keeps it.
template <class Push> void run_value_hook(Vm& vm, const std::vector<int>& list, const char* field, int lo, int hi,
                                          int& value, Push push) {
    for (size_t i = 0; i < list.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, list[i]);
        lua_createtable(L, 0, 6);
        push(L);
        lua_pushnumber(L, value);
        lua_setfield(L, -2, field);
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TNUMBER) {
            const double v = lua_tonumber(L, -1);
            if (std::isfinite(v)) value = static_cast<int>(std::fmin(hi, std::fmax(lo, std::floor(v + 0.5))));
        }
        lua_pop(L, 1);
    }
}

// Runs one mod's level-up handlers in registration order; each sees the gain so far.
void run_levelup(Vm& vm, int growth, int blossom, int level, int stat, int& gain) {
    for (size_t i = 0; i < vm.levelups.size() && vm.L && !vm.mod.failed; ++i) {
        lua_State* L = vm.L;
        lua_getref(L, vm.levelups[i]);
        lua_createtable(L, 0, 5);
        const int values[] = {growth, blossom, level, stat, gain};
        const char* const names[] = {"growth", "blossom", "level", "stat", "gain"};
        for (int k = 0; k < 5; ++k) {
            lua_pushnumber(L, values[k]);
            lua_setfield(L, -2, names[k]);
        }
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TNUMBER) {
            const double v = lua_tonumber(L, -1);
            if (std::isfinite(v)) gain = static_cast<int>(std::fmin(3.0, std::fmax(0.0, std::floor(v + 0.5))));
        }
        lua_pop(L, 1);
    }
}

// FE10_SCRIPT_SELFTEST=1: once, calls the host's level-up hook with fixed arguments (the game's
// RNG state is put back after each call) and logs the results.
extern "C" int fe10_levelup_gain(int growth, int blossom, int level, int stat);
extern "C" uint16_t lbl_804CB5D0[3];
void selftest_levelup() {
    static bool done;
    static const char* on = getenv("FE10_SCRIPT_SELFTEST");
    if (done || !on || !*on || *on == '0') return;
    done = true;
    static const int tuples[][4] = {{0, 0, 1, 0}, {150, 0, 5, 1}, {150, 0, 5, 2}, {150, 0, 5, 3}, {150, 0, 5, 5},
                                    {150, 0, 5, 6}, {50, 0, 9, 7}, {50, 1, 9, 7}, {150, 0, 5, 4}, {150, 0, 5, 0}};
    uint16_t saved[3];
    memcpy(saved, lbl_804CB5D0, sizeof saved);
    for (const auto& t : tuples) {
        memcpy(lbl_804CB5D0, saved, sizeof saved);
        const int result = fe10_levelup_gain(t[0], t[1], t[2], t[3]);
        fprintf(stderr, "fe10: script self-test levelup growth=%d blossom=%d level=%d stat=%d -> %d\n", t[0], t[1], t[2],
                t[3], result);
    }
    memcpy(lbl_804CB5D0, saved, sizeof saved);
}
} // namespace

extern "C" {

void fe10_scripts_forecast(void* battle, void* attacker, void* defender) {
    (void)battle;
    if (!gForecastHandlers || std::this_thread::get_id() != gThread) return;
    for (auto& vm : gVms)
        if (vm->L && !vm->forecasts.empty()) guarded(*vm, [&] { run_forecast(*vm, attacker, defender); });
}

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
void fe10_scripts_event_end(const void* header, int result) {
#ifdef FE10_PRELAUNCH
    fe10::editor::host::event_end(header, result);
#endif
    report_event(header, true, result);
}

int fe10_scripts_damage(void* battle, void* attacker, void* defender, int damage, int result) {
    (void)battle;
    if (!gDamageHandlers || std::this_thread::get_id() != gThread) return damage;
    int hp = 0;
    const bool hpKnown = fe10_fe_bu_hp(defender, &hp) != 0;
    for (auto& vm : gVms)
        if (vm->L && !vm->damages.empty())
            guarded(*vm, [&] {
                run_value_hook(*vm, vm->damages, "damage", 0, 127, damage, [&](lua_State* L) {
                    set_bu_unit(L, attacker, "attacker");
                    set_bu_unit(L, defender, "defender");
                    lua_pushboolean(L, result == 0x6F);
                    lua_setfield(L, -2, "crit");
                    if (hpKnown) {
                        lua_pushnumber(L, hp);
                        lua_setfield(L, -2, "defender_hp");
                    }
                });
            });
    return damage;
}

int fe10_scripts_exp(void* unit, void* opponent, int exp) {
    if (!gExpHandlers || std::this_thread::get_id() != gThread) return exp;
    int hp = 1;
    const bool hpKnown = fe10_fe_bu_hp(opponent, &hp) != 0;
    for (auto& vm : gVms)
        if (vm->L && !vm->exps.empty())
            guarded(*vm, [&] {
                run_value_hook(*vm, vm->exps, "exp", 0, 100, exp, [&](lua_State* L) {
                    set_bu_unit(L, unit, "unit");
                    set_bu_unit(L, opponent, "opponent");
                    if (hpKnown) {
                        lua_pushboolean(L, hp <= 0);
                        lua_setfield(L, -2, "killed");
                    }
                });
            });
    return exp;
}

int fe10_scripts_levelup_gain(int growth, int blossom, int level, int stat, int gain) {
    if (!gLevelupHandlers || std::this_thread::get_id() != gThread) return gain;
    for (auto& vm : gVms)
        if (vm->L && !vm->levelups.empty()) guarded(*vm, [&] { run_levelup(*vm, growth, blossom, level, stat, gain); });
    return gain;
}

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

int fe10_scripts_running(void) {
    int count = 0;
    for (const auto& vm : gVms) count += vm->L != nullptr;
    return count;
}

} // extern "C"
