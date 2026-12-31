/* Rewind window and mod menu section (docs/port/REWIND.md). The rewind button (input action
   "rewind", default R / LB), the map menu or the mod menu opens it: a list of moments stands beside
   the map, and the map itself shows the selected one. Up/down pick a moment, left/right a turn,
   Confirm rewinds there, Cancel or the rewind button brings the present back. While it is open (and
   until every button is released after it) the game gets no input from the port. After a caught Game
   Over it opens by itself; its last entry takes the Game Over. The mod menu closes the window; after
   a Game Over it covers it instead, and the window waits until the menu is gone. */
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
bool gCovered;           /* the mod menu covered the window: what is held since then is no press here */
int gSel;                /* selected point (rewind.h: 0 = oldest, the last one = the present) */
int gShowWait;           /* frames until the map follows the selection (held direction) */
int gSettle;             /* frames a press waited for the cursor to come to rest */
int gAnim;               /* frames since the window opened */
uint32_t gPrev;
std::string gToast;
int gToastFrames, gToastAge;
bool gDrawn;             /* the window can be seen (not in a run without a picture) */
bool gToastWarn;
int gRepeatAct = -1, gRepeatFrames;

void toast(const char* s, bool warn = false) {
    gToast = s;
    gToastFrames = 210;
    gToastAge = 0;
    gToastWarn = warn;
    fprintf(stderr, "fe10-rewind: %s\n", s);
}
void notifyFromCore(const char* s, int warn) { gToast = s, gToastFrames = 240, gToastAge = 0, gToastWarn = warn != 0; }
int left() {
    int lim = fe10_rewind_limit();
    return lim ? lim - fe10_rewind_uses() : 1 << 30;
}
void select(int p, bool atOnce) {
    p = std::clamp(p, 0, fe10_rewind_points() - 1);
    if (p == gSel) return;
    gSel = p;
    gShowWait = atOnce ? 0 : 6;
    fe10_menu_sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
}
int openWindow() {
    if (!fe10_rewind_view_begin()) return 0;
    gAnim = 0;
    gRepeatAct = -1;
    gReqWait = 0;
    gCovered = false;
    gShowWait = 0;
    gToastFrames = 0;
    gSel = fe10_rewind_points() - 2;   /* the newest step is undone: confirming at once is a plain undo */
    gOpen = true;
    fe10_menu_sound("SFX_SYS_WINDOW_OPEN1");
    fprintf(stderr, "fe10-rewind: window open (%d points%s)\n", fe10_rewind_points(), fe10_rewind_view_gameover() ? ", Game Over" : "");
    gPrev = ~0u;   /* what is held now is not a press inside */
    return 1;
}
void open() {
    if (!fe10_rewind_enabled()) toast("Rewind is off (mod menu > Rewind and Checkpoints)", true);
    else if (!fe10_rewind_ready()) toast("Rewind works only in the player phase with no unit selected", true);
    else if (fe10_rewind_count() < 2) toast("Nothing to rewind in this chapter yet", true);
    else if (!openWindow()) toast("Rewind failed", true);
}
void close() {
    if (fe10_rewind_viewing()) fe10_rewind_view_cancel();
    gOpen = false;
    gSwallow = true;
}
bool edge(uint32_t now, int a) { return (now & (1u << a)) && !(gPrev & (1u << a)); }

void confirm() {
    const int last = fe10_rewind_points() - 1;
    if (gSel == last) {
        if (fe10_rewind_view_gameover()) {
            fe10_menu_sound("SFX_SYS_SELECT1");
            fe10_rewind_accept_gameover();
        } else {
            fe10_menu_sound("SFX_SYS_CANCEL1");
        }
        close();
        return;
    }
    if (left() <= 0) {
        fe10_menu_sound("SFX_SYS_MISS1");
        return;
    }
    fe10_rewind_view(gSel);
    if (fe10_rewind_view_commit()) {
        fe10_menu_sound("SFX_SYS_SELECT1");
        const int lim = fe10_rewind_limit(), n = left();
        char b[64];
        if (lim) {
            snprintf(b, sizeof b, n == 1 ? "Rewound: %d use left" : "Rewound: %d uses left", n);
            toast(b, n == 0);
            gToastFrames = 120;
        }
    } else {
        toast("Rewind failed", true);
    }
    close();
}
void cancel() {
    fe10_menu_sound("SFX_SYS_CANCEL1");
    /* a Game Over is only taken by choosing it */
    if (fe10_rewind_view_gameover()) gSel = fe10_rewind_points() - 1, gShowWait = 0;
    else close();
}
/* a caught Game Over: 1 = the player chooses in the window */
int askGameOver() {
    static const bool forced = getenv("FE10_REWIND_ASK") != nullptr;   /* tests without a window */
    if (gOpen) return 1;
    if (!forced && !gDrawn) return 0;
    return openWindow();
}

void draw() {
    if (!gOpen) {
        if (gToastFrames > 0) {
            fe10_gamemenu_message(gToast, gToastAge++, gToastWarn);
            gToastFrames--;
        }
        return;
    }
    if (fe10_mods_menu_open()) return;
    const int n = fe10_rewind_points();
    const bool over = fe10_rewind_view_gameover() != 0;
    GTimeline t;
    t.anim = gAnim;
    t.sel = gSel;
    t.limit = fe10_rewind_limit();
    t.left = left();
    for (int p = 0; p < n; p++) t.rows.push_back({fe10_rewind_point_step(p), fe10_rewind_point_turn(p)});
    const int undo = n - 1 - gSel;
    if (undo == 0) t.note = over ? "Take the Game Over" : "The present";
    else if (t.left <= 0) t.note = "No rewinds left in this chapter", t.warn = true;
    else t.note = undo == 1 ? "Back to before this action" : "Undoes " + std::to_string(undo) + " steps";
    t.hints = {{0, "Moment"}, {1, "Turn"}, {2, over ? "Give Up" : "Back"}, {3, undo ? "Rewind" : over ? "Game Over" : "Close"}};
    if (over && !undo) t.hints.erase(t.hints.begin() + 2);
    GPopupResult r = fe10_gamemenu_timeline(t);
    if (gCovered) return;
    if (r.wheel) select(gSel + r.wheel, true);
    if (r.clicked == gSel) confirm();   /* a second click on the selected moment */
    else if (r.clicked >= 0) select(r.clicked, true);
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
    if (!sInit) sInit = true, fe10_rewind_set_notify(notifyFromCore), fe10_rewind_set_ask(askGameOver);
    if (drawUi) gDrawn = true;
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
        if (gOpen) {
            if (gReqWait > 0) gReqWait = 0;   /* "Rewind now" in the menu over a Game Over: the window is there */
            else cancel();
        } else if (!fe10_mods_menu_open() && !fe10_restart_overlay_open() && !fe10_checkpoint_overlay_open()) {
            if (gReqWait > 0 && !fe10_rewind_ready()) gReq = true;   /* wait for the free cursor */
            else if (fe10_rewind_enabled() && fe10_map_free_cursor() && !fe10_rewind_ready() && gSettle++ < 60) gReq = true;   /* pressed right after an action */
            else gSettle = 0, open();
        }
    }
    if (gReqWait > 0) gReqWait--;
    if (gOpen) {
        if (!fe10_rewind_viewing()) {   /* the map is gone, or a script took it */
            close();
        } else if (fe10_mods_menu_open()) {
            if (fe10_rewind_view_gameover()) gCovered = true;
            else close();
        } else if (gCovered && now) {   /* the button that closed the menu */
        } else {
            gCovered = false;
            int dir = 0;   /* with auto-repeat for held directions */
            bool pressed = false;
            {
                static const int kDirs[4] = {FE10_ACT_UP, FE10_ACT_DOWN, FE10_ACT_LEFT, FE10_ACT_RIGHT};
                int held = -1;
                for (int a : kDirs)
                    if (now & (1u << a)) held = a;
                for (int a : kDirs)
                    if (edge(now, a)) held = a, gRepeatAct = a, gRepeatFrames = 0, dir = a + 1, pressed = true;
                if (!dir && held >= 0 && held == gRepeatAct) {
                    gRepeatFrames++;
                    if (gRepeatFrames >= 20 && (gRepeatFrames - 20) % 5 == 0) dir = held + 1;
                }
                if (held < 0) gRepeatAct = -1;
            }
            /* up = older, down = newer; left/right: the start of a turn */
            if (dir == FE10_ACT_UP + 1) select(gSel - 1, pressed);
            if (dir == FE10_ACT_DOWN + 1) select(gSel + 1, pressed);
            if (dir == FE10_ACT_LEFT + 1 || dir == FE10_ACT_RIGHT + 1) {
                const bool older = dir == FE10_ACT_LEFT + 1;
                const int end = fe10_rewind_points() - 1;
                int p = gSel;
                if (older) {
                    if (p > 0) p--;
                    while (p > 0 && fe10_rewind_point_turn(p - 1) == fe10_rewind_point_turn(p)) p--;
                } else {
                    while (p < end && fe10_rewind_point_turn(p) == fe10_rewind_point_turn(gSel)) p++;
                }
                select(p, pressed);
            }
            if (edge(now, FE10_ACT_CANCEL)) cancel();
            else if (edge(now, FE10_ACT_CONFIRM)) confirm();
            /* while a direction is held the map waits for the list to come to rest */
            if (gOpen && gShowWait > 0) gShowWait--;
            if (gOpen && gShowWait == 0) fe10_rewind_view(gSel);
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
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("When a lord falls and rewinds are left, choose a moment to go back to instead of Game Over.");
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
                                "When a lord falls and rewinds are left, choose a moment to go back to instead of Game Over.", 1));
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
        }, "Closes this menu and opens the rewind window (map, player phase): the map shows every moment you select. Button: LB / key R."));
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
