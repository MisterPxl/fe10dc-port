/* setupui.cpp: the page the app shows in its own window before the game starts
 * (docs/port/RELEASE.md "First start"), in the look of the Path of Radiance port's pages, the
 * same on every platform. Everything is chosen on one page: the game disc and
 * a mod folder (modbuild.cpp); Start then builds the HD pack and starts the game. Shown when
 * no usable disc is stored (settings.ini game.root) or on the first start (mods.setup unset).
 * They run on the main thread, with Aurora frames of their own (gx_aurora.cpp
 * fe10_gfx_setup_frame); no game code has run yet. Afterwards the window becomes the game's
 * (size, fullscreen) and the mod folder is scanned, so mods built here need no restart.
 * Automated runs and FE10_DISC never show them (gamesetup.cpp fe10_game_setup as before).
 *
 * Also here: the light look of these pages, which the mod builder's window in the game uses too.
 * Fonts come from the system (nothing is shipped for it), else the package's, else ImGui's own.
 */
#include <imgui.h>
#include <imgui_internal.h>

#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <aurora/aurora.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#include <io.h>
#define access _access
#define R_OK 4
#else
#include <unistd.h>
#endif

#include "fe10/mods.h"
#include "fe10/setup.h"
#include "fe10/update.h"

extern "C" {
int fe10_gfx_setup_open(int argc, char** argv);   /* gx_aurora.cpp */
int fe10_gfx_setup_frame(void (*draw)(void));
const char* fe10_game_setup(const char* userDir, const char* exeDir);   /* gamesetup.cpp */
}

namespace fe10ui {
namespace {
ImFont* gFonts[kFonts];
float gFooterX;

constexpr ImU32 kBack = IM_COL32(27, 38, 62, 255), kPanel = IM_COL32(250, 248, 243, 255),
                kInk = IM_COL32(28, 33, 46, 255), kGrey = IM_COL32(88, 94, 110, 255),
                kLine = IM_COL32(198, 196, 188, 255), kWhite = IM_COL32(255, 255, 255, 255),
                kAccent = IM_COL32(38, 84, 156, 255), kAccentHi = IM_COL32(52, 103, 182, 255),
                kAccentLo = IM_COL32(28, 66, 126, 255), kHover = IM_COL32(232, 239, 250, 255),
                kPress = IM_COL32(214, 226, 245, 255), kErr = IM_COL32(150, 32, 28, 255),
                kErrBack = IM_COL32(252, 232, 228, 255), kGood = IM_COL32(36, 122, 66, 255),
                kGoodHi = IM_COL32(46, 142, 80, 255), kGoodLo = IM_COL32(26, 98, 52, 255);

ImVec4 v4(ImU32 c) { return ImGui::ColorConvertU32ToFloat4(c); }
float density() {
    SDL_Window* w = aurora_get_window();
    float d = w ? SDL_GetWindowPixelDensity(w) : 1.f;
    return d > 0.f ? d : 1.f;
}
}  // namespace

static float testScale(void) {
    static const float s = getenv("FE10_SETUP_SCALE") ? (float)atof(getenv("FE10_SETUP_SCALE")) : 0.f;
    return s >= 1.f && s <= 4.f ? s : 0.f;
}
/* the display's scale: what the fonts are made for */
static float displayScale(void) {
    if (float t = testScale(); t > 0.f) return t;
    SDL_Window* w = aurora_get_window();
    float s = w ? SDL_GetWindowDisplayScale(w) / density() : 1.f;
    return s < 1.f ? 1.f : s > 4.f ? 4.f : s;
}
/* the panel with a margin all around, at scale 1; the setup window opens at this size or larger */
constexpr float kPanelW = 880.f, kPanelH = 752.f, kMargin = 24.f;
static float gFit = 1.f;   /* < 1 in a window too small for the panel: the whole page shrinks */
float scale(void) { return displayScale() * gFit; }
void windowSize(int* w, int* h) {
    const float s = displayScale();
    *w = (int)(960 * s);
    *h = (int)((kPanelH + 2 * kMargin) * s);
}

void initFonts(void) {
    ImFontAtlas* at = ImGui::GetIO().Fonts;
    ImGui::GetIO().FontDefault = at->AddFontDefault();   /* the overlay menu's, as before */
    static const struct { const char *regular, *bold; } files[] = {
#if defined(_WIN32)
        /* as on the Mac; Segoe UI has taller lines, so its letters are smaller at the same size */
        {"C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/arialbd.ttf"},
        {"C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/seguisb.ttf"},
#elif defined(__APPLE__)
        {"/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Supplemental/Arial Bold.ttf"},
        {"/System/Library/Fonts/Helvetica.ttc", "/System/Library/Fonts/Helvetica.ttc"},
#else
        /* Liberation Sans has the metrics of Arial: the pages look as on the Mac */
        {"/usr/share/fonts/liberation/LiberationSans-Regular.ttf",
         "/usr/share/fonts/liberation/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
         "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
         "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf",
         "/usr/share/fonts/liberation-sans/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/liberation-sans-fonts/LiberationSans-Regular.ttf",
         "/usr/share/fonts/liberation-sans-fonts/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/noto/NotoSans-Regular.ttf", "/usr/share/fonts/noto/NotoSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"},
        {"/usr/share/fonts/TTF/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"},
#endif
    };
    std::string reg, bold;
    for (auto& f : files)
        if (access(f.regular, R_OK) == 0) {
            reg = f.regular;
            bold = access(f.bold, R_OK) == 0 ? f.bold : f.regular;
            break;
        }
    if (reg.empty()) {   /* a font the package ships (modbuilder/fonts), else ImGui's own */
        std::string f = fe10_modbuilder_dir();
        if (!f.empty() && access((f + "/fonts/latin.otf").c_str(), R_OK) == 0) reg = bold = f + "/fonts/latin.otf";
    }
    static const ImWchar ranges[] = {0x20, 0x17F, 0x2010, 0x2026, 0};
    static const float px[kFonts] = {22.f, 19.f, 22.f, 37.f};
    for (int i = 0; i < kFonts; i++) {
        ImFontConfig c;
        c.RasterizerDensity = density();
        c.SizePixels = px[i] * displayScale();
        const std::string& f = i >= Heading ? bold : reg;
        gFonts[i] = f.empty() ? nullptr : at->AddFontFromFileTTF(f.c_str(), c.SizePixels, &c, ranges);
        if (!gFonts[i]) gFonts[i] = at->AddFontDefault(&c);
    }
}

Look::Look() {
    ImGuiStyle& st = ImGui::GetStyle();
    old = new ImGuiStyle(st);
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    const float d = displayScale();
    gFit = std::clamp(std::min(ds.x / ((kPanelW + kMargin) * d), ds.y / ((kPanelH + kMargin) * d)), 0.6f, 1.f);
    oldFontScale = ImGui::GetIO().FontGlobalScale;
    ImGui::GetIO().FontGlobalScale = gFit;
    const float s = scale();
    st = ImGuiStyle();
    ImGui::StyleColorsLight(&st);
    st.WindowPadding = ImVec2(0, 0);
    st.FramePadding = ImVec2(16 * s, 9 * s);
    st.ItemSpacing = ImVec2(10 * s, 7 * s);
    st.ItemInnerSpacing = ImVec2(10 * s, 6 * s);
    st.IndentSpacing = 34 * s;
    st.ScrollbarSize = 14 * s;
    st.WindowBorderSize = 0;
    st.WindowRounding = st.ChildRounding = 10 * s;
    st.ChildBorderSize = 0;
    st.FrameRounding = 6 * s;
    st.FrameBorderSize = s;
    st.DisabledAlpha = 0.45f;
    auto& c = st.Colors;
    c[ImGuiCol_Text] = v4(kInk);
    c[ImGuiCol_TextDisabled] = v4(kGrey);
    c[ImGuiCol_WindowBg] = c[ImGuiCol_ChildBg] = v4(kPanel);
    c[ImGuiCol_Border] = v4(kLine);
    c[ImGuiCol_FrameBg] = v4(kWhite);
    c[ImGuiCol_FrameBgHovered] = v4(kHover);
    c[ImGuiCol_FrameBgActive] = v4(kPress);
    c[ImGuiCol_CheckMark] = v4(kAccent);
    c[ImGuiCol_NavCursor] = v4(kAccentHi);
    ImGui::PushFont(gFonts[Body]);   /* null: the default font */
}
Look::~Look() {
    ImGui::GetIO().FontGlobalScale = oldFontScale;
    ImGui::PopFont();
    ImGui::GetStyle() = *(ImGuiStyle*)old;
    delete (ImGuiStyle*)old;
}

void beginPanel(const char* title, bool wholeWindow) {
    const float s = scale();
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    const ImGuiWindowFlags fl = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings;
    const ImVec2 size(std::min(kPanelW * s, ds.x - kMargin * s), std::min(kPanelH * s, ds.y - kMargin * s));
    if (wholeWindow) {
        ImGui::PushStyleColor(ImGuiCol_WindowBg, kBack);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ds);
        ImGui::Begin("##setup", nullptr, fl);
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
        ImGui::SetCursorPos(ImVec2((ds.x - size.x) * 0.5f, (ds.y - size.y) * 0.5f));
    } else {
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), ds, IM_COL32(0, 0, 0, 120));
        ImGui::SetNextWindowPos(ImVec2(ds.x * 0.5f, ds.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(size);
        ImGui::Begin("##modbuild", nullptr, fl);
    }
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(36 * s, 28 * s));
    ImGui::BeginChild("panel", size, ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_NoScrollbar);
    ImGui::PopStyleVar();
    ImGui::PushFont(gFonts[Title]);
    ImGui::TextUnformatted(title);
    ImGui::PopFont();
    gap(4);
    /* the page shrinks with a small window (gFit); below that the content scrolls, the footer stays */
    ImGui::BeginChild("content", ImVec2(0, -(ImGui::GetFrameHeight() + 22 * s)), ImGuiChildFlags_NavFlattened);
}
void beginFooter(void) {
    const float s = scale();
    ImGui::EndChild();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x, p.y), ImVec2(p.x + w, p.y), kLine, s);
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 28 * s - ImGui::GetFrameHeight());
    gFooterX = ImGui::GetCursorPosX() + w;
}
void endPanel(void) {
    ImGui::Dummy(ImVec2(0, 0));   /* the footer moved the cursor */
    ImGui::EndChild();
    ImGui::End();
}

void gap(float units) { ImGui::Dummy(ImVec2(0, units * scale())); }
void text(const char* s) {
    ImGui::PushTextWrapPos(0.f);
    ImGui::TextUnformatted(s);
    ImGui::PopTextWrapPos();
}
void hint(const char* s) {
    ImGui::PushFont(gFonts[Small]);
    ImGui::PushStyleColor(ImGuiCol_Text, kGrey);
    text(s);
    ImGui::PopStyleColor();
    ImGui::PopFont();
}
void path(const char* s) {
    const float w = ImGui::GetContentRegionAvail().x;
    std::string t = s;
    if (ImGui::CalcTextSize(s).x > w) {
        const char* p = s;
        while (*p && ImGui::CalcTextSize(("..." + std::string(p)).c_str()).x > w)
            do p++; while ((*p & 0xC0) == 0x80);   /* whole UTF-8 characters */
        t = "..." + std::string(p);
    }
    ImGui::TextUnformatted(t.c_str());
}
void heading(const char* s) {
    ImGui::PushFont(gFonts[Heading]);
    ImGui::TextUnformatted(s);
    ImGui::PopFont();
}
void error(const char* s) {
    const float k = scale();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, kErrBack);
    ImGui::PushStyleColor(ImGuiCol_Text, kErr);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14 * k, 10 * k));
    ImGui::PushID(s);
    ImGui::BeginChild("error", ImVec2(0, 0), ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    text(s);
    ImGui::EndChild();
    ImGui::PopID();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(2);
}
void progress(const char* name, float f, const char* state, bool failed) {
    const float s = scale(), w = ImGui::GetContentRegionAvail().x, x = ImGui::GetCursorPosX();
    ImGui::TextUnformatted(name);
    ImGui::SameLine(x + w - ImGui::CalcTextSize(state).x);
    ImGui::PushStyleColor(ImGuiCol_Text, failed ? kErr : kGrey);
    ImGui::TextUnformatted(state);
    ImGui::PopStyleColor();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = 8 * s, r = h * 0.5f;
    f = f < 0.f ? 0.f : f > 1.f ? 1.f : f;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), IM_COL32(222, 220, 212, 255), r);
    if (f > 0.f) dl->AddRectFilled(p, ImVec2(p.x + std::max(h, w * f), p.y + h), failed ? kErr : kAccent, r);
    ImGui::Dummy(ImVec2(w, h + 8 * s));
}
bool button(const char* label, ButtonKind kind) {
    const bool ok = kind == Found, pr = kind != Secondary;
    ImGui::PushStyleColor(ImGuiCol_Button, ok ? kGood : pr ? kAccent : kWhite);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ok ? kGoodHi : pr ? kAccentHi : kHover);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ok ? kGoodLo : pr ? kAccentLo : kPress);
    ImGui::PushStyleColor(ImGuiCol_Text, pr ? kWhite : kInk);
    ImGui::PushStyleColor(ImGuiCol_Border, ok ? kGood : pr ? kAccent : IM_COL32(150, 152, 160, 255));
    const ImGuiStyle& st = ImGui::GetStyle();
    const float tick = ImGui::GetFontSize() * 0.8f;   /* drawn: not every system font has one */
    ImVec2 size(0, 0);
    if (ok) {
        size.x = ImGui::CalcTextSize(label, nullptr, true).x + 2 * st.FramePadding.x + tick + st.ItemInnerSpacing.x;
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(1.f, 0.5f));
    }
    const bool hit = ImGui::Button(label, size);
    if (ok) {
        ImGui::PopStyleVar();
        const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        ImGui::RenderCheckMark(ImGui::GetWindowDrawList(), ImVec2(a.x + st.FramePadding.x, (a.y + b.y - tick) * 0.5f),
                               ImGui::GetColorU32(kWhite), tick);
    }
    if (kind == Primary) ImGui::SetItemDefaultFocus();
    ImGui::PopStyleColor(5);
    return hit;
}
bool footerButton(const char* label, ButtonKind kind) {
    const float w = ImGui::CalcTextSize(label, nullptr, true).x + 2 * ImGui::GetStyle().FramePadding.x;
    const ImVec2 p = ImGui::GetCursorPos();
    gFooterX -= w;
    ImGui::SetCursorPosX(gFooterX);
    const bool hit = button(label, kind);
    gFooterX -= ImGui::GetStyle().ItemSpacing.x;
    ImGui::SetCursorPos(p);
    return hit;
}
bool footerLeft(const char* label) {
    const ImVec2 p = ImGui::GetCursorPos();
    const bool hit = button(label, Secondary);
    ImGui::SetCursorPos(p);
    return hit;
}

bool autoPress(const char* what) {
    struct Seen { int last = -2, frames = 0; };
    static std::map<std::string, Seen> seen;
    const char* e = getenv("FE10_SETUP_AUTO");
    if (!e || !strstr(e, what)) return false;
    Seen& s = seen[what];
    const int now = ImGui::GetFrameCount();
    if (now - s.last > 1) s.frames = 0;   /* shown again */
    s.last = now;
    const char* d = getenv("FE10_SETUP_AUTO_DELAY");
    if (++s.frames != (d && *d ? atoi(d) : 300)) return false;
    fprintf(stderr, "fe10-setup: FE10_SETUP_AUTO presses %s\n", what);
    return true;
}
}  // namespace fe10ui

std::string gSetupFiles;   /* modbuild.cpp: the files/ folder or disc image the mods are built from */

namespace {
std::string gUser, gExe;

/* ---- the disc: dialog and check, then the extraction, on a worker thread ---- */
std::atomic<int> gWork{0};   /* 0 idle, 1 dialog, 2 checking, 3 checked, 4 extracting, 5 extracted */
std::mutex gLock;
std::string gPath, gErr, gFiles;   /* under gLock */

void result(int state, const std::string& err, const std::string& files) {
    std::lock_guard<std::mutex> g(gLock);
    gErr = err, gFiles = files;
    gWork = state;
}
void pickDisc(bool folder) {
    if (gWork.exchange(1)) return;
    std::thread([folder] {
        std::string err, path;
        if (const char* t = getenv("FE10_SETUP_PICK"); t && *t) path = t;   /* tests: instead of the dialog */
        else path = fe10_game_choose(folder, err);
        {
            std::lock_guard<std::mutex> g(gLock);
            gPath = path;
        }
        gWork = 2;
        if (!path.empty()) err = fe10_game_check(path);
        result(3, err, "");
    }).detach();
}
void useDisc(const std::string& path) {
    gWork = 4;
    std::thread([path] {
        std::string files;
        std::string err = fe10_game_use(path, files);
        result(5, err, files);
    }).detach();
}

std::string gDisc, gDiscError;   /* the chosen disc, or why the last one cannot be used */
std::string gResult;             /* the files/ folder to run from ("" = gDisc is still to be prepared) */
bool gRunning;                   /* Start was pressed */
bool gSkip;                      /* Skip was pressed: the game starts once the build has stopped */

/* true = go on with the game */
bool choosePage() {
    const int work = gWork.load();
    if (work == 3) {
        std::lock_guard<std::mutex> g(gLock);
        gWork = 0;
        gDiscError = gErr;
        if (!gPath.empty() && gErr.empty()) gDisc = gPath, gResult.clear();
    }
    const bool busy = work != 0;
    fe10ui::beginPanel("Set Up Radiant Dawn", true);
    fe10ui::heading("Your game");
    fe10ui::hint("Fire Emblem: Radiant Dawn for Wii (US version, revision 1).");
    fe10ui::hint("ISO, WBFS, RVZ, WIA, CISO, GCZ or an extracted disc folder.");
    ImGui::BeginDisabled(busy);
    /* the button of the chosen disc turns green; pressed again it chooses another one. ### keeps the
       button the same one for the keyboard focus */
    const bool isImage = !gDisc.empty() && fe10_game_is_image(gDisc), isFolder = !gDisc.empty() && !isImage;
    bool image = isImage ? fe10ui::button("Disc found###image", fe10ui::Found)
                         : fe10ui::button("Choose Disc Image...###image", gDisc.empty() ? fe10ui::Primary : fe10ui::Secondary);
    ImGui::SameLine();
    bool folder = isFolder ? fe10ui::button("Folder found###folder", fe10ui::Found)
                           : fe10ui::button("Choose Extracted Folder...###folder", fe10ui::Secondary);
    ImGui::EndDisabled();
    if (work == 2) fe10ui::text("Checking...");
    else if (!gDisc.empty()) fe10ui::path(gDisc.c_str());
    if (!gDiscError.empty()) fe10ui::error(gDiscError.c_str());
    if (isImage && work != 2)
        fe10ui::hint("The game plays straight from the disc image. Leave the file where it is.");
    fe10ui::gap(6);
    fe10_modbuild_options();
    fe10ui::beginFooter();
    ImGui::BeginDisabled(busy || gDisc.empty() || fe10_modbuild_choosing());
    bool start = fe10ui::footerButton("Start", fe10ui::Primary);
    ImGui::EndDisabled();
    if (fe10ui::footerLeft("Quit")) {
        fe10_update_clean_exit();
        fflush(nullptr);
        _exit(0);
    }
    if (!busy) {
        if (gDisc.empty()) {
            image |= fe10ui::autoPress("disc");
            folder |= fe10ui::autoPress("folder");
        }
        if (image || folder) pickDisc(folder && !image);
        else if (!gDisc.empty() && !fe10_modbuild_choosing()) start |= fe10ui::autoPress("start");
    }
    fe10ui::endPanel();
    if (!start || gDisc.empty()) return false;
    gRunning = true;
    gDiscError.clear();
    if (gResult.empty()) {
        useDisc(gDisc);
        return false;
    }
    gSetupFiles = gResult;
    return !fe10_modbuild_start();
}

/* after Skip: the movies are written into their mod one by one, unlike the other mods. Finished ones stay */
void dropUnfinishedMovies() {
    namespace fs = std::filesystem;
    std::error_code ec;
    const fs::path mod = fs::path(fe10_mods_dir()) / "hd-movies", videos = mod / "videos";
    std::vector<fs::path> parts;
    for (auto it = fs::directory_iterator(videos, ec); !ec && it != fs::directory_iterator(); it.increment(ec))
        if (it->path().extension() == ".part") parts.push_back(it->path());
    for (auto& p : parts) fs::remove(p, ec);
    if (fs::is_directory(videos, ec) && fs::is_empty(videos, ec) && !ec) fs::remove_all(mod, ec);
}

bool runningPage() {
    const int work = gWork.load();
    if (work == 5) {
        std::lock_guard<std::mutex> g(gLock);
        gWork = 0;
        if (gFiles.empty()) {
            gDiscError = gErr;
            gRunning = false;
            return false;
        }
        gSetupFiles = gResult = gFiles;
        if (!fe10_modbuild_start()) return true;
    }
    const int st = work == 4 ? FE10_BUILD_IDLE : fe10_modbuild_state();
    static int ready;
    const bool running = st == FE10_BUILD_RUNNING || st == FE10_BUILD_MOVIES;
    if (work != 4 && gSkip && !running) {   /* stopped: only finished mods are in place */
        gSkip = false;
        dropUnfinishedMovies();
        fe10_modbuild_done();
        return true;
    }
    fe10ui::beginPanel(gSkip || st == FE10_BUILD_OK ? "Ready" : st == FE10_BUILD_FAILED ? "Not everything worked" : "Setting up...", true);
    fe10ui::text(gSkip || st == FE10_BUILD_OK ? "Starting the game..."
                 : st == FE10_BUILD_FAILED ? "You can start the game anyway and try again later from the mod menu."
                 : st == FE10_BUILD_MOVIES ? "The game is ready. You can play now: the movies are converted in the background "
                                             "and used as soon as each one is done."
                                           : "This can take up to 5 minutes on slower computers, but only once. Then the game starts.");
    if ((st == FE10_BUILD_RUNNING || (work == 4 && fe10_modbuild_wanted())) && !gSkip)
        fe10ui::hint("Skip starts the game without the unfinished mods. You can make them later in the mod menu.");
    fe10ui::gap(8);
    fe10_modbuild_rows();
    fe10ui::beginFooter();
    bool leave = false;
    if (work == 4) {
        ready = 0;   /* the disc is checked: a moment */
        ImGui::BeginDisabled();
        fe10ui::footerButton("Skip###skip", fe10ui::Secondary);
        ImGui::EndDisabled();
    } else if (gSkip) {
        /* again now and then: a press before the builder process was there would be lost */
        static int frames;
        if (frames++ % 30 == 0) fe10_modbuild_cancel();
        ImGui::BeginDisabled();
        fe10ui::footerButton("Skip###skip", fe10ui::Secondary);
        ImGui::EndDisabled();
    } else if (running) {
        ready = 0;
        if (st == FE10_BUILD_MOVIES && (fe10ui::footerButton("Play Now", fe10ui::Primary) || fe10ui::autoPress("play"))) {
            fe10_modbuild_background();
            leave = true;
        } else if (fe10ui::footerButton(st == FE10_BUILD_MOVIES ? "Skip Movies###skip" : "Skip###skip", fe10ui::Secondary) ||
                   fe10ui::autoPress("skip")) {
            gSkip = true;
            fe10_modbuild_cancel();
        }
    } else if (st == FE10_BUILD_OK) {
        leave = ++ready > 90;   /* long enough to read it */
    } else {
        if (fe10ui::footerButton("Start Game", fe10ui::Primary) || fe10ui::autoPress("go")) leave = true;
        if (fe10ui::footerButton("Back", fe10ui::Secondary)) {
            fe10_modbuild_done();
            gRunning = false;
        }
    }
    fe10ui::endPanel();
    if (leave) fe10_modbuild_done();
    return leave;
}
bool setupPage() { return gRunning ? runningPage() : choosePage(); }

/* after an update that makes a mod differently (modbuild.cpp) */
bool rebuildPage() {
    bool leave = false;
    if (gRunning) {
        leave = runningPage();
    } else {
        fe10ui::beginPanel("Rebuild Your Mods?", true);
        fe10_modbuild_options();
        fe10ui::beginFooter();
        if (fe10ui::footerButton("Rebuild Now", fe10ui::Primary) || fe10ui::autoPress("rebuild")) gRunning = fe10_modbuild_start();
        if (fe10ui::footerButton("Later", fe10ui::Secondary) || fe10ui::autoPress("later")) leave = true;
        fe10ui::endPanel();
    }
    if (leave) fe10_modbuild_later();   /* not at every start: the mod menu keeps the entry */
    return leave;
}

bool (*gPage)(void);
bool gDonePage;
void drawPage() {
    if (!ImGui::GetCurrentContext() || !GImGui->WithinFrameScope) return;
    fe10ui::Look look;
    if (!gDonePage) gDonePage = gPage();
}
void runPage(bool (*page)(void)) {
    gPage = page;
    gDonePage = false;
    while (!gDonePage) {
        if (!fe10_gfx_setup_frame(drawPage)) {
            fprintf(stderr, "fe10-setup: window closed\n");
            fe10_modbuild_stop();
            fe10_update_clean_exit();
            fflush(nullptr);
            _exit(0);
        }
        SDL_Delay(4);
    }
}
}  // namespace
bool fe10_setup_automated(void) {
    if (getenv("FE10_SETUP_PAGES")) return false;   /* tests of the page */
    static const char* const vars[] = {"FE10_BOT", "FE10_OFFSCREEN", "FE10_FAST", "FE10_HEADLESS", "FE10_AUTOPRESS",
                                       "FE10_QUIT_FRAME", "FE10_INPUT_SIM", "FE10_SHOT", "FE10_DISC"};
    for (const char* v : vars)
        if (getenv(v) && *getenv(v)) return true;
    return false;
}
namespace {
bool modsPageDue() {
    const char* s = fe10_setting("mods.setup", "");
    return !(s && *s) && !getenv("FE10_NO_MODS_SETUP");
}
}  // namespace

const char* fe10_setup_run(int argc, char** argv, const char* userDir, const char* exeDir) {
    static std::string files;
    gUser = userDir ? userDir : fe10_user_dir();
    gExe = exeDir ? exeDir : ".";
    fe10_modbuild_cleanup();
    if (fe10_setup_automated()) return fe10_game_setup(gUser.c_str(), gExe.c_str());
    files = fe10_game_stored(gUser);
    if (!files.empty() && !modsPageDue()) {
        gSetupFiles = files;
        if (fe10_modbuild_outdated() && !getenv("FE10_NO_MODS_SETUP")) {
            fe10_gfx_setup_open(argc, argv);
            fprintf(stderr, "fe10-setup: page: rebuild mods\n");
            runPage(rebuildPage);
            fprintf(stderr, "fe10-setup: done\n");
        }
        fe10_modbuild_resume();
        return files.c_str();
    }
    fe10_gfx_setup_open(argc, argv);
    if (!files.empty()) {   /* a disc is there already: shown, can be changed */
        gResult = files;
        const char* src = fe10_setting("game.source", "");
        gDisc = src && *src ? src : files;
    } else {
        gDiscError = fe10_game_problem();
        if (!modsPageDue()) fe10_modbuild_pack_off();   /* only the disc is missing: the mods are there */
    }
    fprintf(stderr, "fe10-setup: page: setup\n");
    runPage(setupPage);
    files = gResult;
    fe10_setting_set("mods.setup", "done");   /* only now: a start broken off here asks again */
    fe10_settings_save();
    fprintf(stderr, "fe10-setup: done\n");
    return files.c_str();
}
