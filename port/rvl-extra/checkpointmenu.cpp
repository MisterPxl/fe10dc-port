/* The windows of the checkpoints (checkpoints.cpp, docs/port/CHECKPOINTS.md): the list the map menu's
   entry opens (save, load, overwrite, delete), the part of the mod menu page "Rewind and Checkpoints"
   (switch, save, load, export, import, delete all) and the shortcuts. Where nothing can be saved
   (title screen, base, another army's phase) the list only loads and deletes.

   Tests (no dialogs): FE10_CHECKPOINTS_AT=F:cmd[;F:cmd], at frame F "export:DIR", "import:FILE",
   "list" (open it), "save" / "load" (the shortcuts), "deleteall" (ask). */
#include "fe10/checkpoints.h"
#include "fe10/gamemenu.h"
#include "fe10/input.h"
#include "fe10/mods.h"
#include "fe10/restart.h"
#include "fe10/rewind.h"

#include "imgui.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <thread>

std::string fe10_pick_folder(const std::string& prompt);        /* modtools.cpp */
std::string fe10_pick_checkpoints(const std::string& prompt);   /* one path per line */

namespace fs = std::filesystem;

namespace {
enum View { LIST, ENTRY, OVERWRITE, DELETE_, DELETE_ALL };
std::atomic<bool> gOpen{false}, gSwallow{false};
std::atomic<bool> gWant{false};
std::atomic<int> gKey{-1};   /* a shortcut: 0 save, 1 load the newest */
bool gLoadFirst;             /* from the mod menu's "Load Checkpoint...": the newest one selected */
bool gWantAll, gSaveNow;     /* the mod menu's "Delete All Checkpoints..." and "Save New Checkpoint" */
int gWaited, gAnim;
int gView, gSel, gEntry;
uint32_t gPrev;
int gRepeatAct = -1, gRepeatFrames;
std::string gMsg;            /* in the open window */

using Clock = std::chrono::steady_clock;   /* real time: turbo does not shorten it */
std::string gNotice;         /* what a shortcut did, at the top of the picture */
bool gNoticeWarn;
int gNoticeFrames;
Clock::time_point gNoticeUntil;

/* ---- export / import */
std::mutex gLock;
std::atomic<bool> gBusy{false};
std::string gPickExport, gPickImport;   /* dialog results for the game thread (gLock) */
struct Picture { std::string path; std::vector<uint8_t> png; };
std::vector<Picture> gTaken;            /* for the game thread (gLock) */
std::string gStatus;                    /* game thread */
bool gStatusWarn;
Clock::time_point gStatusUntil;          /* so long it stands in place of the help text, too */

std::string plural(size_t n) { return std::to_string(n) + (n == 1 ? " checkpoint" : " checkpoints"); }
void setStatus(const std::string& s, bool warn) {
    gStatus = s;
    gStatusWarn = warn;
    gStatusUntil = Clock::now() + std::chrono::seconds(15);
    fprintf(stderr, "fe10-checkpoint: %s\n", s.c_str());
}
void notice(const std::string& s, bool warn) {
    gNotice = s;
    gNoticeWarn = warn;
    gNoticeFrames = 0;
    gNoticeUntil = Clock::now() + std::chrono::seconds(3);
    fprintf(stderr, "fe10-checkpoint: shortcut: %s\n", s.c_str());
}
void pictureTaken(const std::string& path, const uint8_t* rgba, unsigned w, unsigned h) {   /* its own thread */
    std::vector<uint8_t> png = fe10_small_png(rgba, w, h, 256, 144);
    std::lock_guard lk{gLock};
    gTaken.push_back({path, std::move(png)});
}
void takePicture(const std::string& path) {   /* saved just now (checkpoints.cpp) */
    fe10_gamemenu_picture_changed(path);   /* the name may have been used before */
    fe10_gfx_request_picture(path, pictureTaken);
}
void ask(bool exporting) {
    if (gBusy.exchange(true)) return;
    std::thread([exporting] {
        const std::string r = exporting ? fe10_pick_folder("Choose where to put the exported checkpoints")
                                        : fe10_pick_checkpoints("Choose checkpoints (.checkpoint)");
        {
            std::lock_guard lk{gLock};
            (exporting ? gPickExport : gPickImport) = r;
        }
        gBusy = false;
    }).detach();
}
void doExport(const std::string& where) {
    const std::vector<Checkpoint>& list = fe10_checkpoints(true);
    if (list.empty()) return setStatus("There is no checkpoint to export yet.", true);
    const time_t t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    struct tm lt = {};
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char day[32];
    strftime(day, sizeof day, "%Y-%m-%d %H-%M", &lt);
    std::error_code ec;
    const std::string name = std::string("Radiant Dawn Checkpoints ") + day;
    fs::path dir = fs::path(where) / name;
    for (int i = 2; fs::exists(dir, ec); i++) dir = fs::path(where) / (name + " " + std::to_string(i));
    fs::create_directories(dir, ec);
    size_t n = 0;
    for (const Checkpoint& c : list) {
        std::vector<uint8_t> d;
        if (fe10_file_read(c.path, d, 4u << 20) && fe10_file_write((dir / fs::path(c.path).filename()).string(), d)) n++;
    }
    fprintf(stderr, "fe10-checkpoint: export folder %s\n", dir.make_preferred().string().c_str());
    const std::string to = "the new folder \"" + dir.filename().string() + "\"";   /* a whole path can be too wide for the page */
    if (n == list.size()) setStatus(plural(n) + " exported to " + to + ".", false);
    else setStatus("Only " + std::to_string(n) + " of " + plural(list.size()) + " could be written to " + to + ".", true);
}
void doImport(const std::string& paths) {
    size_t added = 0, known = 0, failed = 0;
    std::string why;
    for (size_t at = 0; at < paths.size();) {
        const size_t end = std::min(paths.find('\n', at), paths.size());
        std::string p = paths.substr(at, end - at);
        at = end + 1;
        if (!p.empty() && p.back() == '\r') p.pop_back();
        if (p.empty()) continue;
        bool k;
        const std::string err = fe10_checkpoint_import(p, &k);
        if (!err.empty()) failed++, why = fs::path(p).filename().string() + ": " + err;
        else if (k) known++;
        else added++;
    }
    std::string s;
    if (added || (!failed && !known)) s = plural(added) + " imported.";
    if (known) s += (s.empty() ? "" : " ") + plural(known) + (known == 1 ? " was" : " were") + " already here.";
    if (failed) s += (s.empty() ? "" : " ") + (failed > 1 ? std::to_string(failed) + " files could not be used. " : std::string()) + why;
    setStatus(s, failed > 0);
}

/* ---- the list */
void open(int view, int sel) {
    gOpen = true;
    gView = view, gSel = sel, gEntry = 0;
    gAnim = 0;
    gRepeatAct = -1;
    gMsg.clear();
    gPrev = fe10_input_actions();   /* the button that opened it is not a press inside */
    fe10_menu_sound("SFX_SYS_WINDOW_OPEN1");
    fprintf(stderr, "fe10-checkpoint: list open (%zu)\n", fe10_checkpoints().size());
}
void close() {
    gOpen = false;
    gSwallow = true;
}
void closeModMenu() {
    if (fe10_mods_menu_open()) fe10_mods_menu_toggle();
}
void openToLoad() {
    closeModMenu();
    gLoadFirst = true;
    gWant = true;
}
bool canSave() { return fe10_checkpoint_ready() != 0; }
int top() { return canSave() ? 1 : 0; }   /* rows above the checkpoints */
void to(int view, int sel) { gView = view, gSel = sel; }

GPopup window() {
    const std::vector<Checkpoint>& list = fe10_checkpoints();
    const bool map = canSave();
    GPopup p;
    p.anim = gAnim;
    p.width = 400;
    p.fit = true;
    p.rows = 5;
    p.load = fe10_checkpoint_picture;
    std::string confirm = "Select", note;
    if (gView == LIST) {
        p.title = "Checkpoints";
        if (map) p.items.push_back({"Save New Checkpoint", "", false, "", ""});
        else if (list.empty()) p.items.push_back({"No checkpoint yet", "", true, "", ""});
        for (const Checkpoint& c : list)
            p.items.push_back({fe10_checkpoint_label(c), "", false, fe10_checkpoint_when(c) + "   " + c.title, c.path});
        const bool onOne = gSel >= top() && gSel - top() < (int)list.size();
        if (!map && !onOne) p.help = "Checkpoints are saved on the map, in your own phase.";
        else if (!onOne) p.help = "Your normal saves stay untouched.", confirm = "Save";
        else p.help = map ? "Load, overwrite or delete this checkpoint." : "Load or delete this checkpoint.";
        note = list.empty() ? (map ? "No checkpoint yet" : "") : plural(list.size());
    } else if (gView == DELETE_ALL) {
        p.title = "Delete All Checkpoints";
        note = plural(list.size());
        p.help = "Delete all your checkpoints? This cannot be undone. Your normal saves and exported checkpoints stay.";
    } else {
        const Checkpoint& c = list[gEntry];
        p.big = c.path;
        p.title = c.number + ", Turn " + std::to_string(c.turn) + "   " + fe10_checkpoint_when(c);
        note = c.action.empty() ? c.title : c.action == "start" ? "Start of the turn" : c.action;
        if (gView == ENTRY) {
            p.items.push_back({"Load", "", false, "", ""});
            if (map) p.items.push_back({"Overwrite", "", false, "", ""});
            p.items.push_back({"Delete", "", false, "", ""});
            p.help = gSel == 0 ? "Goes back to this moment. What you did since your last save or checkpoint is lost."
                     : gSel == 1 && map ? "Replaces this checkpoint with this moment." : "Removes this checkpoint for good.";
        } else {
            p.help = gView == OVERWRITE ? "Overwrite this checkpoint with this moment?" : "Delete this checkpoint? This cannot be undone.";
        }
    }
    if (p.items.empty()) p.items = {{"No", "", false, "", ""}, {"Yes", "", false, "", ""}};
    if (!gMsg.empty()) note = gMsg;
    if (!note.empty()) p.notes.push_back(note);
    p.sel = gSel;
    p.hints = {{0, "Select"}, {2, "Back"}, {3, confirm}};
    return p;
}
void cancel() {
    fe10_menu_sound("SFX_SYS_CANCEL1");
    gMsg.clear();
    if (gView == LIST || gView == DELETE_ALL) close();
    else if (gView == ENTRY) to(LIST, gEntry + top());
    else to(ENTRY, gView == OVERWRITE ? 1 : 1 + top());
}
void confirm() {
    const std::vector<Checkpoint>& list = fe10_checkpoints();
    const bool map = canSave();
    bool good = true;
    gMsg.clear();
    if (gView == LIST && list.empty() && !map) {
        good = false;
    } else if (gView == DELETE_ALL) {
        if (gSel == 1) {
            size_t gone = 0;
            while (!list.empty() && fe10_checkpoint_delete((int)list.size() - 1)) gone++;
            good = list.empty();
            setStatus(good ? plural(gone) + " deleted." : "Not all checkpoints could be deleted.", !good);
            gMsg = gStatus;
        }
        if (gSel == 1 && fe10_checkpoint_can_load()) to(LIST, 0);
        else close();
    } else if ((gView == LIST && map && gSel == 0) || (gView == OVERWRITE && gSel == 1)) {
        const int i = fe10_checkpoint_save(gView == OVERWRITE ? gEntry : -1);
        good = i >= 0;
        gMsg = good ? "Checkpoint saved" : "The checkpoint could not be saved";
        to(LIST, good ? i + 1 : 0);
    } else if (gView == LIST) {
        gEntry = gSel - top();
        to(ENTRY, 0);
    } else if (gView == ENTRY && gSel == 0) {
        good = fe10_checkpoint_load(gEntry);
        if (good) close();
        else gMsg = "This checkpoint could not be loaded";
    } else if (gView == ENTRY) {
        to(gSel == 1 && map ? OVERWRITE : DELETE_, 0);
    } else if (gSel == 0) {
        to(ENTRY, gView == OVERWRITE ? 1 : 1 + top());
    } else {
        good = fe10_checkpoint_delete(gEntry);
        gMsg = good ? "Checkpoint deleted" : "The checkpoint could not be deleted";
        to(LIST, 0);
    }
    fe10_menu_sound(good ? "SFX_SYS_SELECT1" : "SFX_SYS_MISS1");
}
bool edge(uint32_t now, int a) { return (now & (1u << a)) && !(gPrev & (1u << a)); }
void frameOpen(int drawUi) {
    if ((gView != DELETE_ALL && !fe10_checkpoint_can_load()) || fe10_mods_menu_open()) return close();
    if (gView != LIST && gView != DELETE_ALL && gEntry >= (int)fe10_checkpoints().size()) to(LIST, 0);
    /* a list opened in the own phase can outlive it, and the other way round: the first row comes or goes */
    static bool wasMap;
    const bool map = canSave();
    if (gAnim > 0 && map != wasMap) {
        if (gView == LIST) gSel = std::max(0, gSel + (map ? 1 : -1));
        else if (gView == ENTRY || gView == OVERWRITE) to(ENTRY, 0);
    }
    wasMap = map;
    const uint32_t now = fe10_input_actions();
    int step = 0;   /* with auto-repeat for held directions */
    int held = -1;
    for (int a : {FE10_ACT_UP, FE10_ACT_DOWN}) {
        if (now & (1u << a)) held = a;
        if (edge(now, a)) gRepeatAct = a, gRepeatFrames = 0, step = a == FE10_ACT_UP ? -1 : 1;
    }
    if (!step && held >= 0 && held == gRepeatAct && ++gRepeatFrames >= 20 && gRepeatFrames % 5 == 0) step = held == FE10_ACT_UP ? -1 : 1;
    if (held < 0) gRepeatAct = -1;
    GPopup p = window();
    const int n = (int)p.items.size();
    gSel = p.sel = std::clamp(gSel, 0, n - 1);
    GPopupResult r;
    if (drawUi) r = fe10_gamemenu_popup(p);
    gAnim++;
    if (r.wheel) step = r.wheel;
    if (r.clicked >= 0 && r.clicked < n && r.clicked != gSel) step = r.clicked - gSel;   /* a second click takes it */
    if (step && gSel + step >= 0 && gSel + step < n) {
        gSel += step;
        gMsg.clear();
        fe10_menu_sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
    } else if (edge(now, FE10_ACT_CANCEL)) {
        cancel();
    } else if ((edge(now, FE10_ACT_CONFIRM) && !(drawUi && ImGui::GetIO().MouseClicked[0])) || r.clicked == gSel) {
        confirm();
    }
    gPrev = now;
}

/* ---- shortcuts */
bool keysOn() { return fe10_checkpoints_enabled() && fe10_setting_bool("checkpoints.keys", 1); }
void shortcut(int load) {   /* says what happened: no window is open that could */
    bool ok = false;
    std::string say;
    if (load) {
        const bool any = !fe10_checkpoints(true).empty(), can = fe10_checkpoint_can_load() != 0;
        ok = any && can && fe10_checkpoint_load(0);
        say = ok ? "Loading " + fe10_checkpoint_label(fe10_checkpoints()[0]) : !any ? "No checkpoint yet"
              : fe10_checkpoint_loading() ? "A checkpoint is being loaded" : can ? "The checkpoint could not be loaded"
              : "Can't load now: only in a chapter or in the main menu";
    } else {
        const bool can = canSave();
        const int i = can ? fe10_checkpoint_save(-1) : -1;
        ok = i >= 0;
        say = ok ? "Checkpoint saved: " + fe10_checkpoint_label(fe10_checkpoints()[i])
              : can ? "The checkpoint could not be saved" : "Can't save now: only in your own turn, with no menu open";
    }
    notice(say, !ok);
    fe10_menu_sound(ok ? "SFX_SYS_SELECT1" : "SFX_SYS_MISS1");
}
void scripted() {
    static const char* e = getenv("FE10_CHECKPOINTS_AT");
    if (!e) return;
    static int frame;
    frame++;
    const std::string all = e;
    for (size_t at = 0; at < all.size();) {
        const size_t end = std::min(all.find(';', at), all.size());
        const std::string item = all.substr(at, end - at);
        at = end + 1;
        const size_t c = item.find(':');
        if (c == std::string::npos || atoi(item.c_str()) != frame) continue;
        const std::string cmd = item.substr(c + 1);
        if (cmd.rfind("export:", 0) == 0) doExport(cmd.substr(7));
        else if (cmd.rfind("import:", 0) == 0) doImport(cmd.substr(7));
        else if (cmd == "list") gWant = true;
        else if (cmd == "save" || cmd == "load") fe10_checkpoint_key(cmd == "load");
        else if (cmd == "deleteall") gWantAll = true;
    }
}
void saveNow() {
    const int i = fe10_checkpoint_save(-1);
    if (i >= 0) setStatus("Saved: " + fe10_checkpoint_label(fe10_checkpoints()[i]), false);
    else setStatus("The checkpoint could not be saved.", true);
    fe10_menu_sound(i >= 0 ? "SFX_SYS_SELECT1" : "SFX_SYS_MISS1");
}
}  // namespace

extern "C" {
void fe10_checkpoint_request(void) { gWant = true; }
int fe10_checkpoint_overlay_open(void) { return gOpen || gSwallow; }
void fe10_checkpoint_key(int load) {
    if (keysOn() && !gOpen && !fe10_rewind_overlay_open() && !fe10_mods_menu_open()) gKey = load;
}
void fe10_checkpoint_ui_frame(int drawUi) {
    static bool sInit;
    if (!sInit) sInit = true, fe10_checkpoint_on_saved(takePicture);
    scripted();
    if (const int k = gKey.exchange(-1); k >= 0) shortcut(k);
    if (gSaveNow) gSaveNow = false, saveNow();
    std::string ex, im;
    std::vector<Picture> pics;
    {
        std::lock_guard lk{gLock};
        ex.swap(gPickExport);
        im.swap(gPickImport);
        pics.swap(gTaken);
    }
    for (const Picture& p : pics)
        if (fe10_checkpoint_set_picture(p.path, p.png)) {
            fe10_gamemenu_picture_changed(p.path);
            fprintf(stderr, "fe10-checkpoint: picture of %s (%zu bytes)\n", fs::path(p.path).filename().string().c_str(), p.png.size());
        }
    if (!ex.empty()) doExport(ex);
    if (!im.empty()) doImport(im);

    if (gSwallow && fe10_input_actions() == 0) gSwallow = false;
    if (gWantAll) {
        gWantAll = false;
        if (!gOpen && !fe10_checkpoints(true).empty()) open(DELETE_ALL, 0);
    }
    if (!gWant || gOpen) gWaited = 0;
    if (gWant && !gOpen && !fe10_mods_menu_open()) {
        /* from the map menu: the free cursor comes back a few frames later */
        const bool ready = canSave() || (++gWaited > 30 && fe10_checkpoint_can_load());
        if (fe10_checkpoints_enabled() && ready) {
            gWant = false;
            const bool any = !fe10_checkpoints(true).empty();
            open(LIST, gLoadFirst && any && canSave() ? 1 : 0);
            gLoadFirst = false;
        } else if (gWaited > 120) {
            gWant = gLoadFirst = false;
            fe10_menu_sound("SFX_SYS_MISS1");
        }
    }
    if (gOpen) frameOpen(drawUi);
    else if (Clock::now() < gNoticeUntil && drawUi) fe10_gamemenu_message(gNotice, gNoticeFrames++, gNoticeWarn);
}

/* Advanced View (mods.cpp) */
void fe10_checkpoint_menu(void) {
    bool on = fe10_checkpoints_enabled() != 0;
    if (ImGui::Checkbox("Checkpoints", &on)) fe10_setting_set("checkpoints.enabled", on ? "on" : "off"), fe10_settings_save();
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Save at any moment of your own phase and load it again later, also after closing the game.");
    if (!on) return;
    bool keys = keysOn();
    if (ImGui::Checkbox("Shortcuts: save a checkpoint, load the newest (keys: Controls)", &keys))
        fe10_setting_set("checkpoints.keys", keys ? "on" : "off"), fe10_settings_save();
    const bool any = !fe10_checkpoints().empty();
    auto button = [](const char* label, bool can) {
        ImGui::BeginDisabled(!can);
        const bool hit = ImGui::Button(label);
        ImGui::EndDisabled();
        return hit;
    };
    if (button("Save new checkpoint", canSave())) gSaveNow = true;
    ImGui::SameLine();
    if (button("Load checkpoint...", any && fe10_checkpoint_can_load())) openToLoad();
    if (button("Export checkpoints...", any && !gBusy)) ask(true);
    ImGui::SameLine();
    if (button("Import checkpoints...", !gBusy)) ask(false);
    if (button("Delete all checkpoints...", any && !gBusy)) closeModMenu(), gWantAll = true;
    if (!gStatus.empty()) ImGui::TextWrapped("%s", gStatus.c_str());
}
}  // extern "C"

/* mod menu page "Rewind and Checkpoints", below the rewind rows (rewind_ui.cpp) */
void fe10_rows_checkpoints(GRows& r) {
    r.push_back(grow_toggle("Checkpoints", "checkpoints.enabled",
                            "Save at any moment of your own phase and load it again later, also after closing the game. "
                            "On the map: map menu, Checkpoints."));
    if (!fe10_checkpoints_enabled()) return;
    const bool any = !fe10_checkpoints().empty();
    auto add = [&](const char* label, void (*act)(), const char* help, bool enabled) {
        GRow g = grow_action(label, act, help);
        g.enabled = enabled;
        r.push_back(g);
    };
    add("Save New Checkpoint", [] { gSaveNow = true; }, "Saves this moment. Only on the map, in your own phase.", canSave());
    add("Load Checkpoint...", openToLoad,
        "Closes this menu and opens the list. Possible at any time in a chapter, on the title screen and in the main menu.",
        any && fe10_checkpoint_can_load());
    /* the status line is the last one of the page, mostly out of sight: the result also takes the
       place of the help text of these two rows, where the selection is */
    const bool result = gBusy || (!gStatus.empty() && Clock::now() < gStatusUntil);
    bool w;
    const std::string status = result ? fe10_checkpoints_status(&w) : "";
    add("Export Checkpoints...", [] { ask(true); }, result ? status.c_str() : "Copies all your checkpoints into a new folder, one file each.", any && !gBusy);
    add("Import Checkpoints...", [] { ask(false); },
        result ? status.c_str() : "Adds checkpoint files, also from another computer or system. Your own checkpoints stay.", !gBusy);
    add("Delete All Checkpoints...", [] { closeModMenu(), gWantAll = true; },
        "Closes this menu and asks before anything is deleted. A single one is deleted in the list (Load Checkpoint).", any && !gBusy);
    r.push_back(grow_toggle("Shortcuts", "checkpoints.keys",
                            "One key saves a checkpoint, another one loads the newest at once, without asking.", 1));
    if (keysOn()) {
        r.push_back(fe10_input_control_row(FE10_ACT_CHECKPOINT_SAVE));
        r.push_back(fe10_input_control_row(FE10_ACT_CHECKPOINT_LOAD));
    }
}
std::string fe10_checkpoints_status(bool* warn) {
    *warn = gBusy || (!gStatus.empty() && gStatusWarn);
    if (!fe10_checkpoints_enabled()) return "";
    const size_t n = fe10_checkpoints().size();
    return gBusy ? "A dialog is open (it may be behind the game window)." : !gStatus.empty() ? gStatus
           : n ? "You have " + plural(n) + "." : "No checkpoint yet.";
}
