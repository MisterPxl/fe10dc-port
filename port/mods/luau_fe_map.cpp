// fe10.map bindings (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp; pure logic: fe_map_logic.hpp.
#include "luau_internal.hpp"

#include "fe_map_logic.hpp"

namespace fe10::luau {
namespace {
using namespace fe10::fe::maplogic;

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

/* ---- 1.1 ---- */
// A whole-number argument in int range (argument error otherwise).
int int_arg(lua_State* L, int index, const char* what) {
    const double v = luaL_checknumber(L, index);
    if (!(v >= -2147483648.0 && v <= 2147483647.0) || v != std::floor(v)) luaL_argerror(L, index, what);
    return static_cast<int>(v);
}

int l_map_set_terrain(lua_State* L) {
    const int x = int_arg(L, 1, "not a tile"), y = int_arg(L, 2, "not a tile");
    const int id = lua_isnoneornil(L, 3) ? -1 : int_arg(L, 3, "not a terrain id");
    if (id < 0 && !lua_isnoneornil(L, 3)) luaL_argerror(L, 3, "not a terrain id");
    const Fe10Result r = vm_of(L)->map->set_terrain(x, y, id);
    if (r != FE10_OK) raise(L, r, "map.set_terrain");
    return 0;
}

// The w x h part of a 64 x 64 grid as a buffer (x + y * w).
int push_grid(lua_State* L, const uint8_t* grid) {
    int w = 0, h = 0;
    vm_of(L)->map->size(&w, &h);
    if (w < 1 || h < 1) {
        lua_pushnil(L);
        return 1;
    }
    void* out = lua_newbuffer(L, static_cast<size_t>(w) * h);
    grid_to_rows(grid, w, h, static_cast<uint8_t*>(out));
    return 1;
}

int l_map_range(lua_State* L) {
    const double n = luaL_checknumber(L, 1);
    if (!(n >= 1 && n <= 2147483647.0) || n != std::floor(n)) luaL_argerror(L, 1, "not a unit number");
    uint8_t grid[gridCells];
    if (vm_of(L)->map->range(static_cast<int>(n), grid) != FE10_OK) {
        lua_pushnil(L);
        return 1;
    }
    return push_grid(L, grid);
}

int l_map_danger(lua_State* L) {
    const int side = lua_isnoneornil(L, 1) ? 1 : int_arg(L, 1, "not an army");
    uint8_t grid[gridCells];
    const Fe10Result r = vm_of(L)->map->danger(side, grid);
    if (r == FE10_INVALID_ARGUMENT) raise(L, r, "map.danger");
    if (r != FE10_OK) {
        lua_pushnil(L);
        return 1;
    }
    return push_grid(L, grid);
}

int l_map_fog(lua_State* L) { return push_number_or_nil(L, vm_of(L)->map->fog(), -1); }

int l_map_visible(lua_State* L) {
    int x = 0, y = 0;
    const bool ok = tile_arg(L, 1, x) & tile_arg(L, 2, y);
    const int v = ok ? vm_of(L)->map->visible(x, y) : -1;
    if (v < 0) lua_pushnil(L);
    else lua_pushboolean(L, v);
    return 1;
}

int l_map_set_fog(lua_State* L) {
    const Fe10Result r = vm_of(L)->map->set_fog(int_arg(L, 1, "not a fog mode"));
    if (r != FE10_OK) raise(L, r, "map.set_fog");
    return 0;
}

int l_map_objects(lua_State* L) {
    const Fe10MapService* map = vm_of(L)->map;
    const int n = map->object_count();
    lua_createtable(L, n, 0);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        Fe10MapObject o;
        if (map->object(i, &o) != FE10_OK) continue;
        lua_createtable(L, 0, 5);
        lua_pushnumber(L, o.x);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, o.y);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, o.type);
        lua_setfield(L, -2, "type");
        lua_pushnumber(L, o.ext);
        lua_setfield(L, -2, "ext");
        lua_createtable(L, 4, 0);
        for (int j = 0; j < 4; ++j) {
            lua_pushnumber(L, o.data[j]);
            lua_rawseti(L, -2, j + 1);
        }
        lua_setfield(L, -2, "data");
        lua_rawseti(L, -2, ++k);
    }
    return 1;
}

int push_state(lua_State* L, int v) {
    if (v < 0) lua_pushnil(L);
    else lua_pushstring(L, v ? "open" : "closed");
    return 1;
}

int l_map_door(lua_State* L) {
    int x = 0, y = 0;
    const bool ok = tile_arg(L, 1, x) & tile_arg(L, 2, y);
    return push_state(L, ok ? vm_of(L)->map->door(x, y) : -1);
}

int l_map_chest(lua_State* L) {
    int x = 0, y = 0;
    const bool ok = tile_arg(L, 1, x) & tile_arg(L, 2, y);
    return push_state(L, ok ? vm_of(L)->map->chest(x, y) : -1);
}

int l_map_set_door(lua_State* L) {
    const int x = int_arg(L, 1, "not a tile"), y = int_arg(L, 2, "not a tile");
    luaL_checktype(L, 3, LUA_TBOOLEAN);
    const Fe10Result r = vm_of(L)->map->set_door(x, y, lua_toboolean(L, 3));
    if (r != FE10_OK) raise(L, r, "map.set_door");
    return 0;
}

int l_map_set_chest(lua_State* L) {
    const int x = int_arg(L, 1, "not a tile"), y = int_arg(L, 2, "not a tile");
    luaL_checktype(L, 3, LUA_TBOOLEAN);
    const Fe10Result r = vm_of(L)->map->set_chest(x, y, lua_toboolean(L, 3));
    if (r != FE10_OK) raise(L, r, "map.set_chest");
    return 0;
}

void set_text(lua_State* L, const char* field, const char* text) {
    if (!text) return;
    lua_pushstring(L, text);
    lua_setfield(L, -2, field);
}

int l_map_dispos(lua_State* L) {
    const char* group = check_text(L, 1);
    const Fe10MapService* map = vm_of(L)->map;
    const int n = map->dispos(group, -1, nullptr);
    if (n < 0) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, n, 0);
    for (int i = 0; i < n; ++i) {
        Fe10DisposUnit u{};
        if (map->dispos(group, i, &u) != n) break;
        lua_createtable(L, 0, 12);
        const std::pair<const char*, int> numbers[] = {{"serial", u.serial}, {"flags", u.flags}, {"x", u.x},
                                                       {"y", u.y}, {"x_end", u.x_end}, {"y_end", u.y_end},
                                                       {"level", u.level}, {"army", u.army}};
        for (const auto& f : numbers) {
            lua_pushnumber(L, f.second);
            lua_setfield(L, -2, f.first);
        }
        set_text(L, "pid", u.pid);
        set_text(L, "jid", u.jid);
        lua_createtable(L, disposItems, 0);
        int k = 0;
        for (const char* item : u.items) {
            if (!item) continue;
            lua_pushstring(L, item);
            lua_rawseti(L, -2, ++k);
        }
        lua_setfield(L, -2, "items");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

/* ---- on_deploy ---- */
const char deployKey = 0;
unsigned gDeployHandlers;

int l_map_on_deploy(lua_State* L) {
    add_callback(L, hook_list(*vm_of(L), &deployKey));
    ++gDeployHandlers;
    return 0;
}

struct DeployNumber {
    const char* name;
    int Fe10DeployUnit::*field;
    unsigned bit; // 0: read only
};
const DeployNumber deployNumbers[] = {
    {"serial", &Fe10DeployUnit::serial, 0},          {"flags", &Fe10DeployUnit::flags, 0},
    {"army", &Fe10DeployUnit::army, FE10_DEPLOY_ARMY}, {"level", &Fe10DeployUnit::level, FE10_DEPLOY_LEVEL},
    {"x", &Fe10DeployUnit::x, FE10_DEPLOY_X},        {"y", &Fe10DeployUnit::y, FE10_DEPLOY_Y},
    {"x_end", &Fe10DeployUnit::x_end, FE10_DEPLOY_X_END}, {"y_end", &Fe10DeployUnit::y_end, FE10_DEPLOY_Y_END},
    {"gauge", &Fe10DeployUnit::gauge, FE10_DEPLOY_GAUGE}};
const char* const statNames[8] = {"hp", "str", "mag", "skl", "spd", "lck", "def", "res"};

void push_texts(lua_State* L, const char* field, const char* const* texts, int count) {
    lua_createtable(L, count, 0);
    for (int i = 0, k = 0; i < count; ++i) {
        if (!texts[i]) continue;
        lua_pushstring(L, texts[i]);
        lua_rawseti(L, -2, ++k);
    }
    lua_setfield(L, -2, field);
}

void push_deploy(lua_State* L, const Fe10DeployUnit& u) {
    lua_createtable(L, 0, 14);
    for (const DeployNumber& n : deployNumbers) {
        lua_pushnumber(L, u.*n.field);
        lua_setfield(L, -2, n.name);
    }
    set_text(L, "pid", u.pid);
    set_text(L, "jid", u.jid);
    push_texts(L, "items", u.items, 7);
    push_texts(L, "skills", u.skills, 5);
    lua_createtable(L, 0, 8);
    for (int i = 0; i < 8; ++i) {
        lua_pushnumber(L, u.stat_mod[i]);
        lua_setfield(L, -2, statNames[i]);
    }
    lua_setfield(L, -2, "stat_mod");
}

bool whole(lua_State* L, int index, int& out) {
    if (lua_type(L, index) != LUA_TNUMBER) return false;
    const double v = lua_tonumber(L, index);
    if (!(v >= -32768 && v <= 32767) || v != std::floor(v)) return false;
    out = static_cast<int>(v);
    return true;
}

// The list of at most `count` strings on top of the stack, into `out`; `keep` owns the copies.
bool read_texts(lua_State* L, const char** out, int count, std::vector<std::unique_ptr<std::string>>& keep) {
    if (lua_type(L, -1) != LUA_TTABLE || lua_objlen(L, -1) > count) return false;
    const int n = lua_objlen(L, -1);
    for (int i = 0; i < count; ++i) {
        out[i] = nullptr;
        if (i >= n) continue;
        lua_rawgeti(L, -1, i + 1);
        const bool ok = lua_type(L, -1) == LUA_TSTRING;
        if (ok) {
            keep.push_back(std::make_unique<std::string>(lua_tostring(L, -1)));
            out[i] = keep.back()->c_str();
        }
        lua_pop(L, 1);
        if (!ok) return false;
    }
    return true;
}

// Reads the change table on top of the stack over `u`. Returns the refused key, or an empty string.
std::string read_change(lua_State* L, Fe10DeployUnit& u, unsigned& fields, std::vector<std::unique_ptr<std::string>>& keep) {
    const int table = lua_gettop(L);
    lua_pushnil(L);
    while (lua_next(L, table)) {
        const std::string key = lua_type(L, -2) == LUA_TSTRING ? lua_tostring(L, -2) : "?";
        bool ok = false;
        if (key == "pid" || key == "jid") {
            if ((ok = lua_type(L, -1) == LUA_TSTRING)) {
                keep.push_back(std::make_unique<std::string>(lua_tostring(L, -1)));
                (key == "pid" ? u.pid : u.jid) = keep.back()->c_str();
                fields |= key == "pid" ? FE10_DEPLOY_PID : FE10_DEPLOY_JID;
            }
        } else if (key == "items" || key == "skills") {
            ok = key == "items" ? read_texts(L, u.items, 7, keep) : read_texts(L, u.skills, 5, keep);
            fields |= key == "items" ? FE10_DEPLOY_ITEMS : FE10_DEPLOY_SKILLS;
        } else if (key == "stat_mod") {
            ok = lua_type(L, -1) == LUA_TTABLE;
            for (int i = 0; ok && i < 8; ++i) {
                lua_rawgetfield(L, -1, statNames[i]);
                if (!lua_isnil(L, -1)) ok = whole(L, -1, u.stat_mod[i]);
                lua_pop(L, 1);
            }
            fields |= FE10_DEPLOY_STAT_MOD;
        } else {
            for (const DeployNumber& n : deployNumbers)
                if (n.bit && key == n.name) {
                    ok = whole(L, -1, u.*n.field);
                    fields |= n.bit;
                }
        }
        lua_pop(L, 1);
        if (!ok) {
            lua_pop(L, 1);
            return key.substr(0, 48);
        }
    }
    return {};
}

// One mod's handlers: each sees the record the previous one left; a change with a refused field
// is ignored as a whole, with one warning per mod and field.
void run_deploy(Vm& vm, void* rec) {
    const std::vector<int>& list = hook_list(vm, &deployKey);
    for (size_t i = 0; i < list.size() && vm.L && !vm.mod.failed; ++i) {
        Fe10DeployUnit u{};
        if (!fe10_fe_deploy_get(rec, &u)) return;
        lua_State* L = vm.L;
        lua_getref(L, list[i]);
        push_deploy(L, u);
        std::string error;
        if (!call(vm, L, 1, 1, callbackBudget, error)) {
            fe10::script::fail(vm.mod, error);
            return;
        }
        if (lua_type(L, -1) == LUA_TTABLE) {
            unsigned fields = 0;
            std::vector<std::unique_ptr<std::string>> keep;
            std::string bad = read_change(L, u, fields, keep);
            if (bad.empty())
                if (const char* field = fe10_fe_deploy_set(rec, &u, fields)) bad = field;
            if (!bad.empty() && vm.log && vm.warned.size() < maxWarned && vm.warned.insert("deploy " + bad).second)
                vm.log->write(&vm.mod, FE10_LOG_WARN, ("on_deploy: change ignored, bad field '" + bad + "'").c_str());
        }
        lua_pop(L, 1);
    }
}

void deploy(void* rec) {
    for (auto& vm : gVms)
        if (vm->L && !hook_list(*vm, &deployKey).empty()) guarded(*vm, [&] { run_deploy(*vm, rec); });
}
bool deploy_wanted() { return gDeployHandlers && std::this_thread::get_id() == gThread; }
} // namespace

// The fe10.map module, added to the modules table on top of the stack.
void install_map(Vm& vm) {
    if (!vm.map) return;
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "size", l_map_size);
    add_function(L, "terrain", l_map_terrain);
    add_function(L, "unit", l_map_unit);
    // 1.1: every function is guarded by its own field, so an older provider simply lacks it.
    const Fe10MapService* m = vm.map;
    if (FE10_SERVICE_HAS(m, Fe10MapService, set_terrain)) add_function(L, "set_terrain", l_map_set_terrain);
    if (FE10_SERVICE_HAS(m, Fe10MapService, range)) add_function(L, "range", l_map_range);
    if (FE10_SERVICE_HAS(m, Fe10MapService, danger)) add_function(L, "danger", l_map_danger);
    if (FE10_SERVICE_HAS(m, Fe10MapService, fog)) add_function(L, "fog", l_map_fog);
    if (FE10_SERVICE_HAS(m, Fe10MapService, visible)) add_function(L, "visible", l_map_visible);
    if (FE10_SERVICE_HAS(m, Fe10MapService, set_fog)) add_function(L, "set_fog", l_map_set_fog);
    if (FE10_SERVICE_HAS(m, Fe10MapService, object)) add_function(L, "objects", l_map_objects);
    if (FE10_SERVICE_HAS(m, Fe10MapService, door)) add_function(L, "door", l_map_door);
    if (FE10_SERVICE_HAS(m, Fe10MapService, set_door)) add_function(L, "set_door", l_map_set_door);
    if (FE10_SERVICE_HAS(m, Fe10MapService, chest)) add_function(L, "chest", l_map_chest);
    if (FE10_SERVICE_HAS(m, Fe10MapService, set_chest)) add_function(L, "set_chest", l_map_set_chest);
    if (FE10_SERVICE_HAS(m, Fe10MapService, dispos)) add_function(L, "dispos", l_map_dispos);
    add_function(L, "on_deploy", l_map_on_deploy);
    end_module(L, "fe10.map");
}
void run_deploy_hooks(void* rec) {
    if (deploy_wanted()) deploy(rec);
}
} // namespace fe10::luau

extern "C" void fe10_scripts_deploy(void* rec) { fe10::luau::run_deploy_hooks(rec); }
