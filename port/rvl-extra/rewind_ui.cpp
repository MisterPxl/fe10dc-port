/* Rewind overlay and mod menu section (docs/port/REWIND.md). The rewind button (input action
   "rewind", default R / LB) or the mod menu opens a small window over the map: left/up picks an
   older point, right/down a newer one, Confirm rewinds there, Cancel or the rewind button closes
   it. While it is open (and until every button is released after it) the game gets no input
   from the port. */
#include "fe10/rewind.h"
#include "fe10/restart.h"
#include "fe10/checkpoints.h"
#include "fe10/input.h"
#include "fe10/mods.h"
#include "fe10/gamemenu.h"

#include "imgui.h"
#include "imgui_internal.h"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

extern "C" {
extern uintptr_t fe10_win;
void* fe10_alloc(size_t size, size_t align);   /* os_min.cpp: zeroed memory inside the game window */
extern uint32_t lbl_80379060[];   /* map menu entries: 32-bit addresses of the item objects, 0-terminated */
extern uint8_t lbl_803790D0[];    /* vtable of the map menu item "End" (host slot array) */
extern uint32_t lbl_804CB160[2];  /* map menu definition: +0 entry list (32-bit), +4 vtable */
}

namespace {
std::atomic<bool> gReq{false};
int gReqWait;            /* frames a request may wait for the free cursor (map menu entry) */
std::atomic<bool> gOpen{false};
std::atomic<bool> gSwallow{false};
int gSel;                /* 0 = the newest step (list: newest at the top), 1 = the one before ... */
int gAnim;               /* frames since the window opened */
uint32_t gPrev;
std::string gToast;
int gToastFrames;
bool gToastWarn;
int gRepeatAct = -1, gRepeatFrames;

void toast(const char* s, bool warn = false) {
    gToast = s;
    gToastFrames = 210;
    gToastWarn = warn;
    fprintf(stderr, "fe10-rewind: %s\n", s);
}
void notifyFromCore(const char* s, int warn) { gToast = s, gToastFrames = 240, gToastWarn = warn != 0; }
int left() {
    int lim = fe10_rewind_limit();
    return lim ? lim - fe10_rewind_uses() : 1 << 30;
}
void open() {
    if (!fe10_rewind_enabled()) {
        toast("Rewind is off (mod menu > Rewind and Checkpoints)", true);
        return;
    }
    if (!fe10_rewind_ready()) {
        toast("Rewind works only in the player phase with no unit selected", true);
        return;
    }
    if (fe10_rewind_count() < 2) {
        toast("Nothing to rewind in this chapter yet", true);
        return;
    }
    gSel = 0;
    gAnim = 0;
    gRepeatAct = -1;
    gOpen = true;
    fe10_menu_sound("SFX_SYS_WINDOW_OPEN1");
    fprintf(stderr, "fe10-rewind: overlay open (%d snapshots)\n", fe10_rewind_count());
    gPrev = fe10_input_actions();   /* the button that opened it is not a press inside */
}
void close() {
    gOpen = false;
    gSwallow = true;
}
bool edge(uint32_t now, int a) { return (now & (1u << a)) && !(gPrev & (1u << a)); }
int steps() { return std::max(0, fe10_rewind_count() - 1); }
/* snapshot to go back to for list entry k (0 = undo the newest step) */
int target(int k) { return fe10_rewind_count() - 2 - k; }

void draw() {
    if (!gOpen) {
        if (gToastFrames > 0) {
            fe10_gamemenu_message(gToast, 210 - gToastFrames, gToastWarn);
            gToastFrames--;
        }
        return;
    }
    int n = steps();
    GPopup p;
    p.title = "Rewind";
    p.anim = gAnim;
    p.rows = 7;
    p.width = 300;
    for (int k = 0; k < n; k++) {
        int snap = fe10_rewind_count() - 1 - k;
        char tag[16];
        snprintf(tag, sizeof tag, "Turn %d", fe10_rewind_turn(snap));
        p.items.push_back({fe10_rewind_what(snap), tag, false});
    }
    p.sel = gSel;
    int undo = gSel + 1;
    char b[160];
    int lim = fe10_rewind_limit();
    if (lim) snprintf(b, sizeof b, "Undoes %d %s  -  %d of %d uses left", undo, undo == 1 ? "step" : "steps", std::max(0, left()), lim);
    else snprintf(b, sizeof b, "Undoes %d %s  -  unlimited uses", undo, undo == 1 ? "step" : "steps");
    p.notes.push_back(b);
    if (left() <= 0) p.notes.push_back("No rewinds left in this chapter"), p.warnNote = 1;
    else p.notes.push_back(std::string("Back to: ") + fe10_rewind_label(target(gSel)));
    p.hints = {{0, "Select"}, {2, "Back"}, {3, "Rewind"}};
    GPopupResult r = fe10_gamemenu_popup(p);
    if (r.wheel) {
        int ns = std::clamp(gSel + r.wheel, 0, n - 1);
        if (ns != gSel) gSel = ns, fe10_menu_sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
    }
    if (r.clicked >= 0 && r.clicked < n) {
        if (r.clicked == gSel) {   /* a second click on the selected step rewinds */
            if (left() <= 0) fe10_menu_sound("SFX_SYS_MISS1");
            else {
                if (!fe10_rewind_restore(target(gSel))) toast("Rewind failed", true);
                else fe10_menu_sound("SFX_SYS_SELECT1");
                close();
            }
        } else {
            gSel = r.clicked;
            fe10_menu_sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
        }
    }
    if (gToastFrames > 0) gToastFrames--;
}


/* ---- map menu entry "Rewind" ----
   The map menu (rK menu system) takes its entries from the 0-terminated list lbl_80379060 that
   its definition lbl_804CB160 points at; each entry is an object holding only its vtable
   (20 host slots, MWCC slot +0x0C name, +0x10 help text, +0x24 state 0 = on / 2 = grey /
   3 = hidden, +0x30 select -> menu result bits: 1 close, 4 select sound). The rewind entry is a
   copy of End's vtable with those four slots replaced, put in a list of its own (window memory,
   fe10_alloc) right before End; the definition points at that list while rewind is on. The other
   entries work the same way: Checkpoints (while they are on), Restart and Mod Settings. */
char* gName;
char* gHelp;
char* gRstName;
char* gRstHelp;
char* gModName;
char* gModHelp;
char* gCpName;
char* gCpHelp;
uint32_t gLists[4];   /* bit 0: with Rewind, bit 1: with Checkpoints (all carry Mod Settings) */
uint32_t gListOrig;
std::atomic<bool> gModReq{false};

const char* itemName(void*) { return gName; }
const char* itemHelp(void*) { return gHelp; }
int itemState(void*) {
    if (fe10_rewind_count() < 2) return 2;
    int lim = fe10_rewind_limit();
    if (lim && fe10_rewind_uses() >= lim) return 2;
    return 0;
}
int itemSelect(void*, void*, uint8_t* entry) {
    if (entry && entry[0x39]) return 0;   /* greyed: nothing to rewind or no uses left */
    gReq = true;
    gReqWait = 120;   /* the menu closes first; open on the free cursor */
    return 1 | 4;
}
/* "Restart Chapter" entry: opens the window of restart_ui.cpp once the map menu has closed */
const char* rstName(void*) { return gRstName; }
const char* rstHelp(void*) { return gRstHelp; }
int rstState(void*) {
    for (int i = 0; i < FE10_RESTART_COUNT; i++)
        if (fe10_restart_have(i)) return 0;
    return 2;
}
int rstSelect(void*, void*, uint8_t* entry) {
    if (entry && entry[0x39]) return 0;
    fe10_restart_request();
    return 1 | 4;
}
/* "Checkpoints" entry: opens the window of checkpointmenu.cpp once the map menu has closed */
const char* cpName(void*) { return gCpName; }
const char* cpHelp(void*) { return gCpHelp; }
int cpState(void*) { return 0; }
int cpSelect(void*, void*, uint8_t*) {
    fe10_checkpoint_request();
    return 1 | 4;
}
/* "Mod Settings" entry: opens the mod menu (gamemenu.cpp) once the map menu has closed */
const char* modName(void*) { return gModName; }
const char* modHelp(void*) { return gModHelp; }
int modState(void*) { return 0; }
int modSelect(void*, void*, uint8_t*) {
    gModReq = true;
    return 1 | 4;
}
char* winStr(const char* s) {
    size_t n = strlen(s) + 1;
    char* d = (char*)fe10_alloc(n, 4);
    memcpy(d, s, n);
    return d;
}
uint32_t c32(const void* p) { return (uint32_t)((uintptr_t)p - fe10_win); }
void* entryObj(const char* (*name)(void*), const char* (*help)(void*), int (*state)(void*),
               int (*select)(void*, void*, uint8_t*)) {
    void** vt = (void**)fe10_alloc(20 * sizeof(void*), 8);
    memcpy(vt, lbl_803790D0, 20 * sizeof(void*));
    vt[(0x0C - 8) / 4] = (void*)name;
    vt[(0x10 - 8) / 4] = (void*)help;
    vt[(0x24 - 8) / 4] = (void*)state;
    vt[(0x30 - 8) / 4] = (void*)select;
    uint32_t* obj = (uint32_t*)fe10_alloc(4, 4);
    obj[0] = c32(vt);
    return obj;
}
void mapMenuEntry() {
    if (!gListOrig) {
        gListOrig = lbl_804CB160[0];
        if (gListOrig != c32(lbl_80379060)) {   /* someone else changed the menu: leave it alone */
            fprintf(stderr, "fe10-rewind: map menu list is not the original one, no menu entries\n");
            for (uint32_t& l : gLists) l = gListOrig;
            return;
        }
        gName = winStr("Rewind");   /* US English, like the rest of the game menus */
        gHelp = winStr("Undo your last actions.");
        gCpName = winStr("Checkpoints");
        gCpHelp = winStr("Save this moment or load an earlier one.");
        gRstName = winStr("Restart");
        gRstHelp = winStr("Return to the preparations, the base or the chapter start.");
        gModName = winStr("Mod Settings");
        gModHelp = winStr("Open the mod menu (or hold Select+Start).");
        void* rw = entryObj(itemName, itemHelp, itemState, itemSelect);
        void* cp = entryObj(cpName, cpHelp, cpState, cpSelect);
        void* rs = entryObj(rstName, rstHelp, rstState, rstSelect);
        void* md = entryObj(modName, modHelp, modState, modSelect);
        int n = 0;
        while (lbl_80379060[n]) n++;
        /* Battle Save, [Rewind], [Checkpoints], Restart Chapter, Mod Settings, End */
        for (int with = 0; with < 4; with++) {
            uint32_t* list = (uint32_t*)fe10_alloc((size_t)(n + 5) * 4, 4);
            for (int i = 0, k = 0; i < n; i++) {
                if (i == n - 1) {
                    if (with & 1) list[k++] = c32(rw);
                    if (with & 2) list[k++] = c32(cp);
                    list[k++] = c32(rs);
                    list[k++] = c32(md);
                }
                list[k++] = lbl_80379060[i];
            }
            gLists[with] = c32(list);
        }
    }
    if (gListOrig != c32(lbl_80379060)) return;
    lbl_804CB160[0] = gLists[(fe10_rewind_enabled() ? 1 : 0) | (fe10_checkpoints_enabled() ? 2 : 0)];
}

} // namespace

extern "C" {
void fe10_rewind_request(void) { gReq = true; }
int fe10_rewind_overlay_open(void) { return gOpen || gSwallow || fe10_restart_overlay_open() || fe10_checkpoint_overlay_open(); }

void fe10_rewind_ui_frame(int drawUi) {
    static bool sInit;
    if (!sInit) sInit = true, fe10_rewind_set_notify(notifyFromCore);
    fe10_rewind_frame();
    fe10_checkpoint_frame();
    fe10_restart_ui_frame(drawUi);
    fe10_checkpoint_ui_frame(drawUi);
    uint32_t now = fe10_input_actions();
    if (gSwallow && now == 0) gSwallow = false;
    mapMenuEntry();
    if (gModReq.exchange(false) && !fe10_mods_menu_open()) {
        fe10_gamemenu_opened(1);   /* the map menu already played its select sound */
        fe10_mods_menu_toggle();
    }
    if (gReq.exchange(false)) {
        if (gOpen) close();
        else if (!fe10_mods_menu_open() && !fe10_restart_overlay_open() && !fe10_checkpoint_overlay_open()) {
            if (gReqWait > 0 && !fe10_rewind_ready()) gReq = true;   /* wait for the free cursor */
            else open();
        }
    }
    if (gReqWait > 0) gReqWait--;
    if (gOpen) {
        int n = steps();
        if (!fe10_rewind_ready() || n < 1) {
            close();
        } else {
            int dir = 0;   /* with auto-repeat for held directions */
            {
                static const int kDirs[4] = {FE10_ACT_UP, FE10_ACT_DOWN, FE10_ACT_LEFT, FE10_ACT_RIGHT};
                int held = -1;
                for (int a : kDirs)
                    if (now & (1u << a)) held = a;
                for (int a : kDirs)
                    if (edge(now, a)) held = a, gRepeatAct = a, gRepeatFrames = 0, dir = a + 1;
                if (!dir && held >= 0 && held == gRepeatAct) {
                    gRepeatFrames++;
                    if (gRepeatFrames >= 20 && (gRepeatFrames - 20) % 5 == 0) dir = held + 1;
                }
                if (held < 0) gRepeatAct = -1;
            }
            int old = gSel;
            /* up/left: toward older steps (further down the list is older: the list is newest first) */
            if (dir == FE10_ACT_DOWN + 1 || dir == FE10_ACT_RIGHT + 1) gSel = std::min(gSel + 1, n - 1);
            if (dir == FE10_ACT_UP + 1 || dir == FE10_ACT_LEFT + 1) gSel = std::max(gSel - 1, 0);
            if (gSel != old) fe10_menu_sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
            if (edge(now, FE10_ACT_CANCEL)) {
                fe10_menu_sound("SFX_SYS_CANCEL1");
                close();
            } else if (edge(now, FE10_ACT_CONFIRM)) {
                if (left() <= 0) {
                    toast("No rewinds left in this chapter", true);
                    fe10_menu_sound("SFX_SYS_MISS1");
                } else {
                    if (!fe10_rewind_restore(target(gSel))) toast("Rewind failed", true);
                    else fe10_menu_sound("SFX_SYS_SELECT1");
                    close();
                }
            }
        }
        gAnim++;
    }
    gPrev = now;
    if (drawUi) draw();
}

void fe10_rewind_menu(void) {
    bool changed = false;
    bool on = fe10_rewind_enabled() != 0;
    if (ImGui::Checkbox("Enable rewind", &on)) fe10_setting_set("rewind.enabled", on ? "on" : "off"), changed = true;
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("Undo your own actions in the player phase, even across phase changes "
                          "(like Divine Pulse / Mila's Turnwheel in later Fire Emblem games).");
    if (on) {
        static const char* kNames[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Unlimited"};
        int lim = fe10_rewind_limit();
        int idx = lim >= 1 && lim <= 10 ? lim - 1 : 10;
        ImGui::TextUnformatted("Uses per chapter");
        ImGui::SameLine(160);
        ImGui::SetNextItemWidth(140);
        if (ImGui::SliderInt("##rewind_n", &idx, 0, 10, kNames[idx], ImGuiSliderFlags_AlwaysClamp)) {
            fe10_setting_set_int("rewind.per_chapter", idx == 10 ? 0 : idx + 1);
            changed = true;
        }
        int same = fe10_rewind_same_rng();
        ImGui::TextUnformatted("RNG afterwards");
        ImGui::SameLine(160);
        if (ImGui::RadioButton("Reroll", !same)) fe10_setting_set("rewind.rng", "new"), changed = true;
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Repeating the same attack can turn out differently.");
        ImGui::SameLine();
        if (ImGui::RadioButton("Keep", same)) fe10_setting_set("rewind.rng", "same"), changed = true;
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("The random number generator rewinds too: the same action gives the same result.");
        bool go = fe10_setting_bool("rewind.gameover", 1) != 0;
        if (ImGui::Checkbox("Rewind on Game Over", &go)) fe10_setting_set("rewind.gameover", go ? "on" : "off"), changed = true;
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("When a lord falls and rewinds are left, go back one step instead of Game Over.");
        int n = fe10_rewind_count();
        if (lim) ImGui::TextDisabled("This chapter: %d of %d used, %d steps saved", fe10_rewind_uses(), lim, n > 0 ? n - 1 : 0);
        else ImGui::TextDisabled("This chapter: %d used, %d steps saved", fe10_rewind_uses(), n > 0 ? n - 1 : 0);
        ImGui::TextDisabled("Open with key R / controller LB (change under Controls)");
        if (ImGui::Button("Rewind now...")) {
            fe10_mods_menu_toggle();
            gReq = true;
        }
    }
    if (changed) fe10_settings_save();
}
}

/* game-style menu page "Rewind and Checkpoints" (gamemenu.cpp). Rows appear and go only below the
   switch they belong to, so that the selection stays on it. */
void fe10_rows_rewind(GRows& r) {
    const bool on = fe10_rewind_enabled() != 0;
    r.push_back(grow_toggle("Rewind", "rewind.enabled",
                            "Undo your own actions in the player phase, even across phase changes (like Divine "
                            "Pulse / Mila's Turnwheel in later Fire Emblem games)."));
    if (on) {
        GRow n = grow_choice("Uses per chapter", "rewind.per_chapter", {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "0"},
                             {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Unlimited"}, "How often you may rewind in one chapter.");
        const int lim = fe10_rewind_limit(), c = std::max(0, fe10_rewind_count() - 1);
        n.cur = lim >= 1 && lim <= 10 ? lim - 1 : 10;
        n.slider = true;
        r.push_back(n);
        r.push_back(grow_toggle("Rewind on Game Over", "rewind.gameover",
                                "When a lord falls and rewinds are left, go back one step instead of Game Over.", 1));
        GRow g = grow_choice("Random numbers", "rewind.rng", {"new", "same"}, {"Reroll", "Keep"},
                             fe10_checkpoints_enabled()
                                 ? "After a rewind or a loaded checkpoint. Reroll: repeating an attack can turn out differently. "
                                   "Keep: the same action gives the same result."
                                 : "After a rewind. Reroll: repeating an attack can turn out differently. Keep: the same action "
                                   "gives the same result.", "same");
        g.cur = fe10_rewind_same_rng() ? 1 : 0;
        r.push_back(g);
        r.push_back(grow_action("Rewind now", [] {
            fe10_mods_menu_toggle();
            gReq = true;
            gReqWait = 120;
        }, "Closes this menu and opens the rewind window (map, player phase). Button: LB / key R."));
        char b[128];
        if (lim) snprintf(b, sizeof b, "This chapter: %d of %d used, %d steps saved.", fe10_rewind_uses(), lim, c);
        else snprintf(b, sizeof b, "This chapter: %d used, %d steps saved.", fe10_rewind_uses(), c);
        r.push_back(grow_info(b));
    }
    fe10_rows_checkpoints(r);
    GRow rst = grow_action("Restart chapter", [] {
        fe10_mods_menu_toggle();
        fe10_restart_request();
    }, "Closes this menu and asks where to go back to: preparations, base or chapter start (map, player phase). "
       "Works with rewind off.");
    rst.enabled = rstState(nullptr) == 0;
    r.push_back(rst);
    /* the result of a dialog goes last: a line above the entries would move the selection */
    bool warn;
    if (const std::string s = fe10_checkpoints_status(&warn); !s.empty()) {
        GRow i = grow_info(s, warn);
        i.wrap = true;
        r.push_back(i);
    }
}
