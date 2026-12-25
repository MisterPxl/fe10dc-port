// fe10.events hooks: talks and event script functions (docs/port/SCRIPTING.md).
// Shared runtime internals: luau_internal.hpp.
#include "luau_internal.hpp"
#include <cstdio>
#ifdef FE10_PRELAUNCH
#include "../editor/host.hpp"
#endif

namespace fe10::luau {
unsigned gTalkHandlers, gEventHandlers;

namespace {
int l_on_talk(lua_State* L) { ++gTalkHandlers; return add_callback(L, vm_of(L)->talks); }
int l_on_event(lua_State* L) { ++gEventHandlers; return add_callback(L, vm_of(L)->events); }
} // namespace

/* ---- lot E1: on_trigger (skip), get / set_param, on_chapter_start / on_chapter_end ---- */
namespace e1 {
unsigned gTriggerHandlers, gChapterHandlers; // handlers ever registered (one branch when 0)
const char kTrigger = 0, kChapterStart = 0, kChapterEnd = 0; // hook_list keys
int gChapter = -1;      // the last chapter whose script was loaded (fe10_scripts_chapter_start)
char gScript[24] = {};  // its script name

constexpr int maxParams = 8;

// The event table given to on_trigger and returned by events.get.
void push_event(lua_State* L, const void* header, const Fe10EventInfo& info, bool mandatory) {
    lua_createtable(L, 0, 5);
    lua_pushnumber(L, info.kind);
    lua_setfield(L, -2, "kind");
    lua_pushnumber(L, info.index);
    lua_setfield(L, -2, "index");
    lua_pushstring(L, info.script);
    lua_setfield(L, -2, "script");
    lua_pushboolean(L, mandatory);
    lua_setfield(L, -2, "mandatory");
    const char* names[maxParams];
    int values[maxParams];
    const int n = fe10_fe_event_params(header, names, values, maxParams);
    lua_createtable(L, 0, n);
    for (int i = 0; i < n; ++i) {
        lua_pushnumber(L, values[i]);
        lua_setfield(L, -2, names[i]);
    }
    lua_setfield(L, -2, "params");
}

int l_on_trigger(lua_State* L) { ++gTriggerHandlers; return add_callback(L, hook_list(*vm_of(L), &kTrigger)); }
int l_on_chapter_start(lua_State* L) { ++gChapterHandlers; return add_callback(L, hook_list(*vm_of(L), &kChapterStart)); }
int l_on_chapter_end(lua_State* L) { ++gChapterHandlers; return add_callback(L, hook_list(*vm_of(L), &kChapterEnd)); }

const void* event_arg(lua_State* L) { // arguments 1 (script name) and 2 (function index)
    const char* script = check_text(L, 1);
    const double index = luaL_checknumber(L, 2);
    if (!(index >= 0 && index <= 32767) || index != std::floor(index)) luaL_argerror(L, 2, "not a function index");
    return fe10_fe_event_find(script, static_cast<int>(index));
}

int l_get(lua_State* L) {
    const void* header = event_arg(L);
    Fe10EventInfo info;
    if (!header || !fe10_fe_event_info(header, &info)) {
        lua_pushnil(L);
        return 1;
    }
    push_event(L, header, info, fe10_fe_event_mandatory(header) != 0);
    return 1;
}

int l_set_param(lua_State* L) {
    const void* header = event_arg(L);
    const char* name = check_text(L, 3);
    const double value = luaL_checknumber(L, 4);
    if (!header) raise(L, FE10_NOT_FOUND, "events.set_param");
    const Fe10Result result = fe10_fe_event_set_param(header, name, value);
    if (result != FE10_OK) raise(L, result, "events.set_param");
    return 0;
}

void push_chapter(lua_State* L, int chapter, const char* script, int cleared) {
    lua_createtable(L, 0, 3);
    lua_pushnumber(L, chapter);
    lua_setfield(L, -2, "chapter");
    lua_pushstring(L, script);
    lua_setfield(L, -2, "script");
    if (cleared >= 0) {
        lua_pushboolean(L, cleared == 1);
        lua_setfield(L, -2, "cleared");
    }
}

void run_chapter(const char* key, int chapter, const char* script, int cleared) {
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        std::vector<int>& list = hook_list(*vm, key);
        if (!list.empty())
            guarded(*vm, [&] { run_with(*vm, list, [&](lua_State* L) { push_chapter(L, chapter, script, cleared); }); });
    }
}

void install(lua_State* L) {
    add_function(L, "on_trigger", l_on_trigger);
    add_function(L, "get", l_get);
    add_function(L, "set_param", l_set_param);
    add_function(L, "on_chapter_start", l_on_chapter_start);
    add_function(L, "on_chapter_end", l_on_chapter_end);
}
} // namespace e1

// The fe10.events module, added to the modules table on top of the stack.
void install_events(Vm& vm) {
    lua_State* L = vm.L;
    lua_newtable(L);
    add_function(L, "on_talk", l_on_talk);
    add_function(L, "on_event", l_on_event);
    e1::install(L);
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
void fe10_scripts_event_end(const void* header, int result) {
#ifdef FE10_PRELAUNCH
    fe10::editor::host::event_end(header, result);
#endif
    report_event(header, true, result);
}

/* ---- lot E1 ---- */
int fe10_scripts_event_skip(const void* header) {
    if (!e1::gTriggerHandlers || std::this_thread::get_id() != gThread) return 0;
    Fe10EventInfo info;
    if (!fe10_fe_event_info(header, &info) || fe10_fe_event_suspended(header)) return 0;
    const bool mandatory = fe10_fe_event_mandatory(header) != 0;
    bool skip = false;
    for (auto& vm : gVms) {
        if (!vm->L) continue;
        std::vector<int>& list = hook_list(*vm, &e1::kTrigger);
        if (list.empty()) continue;
        bool asked = false;
        guarded(*vm, [&] {
            for (size_t i = 0; i < list.size() && vm->L && !vm->mod.failed; ++i) {
                lua_State* L = vm->L;
                lua_getref(L, list[i]);
                e1::push_event(L, header, info, mandatory);
                std::string error;
                if (!call(*vm, L, 1, 1, callbackBudget, error)) {
                    fe10::script::fail(vm->mod, error);
                    return;
                }
                if (lua_isboolean(L, -1) && lua_toboolean(L, -1)) asked = true;
                lua_pop(L, 1);
            }
        });
        if (asked && mandatory) {
            const std::string key = std::string("skip ") + info.script + "#" + std::to_string(info.index);
            if (vm->log && vm->warned.size() < maxWarned && vm->warned.insert(key).second)
                vm->log->write(&vm->mod, FE10_LOG_WARN, ("on_trigger: skip refused for mandatory event " + key.substr(5)).c_str());
        } else if (asked) {
            skip = true;
        }
    }
    return skip ? 1 : 0;
}

void fe10_scripts_chapter_start(int chapter, const char* script) {
    if (!e1::gChapterHandlers || std::this_thread::get_id() != gThread) return;
    e1::gChapter = chapter;
    snprintf(e1::gScript, sizeof e1::gScript, "%s", script ? script : "");
    for (char* c = e1::gScript; *c; ++c)
        if (*c < 0x20 || *c >= 0x7F) *c = '?';
    e1::run_chapter(&e1::kChapterStart, chapter, e1::gScript, -1);
}

void fe10_scripts_chapter_end(void) {
    if (!e1::gChapterHandlers || std::this_thread::get_id() != gThread) return;
    e1::run_chapter(&e1::kChapterEnd, e1::gChapter, e1::gScript, fe10_fe_flag("gf_complete"));
    e1::gChapter = -1;
    e1::gScript[0] = 0;
}
} // extern "C"
