/* Mod layer: mod folder, texture replacement switches and the overlay menu. docs/port/MODS.md.

   Textures are replaced by Aurora (aurora::texture, lib/gfx/texture_replacement.cpp): when the
   game binds a GX texture, Aurora hashes its bytes and looks for a registered file named
   tex1_{w}x{h}_{texhash}[_{tluthash}]_{fmt}.png|.dds (the Dolphin texture pack scheme). This
   file only decides WHICH folders are registered:

     <user dir>/mods/<mod>/mod.ini              optional: [mod] name, description, priority,
                                                 default = on|off, variants = a,b (then all
                                                 folders below live in <mod>/<variant>/),
                                                 labels = A,B (menu names of the variants)
     <user dir>/mods/<mod>/files/...            disc file overlay (dvd_rvl.cpp, at start)
     <user dir>/mods/<mod>/videos/<name>.webm   replacement movies (hdmovie.cpp, HD_MOVIES.md)
     <user dir>/mods/<mod>/textures/portraits/   Face/ portraits and their parts
     <user dir>/mods/<mod>/textures/illustrations/  illust/ support/ending art
     <user dir>/mods/<mod>/textures/fonts/       Fonts/*.cms glyph sheets (sharp text)
     <user dir>/mods/<mod>/textures/other/       everything else (also files directly in textures/
                                                 and any unknown subfolder)
     <user dir>/mods/<mod>/textures/icons/       window/icon*.cms sheets: item, weapon, skill and
                                                 affinity icons (+ their flash palettes)
     <user dir>/mods/<mod>/textures/<cat>-original/  only for "categories = ignore" mods: what the
                                                 mod shows while category <cat> is set to original
                                                 (button-icons: its glyphs on the original icons)

   Switches (settings.ini, see settings.cpp):
     [textures] portraits / illustrations / fonts / other / icons = hd | original   (default hd)
     [textures] hd_folder = <folder>   "Load HD Textures" (Textures page): a texture pack used where
                                       it is (Dolphin layout, any subfolders, or a mod-style
                                       textures/ folder), as mod "hd-folder"; nothing is copied
     [mods] <mod folder name> = on | off                             (default on)

   Every (mod, category) pair is one Aurora ReplacementGroup, registered or unregistered when a
   switch changes. Aurora drops its converted-texture caches on (un)registration, so a switch
   takes effect on the next bind, without reloading game files.

   Hotkeys (main thread, SDL): F1 opens/closes the menu, F2 flips all texture categories between
   hd and original (A/B comparison). */
#include "fe10/hdmovie.h"
#include "fe10/mods.h"
#include "fe10/setup.h"
#include "fe10/input.h"
#include "fe10/rewind.h"
#include "fe10/gamemenu.h"

#include <dolphin/gx.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXAurora.h>
#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <aurora/texture.hpp>
#include <imgui.h>
#include <imgui_internal.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#ifndef _WIN32
#include <dlfcn.h>
#endif

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <string>
#include <sys/stat.h>
#include <vector>

extern "C" {   /* texpack.cpp */
void fe10_texpack_pick_async(void);
int fe10_texpack_poll(char* buf, size_t n);
int fe10_texpack_busy(void);
void fe10_texpack_open_mods_dir(void);
}
extern "C" {   /* modtools.cpp */
void fe10_pick_folder_async(const char* prompt);
int fe10_pick_folder_poll(char* buf, size_t n);
int fe10_pick_folder_busy(void);
int fe10_bmgen_available(char* why, size_t n);
int fe10_bmgen_start(void);
int fe10_bmgen_poll(char* text, size_t n);
}
std::string fe10_input_bind_text(int action, int col);   /* input.cpp */

namespace {
constexpr const char* kCats[] = {"portraits", "illustrations", "fonts", "other", "icons", "labels"};
constexpr const char* kCatNames[] = {"Portraits", "Illustrations", "Fonts", "Other (map, menus, 3D)",
                                     "Icons (items, weapons, skills)", "Text labels (Time, Turn, HP ...)"};
constexpr int kNumCats = 6;
constexpr int kOther = 3;
constexpr const char* kButtonIcons = "button-icons"; /* tools/mods/button_icons */
constexpr const char* kSharpFont = "sharp-font";     /* tools/mods/font_build.py */
constexpr const char* kBattleModels = "battle-models"; /* tools/mods/build_battle_models.py */
constexpr const char* kHdFolder = "hd-folder";       /* [textures] hd_folder */

struct Mod {
    std::string id;   /* folder name */
    std::string root; /* folder outside the mods folder ("Load HD Textures"); "" = <mods>/<id> */
    std::string name, description;
    int priority = 0;
    bool ignoreCats = false; /* mod.ini "categories = ignore": own switch only (xbox-buttons) */
    std::string catDir[kNumCats]; /* empty = no textures in this category */
    std::string origDir[kNumCats]; /* textures/<cat>-original: ignoreCats mods, category set to original */
    std::string loadedDir[kNumCats]; /* the folder the group was loaded from ("" = none) */
    std::vector<std::string> extraDirs; /* unknown subfolders of textures/: counted as "other" */
    bool loaded[kNumCats] = {};
    aurora::texture::ReplacementGroup group[kNumCats];
    size_t files[kNumCats] = {};
    std::vector<std::string> variants; /* mod.ini "variants": subfolders <mod>/<variant>/ */
    std::vector<std::string> labels;   /* mod.ini "labels": menu names of the variants (same order;
                                          folder names stay stable so settings.ini keeps working) */
    std::string variant;               /* the one the texture groups were scanned from */
    bool hasVideos = false;            /* <mod>[/<variant>]/videos: replacement movies */
    bool hasFiles = false;             /* <mod>[/<variant>]/files: game file overlay (restart) */
};

std::vector<Mod> gMods;
std::string gModsDir;
std::string gPackStatus;   /* last "Load HD Textures" result */
std::string gInstallStatus; /* last "Add texture pack..." result (texpack.cpp) */
std::string gGenStatus;    /* battle model generator (modtools.cpp) */
int gGenState;             /* 0 idle, 1 running */
std::atomic<bool> gDirty{true}, gMenu{false}, gFlip{false};
bool gInit;

bool isFile(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
bool isDir(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
std::vector<std::string> listDir(const std::string& p, bool dirs) {
    std::vector<std::string> out;
    if (DIR* d = opendir(p.c_str())) {
        while (dirent* e = readdir(d)) {
            if (e->d_name[0] == '.') continue;
            if (isDir(p + "/" + e->d_name) == dirs) out.push_back(e->d_name);
        }
        closedir(d);
    }
    std::sort(out.begin(), out.end());
    return out;
}
void readModIni(Mod& m, const std::string& path) {
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return;
    char buf[512];
    while (fgets(buf, sizeof buf, f)) {
        std::string l(buf);
        while (!l.empty() && (l.back() == '\n' || l.back() == '\r')) l.pop_back();
        size_t eq = l.find('=');
        if (eq == std::string::npos || l[0] == ';' || l[0] == '#' || l[0] == '[') continue;
        auto t = [](std::string s) {
            size_t a = s.find_first_not_of(" \t"), b = s.find_last_not_of(" \t");
            return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
        };
        std::string k = t(l.substr(0, eq)), v = t(l.substr(eq + 1));
        if (k == "name") m.name = v;
        else if (k == "description") m.description = v;
        else if (k == "priority") m.priority = atoi(v.c_str());
        else if (k == "categories") m.ignoreCats = v == "ignore";
        else if (k == "labels")
            for (size_t a = 0; a <= v.size();) {
                size_t b = v.find(',', a);
                if (b == std::string::npos) b = v.size();
                m.labels.push_back(t(v.substr(a, b - a)));
                a = b + 1;
            }
    }
    fclose(f);
}

void scan();
void rescanMods() {
    for (Mod& m : gMods)
        for (int c = 0; c < kNumCats; c++) aurora::texture::unregister_replacements(m.group[c]);
    scan();
    gDirty = true;
}

void fill(Mod& m) {
    for (int c = 0; c < kNumCats; c++) m.catDir[c].clear(), m.origDir[c].clear();
    m.extraDirs.clear();
    m.variant = fe10_mod_variant(gModsDir.c_str(), m.id.c_str());
    std::string root = (m.root.empty() ? gModsDir + "/" + m.id : m.root) + (m.variant.empty() ? "" : "/" + m.variant);
    std::string tex = root + "/textures";
    m.hasFiles = isDir(root + "/files");
    m.hasVideos = isDir(root + "/videos");   /* played by hdmovie.cpp */
    if (!m.root.empty() && !isDir(tex)) {
        /* a pack folder from "Load HD Textures": the chosen folder itself; the category folders
           when it has them (it is a mod's textures/), else everything in it (Aurora loads any
           subfolders) counts as "other" */
        tex = root;
        bool cats = false;
        for (const std::string& sub : listDir(tex, true))
            for (int i = 0; i < kNumCats; i++) cats |= sub == kCats[i];
        if (!cats) {
            m.catDir[kOther] = tex;
            return;
        }
    }
    if (isDir(tex)) {
        for (const std::string& sub : listDir(tex, true)) {
            int c = -1;
            int o = -1;
            for (int i = 0; i < kNumCats; i++) {
                if (sub == kCats[i]) c = i;
                if (sub == std::string(kCats[i]) + "-original") o = i;
            }
            if (c >= 0) m.catDir[c] = tex + "/" + sub;
            else if (o >= 0) m.origDir[o] = tex + "/" + sub;
            else m.extraDirs.push_back(tex + "/" + sub);
        }
        /* loose files in textures/ belong to "other" (only when there is no category folder) */
        bool any = !m.extraDirs.empty();
        for (int c = 0; c < kNumCats; c++) any |= !m.catDir[c].empty() || !m.origDir[c].empty();
        if (!any) m.catDir[kOther] = tex;
    } else if (!m.hasFiles && !m.hasVideos && !isFile(gModsDir + "/" + m.id + "/mod.ini") && m.variant.empty()) {
        /* a texture pack dropped in as it is (e.g. a Dolphin pack folder): the whole folder,
           searched recursively for tex1_*.png/.dds, counts as "other" */
        m.catDir[kOther] = root;
    }
}

void scan() {
    gMods.clear();
    gModsDir = fe10_mods_dir();
    for (const std::string& id : listDir(gModsDir, true)) {
        Mod m;
        m.id = id;
        m.name = id;
        readModIni(m, gModsDir + "/" + id + "/mod.ini");
        std::string vl = fe10_mod_variants(gModsDir.c_str(), id.c_str());
        for (size_t a = 0; a < vl.size();) {
            size_t b = vl.find(',', a);
            if (b == std::string::npos) b = vl.size();
            std::string v = vl.substr(a, b - a);
            v.erase(0, v.find_first_not_of(' '));
            v.erase(v.find_last_not_of(' ') + 1);
            if (!v.empty()) m.variants.push_back(v);
            a = b + 1;
        }
        fill(m);
        fprintf(stderr, "fe10: mod '%s' (%s)%s%s%s%s%s%s%s%s\n", id.c_str(), m.name.c_str(),
                m.variant.empty() ? "" : " variant ", m.variant.c_str(), m.catDir[0].empty() ? "" : " portraits",
                m.catDir[1].empty() ? "" : " illustrations", m.catDir[2].empty() ? "" : " fonts",
                m.catDir[kOther].empty() && m.extraDirs.empty() ? "" : " other",
                m.catDir[4].empty() && m.origDir[4].empty() ? "" : " icons", m.catDir[5].empty() ? "" : " labels");
        gMods.push_back(std::move(m));
    }
    std::string ext = fe10_setting("textures.hd_folder", "");
    while (ext.size() > 1 && (ext.back() == '/' || ext.back() == '\\')) ext.pop_back();
    if (!ext.empty() && isDir(ext)) {
        bool dup = false;   /* the folder of an installed mod: that mod already loads it */
        for (const Mod& o : gMods) dup |= ext == gModsDir + "/" + o.id || ext == gModsDir + "/" + o.id + "/textures";
        if (!dup) {
            Mod m;
            m.id = kHdFolder;
            m.root = ext;
            size_t sl = ext.find_last_of("/\\");
            m.name = "HD textures (" + (sl == std::string::npos ? ext : ext.substr(sl + 1)) + ")";
            m.priority = 5;   /* above the packs in the mods folder, below the button icons */
            fill(m);
            fprintf(stderr, "fe10: HD texture folder %s\n", ext.c_str());
            gMods.push_back(std::move(m));
        }
    }
}
/* a mod that only brings textures (an HD pack): listed on the Textures page, not under Mods */
bool isTexPack(const Mod& m) {
    if (m.hasFiles || m.ignoreCats || m.id == kButtonIcons || m.id == kSharpFont || m.id == kBattleModels) return false;
    bool any = !m.extraDirs.empty();
    for (int c = 0; c < kNumCats; c++) any |= !m.catDir[c].empty();
    return any;
}
const Mod* findMod(const char* id) {
    for (const Mod& m : gMods)
        if (m.id == id) return &m;
    return nullptr;
}
std::string modLabel(const Mod& m) {
    if (m.id == "hd-textures") return "HD Textures (Upscale)";   /* the pack's mod.ini name is German */
    return m.name;
}
/* any tex1_*.png / .dds within a few folder levels (a check before a folder is used as a pack) */
bool hasTextures(const std::string& dir, int depth = 4) {
    int dirs = 0;
    std::vector<std::string> todo{dir};
    for (size_t i = 0; i < todo.size() && dirs < 400; i++, dirs++) {
        DIR* d = opendir(todo[i].c_str());
        if (!d) continue;
        while (dirent* e = readdir(d)) {
            if (e->d_name[0] == '.') continue;
            std::string n = e->d_name, p = todo[i] + "/" + n;
            if (isDir(p)) {
                if (std::count(p.begin() + dir.size(), p.end(), '/') <= depth) todo.push_back(p);
                continue;
            }
            if (n.compare(0, 5, "tex1_") == 0 && n.size() > 4) {
                std::string ext = n.substr(n.size() - 4);
                for (char& c : ext) c = (char)tolower((unsigned char)c);
                if (ext == ".png" || ext == ".dds") {
                    closedir(d);
                    return true;
                }
            }
        }
        closedir(d);
    }
    return false;
}
/* the in-game button of the danger zone (Wii B tapped alone on the free map cursor, input.cpp) */
std::string dangerButton() {
    std::string pad = fe10_input_bind_text(FE10_ACT_WII_B, 1), key = fe10_input_bind_text(FE10_ACT_WII_B, 0);
    std::string t = pad != "-" ? pad + " (controller)" : "";
    if (key != "-") t += (t.empty() ? "" : " or ") + key + " (keyboard)";
    return t.empty() ? "Wii B" : t;
}
void loadHdFolder(const std::string& path) {
    if (path.empty()) return;   /* cancelled */
    if (!hasTextures(path)) {
        gPackStatus = "No HD textures (tex1_*.png / .dds) in " + path + ".";
        return;
    }
    fe10_setting_set("textures.hd_folder", path.c_str());
    fe10_setting_set((std::string("mods.") + kHdFolder).c_str(), "on");
    fe10_settings_save();
    rescanMods();
    gPackStatus = "HD textures loaded from " + path + ".";
    fprintf(stderr, "fe10: %s\n", gPackStatus.c_str());
}

bool catOn(int c) { return strcmp(fe10_setting((std::string("textures.") + kCats[c]).c_str(), "hd"), "original") != 0; }
bool modOn(const Mod& m) { return fe10_mod_enabled(gModsDir.c_str(), m.id.c_str()); }
/* the folder (mod, category) is loaded from now: "" = nothing. A "categories = ignore" mod keeps
   its textures when the category is set to original, from <cat>-original/ when it has one. */
std::string wantDir(const Mod& m, int c) {
    if (!modOn(m)) return "";
    if (catOn(c)) return m.catDir[c].empty() && (c != kOther || m.extraDirs.empty()) ? "" : m.catDir[c] + "|hd";
    if (!m.ignoreCats) return "";
    if (!m.origDir[c].empty()) return m.origDir[c];
    return m.catDir[c].empty() && (c != kOther || m.extraDirs.empty()) ? "" : m.catDir[c] + "|hd";
}

void apply() {
    for (Mod& m : gMods) {
        if (!m.variants.empty() && m.variant != fe10_mod_variant(gModsDir.c_str(), m.id.c_str())) {
            for (int c = 0; c < kNumCats; c++) {
                aurora::texture::unregister_replacements(m.group[c]);
                m.group[c] = {};
                m.loaded[c] = false;
                m.loadedDir[c].clear();
            }
            fill(m);
        }
        for (int c = 0; c < kNumCats; c++) {
            std::string dir = wantDir(m, c);
            if (dir == m.loadedDir[c]) continue;
            if (m.loaded[c]) {
                aurora::texture::unregister_replacements(m.group[c]);
                m.group[c] = {};
            }
            bool want = !dir.empty();
            bool hd = want && dir.size() > 3 && dir.compare(dir.size() - 3, 3, "|hd") == 0;
            if (want) {
                aurora::texture::ReplacementOptions opt{.priority = m.priority};
                m.group[c] = {};
                std::string d0 = hd ? m.catDir[c] : dir;
                if (!d0.empty()) m.group[c] = aurora::texture::load_replacement_directory(d0, opt);
                if (c == kOther && hd)
                    for (auto& d : m.extraDirs) {
                        auto g = aurora::texture::load_replacement_directory(d, opt);
                        m.group[c].registrations.insert(m.group[c].registrations.end(), g.registrations.begin(),
                                                        g.registrations.end());
                    }
                m.files[c] = m.group[c].registrations.size();
            } else {
                aurora::texture::unregister_replacements(m.group[c]);
                m.group[c] = {};
            }
            m.loaded[c] = want;
            m.loadedDir[c] = dir;
        }
    }
}

void flipAll() {
    bool anyOn = false;
    for (int c = 0; c < kNumCats; c++) anyOn |= catOn(c);
    for (int c = 0; c < kNumCats; c++) fe10_setting_set((std::string("textures.") + kCats[c]).c_str(), anyOn ? "original" : "hd");
    fe10_setting_set("textures.movies", anyOn ? "original" : "hd");
    fprintf(stderr, "fe10: textures -> %s\n", anyOn ? "original" : "hd");
}

/* ---- overlay menu ---- */

/* one settings key as a row of radio buttons (value strings vals[], first = default) */
bool radioRow(const char* label, const char* key, const char* const* vals, const char* const* names, int n,
              const char* const* tips = nullptr, float col = 190.f) {
    std::string cur = fe10_setting(key, vals[0]);
    bool changed = false;
    ImGui::PushID(key);
    ImGui::TextUnformatted(label);
    ImGui::SameLine(col);
    for (int i = 0; i < n; i++) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(names[i], cur == vals[i])) {
            fe10_setting_set(key, vals[i]);
            changed = true;
        }
        if (tips && tips[i] && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tips[i]);
    }
    ImGui::PopID();
    return changed;
}
bool onOff(const char* label, const char* key, const char* tip, int def = 0) {
    bool on = fe10_setting_bool(key, def);
    bool changed = ImGui::Checkbox(label, &on);
    if (changed) fe10_setting_set(key, on ? "on" : "off");
    if (tip && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tip);
    return changed;
}

/* ---- tempo and text (gameplay.cpp; settings [speed] [battle] [text]) ---- */
void tempoMenu(bool& changed) {
    static const char* kMapV[] = {"original", "fast"};
    static const char* kMapN[] = {"Game option", "Fast"};
    static const char* kMapT[] = {"Follows the game's \"Game Speed\" option.",
                                  "Units always move at the fast speed (Game Speed \"Fast\")."};
    changed |= radioRow("Units on the map", "speed.map", kMapV, kMapN, 2, kMapT);
    static const char* kF4V[] = {"1", "1.5", "2", "3"};
    static const char* kF4N[] = {"1x", "1.5x", "2x", "3x"};
    changed |= radioRow("Battle scenes", "speed.battle", kF4V, kF4N, 4);
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Speed while a full battle scene plays (battle dialogue stays normal).");
    static const char* kF3V[] = {"1", "2", "3"};
    static const char* kF3N[] = {"1x", "2x", "3x"};
    static const char* kE4V[] = {"1", "2", "3", "5"};
    static const char* kE4N[] = {"1x", "2x", "3x", "5x"};
    changed |= radioRow("Enemy phase", "speed.enemy", kE4V, kE4N, 4);
    bool eb = fe10_setting_bool("speed.enemy_button", 0) != 0;
    if (ImGui::Checkbox("A button changes the enemy phase speed", &eb)) {
        fe10_setting_set("speed.enemy_button", eb ? "on" : "off");
        changed = true;
    }
    changed |= radioRow("EXP and level-up animation", "speed.windows", kF3V, kF3N, 3);
    ImGui::TextDisabled("Dialogue always runs at normal speed; the turbo key overrides all of these.");
}
void dangerMenu(bool& changed) {
    std::string tip = "Shows every tile any enemy can attack on its next turn (like marking single enemies in the "
                      "game, but for all of them). In game: press " + dangerButton() + " on the map.";
    changed |= onOff("Danger zone", "map.danger_zone", tip.c_str());
    ImGui::TextDisabled("In game: %s on the map switches it on or off.", dangerButton().c_str());
    static const char* kDcV[] = {"original", "yellow", "green", "pink", "white"};
    static const char* kDcN[] = {"Orange (game)", "Yellow", "Green", "Pink", "White"};
    changed |= radioRow("Danger zone colour", "map.danger_color", kDcV, kDcN, 5);
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("Colour of the danger zone border and tiles. Orange is the game's own colour, the same "
                          "as the attack range of a selected enemy.");
}
void mapMenu(bool& changed) {
    changed |= onOff("Hidden items", "map.hidden_items",
                     "Marks tiles with buried treasure (not found yet) with a soft golden glow. "
                     "Spoiler: shows every hidden item in the chapter.");
    changed |= onOff("Always find treasure", "map.treasure_sure",
                     "A unit that waits on a tile with buried treasure always finds it. In the original game "
                     "the search is a random roll and can fail.");
}
void textMenu(bool& changed) {
    static const char* kAnV[] = {"game", "map", "off"};
    static const char* kAnN[] = {"Game option", "Map only", "Off"};
    static const char* kAnT[] = {"Follows the game's \"Animation\" option (including per-unit settings).",
                                 "Battles always play as short map animations, no battle scene.",
                                 "Battles without animation, only the result."};
    changed |= radioRow("Battle animations", "battle.anims", kAnV, kAnN, 3, kAnT);
    changed |= onOff("Instant text", "text.instant",
                     "Whole pages appear at once, without pauses (like Text Speed \"Max\").");
    static const char* kAuV[] = {"off", "slow", "normal", "fast"};
    static const char* kAuN[] = {"Off", "Slow", "Normal", "Fast"};
    changed |= radioRow("Auto-advance", "text.auto", kAuV, kAuN, 4);
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("Pages turn by themselves after a reading pause; long pages wait longer.");
    changed |= onOff("Skip read dialogue", "text.skip_read",
                     "Conversations whose text was already shown in full skip themselves "
                     "(like pressing the skip button). New conversations play normally.");
    ImGui::TextDisabled("Cutscenes: skip with Wii + as in the original (default key P, pad Start).");
    dangerMenu(changed);
}

/* ---- graphics (settings.ini [graphics]) ----
   resolution = window | 1 | 2 | 3 | 4 | 6 | 8   internal (EFB) resolution: the window's pixels (Retina,
                                          default) or a multiple of the game's 640x480-class
                                          frame buffer; applied live (Aurora VISetFrameBufferScale)
   msaa = 1 | 4                           anti-aliasing (WebGPU allows 1 or 4 samples), restart
   anisotropy = 1 | 2 | 4 | 8 | 16        texture filtering, restart
   vsync = on | off                       live
   aspect = stretch | 4:3 | 16:9          screen shape (docs/port/WIDESCREEN.md): stretch and 4:3
                                          switch live; 16:9 changes what the game draws, restart */
constexpr const char* kResVals[] = {"window", "1", "2", "3", "4", "6", "8"};
#ifdef _WIN32
constexpr const char* kResNames[] = {"Window", "1x (Original)", "2x", "3x", "4x", "6x", "8x"};
#else
constexpr const char* kResNames[] = {"Window (Retina)", "1x (Original)", "2x", "3x", "4x", "6x", "8x"};
#endif
constexpr int kNumRes = 7;   /* 6x/8x are above a Retina window: supersampling (the frame is
                                drawn larger and filtered down when shown, smoother edges) */
int resIndex() {
    std::string v = fe10_setting("graphics.resolution", "window");
    for (int i = 0; i < kNumRes; i++)
        if (v == kResVals[i]) return i;
    return 0;
}
int gAppliedRes = -1, gAppliedVsync = -1, gAppliedAspect = -1;
/* VILockAspectRatio: declared by Aurora's vi.h, implemented by
   port/aurora-patches/0001-vi-lock-aspect-ratio.patch. Weak, so an unpatched Aurora still links
   (16:9 then fills the window like "stretch"). */
#pragma weak VILockAspectRatio
#pragma weak VIUnlockAspectRatio
/* the game's widescreen screen is 796x456 virtual pixels squeezed into its 608x456 frame buffer
   (2D x' = 304 + (x - 304) * 608/796, map tiles 32 -> 24.44 px, rJ fn_8007E84C / fn_8007E9BC) */
constexpr int kWideW = 796, kWideH = 456;
int presentAspect() {
    /* what the game draws is fixed at boot: a 16:9 game stays 16:9 and a 4:3 game never gets
       the anamorphic frame until a restart */
    int boot = fe10_aspect_boot();
    if (boot == FE10_ASPECT_16_9) return boot;
    int now = fe10_aspect_setting();
    return now == FE10_ASPECT_16_9 ? boot : now;
}
void applyAspect() {
    int a = presentAspect();
    if (a == gAppliedAspect) return;
    gAppliedAspect = a;
    if (a == FE10_ASPECT_STRETCH) {
        AuroraSetViewportPolicy(AURORA_VIEWPORT_STRETCH);
        if (VIUnlockAspectRatio) VIUnlockAspectRatio();
    } else {
        AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT);
        if (a == FE10_ASPECT_16_9) {
            if (VILockAspectRatio) VILockAspectRatio(kWideW, kWideH);
            else fprintf(stderr, "fe10: Aurora without VILockAspectRatio (port/aurora-patches): 16:9 fills the window\n");
        } else if (VIUnlockAspectRatio) {
            VIUnlockAspectRatio();
        }
    }
    fprintf(stderr, "fe10: aspect %s\n", a == FE10_ASPECT_16_9 ? "16:9" : a == FE10_ASPECT_4_3 ? "4:3" : "stretch");
}
float gSceneFactor = 1.f;   /* clock factor of the scene's tempo (gameplay.cpp), this frame */
void applyGraphics() {
    applyAspect();
    int r = resIndex();
    if (r != gAppliedRes) {
        VISetFrameBufferScale(r == 0 ? 0.f : (float)atoi(kResVals[r]));
        gAppliedRes = r;
        fprintf(stderr, "fe10: internal resolution %s\n", kResNames[r]);
    }
    /* turbo and fast forward run with vsync off (it would cap them at the display rate) */
    int v = fe10_setting_bool("graphics.vsync", 0) && !fe10_input_turbo() && !fe10_os_fast() && gSceneFactor <= 1.f ? 1 : 0;
    if (v != gAppliedVsync) {
        aurora_enable_vsync(v != 0);
        gAppliedVsync = v;
    }
}
int gStartMsaa = 1, gStartAniso = 16;

void graphicsMenu(bool& changed) {
    int r = resIndex();
    ImGui::TextUnformatted("Internal resolution");
    for (int i = 0; i < kNumRes; i++) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(kResNames[i], r == i)) {
            fe10_setting_set("graphics.resolution", kResVals[i]);
            changed = true;
        }
    }
    {
        static const char* kAsVals[] = {"stretch", "4:3", "16:9"};
        static const char* kAsNames[] = {"Fill window", "4:3", "16:9 widescreen"};
        int as = fe10_aspect_setting();
        ImGui::TextUnformatted("Aspect ratio");
        ImGui::SameLine(160);
        for (int i = 0; i < 3; i++) {
            if (i) ImGui::SameLine();
            if (ImGui::RadioButton(kAsNames[i], as == i)) fe10_setting_set("graphics.aspect", kAsVals[i]), changed = true;
        }
        if ((as == FE10_ASPECT_16_9) != (fe10_aspect_boot() == FE10_ASPECT_16_9))
            ImGui::TextColored(ImVec4(1.f, 0.8f, 0.3f, 1.f), "Switching 16:9 on/off takes effect after a restart");
        if (getenv("FE10_ASPECT") && *getenv("FE10_ASPECT"))
            ImGui::TextDisabled("FE10_ASPECT=%s overrides this setting", getenv("FE10_ASPECT"));
    }
    AuroraWindowSize ws = aurora_get_window_size();
    ImGui::TextDisabled("Frame buffer %ux%u, window %ux%u", ws.fb_width, ws.fb_height, ws.native_fb_width, ws.native_fb_height);
    int msaa = fe10_setting_int("graphics.msaa", 1) >= 4 ? 4 : 1;
    ImGui::TextUnformatted("Anti-aliasing");
    ImGui::SameLine(160);
    if (ImGui::RadioButton("Off", msaa == 1)) fe10_setting_set_int("graphics.msaa", 1), changed = true;
    ImGui::SameLine();
    if (ImGui::RadioButton("4x MSAA", msaa == 4)) fe10_setting_set_int("graphics.msaa", 4), changed = true;
    int an = fe10_setting_int("graphics.anisotropy", 16);
    ImGui::TextUnformatted("Texture filter");
    ImGui::SameLine(160);
    static const int kAn[] = {1, 4, 16};
    static const char* kAnN[] = {"Bilinear", "4x aniso.", "16x aniso."};
    for (int i = 0; i < 3; i++) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(kAnN[i], an == kAn[i])) fe10_setting_set_int("graphics.anisotropy", kAn[i]), changed = true;
    }
    if (fe10_setting_int("graphics.msaa", 1) != gStartMsaa || fe10_setting_int("graphics.anisotropy", 16) != gStartAniso)
        ImGui::TextColored(ImVec4(1.f, 0.8f, 0.3f, 1.f), "Anti-aliasing / texture filter take effect after a restart");
    bool vs = fe10_setting_bool("graphics.vsync", 0) != 0;
    if (ImGui::Checkbox("VSync (prevents tearing; turbo turns it off while active)", &vs)) {
        fe10_setting_set("graphics.vsync", vs ? "on" : "off");
        changed = true;
    }
    /* key stays in [map] (settings.ini written by older versions keep working) */
    changed |= onOff("Battle models on the map", "map.battle_models_on_map",
                     "Draws units on the map with their detailed battle scene models instead of the small "
                     "map models, with the map animations carried over (needs the Battle Models: Map "
                     "Animations mod).", 1);
    ImGui::TextDisabled("Battle models take effect after a restart.");
}

extern "C" int fe10_enemy_speed_badge(char* buf, int n);   /* gameplay.cpp */
/* top right: turbo as a fast-forward symbol (two triangles, drawn as vectors so it stays sharp
   at any window size), without text; else the enemy phase speed badge (text) */
void turboBadge() {
    char b[32] = "";
    bool turbo = fe10_input_turbo() != 0;
    if (!turbo && !fe10_enemy_speed_badge(b, sizeof b)) return;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImGuiIO& io = ImGui::GetIO();
    float fs = io.DisplaySize.y * 0.03f;
    if (fs < 13.f) fs = 13.f;
    ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.f, b);
    float icon = turbo ? ts.y * 1.25f : 0.f;          /* width of the two triangles */
    float w = icon + ts.x;                            /* turbo: ts.x is 0 (empty text) */
    ImVec2 p(io.DisplaySize.x - w - fs, fs * 0.6f);
    dl->AddRectFilled(ImVec2(p.x - fs * 0.45f, p.y - fs * 0.2f), ImVec2(p.x + w + fs * 0.45f, p.y + ts.y + fs * 0.2f),
                      IM_COL32(0, 0, 0, 140), fs * 0.3f);
    const ImU32 col = IM_COL32(255, 230, 120, 255);
    if (turbo) {
        float h = ts.y * 0.62f, top = p.y + (ts.y - h) * 0.5f, tw = icon * 0.5f;
        for (int i = 0; i < 2; i++) {
            float x = p.x + i * tw;
            dl->AddTriangleFilled(ImVec2(x, top), ImVec2(x + tw, top + h * 0.5f), ImVec2(x, top + h), col);
        }
    }
    dl->AddText(ImGui::GetFont(), fs, ImVec2(p.x + icon, p.y), col, b);
}

/* crashreport.cpp: after the player chose "Continue" past a memory error, a notice for 10 s
   (with the report folder), then a small badge for the rest of the session */
extern "C" {
int fe10_crash_recovered(void);
unsigned long fe10_crash_skipped(void);
int fe10_crash_new_frame(void);
int fe10_crash_frame_now(void);
const char* fe10_crash_last_report(void);
}
void crashBadge() {
    int n = fe10_crash_recovered();
    if (!n) return;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImGuiIO& io = ImGui::GetIO();
    float fs = io.DisplaySize.y * 0.026f;
    if (fs < 12.f) fs = 12.f;
    char b[1500];
    bool fresh = fe10_crash_frame_now() - fe10_crash_new_frame() < 600;
    if (fresh)
        snprintf(b, sizeof b,
                 "Memory error skipped (%d so far) - the game may be unstable.\n"
                 "Make a Battle Save in a NEW slot. Report: crash_reports/%s",
                 n, strrchr(fe10_crash_last_report(), '/') ? strrchr(fe10_crash_last_report(), '/') + 1 : fe10_crash_last_report());
    else
        snprintf(b, sizeof b, "Unstable: %d memory error%s skipped", n, n == 1 ? "" : "s");
    ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.f, b);
    ImVec2 p = fresh ? ImVec2((io.DisplaySize.x - ts.x) * 0.5f, io.DisplaySize.y - ts.y - fs * 1.2f)
                     : ImVec2(fs, io.DisplaySize.y - ts.y - fs * 0.8f);
    dl->AddRectFilled(ImVec2(p.x - fs * 0.5f, p.y - fs * 0.3f), ImVec2(p.x + ts.x + fs * 0.5f, p.y + ts.y + fs * 0.3f),
                      IM_COL32(90, 0, 0, fresh ? 210 : 150), fs * 0.3f);
    dl->AddText(ImGui::GetFont(), fs, p, IM_COL32(255, 210, 160, 255), b);
}

/* FE10_MENU_ONLY=<section>: open only that section of the menu (screenshots of every page) */
bool header(const char* name, bool defaultOpen = true) {
    static const char* only = getenv("FE10_MENU_ONLY");
    if (only && *only) ImGui::SetNextItemOpen(strcmp(only, name) == 0, ImGuiCond_Always);
    return ImGui::CollapsingHeader(name, defaultOpen ? ImGuiTreeNodeFlags_DefaultOpen : 0);
}

void menu() {
    bool open = gMenu.load();
    if (!open || !fe10_gamemenu_classic()) return;
    ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_FirstUseEver);
    {
        ImVec2 ds = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowSize(ImVec2(ds.x * 0.55f > 620.f ? 620.f : ds.x * 0.55f, ds.y * 0.85f), ImGuiCond_FirstUseEver);
        /* at least 60% of the window high and 520 wide (an older imgui.ini may remember less) */
        ImGui::SetNextWindowSizeConstraints(ImVec2(ds.x < 520.f ? ds.x : 520.f, ds.y * 0.6f), ImVec2(FLT_MAX, FLT_MAX));
    }
    if (ImGui::Begin("FE10 Mods", &open)) {
        bool changed = false;
        if (ImGui::Button("Back to the game-style menu")) fe10_gamemenu_set_classic(0);
        ImGui::SameLine();
        ImGui::TextDisabled("Hold Select+Start on a controller, %s on the keyboard", fe10_input_key_name(FE10_ACT_MENU).c_str());
        if (header("Graphics")) graphicsMenu(changed);
        if (header("Textures")) {
            if (ImGui::Button(fe10_pick_folder_busy() ? "Load HD Textures (choosing ...)" : "Load HD Textures...") && !fe10_pick_folder_busy())
                fe10_pick_folder_async("Choose the folder with the HD textures (tex1_*.png / .dds files, Dolphin texture pack format):");
            if (const char* f = fe10_setting("textures.hd_folder", ""); f && *f) {
                ImGui::SameLine();
                ImGui::TextDisabled("%s", f);
                ImGui::SameLine();
                if (ImGui::SmallButton("Remove")) {
                    fe10_setting_set("textures.hd_folder", "");
                    rescanMods();
                    changed = true;
                }
            }
            if (!gPackStatus.empty()) ImGui::TextDisabled("%s", gPackStatus.c_str());
            for (int c = 0; c < kNumCats; c++) {
                int v = catOn(c) ? 1 : 0;
                ImGui::TextUnformatted(kCatNames[c]);
                ImGui::SameLine(200);
                ImGui::PushID(c);
                if (ImGui::RadioButton("Original", v == 0)) v = 0, changed = true;
                ImGui::SameLine();
                if (ImGui::RadioButton("HD", v == 1)) v = 1, changed = true;
                ImGui::PopID();
                if (changed) fe10_setting_set((std::string("textures.") + kCats[c]).c_str(), v ? "hd" : "original");
            }
            ImGui::TextDisabled("F2: switch everything between Original and HD (key under Controls)");
            /* button-icons mod (tools/mods/button_icons): own switch + variant, both live */
            const Mod* bi = nullptr;
            for (const Mod& m : gMods)
                if (m.id == kButtonIcons) bi = &m;
            ImGui::TextUnformatted("Button icons");
            if (!bi) {
                ImGui::SameLine(200);
                ImGui::TextDisabled("Original (mod \"%s\" not installed)", kButtonIcons);
            } else {
                std::string cur = modOn(*bi) ? std::string(fe10_mod_variant(gModsDir.c_str(), kButtonIcons)) : "";
                ImGui::PushID(kButtonIcons);
                ImGui::Indent();
                if (ImGui::RadioButton("Original", cur.empty())) fe10_setting_set("mods.button-icons", "off"), changed = true;
                for (const std::string& v : bi->variants) {
                    ImGui::SameLine();
                    if (ImGui::RadioButton(v.c_str(), cur == v)) {
                        fe10_setting_set("mods.button-icons", "on");
                        fe10_setting_set("mods.button-icons.variant", v.c_str());
                        changed = true;
                    }
                }
                ImGui::TextDisabled("Icons follow the default bindings (Controls page)");
                ImGui::Unindent();
                ImGui::PopID();
            }
        }
        if (header("Mods")) {
            if (gMods.empty()) ImGui::TextDisabled("No mods in %s", gModsDir.c_str());
            for (Mod& m : gMods) {
                bool on = modOn(m);
                if (ImGui::Checkbox(m.name.c_str(), &on)) {
                    fe10_setting_set(("mods." + m.id).c_str(), on ? "on" : "off");
                    changed = true;
                }
                ImGui::SameLine();
                ImGui::TextDisabled("%zu/%zu/%zu/%zu/%zu", m.files[0], m.files[1], m.files[2], m.files[3], m.files[4]);
                if (!m.description.empty() && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", m.description.c_str());
                if (!m.variants.empty()) {
                    std::string cur = fe10_mod_variant(gModsDir.c_str(), m.id.c_str());
                    ImGui::Indent();
                    ImGui::PushID(m.id.c_str());
                    for (size_t vi = 0; vi < m.variants.size(); vi++) {
                        const std::string& v = m.variants[vi];
                        const std::string& lab = vi < m.labels.size() && !m.labels[vi].empty() ? m.labels[vi] : v;
                        if (ImGui::RadioButton(lab.c_str(), cur == v)) {
                            fe10_setting_set(("mods." + m.id + ".variant").c_str(), v.c_str());
                            changed = true;
                        }
                        ImGui::SameLine();
                    }
                    ImGui::NewLine();
                    if (m.hasFiles) ImGui::TextDisabled("Replaced game files switch after a restart");
                    ImGui::PopID();
                    ImGui::Unindent();
                }
            }
            {
                char why[1024] = "";
                bool can = fe10_bmgen_available(why, sizeof why) != 0 && gGenState != 1;
                ImGui::BeginDisabled(!can);
                if (ImGui::Button(findMod(kBattleModels) ? "Regenerate Battle Models" : "Generate Battle Models")) {
                    if (fe10_bmgen_start()) gGenState = 1, gGenStatus = "Generating battle models: starting ...";
                }
                ImGui::EndDisabled();
                if (!gGenStatus.empty()) ImGui::TextDisabled("%s", gGenStatus.c_str());
                else if (!can && gGenState != 1) ImGui::TextDisabled("%s", why);
            }
            if (ImGui::Button("Set Mod Folder...")) fe10_modbuild_show(FE10_WIN_FOLDER);
            ImGui::SameLine();
            if (ImGui::Button(fe10_modbuild_have_pack() ? "Regenerate HD Pack..." : "Generate HD Pack...")) fe10_modbuild_show(FE10_WIN_PACK);
            if (ImGui::Button("Rescan mods folder")) {
                rescanMods();
                changed = true;
            }
            ImGui::SameLine();
            if (ImGui::Button(fe10_texpack_busy() ? "Adding texture pack..." : "Add texture pack...") && !fe10_texpack_busy())
                fe10_texpack_pick_async();
            ImGui::SameLine();
            if (ImGui::Button("Open mods folder")) fe10_texpack_open_mods_dir();
            if (!gInstallStatus.empty()) ImGui::TextDisabled("%s", gInstallStatus.c_str());
        }
        if (header("Speed")) {
            fe10_input_speed_menu();
            ImGui::Separator();
            tempoMenu(changed);
        }
        if (header("Text and battles")) textMenu(changed);
        if (header("Map")) mapMenu(changed);
        {   /* FE10_MENU=rewind: scroll to this section once (screenshots) */
            static int sScroll = getenv("FE10_MENU") && strcmp(getenv("FE10_MENU"), "rewind") == 0 ? 3 : 0;
            if (sScroll > 0 && --sScroll == 0) ImGui::SetScrollHereY(0.05f);
        }
        if (header("Rewind")) fe10_rewind_menu();
        if (header("Game rules", false)) {
            static const char* kLvVals[] = {"original", "fixed", "max"};
            static const char* kLvNames[] = {"Random (original)", "Average", "Maximum"};
            static const char* kLvTips[] = {
                "As in the game: one roll per stat against its growth rate.",
                "Fixed, no randomness: each stat rises as often as its growth rate gives on average "
                "(40% = about every second or third level). The same unit always gets the same stats.",
                "Every stat with a growth rate above 0 rises on every level-up."};
            int lv = fe10_levelup_mode();
            ImGui::TextUnformatted("Level-ups");
            ImGui::SameLine(160);
            for (int i = 0; i < 3; i++) {
                if (i) ImGui::SameLine();
                if (ImGui::RadioButton(kLvNames[i], lv == i)) fe10_setting_set("rules.levelups", kLvVals[i]), changed = true;
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", kLvTips[i]);
            }
            ImGui::TextDisabled("Stat caps and the bonus EXP rules still apply");
            changed |= onOff("Unlock Hard on new game", "rules.unlock_hard",
                             "Hard can be chosen when starting a new game. In the original it is locked "
                             "until the game was cleared on Normal. Save files are not changed.", 1);
        }
        /* FE10_MENU=2: start with the input page open (screenshots) */
        static bool sOpenInput = getenv("FE10_MENU") && atoi(getenv("FE10_MENU")) == 2;
        if (sOpenInput) ImGui::SetNextItemOpen(true, ImGuiCond_Once);
        if (header("Controls", false)) fe10_input_menu();
        if (header("Touch", false)) fe10_touch_menu();
#if !defined(FE10_IOS)
        if (header("Saves", false)) fe10_saves_menu();
#endif
        if (changed) {
            fe10_settings_save();
            gDirty = true;
        }
    }
    ImGui::End();
    if (!open) gMenu = false;
}
} // namespace

extern "C" {
void fe10_mods_init(void) {
    fe10_settings_load();
    scan();
    if (getenv("FE10_MENU")) gMenu = true; /* open the menu at start (tests, screenshots) */
    /* FE10_PRINT_WINID=1: the macOS window number, for `screencapture -l N` (captures only this
       window, including the overlay and MSAA output, which FE10_SHOT cannot read back) */
#if defined(__APPLE__) && !defined(FE10_IOS)
    if (getenv("FE10_PRINT_WINID"))
        if (SDL_Window* w = aurora_get_window())
            if (void* nsw = SDL_GetPointerProperty(SDL_GetWindowProperties(w), SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr))
            {
                /* [nsw windowNumber] without the ObjC headers (their BOOL clashes with the SDK's) */
                auto reg = (void* (*)(const char*))dlsym(RTLD_DEFAULT, "sel_registerName");
                auto send = (long (*)(void*, void*))dlsym(RTLD_DEFAULT, "objc_msgSend");
                if (reg && send) fprintf(stderr, "fe10: window number %ld\n", send(nsw, reg("windowNumber")));
            }
#endif
    gInit = true;
    gDirty = true;
}
void fe10_mods_event(const void* ev) {
    (void)ev;   /* hotkeys (menu F1, texture flip F2) are input actions now (input.cpp) */
}
void fe10_mods_flip_textures(void) { gFlip = true; }
void fe10_mods_gfx_config(void* c) {
    AuroraConfig* cfg = (AuroraConfig*)c;
    gStartMsaa = fe10_setting_int("graphics.msaa", 1) >= 4 ? 4 : 1;
    gStartAniso = fe10_setting_int("graphics.anisotropy", 16);
    if (gStartAniso < 1) gStartAniso = 1;
    if (gStartAniso > 16) gStartAniso = 16;
    if (const char* m = getenv("FE10_MSAA")) gStartMsaa = atoi(m) >= 4 ? 4 : 1;
    cfg->msaa = (uint32_t)gStartMsaa;
    cfg->maxTextureAnisotropy = (uint16_t)gStartAniso;
    cfg->vsync = fe10_setting_bool("graphics.vsync", 0) != 0 && !getenv("FE10_FAST");
}
extern "C" void fe10_watchdog_tick(void);   /* os_min.cpp */
/* one log line per window size: logical size, pixels drawn, pixel density, display scale and mode
   (HiDPI check: a 4K screen at 250 % must render at its physical pixels, not the logical ones) */
static void logWindowSize(void) {
    SDL_Window* w = aurora_get_window();
    if (!w) return;
    int lw = 0, lh = 0, pw = 0, ph = 0;
    SDL_GetWindowSize(w, &lw, &lh);
    SDL_GetWindowSizeInPixels(w, &pw, &ph);
    static int lastPw = -1, lastPh = -1, n;
    if ((pw == lastPw && ph == lastPh) || n >= 20) return;
    lastPw = pw, lastPh = ph, n++;
    const SDL_DisplayMode* dm = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(w));
    fprintf(stderr, "fe10: window %dx%d, %dx%d pixels (density %.2f, display scale %.2f, display %dx%d, %s, %s)\n", lw, lh, pw, ph,
            SDL_GetWindowPixelDensity(w), SDL_GetWindowDisplayScale(w), dm ? dm->w : 0, dm ? dm->h : 0,
            (SDL_GetWindowFlags(w) & SDL_WINDOW_FULLSCREEN) ? "fullscreen" : "window", SDL_GetCurrentVideoDriver());
}

void fe10_mods_frame(void) {
    fe10_watchdog_tick();
    logWindowSize();
    if (!gInit) return;
    /* FE10_TEX_FLIP=N[,M..]: press F2 at these frames (tests without a keyboard) */
    static int frame;
    static const char* flipAt = getenv("FE10_TEX_FLIP");
    ++frame;
    for (const char* p = flipAt; p && *p;) {
        if (atoi(p) == frame) gFlip = true;
        p = strchr(p, ',');
        if (p) p++;
    }
    if (gFlip.exchange(false)) {
        flipAll();
        fe10_settings_save();
        gDirty = true;
    }
    /* Aurora opens an ImGui frame only when it presents an XFB; never call ImGui outside it */
    /* render skipping (gx_aurora.cpp): the ImGui frame of the last drawn frame stays open; draw it once */
    bool ui = ImGui::GetCurrentContext() && GImGui->WithinFrameScope && !fe10_gfx_skipping();
    static bool sReported;
    if (getenv("FE10_MENU") && !sReported && frame > 300) {
        fprintf(stderr, "fe10: imgui %s\n", ui ? "frame active" : (ImGui::GetCurrentContext() ? "no frame" : "no context"));
        sReported = true;
    }
    /* FE10_SET_AT="F:section.key=value;...": change a setting at frame F (tests of live switches) */
    for (const char* p = getenv("FE10_SET_AT"); p && *p;) {
        const char* c = strchr(p, ':');
        const char* e = strchr(p, ';');
        if (!e) e = p + strlen(p);
        if (c && c < e && atoi(p) == frame) {
            std::string kv(c + 1, e);
            size_t q = kv.find('=');
            if (q != std::string::npos && kv.substr(0, q) == "textures.hd_folder") {
                loadHdFolder(kv.substr(q + 1));   /* like a folder picked in "Load HD Textures" */
            } else if (q != std::string::npos) {
                fe10_setting_set(kv.substr(0, q).c_str(), kv.substr(q + 1).c_str());
                fprintf(stderr, "fe10: frame %d set %s\n", frame, kv.c_str());
                gDirty = true; /* mod and texture switches apply like a menu change */
            }
        }
        p = *e ? e + 1 : e;
    }
    {   /* "Add texture pack...": status text; rescan once an install has finished */
        char st[1024];
        bool done = fe10_texpack_poll(st, sizeof st);
        gInstallStatus = st;
        if (done) {
            rescanMods();
            fprintf(stderr, "fe10: texture pack: %s\n", st);
        }
    }
    {   /* "Load HD Textures" dialog result; battle model generator (modtools.cpp) */
        char b[1024];
        if (!fe10_modbuild_choosing() && fe10_pick_folder_poll(b, sizeof b)) loadHdFolder(b);
        if (gGenState == 1 && frame % 15 == 0) {
            int g = fe10_bmgen_poll(b, sizeof b);
            gGenStatus = b;
            gGenState = g == 1 ? 1 : 0;
            if (g == 2) rescanMods();
        }
    }
    fe10_input_frame();
    gSceneFactor = fe10_gameplay_frame();
    fe10_input_set_scene_speed(gSceneFactor);
    fe10_rewind_ui_frame(ui);
    fe10_saves_frame();
    fe10_gamemenu_frame(ui);
    applyGraphics();
    if (ui) menu();
    if (ui) fe10_modbuild_frame();   /* "Generate HD Pack", "Set Mod Folder" ... window (modbuild.cpp) */
    if (ui) turboBadge();
    if (ui) crashBadge();
    if (ui) fe10_touch_draw();   /* touch overlay (touch.cpp), above the game and the menu */
    if (gDirty.exchange(false)) apply();
}
int fe10_mods_menu_open(void) { return gMenu.load() || fe10_modbuild_open(); }
void fe10_mods_menu_toggle(void) { gMenu = !gMenu.load(); }
}

/* modbuild.cpp: the HD texture folder chosen on the setup page or in its window ("" = none) */
void fe10_mods_hd_folder_set(const char* path) {
    if (path && *path && gInit) {
        loadHdFolder(path);
        return;
    }
    fe10_setting_set("textures.hd_folder", path ? path : "");
    if (path && *path) fe10_setting_set((std::string("mods.") + kHdFolder).c_str(), "on");
    fe10_settings_save();
    if (gInit) rescanMods();
}

/* ---------------- game-style menu (gamemenu.cpp): pages owned by the mod layer ---------------- */

std::string fe10_mods_find_texture(const std::string& key, int cat) {
    if (cat < 0 || cat >= kNumCats) cat = kOther;
    const Mod* best = nullptr;
    std::string hit;
    for (const Mod& m : gMods) {
        std::string want = wantDir(m, cat);
        if (want.empty()) continue;
        if (best && m.priority <= best->priority) continue;
        std::vector<std::string> dirs;
        bool hd = want.size() > 3 && want.compare(want.size() - 3, 3, "|hd") == 0;
        if (!hd) dirs.push_back(want);
        else if (!m.catDir[cat].empty()) dirs.push_back(m.catDir[cat]);
        if (hd && cat == kOther) dirs.insert(dirs.end(), m.extraDirs.begin(), m.extraDirs.end());
        for (const std::string& d : dirs) {
            std::string p = d + "/" + key + ".png";
            struct stat st;
            if (stat(p.c_str(), &st) == 0) {
                best = &m;
                hit = p;
                break;
            }
        }
    }
    return hit;
}

extern "C" void fe10_mods_settings_changed(void) { gDirty = true; }
extern "C" int fe10_present_aspect(void) { return presentAspect(); }

void fe10_rows_graphics(GRows& r) {
    r.push_back(grow_choice("Internal resolution", "graphics.resolution", {kResVals, kResVals + kNumRes},
                            {kResNames, kResNames + kNumRes},
                            "How sharp the 3D picture is drawn. Window = your screen's pixels; 6x/8x draw larger "
                            "and filter down (smoother edges, slower)."));
    r.push_back(grow_choice("Aspect ratio", "graphics.aspect", {"stretch", "4:3", "16:9"}, {"Fill window", "4:3", "16:9"},
                            "16:9 is the game's own widescreen mode. Switching 16:9 on or off needs a restart."));
    r.back().cur = fe10_aspect_setting() == FE10_ASPECT_16_9 ? 2 : fe10_aspect_setting() == FE10_ASPECT_4_3 ? 1 : 0;
    if ((fe10_aspect_setting() == FE10_ASPECT_16_9) != (fe10_aspect_boot() == FE10_ASPECT_16_9))
        r.push_back(grow_info("Switching 16:9 on/off takes effect after a restart.", true));
    r.push_back(grow_choice("Anti-aliasing", "graphics.msaa", {"1", "4"}, {"Off", "4x MSAA"},
                            "Smooths jagged edges of the 3D models (restart needed)."));
    r.push_back(grow_choice("Texture filter", "graphics.anisotropy", {"1", "4", "16"}, {"Bilinear", "4x aniso.", "16x aniso."},
                            "Keeps textures sharp at flat angles (restart needed).", "16"));
    if (fe10_setting_int("graphics.msaa", 1) != gStartMsaa || fe10_setting_int("graphics.anisotropy", 16) != gStartAniso)
        r.push_back(grow_info("Anti-aliasing / texture filter take effect after a restart.", true));
    r.push_back(grow_toggle("Start in fullscreen", "graphics.fullscreen", "The game starts in fullscreen (" + fe10_input_key_name(FE10_ACT_FULLSCREEN) + " switches during play).", 1));
    r.push_back(grow_toggle("VSync", "graphics.vsync", "Prevents tearing. Turbo turns it off while it is active."));
    /* key stays in [map] (older settings.ini files keep working) */
    r.push_back(grow_toggle("Battle models on the map", "map.battle_models_on_map",
                            "Draws units with their detailed battle models instead of the small map models (restart needed).", 1));
    r.push_back(grow_toggle("Portraits in base unit panels", "ui.prep_portraits",
                            "Base Items and Skills screens: the unit panel shows the unit's portrait instead of "
                            "the small turning map model.", 1));
}

/* "Generate / Regenerate Battle Models" (modtools.cpp runs tools/mods/build_battle_models.py) */
static void fe10_rows_bmgen(GRows& r, bool have) {
    char why[1024] = "";
    bool can = fe10_bmgen_available(why, sizeof why) != 0;
    GRow g = grow_action(have ? "Regenerate Battle Models" : "Generate Battle Models", [] {
        if (gGenState == 1) return;
        if (fe10_bmgen_start()) gGenState = 1, gGenStatus = "Generating battle models: starting ...";
        else {
            char b[1024] = "";
            fe10_bmgen_poll(b, sizeof b);
            gGenStatus = b;
        }
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, can ? std::string(have ? "Builds the animations of all battle models again" : "Builds the animations of all battle models")
                 + " from your game files: 1 to 10 minutes, depending on your machine. Restart the game afterwards."
           : std::string(why));
    g.enabled = can && gGenState != 1;
    r.push_back(g);
    if (!gGenStatus.empty())
        r.push_back(grow_info(gGenStatus, gGenStatus.compare(0, 18, "Generating failed:") == 0 || gGenStatus.compare(0, 17, "Generating failed") == 0));
}

/* a mod with variants as one choice: Off, then its variants (button icons, sharp fonts) */
static GRow modChoice(const Mod& m, const std::string& label, const std::string& help) {
    GRow row;
    row.kind = GRow::Choice;
    row.label = label;
    row.names = {"Off"};
    std::vector<std::string> vals = {""};
    std::string cur = modOn(m) ? std::string(fe10_mod_variant(gModsDir.c_str(), m.id.c_str())) : "";
    for (size_t i = 0; i < m.variants.size(); i++) {
        row.names.push_back(i < m.labels.size() && !m.labels[i].empty() ? m.labels[i] : m.variants[i]);
        vals.push_back(m.variants[i]);
    }
    if (m.variants.empty()) row.names.push_back("On"), vals.push_back("on");
    for (size_t i = 0; i < vals.size(); i++)
        if (vals[i] == cur || (i == 1 && m.variants.empty() && modOn(m))) row.cur = (int)i;
    std::string id = m.id;
    bool variants = !m.variants.empty();
    row.set = [id, vals, variants](int i) {
        if (i <= 0) fe10_setting_set(("mods." + id).c_str(), "off");
        else {
            fe10_setting_set(("mods." + id).c_str(), "on");
            if (variants) fe10_setting_set(("mods." + id + ".variant").c_str(), vals[i].c_str());
        }
        fe10_settings_save();
        gDirty = true;
    };
    row.help = help;
    return row;
}

void fe10_rows_textures(GRows& r) {
    /* fonts, button icons and the Original/HD compare first (2026-12-20 request) */
    if (const Mod* sf = findMod(kSharpFont))
        r.push_back(modChoice(*sf, "Sharp fonts",
                              "The game's fonts redrawn at 4x from a vector font. Switching takes effect after a restart."));
    else
        r.push_back(grow_info("Sharp fonts: Off (mod \"sharp-font\" not installed)."));
    if (const Mod* bi = findMod(kButtonIcons)) {
        GRow row = modChoice(*bi, "Button icons", "Button prompts in the game's help bars, drawn as Xbox, PlayStation or Switch buttons.");
        row.names[0] = "Original";
        r.push_back(row);
    } else {
        r.push_back(grow_info("Button icons: Original (mod \"button-icons\" not installed)."));
    }
    r.push_back(grow_action("Compare Original / HD", [] { gFlip = true; },
                            "Switches every category between Original and HD at once (key F2)."));
    /* HD texture packs: a folder chosen here, and the packs in the mods folder */
    r.push_back(grow_action(fe10_pick_folder_busy() ? "Load HD Textures (choosing a folder ...)" : "Load HD Textures",
                            [] {
                                fe10_pick_folder_async("Choose the folder with the HD textures (tex1_*.png / .dds files, "
                                                       "Dolphin texture pack format):");
                                fe10_menu_sound("SFX_SYS_SELECT1");
                            },
                            "Choose the folder with your HD textures (a Dolphin texture pack: tex1_*.png / .dds "
                            "files). The folder is used where it is, nothing is copied."));
    r.push_back(grow_action("Add texture pack...", [] {
        if (!fe10_texpack_busy()) fe10_texpack_pick_async();
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Copies an HD texture pack (a folder or .zip with tex1_*.png/.dds files in Dolphin's format) into the "
       "mods folder and turns it on."));
    if (!gInstallStatus.empty()) r.push_back(grow_info(gInstallStatus));
    std::string folder = fe10_setting("textures.hd_folder", "");
    for (Mod& m : gMods) {
        if (!isTexPack(m)) continue;
        GRow row;
        row.kind = GRow::Toggle;
        row.label = "   " + modLabel(m);
        row.names = {"Off", "On"};
        row.cur = modOn(m) ? 1 : 0;
        std::string id = m.id;
        row.set = [id](int v) {
            fe10_setting_set(("mods." + id).c_str(), v ? "on" : "off");
            fe10_settings_save();
            gDirty = true;
        };
        row.help = m.id == kHdFolder ? "HD textures from " + folder + "."
                   : m.description.empty() ? "HD texture pack in the mods folder (\"" + m.id + "\")." : m.description;
        r.push_back(row);
    }
    if (!folder.empty())
        r.push_back(grow_action("   Remove HD textures folder", [] {
            fe10_setting_set("textures.hd_folder", "");
            fe10_settings_save();
            rescanMods();
            gPackStatus.clear();
            fe10_menu_sound("SFX_SYS_SELECT1");
        }, "Stops using " + folder + " (the folder itself is not touched)."));
    if (!gPackStatus.empty()) r.push_back(grow_info(gPackStatus, gPackStatus.compare(0, 3, "No ") == 0));
    for (int c = 0; c < kNumCats; c++) {
        GRow row = grow_choice(kCatNames[c], (std::string("textures.") + kCats[c]).c_str(), {"original", "hd"},
                               {"Original", "HD"}, "");
        row.cur = catOn(c) ? 1 : 0;
        row.help = c == 2   ? "Sharp font sheets (from the HD pack or a font mod)."
                   : c == 3 ? "Maps, menus, windows, 3D models and effects."
                   : c == 4 ? "Item, weapon, skill and affinity icons: smoothly redrawn (HD) or the original pixel icons."
                   : c == 5 ? "Words drawn as pictures (Time, Clear, Turn, Hit/Dmg/Crt, HP, status tabs, map help): "
                              "re-set with a matching font (HD) or the original small pixel lettering."
                            : "Upscaled artwork from the HD pack.";
        r.push_back(row);
    }
}

/* below the (last) mod with replacement movies, so that everything about the movies is in one place */
static void rowsMovies(GRows& r, bool on) {
    /* the Blu-ray has only Japanese sound, the supported disc (US) only English; other videos: unknown */
    const bool bluray = fe10_modbuild_movies() > 0;
    GRow sound = grow_choice("Movie language", "textures.movie_sound", {"video", "game"},
                             {bluray ? "Japanese" : "Video", "English"},
                             bluray ? "Japanese: the sound of the Blu-ray. English: the sound of the original game."
                                    : "Video: the sound of the replacement movie. English: the sound of the original "
                                      "game, also for a video without sound.", "video");
    if (!on) sound.cur = 1;   /* the original movies play */
    sound.enabled = on;
    r.push_back(sound);
    r.push_back(grow_choice("Subtitles", "textures.movie_subtitles", {"off", "on"}, {"Off", "On"},
                            "The game's English subtitles for the story movies.", "on"));
}
/* the movies from the player's Blu-ray (modbuild.cpp); not there once all of them are */
static void rowBluray(GRows& r) {
    const int st = fe10_modbuild_state();
    const bool busy = st == FE10_BUILD_RUNNING || st == FE10_BUILD_MOVIES;
    if (!busy && fe10_modbuild_movies() == 10) return;
    r.push_back(grow_action(busy ? "Import HD Movies (working ...)" : "Import HD Movies from Blu-ray", [] {
        fe10_modbuild_show(FE10_WIN_MOVIES);
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, busy ? "Shows how far it is. Each movie is used as soon as it is done."
            : "Converts the movies of your own Blu-ray \"Fire Emblem HD Movie Collection\" for the game."));
}

void fe10_rows_mods(GRows& r) {
    bool any = false;
    const bool hd = strcmp(fe10_setting("textures.movies", "hd"), "original") != 0;   /* F2 */
    const Mod* lastMovies = nullptr;
    bool moviesOn = false;
    /* the converter's folder is there before its first movie */
    auto noMovies = [](const Mod& m) { return m.hasVideos && m.id == "hd-movies" && !fe10_modbuild_movies(); };
    for (const Mod& m : gMods)
        if (m.hasVideos && !noMovies(m)) {
            lastMovies = &m;
            moviesOn |= hd && modOn(m);
        }
    for (Mod& m : gMods) {
        if (!m.hasVideos && (isTexPack(m) || m.id == kButtonIcons || m.id == kSharpFont)) continue;   /* Textures page */
        if (noMovies(m)) continue;
        any = true;
        if (m.id == kBattleModels) {   /* one switch: the models (as on the Graphics page) with their map animations */
            GRow row = grow_toggle("Battle Models", "map.battle_models_on_map",
                                   "Draws units on the map with their detailed battle models (restart needed).", 1);
            auto set = row.set;
            row.set = [set](int v) {
                if (v) fe10_setting_set((std::string("mods.") + kBattleModels).c_str(), "on"), gDirty = true;
                set(v);
            };
            r.push_back(row);
            fe10_rows_bmgen(r, true);
            continue;
        }
        GRow row;
        row.kind = GRow::Toggle;
        row.label = m.name;
        row.names = {"Off", "On"};
        row.cur = modOn(m) && (hd || !m.hasVideos) ? 1 : 0;
        std::string id = m.id;
        const bool videos = m.hasVideos;
        row.set = [id, videos](int v) {
            fe10_setting_set(("mods." + id).c_str(), v ? "on" : "off");
            if (videos) {
                if (v) {   /* switched on: with their own sound */
                    fe10_setting_set("textures.movies", "hd");
                    fe10_setting_set("textures.movie_sound", "video");
                }
                fe10_hdmovie_switch(id.c_str(), v);
            }
            fe10_settings_save();
            gDirty = true;
        };
        row.help = !m.description.empty() ? m.description
                   : m.hasVideos ? "Movies from the mod folder \"" + m.id + "\" in place of the original ones."
                                 : "Mod folder \"" + m.id + "\".";
        r.push_back(row);
        if (!m.variants.empty()) {
            GRow v;
            v.kind = GRow::Choice;
            v.label = "   Variant";
            std::string cur = fe10_mod_variant(gModsDir.c_str(), m.id.c_str());
            for (size_t i = 0; i < m.variants.size(); i++) {
                v.names.push_back(i < m.labels.size() && !m.labels[i].empty() ? m.labels[i] : m.variants[i]);
                if (m.variants[i] == cur) v.cur = (int)i;
            }
            std::vector<std::string> vals = m.variants;
            v.set = [id, vals](int i) {
                fe10_setting_set(("mods." + id + ".variant").c_str(), vals[i].c_str());
                fe10_settings_save();
                gDirty = true;
            };
            v.enabled = row.cur != 0;
            v.help = m.hasFiles ? "Replaced game files (fonts, models) switch after a restart." : "Switches right away.";
            r.push_back(v);
        }
        if (&m == lastMovies) {
            rowsMovies(r, moviesOn);
            rowBluray(r);
        }
    }
    if (!findMod(kBattleModels)) {
        fe10_rows_bmgen(r, false);
        any = true;
    }
    if (!lastMovies) {
        rowBluray(r);
        any = true;
    }
    if (!any) r.push_back(grow_info("No mods in " + gModsDir));
    r.push_back(grow_action(fe10_modbuild_have_pack() ? "Regenerate HD Pack" : "Generate HD Pack", [] {
        fe10_modbuild_show(FE10_WIN_PACK);
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Battle models, sharp fonts, button icons and other improved 3D models, made from your game."));
    r.push_back(grow_action("Set Mod Folder", [] {
        fe10_modbuild_show(FE10_WIN_FOLDER);
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "The folder with your HD texture pack or your Blu-ray."));
    r.push_back(grow_action("Open mods folder", [] {
        fe10_texpack_open_mods_dir();
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Shows the mods folder: drop mods here (or a texture pack folder), then Rescan."));
    r.push_back(grow_action("Rescan mods folder", [] {
        rescanMods();
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Looks for new or removed mods in the mods folder."));
}

void fe10_rows_tempo(GRows& r) {
    r.push_back(grow_choice("Units on the map", "speed.map", {"original", "fast"}, {"Game option", "Fast"},
                            "Game option follows the game's Game Speed; Fast always moves units at the fast speed."));
    r.push_back(grow_choice("Battle scenes", "speed.battle", {"1", "1.5", "2", "3"}, {"1x", "1.5x", "2x", "3x"},
                            "Speed while a full battle scene plays (battle dialogue stays normal)."));
    r.push_back(grow_choice("Enemy phase", "speed.enemy", {"1", "2", "3", "5"}, {"1x", "2x", "3x", "5x"},
                            "Speed of the enemy and allied phases, their battles included."));
    r.push_back(grow_toggle("A changes enemy speed", "speed.enemy_button",
                            "During the enemy phase, each press of A (Confirm) switches 1x, 2x, 3x, 5x, 1x.", 0));
    r.push_back(grow_choice("EXP and level-up animation", "speed.windows", {"1", "2", "3"}, {"1x", "2x", "3x"},
                            "Speed of the EXP bar and the level-up window."));
    r.push_back(grow_info("Dialogue always runs at normal speed; the turbo button overrides all of these."));
}

static void dangerRows(GRows& r) {
    r.push_back(grow_toggle("Danger zone", "map.danger_zone",
                            "Shows every tile any enemy can attack on its next turn. In game: press " + dangerButton() +
                                " on the map to switch it on or off."));
    r.push_back(grow_choice("Danger zone colour", "map.danger_color", {"original", "yellow", "green", "pink", "white"},
                            {"Orange", "Yellow", "Green", "Pink", "White"},
                            "Orange is the game's own colour, the same as the attack range of a selected enemy; "
                            "the others keep the two apart."));
}

void fe10_rows_text(GRows& r) {
    r.push_back(grow_choice("Battle animations", "battle.anims", {"game", "map", "off"}, {"Game option", "Map only", "Off"},
                            "Game option follows the game's Animation setting; Map only always uses the short map "
                            "animations; Off shows only the result."));
    r.push_back(grow_toggle("Instant text", "text.instant", "Whole pages appear at once, without pauses (like Text Speed Max)."));
    r.push_back(grow_choice("Auto-advance", "text.auto", {"off", "slow", "normal", "fast"}, {"Off", "Slow", "Normal", "Fast"},
                            "Pages turn by themselves after a reading pause; long pages wait longer."));
    r.push_back(grow_toggle("Skip read dialogue", "text.skip_read",
                            "Conversations already shown in full skip themselves. New conversations play normally."));
    r.push_back(grow_info("Cutscenes: skip with Wii + as in the original."));
    dangerRows(r);
}

void fe10_rows_map(GRows& r) {
    r.push_back(grow_toggle("Hidden items", "map.hidden_items",
                            "Marks tiles with buried treasure with a soft golden glow. Spoiler: shows every hidden item."));
    r.push_back(grow_toggle("Always find treasure", "map.treasure_sure",
                            "A unit that waits on buried treasure always finds it (normally a random roll)."));
}

void fe10_rows_rules(GRows& r) {
    r.push_back(grow_choice("Level-ups", "rules.levelups", {"original", "fixed", "max"}, {"Random (original)", "Average", "Maximum"},
                            "Random (original): as in the game. Average: no randomness, each stat rises as often as its growth "
                            "rate gives. Maximum: every stat with a growth rate rises."));
    r.push_back(grow_info("Stat caps and the bonus EXP rules still apply."));
    r.push_back(grow_toggle("Unlock Hard on new game", "rules.unlock_hard",
                            "Hard can be chosen when starting a new game. In the original it is locked until "
                            "the game was cleared on Normal. Your save files are not changed.", 1));
}
