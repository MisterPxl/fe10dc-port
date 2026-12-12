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
     [mods] <mod folder name> = on | off                             (default on)

   Every (mod, category) pair is one Aurora ReplacementGroup, registered or unregistered when a
   switch changes. Aurora drops its converted-texture caches on (un)registration, so a switch
   takes effect on the next bind, without reloading game files.

   Hotkeys (main thread, SDL): F1 opens/closes the menu, F2 flips all texture categories between
   hd and original (A/B comparison). */
#include "fe10/mods.h"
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

namespace {
constexpr const char* kCats[] = {"portraits", "illustrations", "fonts", "other", "icons", "labels"};
constexpr const char* kCatNames[] = {"Portraits", "Illustrations", "Fonts", "Other (map, menus, 3D)",
                                     "Icons (items, weapons, skills)", "Text labels (Time, Turn, HP ...)"};
constexpr int kNumCats = 6;
constexpr int kOther = 3;
constexpr const char* kButtonIcons = "button-icons"; /* tools/mods/button_icons */

struct Mod {
    std::string id;   /* folder name */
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
    bool hasFiles = false;             /* <mod>[/<variant>]/files: game file overlay (restart) */
};

std::vector<Mod> gMods;
std::string gModsDir;
std::atomic<bool> gDirty{true}, gMenu{false}, gFlip{false};
std::string gPackStatus;   /* last "Add texture pack..." result (texpack.cpp) */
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
    std::string root = gModsDir + "/" + m.id + (m.variant.empty() ? "" : "/" + m.variant);
    std::string tex = root + "/textures";
    m.hasFiles = isDir(root + "/files");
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
    } else if (!m.hasFiles && !isFile(gModsDir + "/" + m.id + "/mod.ini") && m.variant.empty()) {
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
    bool eb = fe10_setting_bool("speed.enemy_button", 1) != 0;
    if (ImGui::Checkbox("A button changes the enemy phase speed", &eb)) {
        fe10_setting_set("speed.enemy_button", eb ? "on" : "off");
        changed = true;
    }
    changed |= radioRow("EXP and level-up", "speed.windows", kF3V, kF3N, 3);
    ImGui::TextDisabled("Dialogue always runs at normal speed; the turbo key overrides all of these.");
}
void mapMenu(bool& changed) {
    changed |= onOff("Danger zone", "map.danger_zone",
                     "Shows every tile any enemy can attack on its next turn "
                     "(like marking single enemies in the game, but for all of them).");
    ImGui::TextDisabled("Drawn the next time the map cursor is free; updated after every move.");
    static const char* kDcV[] = {"yellow", "green", "pink", "white", "original"};
    static const char* kDcN[] = {"Yellow", "Green", "Pink", "White", "Orange (game)"};
    changed |= radioRow("Danger zone colour", "map.danger_color", kDcV, kDcN, 5);
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("Colour of the danger zone border and tiles. Orange is the game's own colour, the same "
                          "as the attack range of a selected enemy.");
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
    ImGui::TextDisabled("Cutscenes and movies: skip button as in the original (Wii A, key Q).");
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
constexpr const char* kResNames[] = {"Window (Retina)", "1x (Original)", "2x", "3x", "4x", "6x", "8x"};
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
    if (ImGui::Begin("FE10 Mods (F1)", &open)) {
        bool changed = false;
        if (ImGui::Button("Back to the game-style menu")) fe10_gamemenu_set_classic(0);
        ImGui::SameLine();
        ImGui::TextDisabled("Hold Select+Start on a controller, F1 on the keyboard");
        if (header("Graphics")) graphicsMenu(changed);
        if (header("Textures")) {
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
            if (ImGui::Button("Rescan mods folder")) {
                rescanMods();
                changed = true;
            }
            ImGui::SameLine();
            if (ImGui::Button(fe10_texpack_busy() ? "Adding texture pack..." : "Add texture pack...") && !fe10_texpack_busy())
                fe10_texpack_pick_async();
            ImGui::SameLine();
            if (ImGui::Button("Open mods folder")) fe10_texpack_open_mods_dir();
            if (!gPackStatus.empty()) ImGui::TextDisabled("%s", gPackStatus.c_str());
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
            static const char* kLvNames[] = {"Original (random)", "Average", "Maximum"};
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
void fe10_mods_frame(void) {
    fe10_watchdog_tick();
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
            if (q != std::string::npos) {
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
        gPackStatus = st;
        if (done) {
            rescanMods();
            fprintf(stderr, "fe10: texture pack: %s\n", st);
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
    if (ui) turboBadge();
    if (ui) crashBadge();
    if (ui) fe10_touch_draw();   /* touch overlay (touch.cpp), above the game and the menu */
    if (gDirty.exchange(false)) apply();
}
int fe10_mods_menu_open(void) { return gMenu.load(); }
void fe10_mods_menu_toggle(void) { gMenu = !gMenu.load(); }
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
    r.push_back(grow_toggle("Start in fullscreen", "graphics.fullscreen", "The game starts in fullscreen (F11 switches during play).", 1));
    r.push_back(grow_toggle("VSync", "graphics.vsync", "Prevents tearing. Turbo turns it off while it is active."));
    /* key stays in [map] (older settings.ini files keep working) */
    r.push_back(grow_toggle("Battle models on the map", "map.battle_models_on_map",
                            "Draws units with their detailed battle models instead of the small map models (restart needed).", 1));
    r.push_back(grow_toggle("Portraits in base unit panels", "ui.prep_portraits",
                            "Base Items and Skills screens: the unit panel shows the unit's portrait instead of "
                            "the small turning map model.", 1));
}

void fe10_rows_textures(GRows& r) {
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
    const Mod* bi = nullptr;
    for (const Mod& m : gMods)
        if (m.id == kButtonIcons) bi = &m;
    if (!bi) {
        r.push_back(grow_info("Button icons: Original (mod \"button-icons\" not installed)."));
    } else {
        GRow row;
        row.kind = GRow::Choice;
        row.label = "Button icons";
        row.names = {"Original"};
        std::vector<std::string> vals = {""};
        std::string cur = modOn(*bi) ? std::string(fe10_mod_variant(gModsDir.c_str(), kButtonIcons)) : "";
        for (const std::string& v : bi->variants) row.names.push_back(v), vals.push_back(v);
        for (size_t i = 0; i < vals.size(); i++)
            if (vals[i] == cur) row.cur = (int)i;
        row.set = [vals](int i) {
            if (i <= 0) fe10_setting_set("mods.button-icons", "off");
            else fe10_setting_set("mods.button-icons", "on"), fe10_setting_set("mods.button-icons.variant", vals[i].c_str());
            fe10_settings_save();
            gDirty = true;
        };
        row.help = "Button prompts in the game's help bars, drawn as Xbox, PlayStation or Switch buttons.";
        r.push_back(row);
    }
    r.push_back(grow_action("Compare Original / HD", [] { gFlip = true; },
                            "Switches every category between Original and HD at once (key F2)."));
}

void fe10_rows_mods(GRows& r) {
    if (gMods.empty()) r.push_back(grow_info("No mods in " + gModsDir));
    for (Mod& m : gMods) {
        GRow row;
        row.kind = GRow::Toggle;
        row.label = m.name;
        row.names = {"Off", "On"};
        row.cur = modOn(m) ? 1 : 0;
        std::string id = m.id;
        row.set = [id](int v) {
            fe10_setting_set(("mods." + id).c_str(), v ? "on" : "off");
            fe10_settings_save();
            gDirty = true;
        };
        row.help = m.description.empty() ? "Mod folder \"" + m.id + "\"." : m.description;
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
    }
    r.push_back(grow_action("Add texture pack...", [] {
        if (!fe10_texpack_busy()) fe10_texpack_pick_async();
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Copies an HD texture pack (a folder or .zip with tex1_*.png/.dds files in Dolphin's format) into the "
       "mods folder and turns it on. No pack comes with the game; see README \"HD texture packs\"."));
    if (!gPackStatus.empty()) r.push_back(grow_info(gPackStatus));
    r.push_back(grow_action("Open mods folder", [] {
        fe10_texpack_open_mods_dir();
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Shows the mods folder in the Finder: drop texture packs or other mods here, then Rescan."));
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
                            "During the enemy phase, each press of A (Confirm) switches 1x, 2x, 3x, 5x, 1x.", 1));
    r.push_back(grow_choice("EXP and level-up", "speed.windows", {"1", "2", "3"}, {"1x", "2x", "3x"},
                            "Speed of the EXP bar and the level-up window."));
    r.push_back(grow_info("Dialogue always runs at normal speed; the turbo button overrides all of these."));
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
    r.push_back(grow_info("Cutscenes and movies: skip button as in the original (Wii A)."));
}

void fe10_rows_map(GRows& r) {
    r.push_back(grow_toggle("Danger zone", "map.danger_zone",
                            "Shows every tile any enemy can attack on its next turn (like marking every enemy)."));
    r.push_back(grow_choice("Danger zone colour", "map.danger_color", {"yellow", "green", "pink", "white", "original"},
                            {"Yellow", "Green", "Pink", "White", "Orange"},
                            "Orange is the game's own colour, the same as the attack range of a selected enemy; "
                            "the others keep the two apart."));
    r.push_back(grow_toggle("Hidden items", "map.hidden_items",
                            "Marks tiles with buried treasure with a soft golden glow. Spoiler: shows every hidden item."));
    r.push_back(grow_toggle("Always find treasure", "map.treasure_sure",
                            "A unit that waits on buried treasure always finds it (normally a random roll)."));
}

void fe10_rows_rules(GRows& r) {
    r.push_back(grow_choice("Level-ups", "rules.levelups", {"original", "fixed", "max"}, {"Random", "Average", "Maximum"},
                            "Random: as in the game. Average: no randomness, each stat rises as often as its growth "
                            "rate gives. Maximum: every stat with a growth rate rises."));
    r.push_back(grow_info("Stat caps and the bonus EXP rules still apply."));
    r.push_back(grow_toggle("Unlock Hard on new game", "rules.unlock_hard",
                            "Hard can be chosen when starting a new game. In the original it is locked until "
                            "the game was cleared on Normal. Your save files are not changed.", 1));
}
