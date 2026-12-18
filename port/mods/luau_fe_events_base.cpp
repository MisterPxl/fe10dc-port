// fe10.events: messages, and the base, preparations and shop screens (lot E3,
// docs/port/SCRIPTING.md "Messages, base, preparations and shops"). Service side:
// fe_events_base.cpp; pure rules: fe_events_base_logic.hpp.
#include "luau_internal.hpp"
#include "fe10/scripts.h"
#include "fe_events_base_logic.hpp"

#include <cctype>
#include <cstdio>

extern "C" uint8_t lbl_803CAB38[]; // GameData: +0x10 chapter id

namespace fe10::luau {
namespace e3 {
namespace eb = fe10::fe::events_base;
unsigned gScreenHandlers; // handlers ever registered (one branch when 0)
const char kBase = 0, kPrep = 0, kShop = 0; // hook_list keys
std::string gShopLabel;                     // label of the shop that is open

int l_on_base(lua_State* L) { ++gScreenHandlers; return add_callback(L, hook_list(*vm_of(L), &kBase)); }
int l_on_preparations(lua_State* L) { ++gScreenHandlers; return add_callback(L, hook_list(*vm_of(L), &kPrep)); }
int l_on_shop(lua_State* L) { ++gScreenHandlers; return add_callback(L, hook_list(*vm_of(L), &kShop)); }

int l_message(lua_State* L) {
    const char* text = fe10_fe_message(check_text(L, 1));
    if (text) lua_pushstring(L, text);
    else lua_pushnil(L);
    return 1;
}

int l_set_message(lua_State* L) {
    const Fe10Result result = fe10_fe_set_message(check_text(L, 1), check_text(L, 2));
    if (result == FE10_NOT_FOUND) {
        lua_pushboolean(L, false);
        return 1;
    }
    if (result != FE10_OK) raise(L, result, "events.set_message");
    lua_pushboolean(L, true);
    return 1;
}

void collect(void* user, const uint8_t* data, size_t size) {
    static_cast<std::vector<uint8_t>*>(user)->assign(data, data + size);
}

// "Mess/<name>.m", any letter case, no directory below Mess.
bool message_path(const std::string& p) {
    if (p.size() < 8 || p.size() > 64) return false;
    std::string l;
    for (char c : p) l += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (l.compare(0, 5, "mess/") || l.compare(l.size() - 2, 2, ".m")) return false;
    for (size_t i = 5; i < l.size(); ++i)
        if (!(std::isalnum(static_cast<unsigned char>(l[i])) || l[i] == '_' || l[i] == '.')) return false;
    return l.find("..") == std::string::npos;
}

int l_patch_messages(lua_State* L) {
    Vm* vm = vm_of(L);
    const std::string path = check_text(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    if (!message_path(path)) luaL_argerror(L, 1, "not a Mess/*.m path");
    std::map<std::string, std::string> changes;
    lua_pushnil(L);
    while (lua_next(L, 2)) {
        if (lua_type(L, -2) != LUA_TSTRING || lua_type(L, -1) != LUA_TSTRING) luaL_error(L, "events.patch_messages: keys and values must be strings");
        size_t n = 0;
        const char* text = lua_tolstring(L, -1, &n);
        changes[lua_tostring(L, -2)] = std::string(text, n);
        lua_pop(L, 1);
        if (changes.size() > 4096) luaL_error(L, "events.patch_messages: more than 4096 messages");
    }
    if (!vm->vfs) raise(L, FE10_UNAVAILABLE, "events.patch_messages");
    std::vector<uint8_t> in, out;
    const Fe10Result read = vm->vfs->read(&vm->mod, path.c_str(), 0, collect, &in);
    if (read != FE10_OK) raise(L, read, "events.patch_messages");
    std::string missing;
    switch (eb::patch_messages(in, changes, out, missing)) {
    case eb::PatchOk: break;
    case eb::PatchUnknownId: luaL_error(L, "events.patch_messages: %s has no message %s", path.c_str(), missing.c_str());
    case eb::PatchBadFile: luaL_error(L, "events.patch_messages: %s is not a message file", path.c_str());
    case eb::PatchTooLarge: luaL_error(L, "events.patch_messages: the new texts exceed 1 MiB");
    default: luaL_error(L, "events.patch_messages: invalid message ID or text (at most 4095 bytes)");
    }
    const Fe10Result added = vm->vfs->add_buffer(&vm->mod, path.c_str(), out.data(), out.size());
    if (added != FE10_OK) raise(L, added, "events.patch_messages");
    lua_pushnumber(L, static_cast<double>(changes.size()));
    return 1;
}

int shop_kind(lua_State* L, int index) {
    const char* k = check_text(L, index);
    if (!strcmp(k, "weapon")) return eb::WeaponShop;
    if (!strcmp(k, "item")) return eb::ItemShop;
    luaL_argerror(L, index, "\"weapon\" or \"item\"");
    return -1;
}
const char* chapter_arg(lua_State* L, int index) {
    if (lua_isnoneornil(L, index)) return nullptr;
    const char* cid = check_text(L, index);
    if (!eb::valid_chapter_id(cid)) luaL_argerror(L, index, "not a chapter ID");
    return cid;
}

int l_shop_stock(lua_State* L) {
    const int kind = shop_kind(L, 1);
    const char* cid = chapter_arg(L, 2);
    Fe10ShopEntry entries[eb::maxStock];
    const int n = fe10_fe_shop_stock(kind, cid, entries, eb::maxStock);
    if (n < 0) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, n, 0);
    for (int i = 0; i < n; ++i) {
        lua_createtable(L, 0, 3);
        lua_pushstring(L, entries[i].item);
        lua_setfield(L, -2, "item");
        lua_pushboolean(L, entries[i].limited);
        lua_setfield(L, -2, "limited");
        lua_pushnumber(L, entries[i].flag);
        lua_setfield(L, -2, "flag");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

int l_set_shop_stock(lua_State* L) {
    const int kind = shop_kind(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    const char* cid = chapter_arg(L, 3);
    const int n = lua_objlen(L, 2);
    if (n > eb::maxStock) luaL_argerror(L, 2, "more than 64 entries");
    std::vector<std::string> ids(n);
    std::vector<Fe10ShopEntry> entries(n);
    for (int i = 0; i < n; ++i) {
        lua_rawgeti(L, 2, i + 1);
        Fe10ShopEntry& e = entries[i];
        e = {nullptr, 0, 0};
        if (lua_type(L, -1) == LUA_TSTRING) {
            ids[i] = lua_tostring(L, -1);
        } else if (lua_type(L, -1) == LUA_TTABLE) {
            lua_getfield(L, -1, "item");
            if (lua_type(L, -1) != LUA_TSTRING) luaL_error(L, "events.set_shop_stock: entry %d has no item", i + 1);
            ids[i] = lua_tostring(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, -1, "limited");
            e.limited = lua_toboolean(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, -1, "flag");
            if (!lua_isnil(L, -1)) {
                const double f = luaL_checknumber(L, -1);
                if (!(f >= 0 && f <= eb::maxShopFlag) || f != std::floor(f)) luaL_error(L, "events.set_shop_stock: entry %d: flag not in 0..63", i + 1);
                e.flag = static_cast<int>(f);
            }
            lua_pop(L, 1);
        } else {
            luaL_error(L, "events.set_shop_stock: entry %d is not an item ID or a table", i + 1);
        }
        lua_pop(L, 1);
        if (ids[i].size() > 64 || ids[i].find('\0') != std::string::npos) luaL_error(L, "events.set_shop_stock: entry %d: bad item ID", i + 1);
    }
    for (int i = 0; i < n; ++i) entries[i].item = ids[i].c_str();
    const Fe10Result result = fe10_fe_set_shop_stock(kind, cid, entries.data(), n);
    if (result == FE10_NOT_FOUND) {
        lua_pushboolean(L, false);
        return 1;
    }
    if (result != FE10_OK) raise(L, result, "events.set_shop_stock");
    lua_pushboolean(L, true);
    return 1;
}

void run_screen(const char* key, int open, const char* kind, const char* label) {
    const int chapter = lbl_803CAB38[0x10];
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        std::vector<int>& list = hook_list(*vm, key);
        if (list.empty()) continue;
        guarded(*vm, [&] {
            run_with(*vm, list, [&](lua_State* L) {
                lua_createtable(L, 0, 4);
                lua_pushboolean(L, open);
                lua_setfield(L, -2, "open");
                lua_pushnumber(L, chapter);
                lua_setfield(L, -2, "chapter");
                if (kind) {
                    lua_pushstring(L, kind);
                    lua_setfield(L, -2, "kind");
                }
                if (label && *label) {
                    lua_pushstring(L, label);
                    lua_setfield(L, -2, "label");
                }
            });
        });
    }
}
} // namespace e3

void install_events_base(Vm& vm, lua_State* L) {
    (void)vm;
    add_function(L, "message", e3::l_message);
    add_function(L, "set_message", e3::l_set_message);
    add_function(L, "patch_messages", e3::l_patch_messages);
    add_function(L, "shop_stock", e3::l_shop_stock);
    add_function(L, "set_shop_stock", e3::l_set_shop_stock);
    add_function(L, "on_base", e3::l_on_base);
    add_function(L, "on_preparations", e3::l_on_preparations);
    add_function(L, "on_shop", e3::l_on_shop);
}
} // namespace fe10::luau

using namespace fe10::luau;

extern "C" void fe10_scripts_screen(int screen, int open, const char* label) {
    if (!e3::gScreenHandlers || std::this_thread::get_id() != gThread) return;
    switch (screen) {
    case FE10_SCREEN_BASE: e3::run_screen(&e3::kBase, open, nullptr, nullptr); break;
    case FE10_SCREEN_PREPARATIONS: e3::run_screen(&e3::kPrep, open, nullptr, nullptr); break;
    case FE10_SCREEN_WEAPON_SHOP:
    case FE10_SCREEN_ITEM_SHOP: {
        char safe[48] = "";
        if (open && label) { // the game's own label; printable ASCII only, cut at 47
            snprintf(safe, sizeof safe, "%s", label);
            for (char* c = safe; *c; ++c)
                if (*c < 0x20 || *c >= 0x7F) *c = '?';
            e3::gShopLabel = safe;
        }
        const std::string shown = open ? std::string(safe) : e3::gShopLabel;
        e3::run_screen(&e3::kShop, open, screen == FE10_SCREEN_WEAPON_SHOP ? "weapon" : "item", shown.c_str());
        if (!open) e3::gShopLabel.clear();
        break;
    }
    default: break;
    }
}
