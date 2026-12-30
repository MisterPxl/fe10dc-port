/* P4: graphics through Aurora (GX -> WebGPU/Metal, SDL3 window). docs/port/P4_GFX.md.

   Built only with -DFE10_AURORA_DIR=... (host_build.sh --aurora). The game calls GX/VI by
   their Wii addresses; gen_data.py forwards those stubs to Aurora's functions of the same SDK
   name, or to `fe10_<name>` from this file where the Wii and the Aurora ABI differ:

   * GXTexObj / GXTlutObj: 0x20 / 0xC bytes on the Wii, inside Wii-layout game objects;
     Aurora's are 0x40 / 0x28. The Wii object holds a handle {magic, index, key} into a
     host table of Aurora objects (copies of a Wii object share the entry until one of them
     is re-initialised, then it gets its own).
   * GXSetArray(attr, data, stride): Aurora also wants the array size and endianness (the
     game's arrays are big-endian; the size is estimated, see arraySize()).
   * VIFlush (os_rvl.cpp fe10_VIFlush -> fe10_gfx_frame): frame boundary (end + begin of an
     Aurora frame).

   Threads: SDL needs the process main thread for the window and its events; the game runs on
   host threads under the OS layer's CPU lock (os_rvl.cpp). The main thread calls
   fe10_gfx_init() before the game starts and then fe10_gfx_pump() in a loop; the game thread
   ends/begins frames in fe10_gfx_frame. gGfx serialises the two. */
#include <unordered_set>
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/view_replay.hpp>
#include "map_interpolation.hpp"
#include "interpolation_cadence.hpp"
#include "fe10/interpolation_settings.hpp"
#include "pose_interpolation.hpp"
#include <array>
#include <map>
#include <aurora/gfx.h>
#include <chrono>
#include <thread>
#include <aurora/math.hpp>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/vi.h>
#include <revolution/kpad.h>
#include <dolphin/pad.h>

#include "fe10/mods.h"
#include "fe10/effect_replay.h"
#include "fe10/actor_replay.h"
#include "fe10/panel_replay.h"
#include "fe10/input.h"
#ifdef FE10_PRELAUNCH
#include "appearance.hpp"
#include "desktop.hpp"
#include "fe10/prelaunch.hpp"
#include "../editor/host.hpp"
#include "../editor/campaign_host.hpp"
#include "fe10/mod_catalog.hpp"
#endif
#include "fe10/setup.h"
#include "fe10/restart.h"
#include <SDL3/SDL_video.h>
#include <filesystem>
#include <iterator>

#include <algorithm>
#include <atomic>
#ifdef _WIN32
#include <direct.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
struct Dl_info { const char* dli_fname; void* dli_fbase; const char* dli_sname; void* dli_saddr; };
static inline int dladdr(const void*, Dl_info* di) { if (di) { di->dli_fname = nullptr; di->dli_fbase = nullptr; di->dli_sname = nullptr; di->dli_saddr = nullptr; } return 0; }
#ifndef RTLD_DEFAULT
#define RTLD_DEFAULT ((void*)0)
#endif
static inline void* dlsym(void*, const char* name) { return (void*)GetProcAddress(GetModuleHandleA(nullptr), name); }
#else
#include <dlfcn.h>
#include <unistd.h>
#endif
#include <sys/stat.h>
#include <string>
#ifdef __APPLE__
#include <mach/mach.h>
#endif
#include <cstddef>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <bit>
#include <deque>
#include <map>
#include <mutex>
#include <thread>
#include <set>
#include <unordered_map>
#include <vector>
#include "fe10/names.h"

namespace {
std::mutex gGfx;
}
static unsigned long gPipeWrites, gBegins;
static int gFrameNo;
extern "C" __attribute__((noreturn)) void fe10_exit_now(void);   /* exit_now.cpp */
extern "C" u32 fe10_bot_buttons(int frame, u32* trig);   /* bot.cpp */
extern "C" u32 fe10_leave_buttons(u32* trig);   /* leave.cpp */
extern "C" bool fe10_bot_active(void);
extern "C" bool fe10_bot_take_shot(void);
extern "C" bool fe10_bot_in_shot_range(int frame);
namespace {
bool gActive;
bool gInFrame;

char gPipelineBad[1100];   /* <user dir>/pipeline_cache.bad */
void logCb(AuroraLogLevel level, const char* module, const char* message, unsigned int) {
    static const char* names[] = {"DEBUG", "INFO", "WARN", "ERROR", "FATAL"};
    if (level < LOG_INFO && !getenv("FE10_AURORA_DEBUG")) return;
    fprintf(stderr, "aurora %s %s: %s\n", names[level < 5 ? level : 4], module, message);
    if (level == LOG_FATAL) {
        /* Aurora saves a pipeline before it builds it: one it cannot build would stop every later
           start at the same place. The next start drops the cache (gameConfig). */
        if (gPipelineBad[0])
            if (FILE* f = fopen(gPipelineBad, "wb")) fclose(f);
        abort();
    }
}

/* ---- texture / TLUT object handles ---- */
constexpr uint32_t kTexMagic = 0x46545830;  /* 'FTX0' */
constexpr uint32_t kTlutMagic = 0x46544C30; /* 'FTL0' */
struct WiiHandle {
    uint32_t magic;
    uint32_t index;
    uint32_t key;    /* low half of the entry's key */
};
static_assert(sizeof(WiiHandle) <= 0xC, "fits the Wii GXTlutObj");
/* Texture objects are values on the Wii: the game builds most of them on its stack, for every draw
   again, and copies them (0x20 bytes) into draw nodes that are drawn after the original already
   holds another texture (rI windowBarGradientDraw: the 9 parts of the map talk window). So an entry belongs to
   what an object says (the arguments of its inits, as a key), not to its address: equal inits share
   one entry, a new init gives the object another entry and leaves earlier copies theirs. The tables
   grow only with textures never seen before; with an entry per object they grew by gigabytes an hour.
   Entries are never removed: a rewind brings back old objects. Deques: they never move. */
template <class T> struct KeyTab {
    std::deque<T> v;
    std::unordered_map<uint64_t, uint32_t> byKey;
    uint32_t intern(uint64_t key) {
        const auto [it, fresh] = byKey.try_emplace(key, (uint32_t)v.size());
        if (fresh) {
            v.emplace_back();
            memset((void*)&v.back(), 0, sizeof(T));
        }
        return it->second;
    }
    /* the entry an object names; for one never initialised the empty entry (key 0) */
    uint32_t of(const void* w, uint32_t magic) {
        const WiiHandle* h = (const WiiHandle*)w;
        if (h->magic == magic && h->index < v.size()) return h->index;
        static std::unordered_set<const void*> sSeen;   /* once per object: some are hit every frame */
        if (sSeen.insert(w).second) fprintf(stderr, "fe10: GX object %p used before init (reported once)\n", w);
        return intern(0);
    }
};
template <class... A> uint64_t texKey(uint64_t tag, A... a) {
    uint64_t h = 0xCBF29CE484222325ull;
    const auto mix = [&h](uint64_t v) {
        h ^= v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
        h *= 0xFF51AFD7ED558CCDull;
    };
    mix(tag);
    (mix((uint64_t)a), ...);
    return h ? h : 1;
}
uint64_t bits(f32 f) { return std::bit_cast<uint32_t>(f); }
/* Pixels rewritten in place. On the Wii a texture is read from memory at every draw, so the game
   rewrites the pixels, calls DCFlushRange and draws with the same GXTexObj (the fog-of-war mask,
   rL shadeBufferToTexture4bpp). Aurora decodes a texture object once and keeps it until its data version
   changes. So every flushed range is counted, and an object whose pixels were flushed since its
   last load gets a new version (GXInitTexObjData); Aurora then hashes the pixels again and
   uploads them if they changed. The version is 1 + the flushes applied since the init, also in an
   entry made from another one, so equal versions of one object always mean equal pixels. */
struct TexRec {
    GXTexObj obj;
    uint32_t applied, serial;   /* flushes applied, gFlushSerial at the last check */
    uint64_t full, lod;         /* keys of the full init and of the LOD arguments set since */
    int minf, magf;             /* filters set since, 1 up; 0: those of the init */
    int wrap;                   /* wrap modes set since, 1 up; 0: those of the init */
};
KeyTab<TexRec> gTex;
/* Aurora has no GXGetTlutObj* */
struct TlutRec { GXTlutObj obj; const void* data; u16 n; GXTlutFmt fmt; uint32_t flushes, serial; };
KeyTab<TlutRec> gTlut;
struct FlushRange { uint32_t len; uint32_t count; };
std::mutex gFlushLock;                         /* loader threads flush too */
std::map<uintptr_t, FlushRange> gFlushes;      /* by start address; len only grows */
uint32_t gFlushMax;                            /* longest len */
std::atomic<uint32_t> gFlushSerial{1};
void onFlush(const void* p, uint32_t n) {
    if (!p || !n) return;
    std::lock_guard<std::mutex> l(gFlushLock);
    FlushRange& f = gFlushes[(uintptr_t)p];
    if (n > f.len) f.len = n;
    if (f.len > gFlushMax) gFlushMax = f.len;
    f.count++;
    gFlushSerial.fetch_add(1, std::memory_order_release);
}
uint32_t flushesOver(uintptr_t a, uint32_t n) {
    uint32_t sum = 0;
    std::lock_guard<std::mutex> l(gFlushLock);
    auto it = gFlushes.lower_bound(a > gFlushMax ? a - gFlushMax : 0);
    for (; it != gFlushes.end() && it->first < a + n; ++it)
        if (it->first + it->second.len > a) sum += it->second.count;
    return sum;
}
uint32_t flushesOver(const GXTexObj* t) {
    const void* d = GXGetTexObjData(t);
    const u32 n = d ? GXGetTexBufferSize(GXGetTexObjWidth(t), GXGetTexObjHeight(t), GXGetTexObjFmt(t), GX_FALSE, 0) : 0;
    return n ? flushesOver((uintptr_t)d, n) : 0;
}
void texRefresh(TexRec& t) {
    const uint32_t serial = gFlushSerial.load(std::memory_order_acquire);
    if (t.serial == serial) return;
    t.serial = serial;
    for (const uint32_t n = flushesOver(&t.obj); (int32_t)(n - t.applied) > 0; t.applied++)
        GXInitTexObjData(&t.obj, GXGetTexObjData(&t.obj));
}
TexRec& tex(const void* w) {
    /* The game asks for the format of an empty object: gfxStateLoadTexture(0, 0x13) clears the one in
       the draw node (text, the font binds its own texture) and renderSetupTexturing still reads it. The
       Wii reads zeros, so this is the empty entry without the warning of `of`. */
    static const uint32_t zeros[8] = {};
    if (memcmp(w, zeros, sizeof zeros) == 0) return gTex.v[gTex.intern(0)];
    return gTex.v[gTex.of(w, kTexMagic)];
}
TlutRec& tlut(const void* w) { return gTlut.v[gTlut.of(w, kTlutMagic)]; }
/* Every init also writes a new generation word into the game's object (bytes 0xC..0xF of the 0x20-byte
   Wii GXTexObj). The game compares texture objects byte by byte to skip reloads (rA gfxLoadTextureObjectCached, a
   per-map cache), but a repeated init mostly means new pixels, and Aurora reads them only at a load. */
uint32_t gTexGen;
void texPut(void* w, uint64_t key, const TexRec& t) {
    const uint32_t i = gTex.intern(key);
    gTex.v[i] = t;
    *(WiiHandle*)w = {kTexMagic, i, (uint32_t)key};
    ((uint32_t*)w)[3] = ++gTexGen;
}
/* a full init: a new Aurora object, whose pixels are hashed again at the next load */
template <class F> void texInit(void* w, uint64_t key, F init) {
    TexRec t;
    memset((void*)&t, 0, sizeof t);
    init(&t.obj);
    t.full = key;
    t.applied = flushesOver(&t.obj);
    texPut(w, key, t);
}
/* the setters for part of an object: its entry as it is, changed. The key is what the object then says, not
   how it got there: filters switched to and fro must not make new entries */
template <class F> void texChange(void* w, F change) {
    TexRec t = tex(w);
    change(t);
    texPut(w, texKey(3, t.full, t.lod, t.minf, t.magf, t.wrap), t);
}
unsigned long gArrSets, gArrNew;
} // namespace

extern "C" {

/* ---- lifecycle (host_main.cpp / os_rvl.cpp) ---- */
extern void (*fe10_on_dcflush)(const void*, uint32_t);  /* os_rvl.cpp */
static std::chrono::steady_clock::time_point pipelineStart;
static void tracePipelines(int frame) {
    const auto* stats = aurora_get_stats();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - pipelineStart).count();
    fprintf(stderr, "fe10-pipelines: frame=%d ms=%lld queued=%u created=%u\n", frame, (long long)ms,
            __atomic_load_n(&stats->queuedPipelines, __ATOMIC_RELAXED),
            __atomic_load_n(&stats->createdPipelines, __ATOMIC_RELAXED));
}

extern "C" void (*fe10_on_mem_free)(const void* p, u32 size);  /* os_mem.c */
static void onMemFree(const void* p, u32 size);
/* Fast forward (FE10_FAST, test runs): draws wait for their pipeline while they are recorded.
   Normal play waits too, but on Aurora's render thread, with all pipelines of the frame compiling
   side by side (aurora patch 0008); here the simpler wait keeps test runs in step. */
static void drawsBlockingForFast() {
    static const bool fast = [] { const char* f = getenv("FE10_FAST"); return f && atoi(f) > 0; }();
    if (fast) AuroraSetDrawsBlocking(true);
}
static void imguiInit(const AuroraWindowSize*) { fe10ui::initFonts(); }   /* setupui.cpp */
static bool gSetupWindow;   /* the window was opened for the setup pages (fe10_gfx_setup_open) */
static void gameConfig(AuroraConfig& cfg);
/* setupui.cpp: the window for the pages before the game (as large as the page needs, never fullscreen) */
int fe10_gfx_setup_open(int argc, char** argv) {
    if (gActive) return 1;
    AuroraConfig cfg{};
    gameConfig(cfg);
    cfg.startFullscreen = false;
    cfg.windowWidth = 960;
    cfg.windowHeight = 640;
    aurora_initialize(argc, argv, &cfg);
    if (SDL_Window* w = aurora_get_window()) {
        SDL_SetWindowTitle(w, "Radiant Dawn");
        /* no larger than the desktop without its bars (and the title bar); the page shrinks then */
        int ww, wh;
        fe10ui::windowSize(&ww, &wh);
        SDL_Rect r;
        if (SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(w), &r)) {
            int top = 0, left = 0, bottom = 0, right = 0;
            if (!SDL_GetWindowBordersSize(w, &top, &left, &bottom, &right) || !top) top = 32;
            r.x += left, r.y += top, r.w -= left + right, r.h -= top + bottom;
            ww = std::min(ww, r.w), wh = std::min(wh, r.h);
            SDL_SetWindowSize(w, ww, wh);
            SDL_SetWindowPosition(w, r.x + (r.w - ww) / 2, r.y + (r.h - wh) / 2);
        } else {
            SDL_SetWindowSize(w, ww, wh);
            SDL_SetWindowPosition(w, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        }
    }
    gActive = true;
    gSetupWindow = true;
    return 1;
}
/* one frame of a setup page; 0 = the window was closed */
int fe10_gfx_setup_frame(void (*draw)(void)) {
    if (!gActive) return 0;
    std::lock_guard lk{gGfx};
    for (const AuroraEvent* ev = aurora_update(); ev && ev->type != AURORA_NONE; ++ev)
        if (ev->type == AURORA_EXIT) return 0;
    if (!gInFrame) gInFrame = aurora_begin_frame();   /* none while minimised */
    if (!gInFrame) return 1;
    draw();
    aurora_end_frame();
    gInFrame = aurora_begin_frame();
    return 1;
}
int fe10_gfx_init(int argc, char** argv) {
    if (getenv("FE10_HEADLESS")) return 0;
    fe10_on_dcflush = onFlush;
    fe10_on_mem_free = onMemFree;
    if (gSetupWindow) {
        /* after the setup pages: the window becomes the game's (size, fullscreen setting) */
        gSetupWindow = false;
        if (SDL_Window* w = aurora_get_window()) {
            SDL_SetWindowSize(w, 1280, 960);
            SDL_SetWindowPosition(w, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
            if (fe10_setting_bool("graphics.fullscreen", 1)) SDL_SetWindowFullscreen(w, true);
        }
        return 1;
    }
    AuroraConfig cfg{};
    gameConfig(cfg);
    pipelineStart = std::chrono::steady_clock::now();
    aurora_initialize(argc, argv, &cfg);
#ifdef FE10_PRELAUNCH
    if (fe10::campaign::host::active() ||
        (argc == 3 && (!strcmp(argv[1], fe10::disc::gameSessionArgument) ||
                       !strcmp(argv[1], fe10::disc::unmoddedSessionArgument))))
        fe10::ui::applyGameIcon(aurora_get_window());
#endif
    if (getenv("FE10_TRACE_PIPELINES")) tracePipelines(0);
#if defined(FE10_IOS)
    /* phone/tablet screens are wider than 4:3: keep the game's aspect (pillarbox; the touch
       overlay sits on the side bars) instead of stretching it (docs/port/IOS.md) */
    AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT);
#endif
    return 1;
}

static void gameConfig(AuroraConfig& cfg) {
    cfg.imGuiInitCallback = imguiInit;
    cfg.appName = "FE10";
    cfg.logCallback = &logCb;
    /* Negative: let SDL place the window. The zero default puts the client area at the
       screen corner, with the title bar (minimise / maximise / close) above the screen. */
    cfg.windowPosX = cfg.windowPosY = -1;
    /* FE10_TEX_DUMP=DIR: Aurora writes every bound texture without a replacement to
       DIR/texture_dumps/tex1_*.dds (replacement keys; docs/port/MODS.md) */
    if (const char* d = getenv("FE10_TEX_DUMP"); d && *d) {
        cfg.cachePath = d;
        cfg.allowTextureDumps = true;
    }
    /* Aurora's own files (imgui.ini: mod menu window size; input.json: controller mappings) go
       to the user folder (FE10_USER_DIR, "Radiant Dawn"; host_main.cpp sets it on every
       platform) instead of SDL's pref path "FE10". Older builds wrote them there: copy them
       over once, the old folder stays as it is. */
    static std::string userCfg;
    std::filesystem::path cacheDir;
    if (getenv("FE10_USER_DIR")) {
        namespace fs = std::filesystem;
        userCfg = fe10_user_dir();
        std::error_code ec;
        fs::create_directories(userCfg, ec);
        /* SDL_GetPrefPath(nullptr, "FE10") would create the folder, so spell it out */
        fs::path old;
#if defined(_WIN32)
        if (const char* a = getenv("APPDATA")) old = fs::path(a) / "FE10";
#elif defined(__APPLE__)
        if (const char* h = getenv("HOME")) old = fs::path(h) / "Library/Application Support/FE10";
#else
        if (const char* x = getenv("XDG_DATA_HOME"); x && *x) old = fs::path(x) / "FE10";
        else if (const char* h = getenv("HOME")) old = fs::path(h) / ".local/share/FE10";
#endif
        if (!old.empty())
            for (const char* f : {"imgui.ini", "input.json"}) {
                fs::path from = old / f, to = fs::path(userCfg) / f;
                if (!fs::exists(to, ec) && fs::exists(from, ec)) fs::copy_file(from, to, ec);
            }
        cfg.userPath = userCfg.c_str();
        cacheDir = old;
        snprintf(gPipelineBad, sizeof gPipelineBad, "%s/pipeline_cache.bad", userCfg.c_str());
    }
    /* Radiant Dawn.app (host_main.cpp sets FE10_APP): Aurora's caches (pipeline, Dawn) go to
       <user dir>/cache instead of ~/Library/Application Support/FE10 */
    static std::string appCache;
    if (!cfg.cachePath && getenv("FE10_APP")) {
        const auto nativeCache = std::string(fe10_user_dir()) + "/cache";
#ifdef _WIN32
        _mkdir(nativeCache.c_str());
#else
        mkdir(nativeCache.c_str(), 0755);
#endif
#ifdef FE10_PRELAUNCH
        // A campaign has its own profile, but draws with the same shaders.
        const char* shared = getenv("FE10_CAMPAIGN_CACHE");
        appCache = shared && *shared ? fe10::mods::path_text(fe10::mods::host_path(shared)) : fe10::ui::desktopShaderCachePath();
#else
        appCache = nativeCache;
#endif
        cfg.cachePath = appCache.c_str();
    }
    if (cfg.cachePath) cacheDir = cfg.cachePath;
    std::error_code badEc;
    if (gPipelineBad[0] && std::filesystem::exists(gPipelineBad, badEc)) {
        fprintf(stderr, "fe10: the last run ended with a graphics error, pipeline cache dropped\n");
        if (!cacheDir.empty())
            for (const char* f : {"pipeline_cache.db", "pipeline_cache.db-wal", "pipeline_cache.db-shm"})
                std::filesystem::remove(cacheDir / f, badEc);
        std::filesystem::remove(gPipelineBad, badEc);
    }
    fe10_mods_gfx_config(&cfg);   /* settings.ini [graphics]: msaa, anisotropy, vsync */
    /* settings.ini [graphics] fullscreen = on (default, 2026-11-25): start in fullscreen;
       the Fullscreen key (F11) still switches back to a window for the session */
    cfg.startFullscreen = fe10_setting_bool("graphics.fullscreen", 1) != 0;
    /* FE10_OFFSCREEN=1 or WxH (automated tests): no window, the EFB renders offscreen at WxH
       (default 2560x1660, the size of a window on this Mac, so FE10_SHOT images match
       windowed runs). Nothing waits for the display, so with FE10_FAST the game runs as fast
       as the host computes; no window pops up and no keyboard/controller input arrives. */
    if (const char* o = getenv("FE10_OFFSCREEN"); o && *o && strcmp(o, "0")) {
        unsigned w = 2560, h = 1660;
        if (strchr(o, 'x')) sscanf(o, "%ux%u", &w, &h);
        cfg.surface.type = AURORA_SURFACE_HEADLESS;
        cfg.surface.width = w;
        cfg.surface.height = h;
        cfg.surface.scale = 1.f;
        cfg.vsync = false;
        fprintf(stderr, "fe10: offscreen %ux%u\n", w, h);
    }
}

namespace {
using fe10::interpolation::Schedule;
static_assert(Schedule::capacity == FE10_MAX_REPLAYS);
unsigned gReplayHz;
Schedule gSchedule;
float replayPhase(unsigned i) { return gSchedule.quarters[i]; }
bool gTraceViews;
bool gWeatherControl;
bool gPanelMotion, gEffectMotion, gFadeMotion;
fe10::map_view::Sample gViewSample;
bool gHaveView, gBattleView;
using fe10::pose::Matrix;
using Transforms = std::array<Matrix, Schedule::capacity>;
std::vector<Transforms> gTransforms;
void tagTransform(const Transforms& transform) {
    gTransforms.push_back(transform);
    aurora::gfx::set_view_transform(static_cast<uint32_t>(gTransforms.size()));
}
struct Socket {
    int frame, joint;
    bool traced;
    const void* owner;
};
std::map<const void*, Socket> gSockets;
struct CpuPose {
    int frame = -2;
    uint32_t owner = 0;
    const void* mesh = nullptr;
    const void* nodes = nullptr;
    std::vector<Matrix> world;
    Matrix root{};
    struct Sample {
        Matrix root{};
        std::vector<Matrix> joints;
        aurora::gfx::ExtraArray pending{};
    };
    std::array<Sample, Schedule::capacity> samples;
};
std::map<const void*, CpuPose> gFighters, gUnitSkins;
// GX-skinned models use up to ten position/normal slots per primitive.
// Keep a single history per visible actor, independent of material order.
struct MapPalette {
    int frame = -2;
    const void* nodes{};
    std::vector<Matrix> world;
    std::vector<unsigned> indices;
};
struct EffectModel {
    int queued = -2;
    const void* owner{};
    bool screen{};
    fe10::map_view::Motion motion;
    MapPalette palette;
    bool hidden{};
};
std::map<const void*, EffectModel> gModels;
std::vector<Transforms> gJoints;
const void* gJointActor;
const std::vector<unsigned>* gJointIndices;

void samplePalette(MapPalette& pose, const fe10::map_view::Motion& motion,
                   const void* bones, const void* nodes, int count) {
    using namespace fe10::pose;
    const bool consecutive = pose.frame + 1 == gFrameNo;
    pose.frame = gFrameNo;
    pose.indices.clear();
    if (!bones || !nodes || count < 1 || count > 256) {
        pose.world.clear();
        return;
    }
    const size_t length = count * sizeof(Matrix);
    const bool match = consecutive && motion.continuous && pose.nodes == nodes && pose.world.size() == size_t(count);
    if (match && !memcmp(bones, pose.world.data(), length)) return;
    pose.nodes = nodes;
    auto previous = std::move(pose.world);
    pose.world.resize(count);
    memcpy(pose.world.data(), bones, length);
    Matrix rootInv;
    if (!match || !inverse(motion.root, rootInv)) return;
    std::vector<Joint> hierarchy;
    if (!fe10::pose::hierarchy(static_cast<const uint8_t*>(nodes), count, hierarchy)) return;
    std::vector<Matrix> skin(count);
    std::array<std::vector<Matrix>, Schedule::capacity> worlds;
    for (unsigned i = 0; i < gSchedule.count; ++i)
        if (!palette(hierarchy, previous.data(), pose.world.data(), skin, worlds[i], replayPhase(i))) return;
    pose.indices.resize(count);
    for (int j = 0; j < count; ++j) {
        Matrix inv;
        if ((hierarchy[j].flags & 0x10000000) || !memcmp(&previous[j], &pose.world[j], sizeof(Matrix)) ||
            !inverse(pose.world[j], inv)) continue;
        // The inverse bind cancels in intermediate * inverse(current).
        // Root motion and camera motion are applied separately.
        auto& delta = gJoints.emplace_back();
        for (unsigned i = 0; i < gSchedule.count; ++i)
            delta[i] = compose(motion.root, compose(worlds[i][j], compose(inv, rootInv)));
        pose.indices[j] = unsigned(gJoints.size());
    }
}
std::array<std::vector<aurora::gfx::ExtraArray>, Schedule::capacity> gSkins;
const void* gSkinActor;

// SDL display queries stay on the main thread. The game reads the result
// under gGfx, at a frame boundary, after consuming the old schedule.
std::optional<float> gDisplayHz;
std::optional<int> gOverrideHz;
bool gPreviousViewValid;

void refreshInterpolationDisplay() {
    if (auto* window = aurora_get_window()) {
        const auto* display = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
        gDisplayHz = display ? display->refresh_rate : 0.f;
    } else {
        gDisplayHz.reset();
    }
}

unsigned interpolationTarget() {
    using namespace fe10::interpolation;
    if (gOverrideHz) return targetHz("custom", *gOverrideHz, gDisplayHz);
    const auto& mode = modes[modeIndex(fe10_setting(modeKey, "auto"))];
    const int custom = std::string_view(mode.value) == "custom" ? customHz(fe10_setting(rateKey, "")) : defaultHz;
    return targetHz(mode.value, custom, gDisplayHz);
}

void applyInterpolation() {
    const unsigned hz = interpolationTarget();
    if (hz == gReplayHz) return;
    // Alternate palettes are prepared one tick ahead for a specific set
    // of phases. Start a fresh pair instead of reading the old sample slots.
    gFighters.clear();
    gUnitSkins.clear();
    gSockets.clear();
    gSkinActor = nullptr;
    gPreviousViewValid = false;
    gReplayHz = hz;
    aurora::gfx::set_view_replay_enabled(hz != 0);
    if (hz) {
        fprintf(stderr, "fe10: experimental interpolation (%u Hz)\n", hz);
    } else {
        fprintf(stderr, "fe10: interpolation off\n");
    }
}

void initInterpolation() {
    refreshInterpolationDisplay();
    if (const char* mode = getenv("FE10_INTERPOLATE")) {
        gOverrideHz = !strcmp(mode, "1") ? 120 : fe10::interpolation::parseHz(mode);
        if (!*gOverrideHz && strcmp(mode, "0"))
            fprintf(stderr, "fe10: FE10_INTERPOLATE expects 0, 1 or an integer from 90 to 240\n");
    }
    gTraceViews = getenv("FE10_TRACE_INTERPOLATE") != nullptr;
    const char* weather = getenv("FE10_SHOT_WEATHER_AB");
    gWeatherControl = weather && !strcmp(weather, "1");
    applyInterpolation();
    gSchedule = fe10::interpolation::schedule(gReplayHz, 0);
}

// FE10_SHOT_RANGE=first,count uses the film readback ring for consecutive QA frames.
static const auto gShotRange = [] {
    struct Range { int first, count; } range{};
    if (const char* value = getenv("FE10_SHOT_RANGE"))
        sscanf(value, "%d,%d", &range.first, &range.count);
    return range;
}();
static bool inShotRange(int frame) {
    return fe10_bot_in_shot_range(frame) ||
           (gShotRange.first >= 0 && frame >= gShotRange.first && frame - gShotRange.first < gShotRange.count);
}

void finishInterpolation(int frame, bool drawn) {
    static fe10::map_view::Sample previous;
    static bool battle;
    static std::chrono::steady_clock::time_point last;
    const auto now = std::chrono::steady_clock::now();
    // Synchronous disk writes for four offscreen captures can exceed the
    // interactive stall threshold even when the game ticks are consecutive.
    const bool capturing = inShotRange(frame) && !aurora_get_window();
    const bool continuous = drawn && (capturing || now - last < std::chrono::milliseconds(50));
    std::vector<aurora::gfx::ExtraView> views;
    if (continuous && gHaveView && gPreviousViewValid && battle == gBattleView) {
        float zoomRatio = 1;
        auto from = previous;
        // A gradual battle zoom can accompany a continuous shot. Preserve
        // the cut checks for abrupt changes, asymmetric frusta and the map.
        if (gBattleView && gViewSample.projection[1] > 0 && gViewSample.projection[3] > 0) {
            float x = from.projection[1] / gViewSample.projection[1];
            float y = from.projection[3] / gViewSample.projection[3];
            if (std::abs(x-y) < 1e-4f && std::abs(x-1) < .03f) {
                zoomRatio = x;
                from.projection[1] = gViewSample.projection[1];
                from.projection[3] = gViewSample.projection[3];
            }
        }
        Matrix eye, inv, camera;
        memcpy(&eye, gViewSample.view, sizeof eye);
        const bool moving = gPanelMotion || gFadeMotion || gEffectMotion || !gTransforms.empty() || !gJoints.empty() || !gSkins[0].empty() || zoomRatio != 1;
        if (inverse(eye, inv)) {
            for (unsigned i = 0; i < gSchedule.count; ++i) {
                aurora::gfx::ExtraView view{};
                view.phase = replayPhase(i);
                if (!fe10::map_view::cameraDelta(from, gViewSample, view.transform, view.phase, moving)) break;
                view.zoom = 1 + fe10::pose::previousWeight(view.phase)*(zoomRatio-1);
                memcpy(&camera, view.transform, sizeof camera);
                for (const auto& change : gTransforms) {
                    // One FIFO tag identifies the same object in every replay.
                    Matrix result = compose(camera, compose(eye, compose(change[i], inv)));
                    memcpy(view.objects.emplace_back().matrix, &result, sizeof result);
                }
                memcpy(view.projection, gViewSample.projection + 1, sizeof view.projection);
                view.trace = gTraceViews;
                view.frame = frame;
                for (const auto& change : gJoints) {
                    const Matrix pos = compose(eye, compose(change[i], inv));
                    Matrix normal;
                    auto& joint = view.joints.emplace_back();
                    if (inverse(pos, normal)) {
                        memcpy(joint.position.matrix, pos.m, sizeof(pos));
                        for (int r = 0; r < 3; ++r)
                            for (int c = 0; c < 3; ++c) joint.normal.matrix[r][c] = normal.m[c][r];
                    } else {
                        for (int j = 0; j < 3; ++j)
                            joint.position.matrix[j][j] = joint.normal.matrix[j][j] = 1.f;
                    }
                }
                view.arrays = std::move(gSkins[i]);
                views.push_back(std::move(view));
            }
        }
    }
    // A shop or a base menu can have no perspective view. A camera cut
    // also invalidates the world history, while its overlay can still fade.
    if (continuous && views.empty() && (gFadeMotion || gPanelMotion)) {
        for (unsigned i = 0; i < gSchedule.count; ++i) {
            aurora::gfx::ExtraView view{};
            view.phase = replayPhase(i);
            view.panelsOnly = true;
            view.trace = gTraceViews;
            view.frame = frame;
            views.push_back(std::move(view));
        }
    }
    if (views.size() == gSchedule.count) {
        if (capturing && !views.empty()) views.front().weatherControl = gWeatherControl;
        if (gTraceViews && gReplayHz % 60)
            fprintf(stderr, "cadence: frame %d hz %u samples %u endpoint %d\n",
                    frame, gReplayHz, gSchedule.count, int(gSchedule.endpoint));
        aurora::gfx::set_extra_views(std::move(views), gSchedule.periodNs, gSchedule.endpoint);
    }
    last = now;
    gPreviousViewValid = drawn && gHaveView;
    if (gPreviousViewValid) previous = gViewSample;
    battle = gBattleView;
    gHaveView = gBattleView = false;
    gPanelMotion = gEffectMotion = gFadeMotion = false;
    gTransforms.clear();
    gJoints.clear();
    for (auto it = gModels.begin(); it != gModels.end();)
        it = it->second.queued < frame ? gModels.erase(it) : std::next(it);
    for (auto it = gSockets.begin(); it != gSockets.end();)
        it = it->second.frame < frame ? gSockets.erase(it) : std::next(it);
    for (auto& skins : gSkins) skins.clear();
    for (auto* tracks : {&gFighters, &gUnitSkins})
        for (auto it = tracks->begin(); it != tracks->end();)
            it = it->second.frame < frame ? tracks->erase(it) : std::next(it);
}
} // namespace

extern "C" void fe10_map_view_sample(const float* view, const float* projection) {
    if (!gSchedule.count) return;
    memcpy(gViewSample.view, view, sizeof gViewSample.view);
    memcpy(gViewSample.projection, projection, sizeof gViewSample.projection);
    gHaveView = true;
}

/* The launcher owns the window until the disc and DVD roots are ready. */
void fe10_gfx_start_game(void) {
    fe10_mods_init();
    fe10_input_init();
    fe10_touch_init();
#ifdef FE10_PRELAUNCH
    if (fe10::campaign::host::active()) VISetWindowTitle(fe10::campaign::host::title());
    else
#endif
    VISetWindowTitle("Fire Emblem: Radiant Dawn (fe10_host)");
    initInterpolation();
    gActive = true;
    // No game thread exists yet. Pump the window here until the first
    // drawable is ready, including startup with a minimized window.
    do {
        for (auto* event = aurora_update(); event && event->type != AURORA_NONE; ++event) {
            if (event->type == AURORA_EXIT) _exit(0);
            if (event->type != AURORA_SDL_EVENT) continue;
            const auto type = event->sdl.type;
            if (type == SDL_EVENT_GAMEPAD_ADDED || type == SDL_EVENT_GAMEPAD_REMOVED ||
                type == SDL_EVENT_GAMEPAD_REMAPPED)
                fe10_input_event(&event->sdl);
        }
        if (!gInFrame) gInFrame = aurora_begin_frame();   /* open already after the setup pages */
        if (!gInFrame) std::this_thread::sleep_for(std::chrono::milliseconds(12));
    } while (!gInFrame);
    drawsBlockingForFast();
}
int fe10_gfx_active(void) { return gActive; }

static std::atomic<bool> gTestClose{false};   /* FE10_CLOSE_FRAME */
/* main thread: window events (returns 0 when the window was closed) */
int fe10_gfx_pump(void) {
    if (gTestClose) return 0;
    /* Hidden, on the Mac also minimised: aurora_update waits for the next event, however long that takes.
       Wait for it here first, without gGfx, or the game thread could not even get to its own wait
       (fe10_gfx_frame) and its timers would stand still. */
    if (SDL_Window* w = aurora_get_window()) {
        SDL_WindowFlags away = SDL_WINDOW_HIDDEN;
#if defined(__APPLE__)
        away |= SDL_WINDOW_MINIMIZED;
#endif
        if ((SDL_GetWindowFlags(w) & away) && !SDL_WaitEventTimeout(nullptr, 50)) return 1;
    }
    std::lock_guard lk{gGfx};
    const AuroraEvent* ev = aurora_update();
    for (; ev && ev->type != AURORA_NONE; ++ev)
        if (ev->type == AURORA_EXIT) return 0;
        else if (ev->type == AURORA_SDL_EVENT) {
            if (ev->sdl.type == SDL_EVENT_WINDOW_DISPLAY_CHANGED ||
                ev->sdl.type == SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED)
                refreshInterpolationDisplay();
            fe10_mods_event(&ev->sdl);
            fe10_input_event(&ev->sdl);
            fe10_touch_event(&ev->sdl);
        }
    return 1;
}

/* ---- stores to the write-gather pipe (os_min.cpp fault emulation) ---- */
void fe10_wgpipe_report(void);   /* os_min.cpp, FE10_TRACE_WGPIPE */
static unsigned long gPipeBytes;
void fe10_wgpipe_write(unsigned size, unsigned long long v) {
    if (!gActive) return;
    gPipeWrites++;
    gPipeBytes += size;
    switch (size) {
    case 1: GXParam1u8((u8)v); break;
    case 2: GXParam1u16((u16)v); break;
    case 4: GXParam1u32((u32)v); break;
    default: GXCmd1u64((u64)v); break;
    }
}

/* ---- frame boundary ---- */
/* FE10_SHOT=N[,M,...]: write the EFB of frame N to build/port-gfx/shot_N.ppm (debugging; the
   capture is read back asynchronously, a few frames later) */
extern "C" const char* fe10_lineup_shot_take(int* crop);   /* bmlineup.cpp: named, cropped captures */
extern "C" void fe10_lineup_shot_written(void);
/* pictures for the program itself (checkpointmenu.cpp), read back like the test shots but to memory */
extern "C++" {
struct PictureRequest { std::string key; void (*fn)(const std::string&, const uint8_t*, unsigned, unsigned); };
static std::mutex gPictureLock;   /* its own: the menu windows run with gGfx held */
static std::vector<PictureRequest> gPictureRequests;
void fe10_gfx_request_picture(const std::string& key, void (*fn)(const std::string& key, const uint8_t* rgba, unsigned w, unsigned h)) {
    std::lock_guard lk{gPictureLock};
    if (gActive) gPictureRequests.push_back({key, fn});
}
static void pictures(int frame, bool drawn) {
    static AuroraReadbackStream stream;
    static PictureRequest now;
    static u32 w, h;
    static int pending = -1;
    if (pending >= 0) {
        std::vector<u32> px((size_t)w * h);
        AuroraReadbackDest d{(u64)pending, px.data(), (u32)(px.size() * 4), GX_FALSE};
        if (AuroraReadbackGet(stream, &d, 1) && d.found) {
            std::thread([px = std::move(px), r = now, pw = w, ph = h] { r.fn(r.key, (const uint8_t*)px.data(), pw, ph); }).detach();
            pending = -1;
        } else if (frame - pending > 600) {
            pending = -1;
        }
    }
    if (pending >= 0 || !drawn) return;
    {
        std::lock_guard lk{gPictureLock};
        if (gPictureRequests.empty()) return;
        now = std::move(gPictureRequests.front());
        gPictureRequests.erase(gPictureRequests.begin());
    }
    if (!stream) stream = AuroraReadbackCreateStream();
    if (AuroraReadbackCaptureColor(stream, (u64)frame, &w, &h)) pending = frame;
}

}   /* extern "C++" */
/* attack films (bmlineup.cpp): every other frame of the running game, so several captures are on their
   way at once (a stream only keeps its latest one) */
extern "C" bool fe10_film_take(char* name, size_t n, int* crop);
static void filmShots(int frame, bool drawn) {
    struct Slot { AuroraReadbackStream s; u32 w, h; int at = -1; int crop[4]; char name[160]; };
    static Slot slot[48];
    static const bool compareReplays = [] {
        const char* offscreen = getenv("FE10_OFFSCREEN");
        const char* compare = getenv("FE10_SHOT_EFFECTS_AB");
        const char* panels = getenv("FE10_SHOT_PANELS_AB");
        return offscreen && *offscreen && strcmp(offscreen, "0") &&
               (gWeatherControl || (compare && !strcmp(compare, "1")) || (panels && !strcmp(panels, "1")));
    }();
    static int lost;
    for (Slot& c : slot) {
        if (c.at < 0) continue;
        std::vector<u32> px((size_t)c.w * c.h);
        AuroraReadbackDest d{(u64)c.at, px.data(), (u32)(px.size() * 4), GX_FALSE};
        if (AuroraReadbackGet(c.s, &d, 1) && d.found) {
            u32 x0 = 0, y0 = 0, cw = c.w, ch = c.h;
            if (c.crop[2] > 0) x0 = (u32)c.crop[0], y0 = (u32)c.crop[1], cw = std::min<u32>((u32)c.crop[2], c.w - x0), ch = std::min<u32>((u32)c.crop[3], c.h - y0);
            std::string path = std::string(getenv("FE10_SHOT_DIR") ? getenv("FE10_SHOT_DIR") : ".") + "/" + c.name + ".ppm";
            if (FILE* f = fopen(path.c_str(), "wb")) {
                fprintf(f, "P6\n%u %u\n255\n", cw, ch);
                std::vector<u8> row((size_t)cw * 3);
                for (u32 y = y0; y < y0 + ch; y++) {
                    for (u32 x = 0; x < cw; x++) memcpy(&row[x * 3], &px[(size_t)y * c.w + x0 + x], 3);
                    fwrite(row.data(), 1, row.size(), f);
                }
                fclose(f);
            }
            c.at = -1;
        }
    }
    if (!drawn) return;
    auto capture = [&](const char* name, const int* crop, int replay) {
        for (Slot& c : slot) {
            if (c.at >= 0) continue;
            if (!c.s) c.s = AuroraReadbackCreateStream();
            if (replay >= 0 ? aurora::gfx::capture_extra_view(replay, c.s, frame, &c.w, &c.h)
                            : AuroraReadbackCaptureColor(c.s, frame, &c.w, &c.h)) {
                c.at = frame;
                memcpy(c.crop, crop, sizeof c.crop);
                strcpy(c.name, name);
                return;
            }
        }
        fprintf(stderr, "fe10-film: %s lost (%d)\n", name, ++lost);
    };
    int crop[4]{};
    char name[160];
    if (inShotRange(frame)) {
        constexpr const char* names[] = {"sample1", "sample2", "sample3", "sample4"};
        for (unsigned i = 0; i < gSchedule.count; ++i) {
            const char* prefix = gReplayHz == 120 ? "mid" : gReplayHz == 240 ?
                                 (i == 0 ? "q1" : i == 1 ? "mid" : "q3") : names[i];
            snprintf(name, sizeof name, "%s_%d", prefix, frame);
            capture(name, crop, i);
            if (compareReplays) {
                snprintf(name, sizeof name, "control_%s_%d", prefix, frame);
                capture(name, crop, gSchedule.count + i);
            }
        }
        snprintf(name, sizeof name, "shot_%d", frame);
        capture(name, crop, -1);
    }
    if (fe10_film_take(name, sizeof name, crop)) capture(name, crop, -1);
}
static void shots(int frame, bool drawn) {
    static const char* spec = getenv("FE10_SHOT");
    static AuroraReadbackStream stream;
    static u32 w, h;
    static int pending = -1;
    static std::string pendName;
    static int pendCrop[4];
    if (!spec && !fe10_bot_active() && gShotRange.count <= 0) return;
    filmShots(frame, drawn);
    if (!stream) stream = AuroraReadbackCreateStream();
    if (pending >= 0) {
        std::vector<u32> px((size_t)w * h);
        AuroraReadbackDest d{(u64)pending, px.data(), (u32)(px.size() * 4), GX_FALSE};
        if (AuroraReadbackGet(stream, &d, 1) && d.found) {
            char name[256];
            const char* dir = getenv("FE10_SHOT_DIR") ? getenv("FE10_SHOT_DIR") : ".";
            u32 x0 = 0, y0 = 0, cw = w, ch = h;
            if (!pendName.empty()) {
                snprintf(name, sizeof name, "%s/%s.ppm", dir, pendName.c_str());
                if (pendCrop[2] > 0 && pendCrop[3] > 0) {
                    x0 = (u32)pendCrop[0] < w ? (u32)pendCrop[0] : 0;
                    y0 = (u32)pendCrop[1] < h ? (u32)pendCrop[1] : 0;
                    cw = x0 + pendCrop[2] <= w ? (u32)pendCrop[2] : w - x0;
                    ch = y0 + pendCrop[3] <= h ? (u32)pendCrop[3] : h - y0;
                }
            } else {
                snprintf(name, sizeof name, "%s/shot_%d.ppm", dir, pending);
            }
            if (FILE* f = fopen(name, "wb")) {
                fprintf(f, "P6\n%u %u\n255\n", cw, ch);
                std::vector<u8> row((size_t)cw * 3);
                for (u32 y = y0; y < y0 + ch; y++) {
                    for (u32 x = 0; x < cw; x++) {
                        const u8* b = (const u8*)&px[(size_t)y * w + x0 + x];  /* RGBA8 in memory order */
                        row[x * 3] = b[0], row[x * 3 + 1] = b[1], row[x * 3 + 2] = b[2];
                    }
                    fwrite(row.data(), 1, row.size(), f);
                }
                fclose(f);
                if (pendName.empty()) fprintf(stderr, "fe10: wrote %s (%ux%u)\n", name, cw, ch);
            }
            if (!pendName.empty()) fe10_lineup_shot_written();
            pendName.clear();
            pending = -1;
        }
    }
    if (!drawn) return;   /* render skipping: nothing to capture (FE10_SHOT / bot shots force a drawn frame) */
    if (pending < 0) {
        int crop[4];
        if (const char* n = fe10_lineup_shot_take(crop)) {
            if (AuroraReadbackCaptureColor(stream, (u64)frame, &w, &h)) pending = frame, pendName = n, memcpy(pendCrop, crop, sizeof crop);
        }
    }
    if (pending < 0 && fe10_bot_take_shot()) {
        if (AuroraReadbackCaptureColor(stream, (u64)frame, &w, &h)) pending = frame;
    }
    if (pending < 0 && spec) {
        for (const char* p = spec; *p;) {
            if (atoi(p) == frame) {
                if (AuroraReadbackCaptureColor(stream, (u64)frame, &w, &h)) pending = frame;
                break;
            }
            while (*p && *p != ',') p++;
            if (*p) p++;
        }
    }
}

/* FE10_TRACE_PROCS=N: every N frames, the live processes of the rJ process system (pool
   lbl_803D9A58, 0x100 x 0xB0 bytes, Wii layout: script, cur, onEnd, onIdle, loop, name, parent,
   ..., sleep @0x28, lockCnt @0x2D, pause @0x2E) */
extern "C" uintptr_t fe10_win;
static void* fe10_p32(uint32_t v) { return v ? (void*)(fe10_win + v) : nullptr; }
static void traceProcs(int frame) {
    static int every = getenv("FE10_TRACE_PROCS") ? atoi(getenv("FE10_TRACE_PROCS")) : 0;
    if (!every || frame % every) return;
    static const u8* pool = (const u8*)dlsym(RTLD_DEFAULT, "lbl_803D9A58");
    if (!pool) return;
    fprintf(stderr, "fe10: procs at frame %d:\n", frame);
    for (int i = 0; i < 0x100; i++) {
        const u8* p = pool + i * 0xB0;
        const uint32_t* w = (const uint32_t*)p;
        if (!w[0]) continue;
        const char* nm = w[5] ? (const char*)fe10_p32(w[5]) : "";
        fprintf(stderr, "  [%3d] %-24.24s script %08x +%#x loop %08x idle %08x sleep %d lock %d flags %#x pause %d parent %08x child %08x next %08x prev %08x self %08x\n", i,
                nm, w[0], w[1] - w[0], w[4], w[3], *(const int16_t*)(p + 0x28), p[0x2D], p[0x2C], p[0x2E], w[6], w[7], w[8], w[9], (unsigned)((uintptr_t)p - fe10_win));
    }
}

/* FE10_TRACE_PAD=1: pad object 0 (lbl_803D7918[0], rJ pad.h) each frame it changes */
static void tracePad(void) {
    static int on = getenv("FE10_TRACE_PAD") ? 1 : 0;
    static const uint32_t* tab = (const uint32_t*)dlsym(RTLD_DEFAULT, "lbl_803D7918");
    static uint32_t last[8];
    if (!on || !tab || !tab[0]) return;
    const uint32_t* p = (const uint32_t*)fe10_p32(tab[0]);
    uint32_t now[8] = {p[0], p[3], p[4], p[8], p[10], p[12], p[0x54 / 4], 0};
    if (memcmp(now, last, sizeof now)) {
        memcpy(last, now, sizeof now);
        static void** cur = (void**)dlsym(RTLD_DEFAULT, "lbl_804CB5B8");
        fprintf(stderr, "fe10: pad0 %p (lbl_804CB5B8 %p) frame %d vt %08x chan %d flags %#x held %#x press %#x raw %#x flags2 %#x\n",
                (void*)p, cur ? *cur : nullptr, gFrameNo, now[0], now[1], now[2], now[3], now[4], now[5], now[6]);
    }
}

/* ---- render skipping (FE10_RENDER_EVERY=N, docs/port/P4_GFX.md "Render skipping") ----
   For fast automated runs: only every Nth frame is drawn. The game still runs every frame and
   makes every GX call; in the other frames Aurora's command processor applies the state commands
   but drops draws, EFB copies and clears (aurora patch 0005, AuroraSetSkipDraws), and the Aurora
   frame is not ended (no recording, no GPU submit, no present). Nothing of this is visible to
   the game: GX in the port reads nothing back (GXPeekZ is an inert stub, draw sync tokens are
   not used, copies live only on the GPU), VI retraces and their callbacks come from the OS
   layer's clock, and display lists the game builds are encoded as before.
   Frames named in FE10_SHOT and frames after a bot `shot` request are always drawn.
   Side effect, visual only: a texture the game copies from the EFB in a skipped frame
   (screen transitions, blur, battle intro swirl) keeps its older contents in the drawn frames. */
static int gRenderEvery = [] { const char* e = getenv("FE10_RENDER_EVERY"); int v = e ? atoi(e) : 1; return v > 1 ? v : 1; }();
static bool gSkipping;   /* the current frame's draws are dropped */

// A panel is assembled before the 2D queue is sorted. Keep the tag on each
// command, including glyphs, rather than assuming a contiguous run of draws.
struct PanelHistory {
    int frame = -1;
    const void* owner{};
    float x{}, y{};
    int alpha{};
};
static PanelHistory gPanels[FE10_PANEL_COUNT];
// The 2D queue drains on the following frame. Keep the two batches separate
// even if a panel already has a new sample by the time its old commands draw.
static aurora::gfx::PanelDelta gPanelDeltas[256];
static constexpr unsigned kMenuSlots = 128 - FE10_PANEL_COUNT;
static unsigned char gPanelTag;

static bool panelsEnabled() {
    static const bool enabled = [] {
        const char* mode = getenv("FE10_INTERPOLATE_PANELS");
        return !mode || strcmp(mode, "0") != 0;
    }();
    return enabled;
}

void fe10_panel_begin(Fe10Panel id, const void* owner, float x, float y, int alpha) {
    gPanelTag = 0;
    if (!gSchedule.count || gSkipping || !owner || alpha <= 0 || !panelsEnabled()) return;
    auto& old = gPanels[id];
    aurora::gfx::PanelDelta delta{};
    if (old.owner == owner && old.frame + 1 == gFrameNo &&
        std::abs(old.x - x) <= 96 && std::abs(old.y - y) <= 96) {
        delta = {old.x - x, old.y - y, float(old.alpha) / alpha - 1.f};
    } else if (alpha <= 64) {
        // The game omits fully transparent draws. Terrain starts at x = -200.
        delta.alpha = -1.f;
        if (id == FE10_TERRAIN && x < -100) delta.x = -200.f - x;
    }
    old = {gFrameNo, owner, x, y, alpha};
    if (delta.x || delta.y || delta.alpha) {
        gPanelTag = id + (gFrameNo & 1) * FE10_PANEL_COUNT;
        gPanelDeltas[gPanelTag] = delta;
        if (gTraceViews) fprintf(stderr, "panel: frame %d id %d x %.2f y %.2f alpha %d dx %.2f dy %.2f\n",
                                 gFrameNo, int(id), x, y, alpha, delta.x, delta.y);
    }
}

// Match commands inside each widget before depth sorting. The selected
// ornaments belong to the menu, even when a different row emits them.
struct MenuScope {
    const void* owner;
    const void* widget;
    Fe10MenuPart part;
    unsigned ordinal[11]{};
    int x{}, y{}, alpha{}, light{};
    unsigned page{};
};
struct MenuPose {
    float x, y, tx, ty, sx, sy, alpha, brightness, width{}, height{};
};
using MenuKey = std::array<uintptr_t, 6>;
static std::vector<MenuScope> gMenuScopes;
static std::map<MenuKey, MenuPose> gMenuSamples[2];
static int gMenuFrame = -2;
static unsigned gMenuUsed;
int fe10_menu_active;

void fe10_menu_begin(const void* owner, const void* widget, Fe10MenuPart part) {
    if (!gSchedule.count || gSkipping || !panelsEnabled()) return;
    if (gMenuFrame != gFrameNo) {
        gMenuSamples[gFrameNo & 1].clear();
        if (gMenuFrame + 1 != gFrameNo) gMenuSamples[1 - (gFrameNo & 1)].clear();
        gMenuFrame = gFrameNo;
        gMenuUsed = 0;
    }
    if (part == FE10_MENU_MARKER && !gMenuScopes.empty())
        owner = widget = gMenuScopes.back().owner;
    gMenuScopes.push_back({owner, widget, part});
    fe10_menu_active = owner != nullptr;
}

void fe10_portrait_begin(const void* face, const void* texture, int x, int y, int alpha, int light) {
    fe10_menu_begin(face, texture, FE10_PORTRAIT);
    if (!fe10_menu_active) return;
    auto& p = gMenuScopes.back();
    p.x = x;
    p.y = y;
    p.alpha = alpha;
    p.light = light;
}

void fe10_status_page_begin(const void* window, const void* unit, unsigned page) {
    fe10_menu_begin(window, unit, FE10_STATUS_PAGE);
    if (fe10_menu_active) gMenuScopes.back().page = page;
}

int fe10_dialog_fading(const void* window) {
    // The first bar segment is a type-3 gradient. Require a small positive
    // opacity on the preceding tick, even if the same window stays open.
    if (!fe10_menu_active || gMenuFrame != gFrameNo) return 0;
    const auto& prev = gMenuSamples[1 - (gFrameNo & 1)];
    auto it = prev.find({uintptr_t(window), uintptr_t(window), FE10_DIALOG, 3, 0, 0});
    return it != prev.end() && it->second.alpha >= 256 && it->second.alpha < 65 * 256;
}

void fe10_menu_end(void) {
    if (gMenuScopes.empty()) return;
    gMenuScopes.pop_back();
    fe10_menu_active = !gMenuScopes.empty() && gMenuScopes.back().owner;
}

void fe10_menu_command(unsigned char* cmd, const float* m, int alpha, int brightness) {
    auto& scope = gMenuScopes.back();
    const unsigned type = cmd[4];
    if (!type || type > 10 || cmd[5] < 24 || cmd[7]) return;
    MenuKey key{uintptr_t(scope.owner), uintptr_t(scope.widget), uintptr_t(scope.part),
                type, scope.ordinal[type]++, scope.page};
    if (!(m[0] > 0 && m[5] > 0) || m[1] || m[4]) return;
    // Preparation rows use a gray/white text tint for selection, whereas
    // the base uses the RGB scale of the entire command list.
    const bool text = type >= 5 && type <= 9;
    if (scope.part == FE10_PORTRAIT)
        brightness *= scope.light;
    else if (text && scope.part == FE10_MENU_ROW && cmd[12] == cmd[13] && cmd[13] == cmd[14])
        brightness *= cmd[12];
    else
        brightness *= 255;
    MenuPose pose{0, 0, m[3], m[7], m[0], m[5], float(cmd[15] * (alpha + 1)), float(brightness)};
    if (scope.part == FE10_PORTRAIT) {
        // The six portrait slices, blinking eyes and mouth belong to the same
        // face. Their UVs and the transparent edge colours can change abruptly.
        key[3] = key[4] = 0;
        pose.x = float(scope.x);
        pose.y = float(scope.y);
        pose.alpha = float(scope.alpha * (alpha + 1));
    } else if (scope.part != FE10_LENS_FLARE) {
        // A flare rotates its corners around the origin. Its centre comes
        // entirely from the parent transform, after the game's depth test.
        memcpy(&pose.x, cmd + 16, sizeof(float));
        memcpy(&pose.y, cmd + 20, sizeof(float));
        // The file selector parks both parts near (-1000, -1000) when hidden.
        if (scope.part == FE10_FILE_ARROW && pose.tx + pose.sx * pose.x < -500 &&
            pose.ty + pose.sy * pose.y < -500) return;
        const bool stretch = (type <= 4 && (scope.part == FE10_EXP_FILL || scope.part == FE10_HELP_BOX)) ||
                             (scope.part == FE10_UNIT_HP && type == 3) ||
                             (scope.part == FE10_MAP_GAUGE && type == 10);
        if (stretch && cmd[5] >= 40) {
            float end[2];
            memcpy(end, cmd + 32, sizeof(end));
            pose.width = end[0] - pose.x;
            pose.height = end[1] - pose.y;
        }
    }
    const unsigned batch = gFrameNo & 1;
    gMenuSamples[batch][key] = pose;
    auto& prev = gMenuSamples[1 - batch];
    auto it = prev.find(key);
    // These screens can omit a fully transparent draw. A page change
    // deliberately has a new key: fade in the new page at its own position.
    if (it == prev.end()) {
        const bool fading = (scope.part == FE10_DIALOG && !text) ||
                            scope.part == FE10_STATUS_PAGE || scope.part == FE10_EXPERIENCE ||
                            scope.part == FE10_MAP_GAUGE || scope.part == FE10_DIMMER ||
                            scope.part == FE10_LENS_FLARE;
        if (!fading || alpha <= 0 || alpha > (scope.part == FE10_STATUS_PAGE ? 80 : 64)) return;
    }
    MenuPose transparent = pose;
    transparent.alpha = 0;
    const auto& old = it == prev.end() ? transparent : it->second;
    // Reject page changes and discontinuous layouts. Compose the previous
    // transform with the inverse of the current one in logical screen space.
    const float dx = old.x - pose.x, dy = old.y - pose.y;
    // A window can replace the whole stock list when tabs change. Keep
    // new prices and names fixed in their local coordinates.
    if (scope.part == FE10_MENU_WINDOW && text && (dx || dy)) return;
    if (!(std::abs(dx) <= 96 && std::abs(dy) <= 96 &&
          std::abs(old.tx - pose.tx) <= 96 && std::abs(old.ty - pose.ty) <= 96)) return;
    float rx = old.sx / pose.sx, ry = old.sy / pose.sy;
    if (!(rx >= .125f && rx <= 8.f && ry >= .125f && ry <= 8.f)) return;
    // The help box grows in two axes. Its edges change length independently
    // of the parent transform. Keep the top left of each strip anchored.
    auto extent = [](float prev, float now) {
        return prev >= 0 && now >= 1 && std::abs(prev - now) <= 64.f ? prev / now : 1.f;
    };
    rx *= extent(old.width, pose.width);
    ry *= extent(old.height, pose.height);
    aurora::gfx::PanelDelta d{
        old.tx + old.sx * old.x - rx * (pose.tx + pose.sx * pose.x),
        old.ty + old.sy * old.y - ry * (pose.ty + pose.sy * pose.y),
        pose.alpha ? old.alpha / pose.alpha - 1.f : 0.f,
        rx - 1.f, ry - 1.f, brightness ? old.brightness / brightness - 1.f : 0.f};
    // drawQueuedObject truncates alpha to a byte. A relative factor cannot
    // restore the last step from zero. Types 1 and 2 and verified solid
    // rectangles have constant alpha. Leave gradients and glyph masks alone.
    // A type-3 bar gradients its RGB but the corner alphas agree.
    // PrimCmd::quad.c begins at 0x50. Do not lift transparent corners.
    const bool uniformQuad = type == 3 && cmd[5] >= 0x5c && cmd[15] == cmd[0x53] &&
                             cmd[15] == cmd[0x57] && cmd[15] == cmd[0x5b];
    if ((type == 1 || type == 2 || uniformQuad) &&
        scope.part != FE10_PORTRAIT && pose.alpha < 256.f &&
        old.alpha >= 256.f && old.alpha < 81.f * 256.f) {
        d.alpha = 0;
        d.fadeFrom = std::floor(old.alpha / 256.f);
    }
    if (!std::isfinite(d.x) || !std::isfinite(d.y)) return;
    if (!d.x && !d.y && !d.alpha && !d.scaleX && !d.scaleY && !d.brightness && !d.fadeFrom) return;
    const unsigned start = 2 * FE10_PANEL_COUNT + batch * kMenuSlots;
    for (unsigned i = 0; i < gMenuUsed; ++i) {
        const auto& a = gPanelDeltas[start + i];
        if (a.x == d.x && a.y == d.y && a.alpha == d.alpha && a.scaleX == d.scaleX &&
            a.scaleY == d.scaleY && a.brightness == d.brightness && a.fadeFrom == d.fadeFrom) {
            cmd[7] = start + i;
            return;
        }
    }
    if (gMenuUsed == kMenuSlots) return;
    cmd[7] = start + gMenuUsed++;
    gPanelDeltas[cmd[7]] = d;
    if (gTraceViews) fprintf(stderr, "menu: frame %d part %d type %u x %.1f y %.1f dx %.2f dy %.2f scale %.3f alpha %.3f light %.3f from %.0f\n",
                             gFrameNo, int(scope.part), type, pose.x, pose.y, d.x, d.y, d.scaleX, d.alpha, d.brightness, d.fadeFrom);
}

void fe10_panel_end(void) { gPanelTag = 0; }
unsigned char fe10_panel_tag(void) { return gPanelTag; }
void fe10_panel_draw(unsigned char tag) {
    if (!gSchedule.count || gSkipping) return;
    if (tag) gPanelMotion = true;
    aurora::gfx::set_panel(gPanelDeltas[tag]);
}

// The host arena preserves 32-bit game addresses. The renderer only compares
// these identifiers and never dereferences them after the frame is queued.
static bool gEffectTagged;
static bool effectsEnabled() {
    static const bool enabled = [] {
        const char* mode = getenv("FE10_INTERPOLATE_EFFECTS");
        return !mode || strcmp(mode, "0") != 0;
    }();
    return enabled;
}

void fe10_effect_model(const void* owner, const void* actor, int screen) {
    if (!gSchedule.count || gSkipping || !effectsEnabled() || (screen && !panelsEnabled())) return;
    auto& e = gModels[actor];
    if (e.owner != owner || e.screen != bool(screen)) e = {};
    e.queued = gFrameNo;
    e.owner = owner;
    e.screen = screen != 0;
}

// Only tag ordinary terrain and units while the map battle owns a
// separate light group. A late teardown must not clear a newer owner.
static const void* gMapLighting;
void fe10_map_lighting(const void* owner, int active) {
    if (active) gMapLighting = owner;
    else if (gMapLighting == owner) gMapLighting = nullptr;
}

static void beginEffect(aurora::gfx::EffectKind kind, const void* actor, const void* source,
                        const void* slot, float age, uint32_t pass = 0) {
    using Kind = aurora::gfx::EffectKind;
    if (!gSchedule.count || gSkipping || !effectsEnabled()) return;
    if (kind == Kind::Material) {
        auto it = gModels.find(actor);
        if (it != gModels.end() && it->second.screen) {
            if (it->second.hidden) return;
            kind = Kind::Screen;
            gPanelMotion = true;
        } else if (gFighters.empty() && it == gModels.end()) {
            if (!gMapLighting) return;
            kind = Kind::MapLight;
        }
    }
    if (kind == Kind::Fade || kind == Kind::Wind) gFadeMotion = true;
    else if (kind != Kind::Material) gEffectMotion = true;
    auto id = [](const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };
    aurora::gfx::set_effect({kind, id(actor), id(source), id(slot), age, pass});
    gEffectTagged = true;
}

void fe10_tile_begin(const void* colors, int x, int y, float amount) {
    if (unsigned(x) <= 0xffff && unsigned(y) <= 0xffff)
        beginEffect(aurora::gfx::EffectKind::Tile, colors, nullptr, nullptr, amount,
                    (unsigned(y) << 16) | unsigned(x));
}

void fe10_shadow_begin(const void* unit, const void* owner, int joint) {
    beginEffect(aurora::gfx::EffectKind::Shadow, unit, owner, nullptr, 0, unsigned(joint));
}

void fe10_particle_begin(const void* actor, const void* emitter, const void* particle, float age) {
    beginEffect(aurora::gfx::EffectKind::Particle, actor, emitter, particle, age);
}

void fe10_ribbon_begin(const void* actor, const void* emitter, const void* particle, float age) {
    beginEffect(aurora::gfx::EffectKind::Ribbon, actor, emitter, particle, age);
}

void fe10_material_begin(const void* actor, const void* material, const void* primitive, int pass) {
    beginEffect(aurora::gfx::EffectKind::Material, actor, material, primitive, 0, static_cast<uint32_t>(pass));
}

void fe10_flash_begin(const void* flash) {
    beginEffect(aurora::gfx::EffectKind::Flash, flash, nullptr, nullptr, 0);
}

void fe10_fade_begin(const void* owner, int previous, int current) {
    // The full-screen fade task knows its previous color even on the first
    // visible frame. Immediate wipes and jumps keep their original timing.
    if (previous == current || std::abs(previous - current) > 64) return;
    beginEffect(aurora::gfx::EffectKind::Fade, owner, nullptr, nullptr, (previous - current) / 255.f);
    if (gEffectTagged && gTraceViews)
        fprintf(stderr, "fade: frame %d alpha %d to %d\n", gFrameNo, previous, current);
}

static uint32_t gWeatherGeneration;
void fe10_weather_reset(void) { ++gWeatherGeneration; }

void fe10_weather_begin(Fe10WeatherDraw kind, const void* owner, const void* part, float value) {
    using Kind = aurora::gfx::EffectKind;
    switch (kind) {
    case FE10_WEATHER_LAYER:  beginEffect(Kind::Wind, owner, part, nullptr, 0, gWeatherGeneration); break;
    case FE10_WEATHER_SPLASH: beginEffect(Kind::Splash, owner, part, nullptr, value, gWeatherGeneration); break;
    case FE10_WEATHER_STREAK: beginEffect(Kind::Rain, owner, part, nullptr, -value, gWeatherGeneration); break;
    case FE10_WEATHER_POINT:  beginEffect(Kind::WeatherPoint, owner, part, nullptr, value, gWeatherGeneration); break;
    }
}

void fe10_cloud_projection(const void* owner, const void* scroll, const void* matrix, unsigned id) {
    if (!gSchedule.count || gSkipping || !effectsEnabled() || id < 30 || id >= 60 || id % 3) return;
    // One world-space projector feeds every terrain mesh. Sample it once,
    // before applying each tile's local matrix. Only its origin moves.
    static const void* lastOwner;
    static int tick = -2;
    static float last[12], du, dv;
    static uint32_t generation;
    if (tick != gFrameNo || owner != lastOwner || generation != gWeatherGeneration) {
        float m[12];
        memcpy(m, scroll, sizeof(m));
        const bool same = generation == gWeatherGeneration && owner == lastOwner && tick + 1 == gFrameNo &&
                          !memcmp(m, last, 3 * sizeof(float)) && !memcmp(m + 4, last + 4, 3 * sizeof(float));
        du = same ? last[3] - m[3] : 0;
        dv = same ? last[7] - m[7] : 0;
        memcpy(last, m, sizeof(last));
        lastOwner = owner;
        generation = gWeatherGeneration;
        tick = gFrameNo;
        if (gTraceViews) fprintf(stderr, "cloud: frame %d matrix %u du %.7f dv %.7f\n", tick, id, du, dv);
    }
    if ((!du && !dv) || !(std::abs(du) < .05f && std::abs(dv) < .05f)) return;
    float m[12];
    memcpy(m, matrix, sizeof(m));
    gEffectMotion = true;
    aurora::gfx::set_scroll({(id - 30) / 3, m[3], m[7], du, dv});
}

void fe10_effect_end(void) {
    if (!gEffectTagged) return;
    aurora::gfx::set_effect({});
    gEffectTagged = false;
}

void fe10_battle_socket(void* weapon, void* owner, int joint) {
    if (gSchedule.count && !gSkipping) gSockets[weapon] = {gFrameNo, joint, false, owner};
}

void fe10_battle_actor(void* actor) { gSkinActor = gSchedule.count && !gSkipping ? actor : nullptr; }

extern uint8_t* lbl_804CB810;
extern uint8_t lbl_80413510[];

static constexpr size_t unitStride = 0x3f0, unitCapacity = 254;
static size_t mapUnitIndex(const void* actor) {
    const uintptr_t offset = uintptr_t(actor) - uintptr_t(lbl_804CB810) - 0x28;
    return lbl_804CB810 && !(offset % unitStride) ? offset / unitStride : unitCapacity;
}
static uint32_t mapOwner(size_t index) {
    uint32_t person;
    memcpy(&person, lbl_804CB810 + index * unitStride + 0xec, sizeof(person));
    return person;
}
static bool mapPosesEnabled() {
    static const bool enabled = [] {
        const char* mode = getenv("FE10_INTERPOLATE_MAP_POSES");
        return !mode || strcmp(mode, "0") != 0;
    }();
    return enabled;
}

int fe10_skin_requested(void* actor) {
    const bool requested = gSkinActor == actor;
    gSkinActor = nullptr;
    return requested || (gSchedule.count && !gSkipping && mapPosesEnabled() && mapUnitIndex(actor) < unitCapacity);
}

int fe10_skin_prepare(void* actor, void* mesh, u8* dst, u32 bytes, void* palette, void* pose,
                        u8* nodes, int count, const void* root, void** matrices, u8** output) {
    using namespace fe10::pose;
    if (!actor || !mesh || !root || !nodes || !pose || !palette || !dst || count <= 0 || count > 1024 || !bytes || bytes > 4194304) return 0;
    // This double-buffered skin is consumed by the next frame, which can
    // have a different number of display deadlines at fractional rates.
    const auto plan = fe10::interpolation::schedule(gReplayHz, gFrameNo + 1);
    const size_t unit = mapUnitIndex(actor);
    const uint32_t owner = unit < unitCapacity ? mapOwner(unit) : 0;
    auto& track = (unit < unitCapacity ? gUnitSkins : gFighters)[actor];
    if (track.frame == gFrameNo) return 0;
    const bool continuous = track.frame + 1 == gFrameNo && track.owner == owner && track.mesh == mesh && track.nodes == nodes &&
                            track.world.size() == size_t(count);
    const Matrix oldRoot = track.root;
    memcpy(&track.root, root, sizeof track.root);
    for (unsigned i = 0; i < plan.count; ++i) {
        auto& sample = track.samples[i];
        sample.root = continuous && memcmp(&oldRoot, root, sizeof oldRoot)
                    ? interpolate(oldRoot, track.root, plan.quarters[i]) : track.root;
        sample.joints.clear();
        sample.pending = {};
    }
    track.frame = gFrameNo;
    track.owner = owner;
    track.nodes = nodes;
    track.mesh = mesh;
    auto before = std::move(track.world);
    track.world.resize(count);
    const auto length = count * sizeof(Matrix);
    memcpy(track.world.data(), pose, length);
    if (!continuous) return 0;
    if (!memcmp(before.data(), pose, length)) {
        for (unsigned i = 0; i < plan.count; ++i) track.samples[i].joints = track.world;
        return 0;
    }
    // The game consumes all alternate palettes immediately, before the next actor.
    static std::array<std::vector<Matrix>, Schedule::capacity> bones;
    std::vector<Joint> joints;
    if (!hierarchy(nodes, count, joints)) return 0;
    for (unsigned i = 0; i < plan.count; ++i) {
        bones[i].resize(count);
        memcpy(bones[i].data(), palette, length);
        if (!fe10::pose::palette(joints, before.data(), track.world.data(), bones[i],
                                 track.samples[i].joints, plan.quarters[i])) {
            for (auto& sample : track.samples) sample.joints.clear();
            return 0;
        }
    }
    for (unsigned i = 0; i < plan.count; ++i) {
        auto& skin = track.samples[i].pending;
        skin.base = reinterpret_cast<uintptr_t>(dst);
        skin.bytes.resize(bytes);
        output[i] = skin.bytes.data();
        matrices[i] = bones[i].data();
    }
    if (gTraceViews) fprintf(stderr, "bones: frame %d joints %d bytes %u poses %u\n",
                             gFrameNo, count, bytes, plan.count);
    return int(plan.count);
}

void fe10_battle_view(const void* view) {
    if (gBattleView || !view) return;
    float p[7];
    GXGetProjectionv(p);
    if (p[0] != 0) return;
    fe10_map_view_sample(static_cast<const float*>(view), p);
    gBattleView = true;
}

// gModelLayerDraw receives the actual instance and its computed world matrix.
// The map table embeds one actor per record. The cursor has a centre and two
// sets of four corners, each positioned independently on the terrain.
int fe10_map_actor_begin(const void* actor, const void* mesh, const void* world,
                         const void* bones, const void* nodes, int count) {
    if (!gSchedule.count || gSkipping) return 0;
    if (auto it = gFighters.find(actor); it != gFighters.end() && it->second.frame == gFrameNo - 1) {
        // The scene queue consumes the previous tick's double-buffered skin.
        auto& fighter = it->second;
        for (unsigned i = 0; i < gSchedule.count; ++i) {
            auto& pending = fighter.samples[i].pending;
            if (!pending.bytes.empty()) gSkins[i].push_back(std::move(pending));
        }
        Matrix inv;
        if (memcmp(&fighter.samples[0].root, &fighter.root, sizeof(Matrix)) && inverse(fighter.root, inv)) {
            Transforms transforms{};
            for (unsigned i = 0; i < gSchedule.count; ++i) transforms[i] = compose(fighter.samples[i].root, inv);
            tagTransform(transforms);
        }
        return 2;
    }
    // A rigid weapon is a separate model. Move the entire draw by the
    // change in its owner's socket, retaining the game's grip offset.
    if (auto it = gSockets.find(actor); it != gSockets.end() && it->second.frame == gFrameNo - 1) {
        auto& socket = it->second;
        const size_t owner = mapUnitIndex(socket.owner);
        auto& tracks = owner < unitCapacity ? gUnitSkins : gFighters;
        auto found = tracks.find(socket.owner);
        if (found != tracks.end() && found->second.frame == socket.frame &&
            (owner >= unitCapacity || found->second.owner == mapOwner(owner))) {
            const auto& f = found->second;
            const size_t j = socket.joint;
            Matrix inv;
            const auto& first = f.samples[0];
            if (j < first.joints.size() && (memcmp(&f.root, &first.root, sizeof(Matrix)) ||
                memcmp(&first.joints[j], &f.world[j], sizeof(Matrix))) && inverse(compose(f.root, f.world[j]), inv)) {
                Transforms transforms{};
                for (unsigned i = 0; i < gSchedule.count; ++i) {
                    const auto& sample = f.samples[i];
                    transforms[i] = compose(compose(sample.root, sample.joints[j]), inv);
                }
                tagTransform(transforms);
                if (gTraceViews && !socket.traced) {
                    fprintf(stderr, "socket: frame %d joint %zu\n", gFrameNo, j);
                    socket.traced = true;
                }
                return 1;
            }
        }
    }
    // Effect tasks either enqueue a 3D model (a projectile, for example)
    // or issue a 2D callback (the file menu orb). The same instance can be
    // drawn by several material passes. Sample its final transform only once.
    if (auto it = gModels.find(actor); it != gModels.end()) {
        auto& e = it->second;
        auto& t = e.motion;
        const bool first = t.frame != gFrameNo || t.mesh != mesh;
        float m[3][4];
        memcpy(m, world, sizeof(m));
        if (e.screen) {
            // The individual pieces of a phase banner animate in local
            // space. Their final draw matrices include the parent motion.
            e.hidden = m[0][3] < -500 && m[1][3] < -500;
            return 0;
        }
        t.sample(gFrameNo, actor, mesh, 0, m);
        if (first) samplePalette(e.palette, t, bones, nodes, count);
        if (!e.palette.indices.empty()) {
            gJointActor = actor;
            gJointIndices = &e.palette.indices;
        }
        if (!t.moving && !t.turning) return gJointActor == actor;
        Transforms transforms{};
        for (unsigned i = 0; i < gSchedule.count; ++i) transforms[i] = t.correction(replayPhase(i));
        tagTransform(transforms);
        if (first && gTraceViews) fprintf(stderr, "model: frame %d joints %d\n", gFrameNo, count);
        return 1;
    }
    constexpr size_t cursorStride = 0x9c;
    static fe10::map_view::Motion units[unitCapacity], cursor[9];
    const uintptr_t address = reinterpret_cast<uintptr_t>(actor);
    const size_t unitIndex = mapUnitIndex(actor);
    const uintptr_t cursorOffset = address - reinterpret_cast<uintptr_t>(lbl_80413510) - 8 - cursorStride;
    const bool unit = unitIndex < unitCapacity;
    if (!unit && (cursorOffset / cursorStride >= std::size(cursor) || cursorOffset % cursorStride)) return 0;
    const size_t index = unit ? unitIndex : cursorOffset / cursorStride;
    auto& track = unit ? units[index] : cursor[index];
    const uint32_t owner = unit ? mapOwner(index) : 0;
    float m[3][4];
    memcpy(m, world, sizeof m);
    const bool first = track.frame != gFrameNo || track.actor != actor ||
                       track.mesh != mesh || track.owner != owner;
    track.sample(gFrameNo, actor, mesh, owner, m);
    if (mapPosesEnabled()) {
        auto skin = gUnitSkins.find(actor);
        if (unit && skin != gUnitSkins.end() && skin->second.frame == gFrameNo - 1 &&
            skin->second.owner == owner && skin->second.nodes == nodes) {
            if (first && track.continuous) {
                for (unsigned i = 0; i < gSchedule.count; ++i) {
                    auto& pending = skin->second.samples[i].pending;
                    if (!pending.bytes.empty()) gSkins[i].push_back(std::move(pending));
                }
            }
        } else {
            // The centre marker and both sets of corners keep animating
            // when the cursor is stationary. Their palettes are indexed
            // independently of the unit under the cursor.
            static MapPalette palettes[unitCapacity], cursorPalettes[std::size(cursor)];
            auto& palette = unit ? palettes[index] : cursorPalettes[index];
            if (first) samplePalette(palette, track, bones, nodes, count);
            if (!palette.indices.empty()) {
                gJointActor = actor;
                gJointIndices = &palette.indices;
            }
        }
    }
    if (!track.moving && !(mapPosesEnabled() && track.turning)) return gJointActor == actor;
    const auto& d = track.offset;
    if (first && gTraceViews && track.moving) {
        fprintf(stderr, "motion: frame %d %s %zu xyz %.4f %.4f %.4f offset %.4f %.4f %.4f\n",
                gFrameNo, unit ? "unit" : "cursor", unit ? index + 1 : index,
                m[0][3], m[1][3], m[2][3], d[0], d[1], d[2]);
    }
    Transforms transforms{};
    for (unsigned i = 0; i < gSchedule.count; ++i) {
        transforms[i] = track.correction(replayPhase(i), mapPosesEnabled());
    }
    tagTransform(transforms);
    return 1;
}

int fe10_map_sprite_begin(const void* actor, const void* world) {
    if (!gSchedule.count || gSkipping) return 0;
    const size_t index = mapUnitIndex(actor);
    if (index >= unitCapacity) return 0;
    // Sprites are camera-facing. Only move their feet, never rotate or
    // crossfade the artwork when a new animation cell is selected.
    static fe10::map_view::Motion history[unitCapacity];
    float m[3][4];
    memcpy(m, world, sizeof(m));
    auto& track = history[index];
    if (!track.sample(gFrameNo, actor, actor, mapOwner(index), m)) return 0;
    Transforms transforms{};
    for (unsigned i = 0; i < gSchedule.count; ++i) transforms[i] = track.correction(replayPhase(i), false);
    tagTransform(transforms);
    return 1;
}

void fe10_map_joint(const void* actor, int id, int joint) {
    if (gJointActor != actor || !gJointIndices || id < 0 || id >= 30 || id % 3) return;
    const auto& slots = *gJointIndices;
    aurora::gfx::set_joint_slot(unsigned(id / 3), size_t(joint) < slots.size() ? slots[joint] : 0);
}

void fe10_map_actor_end(void) {
    gJointActor = nullptr;
    gJointIndices = nullptr;
    aurora::gfx::set_view_transform(0);
}

/* the scene asks for skipping too (gameplay.cpp: enemy phase at 3x and more, so the host only
   draws about 60 frames a second while the console clock runs faster); 1 = draw every frame */
static std::atomic<int> gSceneEvery{1};
extern "C" void fe10_gfx_set_scene_render_every(int n) { gSceneEvery.store(n > 1 ? n : 1, std::memory_order_relaxed); }
static unsigned long gRendered, gSkipped, gCopies, gCopiesDropped;
extern "C" bool fe10_bot_shot_pending(void);
extern "C" bool fe10_lineup_shot_pending(void);
extern "C" int fe10_gfx_skipping(void) { return gSkipping; }
extern "C" unsigned fe10_gfx_interpolation_hz(void) { return gReplayHz; }
/* On the Wii an EFB copy lands in main memory. Aurora keeps it as a GPU texture under that address
   and binds it for every later texture object there, for ever; but the game frees such buffers and
   loads other textures into them (an old piece of screen in the HP circle of a battle). So a mark is
   written where the Wii writes the pixels: once something else is there, the copy is dropped. */
static std::unordered_set<uintptr_t> gCopyDest;
static void copyMark(uintptr_t d, u32 m[4]) {
    for (u32 i = 0; i < 4; i++) m[i] = 0x45464200u ^ (u32)d ^ (i * 0x9E3779B9u);
}
static bool copyAlive(uintptr_t d) {
    u32 m[4];
    copyMark(d, m);
    return memcmp((const void*)d, m, sizeof m) == 0;
}
static void copyDropStale(uintptr_t d) {
    auto it = gCopyDest.find(d);
    if (it == gCopyDest.end() || copyAlive(d)) return;
    GXDestroyCopyTex((void*)d);
    gCopyDest.erase(it);
}
static void copyNote(uintptr_t d) {
    static unsigned n;
    if (n++ % 50 == 0)   /* old ones: frees their GPU memory */
        for (auto it = gCopyDest.begin(); it != gCopyDest.end();)
            if (*it != d && !copyAlive(*it)) {
                GXDestroyCopyTex((void*)*it);
                it = gCopyDest.erase(it);
            } else ++it;
    u32 m[4];
    copyMark(d, m);
    memcpy((void*)d, m, sizeof m);
    gCopyDest.insert(d);
}
extern "C" void fe10_GXCopyTex(void* dest, GXBool clear) {
    if (dest) copyNote((uintptr_t)dest);   /* no buffer: the paused tutorial demonstrations of 1-2 */
    gCopies++;
    if (gSkipping) gCopiesDropped++;
    GXCopyTex(dest, clear);
}
static bool shotFrame(int frame) {
    static const char* spec = getenv("FE10_SHOT");
    for (const char* p = spec; p && *p;) {
        if (atoi(p) == frame) return true;
        p = strchr(p, ',');
        if (p) p++;
    }
    return false;
}
static int renderEvery() {
#ifdef FE10_PRELAUNCH
    if (fe10::editor::host::booting()) return 8;
#endif
    int s = gSceneEvery.load(std::memory_order_relaxed);
    return s > gRenderEvery ? s : gRenderEvery;
}
/* a chapter restart takes the map down (restart.cpp): the last picture stays; at most two seconds */
static bool restartLeaving() {
    static int n;
    n = fe10_restart_leaving() ? n + 1 : 0;
    return n > 0 && n <= 120;
}
static bool renderFrame(int frame) {
    int every = renderEvery();
    return every <= 1 || frame % every == 0 || inShotRange(frame) || shotFrame(frame) || fe10_bot_shot_pending() || fe10_lineup_shot_pending();
}
static void renderSkipReport(int frames) {
    if (gRenderEvery > 1)
        fprintf(stderr, "fe10: render skip: every %d, %d frames, %lu drawn, %lu skipped, GXCopyTex %lu (%lu dropped)\n",
                gRenderEvery, frames, gRendered, gSkipped, gCopies, gCopiesDropped);
}

u32 VIGetRetraceCount(void);   /* os_rvl.cpp */
extern "C" void fe10_crash_frame(int frame);   /* crashreport.cpp */
extern "C" void fe10_vi_wait(void);   /* os_rvl.cpp */
/* FE10_TRACE_MEM=SECONDS: how full the tables are; both level off in a long run (Mac: with the footprint) */
static void traceMem() {
    static const int every = getenv("FE10_TRACE_MEM") ? atoi(getenv("FE10_TRACE_MEM")) : 0;
    static time_t next;
    if (every <= 0 || time(nullptr) < next) return;
    next = time(nullptr) + every;
    double mb = 0;
#ifdef __APPLE__
    task_vm_info_data_t v{};
    mach_msg_type_number_t n = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&v, &n) == KERN_SUCCESS) mb = v.phys_footprint / 1048576.;
#endif
    fprintf(stderr, "fe10: memory frame %d footprint %.0f MB, texture objects %zu, palettes %zu, inits %u, copies of the screen %zu\n",
            gFrameNo, mb, gTex.v.size(), gTlut.v.size(), gTexGen, gCopyDest.size());
}
void fe10_gfx_frame(void) {
    traceMem();
    traceProcs(gFrameNo);
    tracePad();
    if (!gActive) return;
    static int sFrames;
    std::unique_lock lk{gGfx};
    if (gInFrame) shots(sFrames, !gSkipping), pictures(sFrames, !gSkipping);
#ifdef FE10_PRELAUNCH
    if (gInFrame) fe10::editor::host::frame(sFrames, !gSkipping);
    fe10::campaign::host::frame();
#endif
    if (gSchedule.count) finishInterpolation(sFrames, gInFrame && !gSkipping && !fe10_restart_leaving());
    if (!gSkipping) {
        gRendered++;
        /* The frame that opens next stays open while the map is taken down (below) and is the first one
           shown after that: it must not start with the map's background colour (1-3, 1-6: one plain
           frame). Before the end of this frame, which drains the FIFO: the next one takes the colour then */
        if (gInFrame && fe10_restart_leaving()) GXSetCopyClear(GXColor{0, 0, 0, 255}, 0xFFFFFF);
        if (gInFrame) aurora_end_frame();
        gInFrame = aurora_begin_frame();
        /* Minimised on the Mac, or hidden: Aurora begins no frame and would keep every GX command until the
           window is back; one frame then drew all of them, from memory freed long ago, and overflowed its
           buffers (abort). The game waits here instead, one retrace at a time and without gGfx (the main
           thread needs it for the event that ends this); sound, timers and quitting go on. Only with a
           window: headless runs never wait. */
        while (!gInFrame && aurora_get_window()) {
            lk.unlock();
            fe10_vi_wait();
            lk.lock();
            gInFrame = aurora_begin_frame();
        }
        if (gInFrame) drawsBlockingForFast();
    } else {
        gSkipped++;   /* the Aurora frame stays open; its command processor keeps up on its own thread */
    }
    fe10_touch_frame(sFrames);
    if (gInFrame) fe10_mods_frame();
    ++sFrames;
    gFrameNo = sFrames;
    if (!gSkipping) applyInterpolation();
    gSchedule = fe10::interpolation::schedule(gReplayHz, sFrames);
    if (static bool trace = getenv("FE10_TRACE_PIPELINES") != nullptr; trace && (sFrames == 1 || sFrames % 300 == 0))
        tracePipelines(sFrames);
    fe10_crash_frame(sFrames);   /* crash reports name the frame */
    /* FE10_TRACE_RETRACE=1: frame number and VI retrace count per frame (determinism checks: in
       fast forward a slow host frame, mostly at boot, can let an extra retrace pass, which
       shifts every retrace-timed animation of the run by one; docs/port/P4_GFX.md) */
    if (static bool tr = getenv("FE10_TRACE_RETRACE"); tr) fprintf(stderr, "fe10: frame %d retrace %u\n", sFrames, VIGetRetraceCount());
    const bool leaving = restartLeaving();
    if ((renderEvery() > 1 || gSkipping || leaving) && gInFrame) {
        const bool skip = leaving || !renderFrame(sFrames);
        if (skip != gSkipping) {
            AuroraSetSkipDraws(skip);
            gSkipping = skip;
        }
        if (static int every = getenv("FE10_TRACE_FAST") ? 300 : 0; every && sFrames % every == 0) renderSkipReport(sFrames);
    }
    /* FE10_TRACE_CAM=F1,F2,...: dump the map camera (gCameraGetActive) floats at these frames */
    if (static const char* tc = getenv("FE10_TRACE_CAM"); tc) {
        for (const char* q = tc; *q;) {
            if (atoi(q) == sFrames) {
                extern void* gCameraGetActive(void);
                const float* c = (const float*)gCameraGetActive();
                fprintf(stderr, "fe10: cam f%d %p:", sFrames, (const void*)c);
                for (int i = 0; c && i < 0x160 / 4; i++) fprintf(stderr, "%s%g", i % 8 ? " " : "\n   ", c[i]);
                fprintf(stderr, "\n");
                {   /* game heaps: name, window range */
                    void** hs = (void**)dlsym(RTLD_DEFAULT, "lbl_803CD868");
                    void** ga = (void**)dlsym(RTLD_DEFAULT, "lbl_804CB5B0");
                    for (int i = 0; hs && i < 17; i++) {
                        const u8* h = (const u8*)(i < 16 ? hs[i] : (ga ? *ga : nullptr));
                        if (!h) continue;
                        uint32_t lo = (uint32_t)(uintptr_t)h, sz = *(const uint32_t*)(h + 0x1C);
                        fprintf(stderr, "fe10: heap[%d] %.12s %#x..%#x\n", i, (const char*)h + 4, lo, lo + sz);
                    }
                }
                {   /* map move-cost table and the terrain/cost around the playable area */
                    const u8* M = (const u8*)dlsym(RTLD_DEFAULT, "lbl_803EC898");
                    if (M) {
                        const u16* ct = (const u16*)(M + 0x15294);
                        fprintf(stderr, "fe10: map count %d limit %d team %d %d %d %d u3D %d u3E %d\n", M[0x26235], *(const u16*)(M + 0x26236), M[0x26238], M[0x26239], M[0x2623A], M[0x2623B], M[0x2623D], M[0x2623E]);
                        {
                            u8** UA = (u8**)dlsym(RTLD_DEFAULT, "lbl_804CB810");
                            if (UA && *UA) for (int k = 0; k < 6; k++) {
                                const u8* u = *UA + k * 0x3F0;
                                fprintf(stderr, "fe10: unit %d ec %08x xy %d,%d w110 %04x w10c %08x person %08x job %08x\n", k + 1, *(const u32*)(u + 0xEC),
                                        (s8)u[0x102], (s8)u[0x103], *(const u16*)(u + 0x110), *(const u32*)(u + 0x10C), *(const u32*)(u + 0x0), *(const u32*)(u + 0x4));
                                uint32_t jw = *(const u32*)(u + 0xF0);
                                if (jw) { const u8* j = (const u8*)(0x500000000000ull + jw); fprintf(stderr, "    job %08x name %08x f0..ff:", jw, *(const u32*)j); for (int b = 0xF0; b < 0x100; b++) fprintf(stderr, " %02x", j[b]); fprintf(stderr, " u116 %d\n", (s8)u[0x116]); }
                            }
                        }
                        fprintf(stderr, "fe10: costTbl:");
                        for (int i = 0; i < 0x30; i++) fprintf(stderr, " %d", (s16)ct[i]);
                        fprintf(stderr, "\n");
                        const u8* ter = M + 0xD + 0x1000;
                        const u16* cost = (const u16*)(M + 0x710E);
                        for (int y = 0; y < 16; y++) {
                            fprintf(stderr, "  y%2d ter:", y);
                            for (int x = 0; x < 20; x++) fprintf(stderr, " %3d", ter[x + y * 64]);
                            fprintf(stderr, " | cost:");
                            for (int x = 0; x < 20; x++) fprintf(stderr, " %5d", (s16)cost[x + y * 64]);
                            fprintf(stderr, "\n");
                        }
                    }
                }
                extern void* sceneryRootGet(void);
                const u8* mm = (const u8*)sceneryRootGet();
                if (mm) fprintf(stderr, "fe10: map %p name '%.32s' nGroup %d nMesh %d version %d xb1 %d flags %#x scale %g\n", (const void*)mm,
                                (const char*)mm + 0x8A, *(const s16*)(mm + 0x50), *(const s16*)(mm + 0x52), mm[0xAA], mm[0xB1],
                                *(const u32*)(mm + 0xB4), *(const float*)(mm + 0xD0));
            }
            const char* cm = strchr(q, ',');
            if (!cm) break;
            q = cm + 1;
        }
    }
    /* FE10_CLOSE_FRAME=N (testing): act as if the window were closed (Cmd+Q) at frame N */
    if (static const char* q = getenv("FE10_CLOSE_FRAME"); q && sFrames >= atoi(q)) gTestClose = true;
    /* FE10_QUIT_FRAME=N (testing): end the process at frame N */
    if (static const char* q = getenv("FE10_QUIT_FRAME"); q && sFrames >= atoi(q)) {
        fprintf(stderr, "fe10: FE10_QUIT_FRAME %d reached\n", sFrames);
        renderSkipReport(sFrames);
        fe10_wgpipe_report();
        fflush(NULL);
        fe10_exit_now();
    }
    if (getenv("FE10_TRACE_FRAMES") && sFrames % 60 == 0)
        fprintf(stderr, "fe10: aurora frame %d (pipe writes %lu, GXBegin %lu, arrays %lu/%lu)\n", sFrames, gPipeWrites, gBegins, gArrNew, gArrSets);
}

static void flushArrays();
/* counts draws for FE10_TRACE_FRAMES */
void fe10_GXBegin(GXPrimitive p, GXVtxFmt f, u16 n) {
    gBegins++;
    static const char* const traceBegin = getenv("FE10_TRACE_BEGIN");   /* per draw: getenv locks and scans the environment */
    if (const char* t = traceBegin; t && gFrameNo >= atoi(t)) {
        Dl_info di{};
        static unsigned long lastBytes;
        fprintf(stderr, "fe10: begin f%d prim %#x fmt %d n %u <- %s (pipe bytes since last begin %lu)\n", gFrameNo, p, f, n,
                dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?", gPipeBytes - lastBytes);
        lastBytes = gPipeBytes;
    }
    if (n > 0x4000) {   /* implausible vertex count: report the caller once */
        static int once;
        if (!once++) {
            Dl_info di{};
            fprintf(stderr, "fe10: GXBegin with %u vertices (prim %#x fmt %d) <- %s\n", n, p, f,
                    dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?");
        }
    }
    flushArrays();
    GXBegin(p, f, n);
}

/* ---- GXSetArray: Wii signature ---- */
extern "C" u32 fe10_mem_rest(const void* p);
/* the game's own heaps (rJ heapCreate: table lbl_803CD868 of 16 heaps in Wii layout, used
   blocks with a 32-byte header and |size| = header + payload, links as window offsets) */
struct GameBlk { u32 v0, v4, prev, next; s32 size; u32 heap; u8 p18[8]; };
struct GameHeap { u32 magic; char name[12]; u32 below, used, free_, size; };
static u32 gameHeapRest(const void* p_) {
    static GameHeap** heaps = (GameHeap**)dlsym(RTLD_DEFAULT, "lbl_803CD868");
    if (!heaps) return 0;
    const uintptr_t p = (uintptr_t)p_;
    for (int i = 0; i < 16; i++) {
        GameHeap* h = heaps[i];
        if (!h || (uintptr_t)h < 0x500000000000ull) continue;
        const uintptr_t hs = (uintptr_t)h, he = hs + h->size + 0x40;
        if (p < hs || p >= he) continue;
        int guard = 1 << 16;
        for (u32 o = h->used; o && guard--;) {
            const GameBlk* blk = (const GameBlk*)(0x500000000000ull + (uintptr_t)o);
            const uintptr_t bs = (uintptr_t)blk;
            const u32 n = (u32)(blk->size < 0 ? -blk->size : blk->size);
            if (p >= bs + 0x20 && p < bs + n) return (u32)(bs + n - p);
            o = blk->next;
        }
    }
    return 0;
}
/* Arrays the CPU fills every frame, with their exact extent (fe10_gx_array_extent): the
   envelope-skinned vertex buffers of the battle/cutscene models (rA gActorSkinVerticesCompute, 16 bytes per
   slot, ~66 KiB for Edward and the bandit in the prologue battle, so the 64 KiB cap below cut
   off their last vertices, the head, which then stretched across the screen). Only extents
   reported in this or the previous frame count (the memory may be reused afterwards). */
namespace {
struct Extent { u32 size; int frame; };
std::map<uintptr_t, Extent> gExtents;
std::mutex gArrMu;   /* gExtents, gBases: draws and frees come from different game threads */
}
extern "C" void fe10_gx_array_extent(const void* p, u32 size) {
    std::lock_guard lk{gArrMu};
    if (gExtents.size() > 4096) gExtents.clear();
    gExtents[(uintptr_t)p] = {size, gFrameNo};
}
static u32 extentRest(const void* p_) {
    if (gExtents.empty()) return 0;
    const uintptr_t p = (uintptr_t)p_;
    auto it = gExtents.upper_bound(p);
    if (it == gExtents.begin()) return 0;
    --it;
    if (it->second.frame < gFrameNo - 1 || p >= it->first + it->second.size) return 0;
    return (u32)(it->first + it->second.size - p);
}
static u32 gFreeSerial;   /* onMemFree: sizes cached before a free are void */
static u32 arraySize(const void* p) {
    /* Aurora uploads [p, p+size) to its 8 MiB per-frame storage buffer for every array change,
       so the size must be close to the real array: the rest of the heap block holding p (model
       files are game-heap or MEM blocks), capped at 64 KiB; 64 KiB outside the heaps.
       Cached per frame, until a block is freed. */
    constexpr u32 kCap = 0x40000;
    struct Ent { const void* p; int frame; u32 serial, size; };
    static Ent cache[512];
    Ent& e = cache[((uintptr_t)p >> 2) & 511];
    if (e.p == p && e.frame == gFrameNo && e.serial == gFreeSerial) return e.size;
    u32 r = gameHeapRest(p);
    if (r == 0) r = fe10_mem_rest(p);
    const u32 sz = (r == 0 || r > kCap) ? kCap : r;
    e = {p, gFrameNo, gFreeSerial, sz};
    return sz;
}
/* GXSetArray is deferred to the next draw (GXBegin / GXCallDisplayList): by then every array
   of the mesh is known, and an array cannot reach into the next one, so its size is also
   bounded by the closest other array base seen so far (at least one stride above it:
   interleaved arrays share a stride-sized record).
   Only bases set in this or the previous frame count: memory of a freed model (an earlier
   map, the prologue map before the tutorial map tutorial01) is reused by the next one, and
   its stale bases would cut the new arrays short (vertices past the cut read as zero). */
namespace {
struct PendArr { const void* data; u8 stride; bool dirty; };
PendArr gPend[GX_VA_MAX_ATTR];
bool gPendAny;
std::map<uintptr_t, int> gBases;   /* array base -> last frame it was set */
}
/* Before a block is freed (os_mem.c, heapover.cpp). The game frees models in the middle of a frame,
   for example when a unit leaves the map or changes its model, and a new model often gets the same
   memory at once. Two things then stretched meshes across the screen for a frame:
   * Aurora reads vertex arrays, matrices and textures on its own thread, a little after the game
     issued the draw. On a busy CPU it read the block after it had been cleared or filled again.
     So the free waits for the draws issued before it.
   * The array bases of the old model (this or the previous frame) cut the arrays of the new one
     short (flushArrays). So they are forgotten here. */
static void onMemFree(const void* p, u32 size) {
    AuroraGXWaitDraws();
    std::lock_guard lk{gArrMu};
    gFreeSerial++;
    if (!p) {   /* a whole heap */
        gBases.clear();
        gExtents.clear();
        return;
    }
    const uintptr_t lo = (uintptr_t)p;
    gBases.erase(gBases.lower_bound(lo), gBases.lower_bound(lo + size));
    gExtents.erase(gExtents.lower_bound(lo), gExtents.lower_bound(lo + size));
}
static void flushArrays() {
    if (!gPendAny) return;
    gPendAny = false;
    for (int i = 0; i < GX_VA_MAX_ATTR; i++) {
        PendArr& a = gPend[i];
        if (!a.dirty) continue;
        a.dirty = false;
        u32 size = 0;
        if (a.data) {
            std::lock_guard lk{gArrMu};
            const u32 exact = extentRest(a.data);   /* known extent: no guess, no neighbour bound */
            size = exact ? exact : arraySize(a.data);
            const uintptr_t p = (uintptr_t)a.data;
            auto it = gBases.lower_bound(p + (a.stride ? a.stride : 1));
            while (it != gBases.end() && it->second < gFrameNo - 1) it = gBases.erase(it);   /* stale */
            static const bool nb = getenv("FE10_ARRAY_NOBOUND") != nullptr;   /* testing: heap-block bound only */
            if (!nb && !exact && it != gBases.end() && it->first - p < size) size = (u32)(it->first - p);
        }
        static const char* const traceArr = getenv("FE10_TRACE_ARR");
        if (const char* ta = traceArr; ta && gFrameNo >= atoi(ta))
            fprintf(stderr, "fe10: arr %d %p stride %d size %u\n", i, a.data, a.stride, size);
        GXSetArray((GXAttr)i, a.data, size, a.stride, false);
    }
}
void fe10_GXSetArray(GXAttr attr, const void* data, u8 stride) {
    gArrSets++;
    if ((unsigned)attr >= GX_VA_MAX_ATTR) return;
    PendArr& a = gPend[attr];
    if (a.data != data || a.stride != stride) gArrNew++;
    a = {data, stride, true};
    gPendAny = true;
    if (data) {
        std::lock_guard lk{gArrMu};
        if (gBases.size() > 200000) gBases.clear();
        gBases[(uintptr_t)data] = gFrameNo;
    }
}
/* GXInitFogAdjTable is not in Aurora (it was an inert stub, so GXSetFogRangeAdj got the
   caller's uninitialised stack table: the battle fog (rA gFogApply, range adjustment on)
   then covered the whole background in fog colour). SDK algorithm (lib/ogws GXPixel.c). */
void fe10_GXInitFogAdjTable(GXFogAdjTable* table, u16 width, const f32 proj[4][4]) {
    f32 nearZ, sideX;
    if (proj[3][3] == 0.0f) {
        nearZ = proj[2][3] / (proj[2][2] - 1.0f);
        sideX = nearZ / proj[0][0];
    } else {
        sideX = 1.0f / proj[0][0];
        nearZ = 1.7320508f * sideX;
    }
    const f32 iw = 2.0f / width;
    for (u32 i = 0; i < 10; i++) {
        f32 xi = (f32)((i + 1) * 32) * iw * sideX;
        f32 r = sqrtf(1.0f + (xi * xi) / (nearZ * nearZ));
        table->r[i] = (u16)((u32)(r * 256.0f) & 0xFFF);
    }
}
void fe10_GXCallDisplayList(const void* list, u32 nbytes) {
    static const char* const traceDl = getenv("FE10_TRACE_DL");
    if (const char* t = traceDl; t && (atoi(t) < 0 ? gFrameNo >= -atoi(t) : nbytes == (u32)atoi(t))) {
        Dl_info di{};
        fprintf(stderr, "fe10: DL %p size %u pos %p <- %s\n", list, nbytes, gPend[9].data,
                dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?");
    }
    flushArrays();
    GXCallDisplayList(list, nbytes);
}

/* ---- texture objects ---- */
void fe10_GXInitTexObj(void* o, const void* data, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode ws, GXTexWrapMode wt,
                       GXBool mip) {
    /* depth formats (EFB depth copies, battle scene): Aurora has no converter for them; the
       same texel sizes as I8 / IA8 / RGBA8 (the copy itself is not emulated) */
    switch ((int)fmt) {
    case 0x11: fmt = GX_TF_I8; break;      /* GX_TF_Z8 */
    case 0x13: fmt = GX_TF_IA8; break;     /* GX_TF_Z16 */
    case 0x16: fmt = GX_TF_RGBA8; break;   /* GX_TF_Z24X8 */
    default: break;
    }
    if ((uintptr_t)data >> 32 == 0xFFFFFFFFu) data = (const void*)(uintptr_t)(uint32_t)(uintptr_t)data;   /* through an s32: every texel read would fault and be emulated */
    if ((uintptr_t)data >= 0x80000000u && (uintptr_t)data < 0x100000000ull) {
        /* a Wii address passed as a pointer (32-bit slot read as an integer): map it, report the caller once */
        static int once;
        if (!once++) {
            Dl_info di{};
            fprintf(stderr, "fe10: GXInitTexObj with a Wii address %p <- %s\n", data,
                    dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?");
        }
        data = (const void*)(fe10_win + (uintptr_t)data);
    }
    texInit(o, texKey(1, (uintptr_t)data, w, h, (int)fmt, (int)ws, (int)wt, mip),
            [&](GXTexObj* t) { GXInitTexObj(t, data, w, h, fmt, ws, wt, mip); });
}
void fe10_GXInitTexObjCI(void* o, const void* data, u16 w, u16 h, GXCITexFmt fmt, GXTexWrapMode ws,
                         GXTexWrapMode wt, GXBool mip, u32 tlutName) {
    if ((uintptr_t)data >> 32 == 0xFFFFFFFFu) data = (const void*)(fe10_win + (uint32_t)(uintptr_t)data);
    texInit(o, texKey(2, (uintptr_t)data, w, h, (int)fmt, (int)ws, (int)wt, mip, tlutName),
            [&](GXTexObj* t) { GXInitTexObjCI(t, data, w, h, fmt, ws, wt, mip, tlutName); });
}
void fe10_GXInitTexObjLOD(void* o, GXTexFilter minf, GXTexFilter magf, f32 minLod, f32 maxLod, f32 bias,
                          GXBool clamp, GXBool edge, GXAnisotropy aniso) {
    texChange(o, [&](TexRec& t) {
        GXInitTexObjLOD(&t.obj, minf, magf, minLod, maxLod, bias, clamp, edge, aniso);
        t.lod = texKey(4, bits(minLod), bits(maxLod), bits(bias), clamp, edge, (int)aniso);
        t.minf = minf + 1, t.magf = magf + 1;
    });
}
void fe10_GXInitTexObjFilter(void* o, GXTexFilter minf, GXTexFilter magf) {
    texChange(o, [&](TexRec& t) {
        GXInitTexObjFilter(&t.obj, minf, magf);
        t.minf = minf + 1, t.magf = magf + 1;
    });
}
void fe10_GXInitTexObjWrapMode(void* o, GXTexWrapMode ws, GXTexWrapMode wt) {
    texChange(o, [&](TexRec& t) {
        GXInitTexObjWrapMode(&t.obj, ws, wt);
        t.wrap = 1 + ((int)ws << 4 | (int)wt);
    });
}
void fe10_GXLoadTexObj(void* o, GXTexMapID id) {
    static const char* spec = getenv("FE10_TRACE_TEV");
    if (spec && gFrameNo == atoi(spec)) {
        Dl_info di;
        void* ra = __builtin_return_address(0);
        const GXTexObj* t = &tex(o).obj;
        fprintf(stderr, "fe10: tev f%d loadtex map %d obj %p data %p %dx%d fmt %d <- %s\n", gFrameNo, id, o, GXGetTexObjData(t),
                GXGetTexObjWidth(t), GXGetTexObjHeight(t), GXGetTexObjFmt(t), dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?");
    }
    TexRec& t = tex(o);
    texRefresh(t);
    copyDropStale((uintptr_t)GXGetTexObjData(&t.obj));
    GXLoadTexObj(&t.obj, id);
}
GXBool fe10_GXGetTexObjMipMap(const void* o) { return GXGetTexObjMipMap(&tex(o).obj); }
GXTexFmt fe10_GXGetTexObjFmt(const void* o) { return GXGetTexObjFmt(&tex(o).obj); }
u16 fe10_GXGetTexObjHeight(const void* o) { return GXGetTexObjHeight(&tex(o).obj); }
u16 fe10_GXGetTexObjWidth(const void* o) { return GXGetTexObjWidth(&tex(o).obj); }
void* fe10_GXGetTexObjData(const void* o) { return GXGetTexObjData(&tex(o).obj); }

void fe10_GXInitTlutObj(void* o, const void* data, GXTlutFmt fmt, u16 n) {
    const uint64_t key = texKey(5, (uintptr_t)data, (int)fmt, n);
    const uint32_t i = gTlut.intern(key);
    TlutRec& r = gTlut.v[i];
    GXInitTlutObj(&r.obj, data, fmt, n);
    r.data = data;
    r.n = n;
    r.fmt = fmt;
    r.flushes = flushesOver((uintptr_t)data, n * 2);
    r.serial = 0;
    *(WiiHandle*)o = {kTlutMagic, i, (uint32_t)key};
}
void fe10_GXLoadTlut(const void* o, u32 idx) {
    TlutRec* r = &tlut(o);
    const uint32_t serial = gFlushSerial.load(std::memory_order_acquire);
    if (r->data && r->serial != serial) {   /* colours rewritten in place (tinted sprites, rK sheetIconDrawColoured) */
        r->serial = serial;
        const uint32_t n = flushesOver((uintptr_t)r->data, r->n * 2);
        if (n != r->flushes) {
            r->flushes = n;
            GXInitTlutObj(&r->obj, r->data, r->fmt, r->n);
        }
    }
    GXLoadTlut(&r->obj, idx);
}
void* fe10_GXGetTlutObjData(const void* o) { return (void*)tlut(o).data; }
u16 fe10_GXGetTlutObjNumEntries(const void* o) { return tlut(o).n; }

} /* extern "C" */

extern "C" {
/* ---- input: KPAD through Aurora (SDL gamepads / keyboard). FE10_AUTOPRESS="F:MASK,..." ORs
   MASK into the buttons of channel 0 at frame F (hold + trig), for unattended tests:
   A = 0x800, B = 0x400, PLUS = 0x10, MINUS = 0x1000, 1 = 0x200, 2 = 0x100, d-pad 1/2/4/8 ---- */
s32 fe10_KPADRead(s32 chan, KPADStatus* samples, s32 count) {
    s32 n = KPADRead(chan, samples, count);
    /* no Home button in the port: Aurora's own mapping ([input] layer = off) or a real remote could send it */
    for (s32 i = 0; i < n && i < count; i++) {
        samples[i].hold &= ~0x8000u;
        samples[i].trig &= ~0x8000u;
        samples[i].release &= ~0x8000u;
    }
    /* fast forward (FE10_FAST / turbo Max): Aurora samples the remote in real time (~200 Hz,
       3-4 samples per frame at normal speed), so at several hundred frames per second many
       reads come back empty; the game then rebuilds its pad object (another subclass) and
       sees a held button as a fresh press every frame. While fast forward is on every read
       returns exactly one sample per frame: the newest one with the edges of all, or the last
       one again (no edges) when nothing new arrived. */
    if (fe10_os_fast() && chan >= 0 && chan < 4 && count > 0) {
        static KPADStatus last[4];
        static bool have[4];
        if (n > 0) {
            for (s32 i = 1; i < n; i++) {
                samples[0].trig |= samples[i].trig;
                samples[0].release |= samples[i].release;
            }
            last[chan] = samples[0];
            have[chan] = true;
            n = 1;
        } else if (n == 0 && have[chan]) {
            samples[0] = last[chan];
            samples[0].trig = samples[0].release = 0;
            n = 1;
        }
    }
    /* the port input layer (input.cpp) replaces Aurora's button mapping: Aurora's defaults
       treat the remote as upright (arrow keys rotated for FE10's sideways remote) */
    if (fe10_input_layer())
        for (s32 i = 0; i < n; i++) samples[i].hold = samples[i].trig = samples[i].release = 0;
    if (getenv("FE10_TRACE_PAD")) {
        static void* seen[16];
        void* ra = __builtin_return_address(0);
        bool f = false;
        for (void* x : seen) f |= x == ra;
        if (!f) {
            for (auto& x : seen) if (!x) { x = ra; break; }
            Dl_info di;
            if (dladdr(ra, &di) && di.dli_sname) fprintf(stderr, "fe10: KPADRead caller %s chan %d buf %p\n", di.dli_sname, chan, (void*)samples);
        }
    }
    /* FE10_AUTOPRESS="F:MASK[:N],...": from frame F on, MASK is held for the next N reads of
       channel 0 (default 60; each entry once) */
    static const char* spec = getenv("FE10_AUTOPRESS");
    static int done[512];
    static int left[512];
    static int trigd[512];
    if (spec && chan == 0 && count > 0) {
        int idx = 0;
        for (const char* p = spec; *p && idx < 512; idx++) {
            int f = atoi(p);
            const char* c = strchr(p, ':');
            if (!c) break;
            char* e = nullptr;
            u32 mask = (u32)strtoul(c + 1, &e, 0);
            int hold = (e && *e == ':') ? atoi(e + 1) : 60;   /* optional ":N" reads held */
            if (!done[idx] && gFrameNo >= f) {
                done[idx] = 1;
                left[idx] = hold;
                fprintf(stderr, "fe10: autopress %#x from frame %d\n", mask, gFrameNo);
            }
            if (left[idx] > 0) {
                left[idx]--;
                if (n <= 0) {
                    memset(samples, 0, sizeof(KPADStatus));
                    n = 1;
                }
                samples[0].hold |= mask;
                if (!trigd[idx]) { trigd[idx] = 1; samples[0].trig |= mask; }
                if (getenv("FE10_TRACE_PAD")) fprintf(stderr, "fe10: injected into %p -> %#x (frame %d)\n", (void*)samples, *(u32*)samples, gFrameNo);
            }
            const char* nx = strchr(c, ',');
            if (!nx) break;
            p = nx + 1;
        }
    }
    /* FE10_BOT closed-loop test driver (bot.cpp) */
    if (chan == 0 && count > 0) {
        u32 t = 0;
        u32 m = fe10_bot_buttons(gFrameNo, &t), lt = 0;
        m |= fe10_leave_buttons(&lt);
        t |= lt;
        if (m) {
            if (n <= 0) {
                memset(samples, 0, sizeof(KPADStatus));
                n = 1;
            }
            samples[0].hold |= m;
            samples[0].trig |= t;
        }
    }
    /* port input sources (touch overlay, fe10/input.h): ORed into channel 0 */
    if (chan == 0 && count > 0) {
        static u32 sPrev;
        u32 m = fe10_input_port_buttons();
#ifdef FE10_PRELAUNCH
        if (fe10::editor::host::active()) {
            // A headless window has no physical pad. Supply exactly one
            // sample even on release so each editor tap has a single edge.
            n = 1;
            memset(samples, 0, sizeof(KPADStatus));
            m = fe10::editor::host::buttons(gFrameNo);
        }
#endif
        short cx, cy;
        int cm;
        if ((m || sPrev || fe10_input_camera(&cx, &cy, &cm)) && n <= 0) {   /* the pad reader runs only on a sample */
            memset(samples, 0, sizeof(KPADStatus));
            n = 1;
        }
        for (s32 i = 0; i < n; i++) {
            samples[i].hold |= m;
            samples[i].trig |= m & ~sPrev;
            samples[i].release |= sPrev & ~m;
        }
        sPrev = m;
    }
    if (getenv("FE10_TRACE_PAD") && chan == 0) {
        static s32 ln = -99;
        static u32 lh = ~0u;
        u32 h = n > 0 ? samples[0].hold : 0;
        if (n != ln || h != lh) {
            ln = n;
            lh = h;
            fprintf(stderr, "fe10: KPADRead(0) frame %d -> %d, hold %#x dev %d err %d fmt %d\n", gFrameNo, n, h,
                    n > 0 ? samples[0].dev_type : -1, n > 0 ? samples[0].wpad_err : 0, n > 0 ? samples[0].data_format : -1);
        }
    }
    return n;
}
}

extern "C" {
/* PADRead: Aurora's PADStatus has a host-only `extButton` (16 bytes); the game passes the Wii
   array of four 12-byte records (rJ inputPadUpdate: status[4] right before the KPAD buffers, which
   the wider records overwrote). Read into host records and copy the Wii part. */
u32 fe10_PADRead(void* wii) {
    static_assert(offsetof(PADStatus, err) == 10, "PADStatus Wii part");
    PADStatus st[4];
    u32 r = PADRead(st);
    /* with the port input layer on, controllers reach the game only as the Wii Remote
       (input.cpp); Aurora would also present each one as a GameCube pad */
    if (fe10_input_layer())
        for (int i = 0; i < 4; i++) {
            memset(&st[i], 0, sizeof st[i]);
            st[i].err = PAD_ERR_NO_CONTROLLER;
        }
    for (int i = 0; i < 4; i++) memcpy((u8*)wii + 12 * i, &st[i], 12);
    return r;
}

/* FE10_AUTOPRESS also reports a Wii Remote on channel 0 (core, connected), so that the game
   reads the injected buttons when no controller is attached */
s32 fe10_WPADProbe(s32 chan, u32* type) {
    s32 r = WPADProbe(chan, type);
    bool remote = getenv("FE10_AUTOPRESS") || fe10_bot_active() || fe10_input_virtual_remote();
#ifdef FE10_PRELAUNCH
    remote |= fe10::editor::host::active();
#endif
    if (remote && chan == 0 && r != 0) {
        if (type) *type = 0;
        r = 0;
    }
    return r;
}
}

/* ---- TPL palettes (SDK TPLBind / TPLGet / TPLGetGXTexObjFromPalette) ----
   The .tpl file arrives big-endian with file offsets. TPLBind turns it into the Wii-layout
   structures with native fields and 32-bit window addresses (the game reads them through
   FE10_P32 views): palette {version, count, descriptors}, descriptor {texture header, CLUT
   header}, texture header (0x24: u16 height, u16 width, format, data, wrapS, wrapT, minFilter,
   magFilter, f32 LOD bias, u8 edgeLOD, minLOD, maxLOD, unpacked), CLUT header (0xC: u16 count,
   u8 unpacked, pad, format, data). Pixel data stays big-endian for GX. */
namespace {
uint32_t be32p(const u8* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
void nat32(u8* p) { uint32_t v = be32p(p); memcpy(p, &v, 4); }
void nat16(u8* p) { uint16_t v = (uint16_t)(p[0] << 8 | p[1]); memcpy(p, &v, 2); }
u8* win(uint32_t a) { return a ? (u8*)(fe10_win + a) : nullptr; }
uint32_t wiiOf(const void* p) { return (uint32_t)((uintptr_t)p - fe10_win); }
}
extern "C" {
extern uintptr_t fe10_win;
void fe10_TPLBind(void* pal) {
    u8* h = (u8*)pal;
    if (!h || be32p(h) != 0x0020AF30) return;   /* bound already (native now) */
    uint32_t base = wiiOf(h);
    uint32_t n = be32p(h + 4), descs = be32p(h + 8);
    nat32(h);
    nat32(h + 4);
    uint32_t dw = descs + base;
    memcpy(h + 8, &dw, 4);
    for (uint32_t i = 0; i < n; i++) {
        u8* d = h + descs + 8 * i;
        uint32_t tex = be32p(d), clut = be32p(d + 4);
        uint32_t tw = tex ? tex + base : 0, cw = clut ? clut + base : 0;
        memcpy(d, &tw, 4);
        memcpy(d + 4, &cw, 4);
        if (tex && be32p(h + tex + 8) < 0x01000000) {   /* data still a file offset: not converted */
            u8* t = h + tex;
            nat16(t);
            nat16(t + 2);
            for (int o = 4; o < 0x20; o += 4) nat32(t + o);
            uint32_t a = *(uint32_t*)(t + 8) + base;
            memcpy(t + 8, &a, 4);
        }
        if (clut && be32p(h + clut + 8) < 0x01000000) {
            u8* c = h + clut;
            nat16(c);
            nat32(c + 4);
            nat32(c + 8);
            uint32_t a = *(uint32_t*)(c + 8) + base;
            memcpy(c + 8, &a, 4);
        }
    }
}
void* fe10_TPLGet(void* pal, u32 id) {
    u8* h = (u8*)pal;
    uint32_t n = *(uint32_t*)(h + 4);
    if (n) id %= n;
    return win(*(uint32_t*)(h + 8)) + 8 * id;
}
void fe10_TPLGetGXTexObjFromPalette(void* pal, void* obj, u32 id) {
    u8* d = (u8*)fe10_TPLGet(pal, id);
    u8* t = win(*(uint32_t*)d);
    if (!t) return;
    uint16_t hgt = *(uint16_t*)t, wid = *(uint16_t*)(t + 2);
    uint32_t* w = (uint32_t*)t;
    float bias;
    memcpy(&bias, t + 0x1C, 4);
    u8 edge = t[0x20], minL = t[0x21], maxL = t[0x22];
    fe10_GXInitTexObj(obj, win(w[2]), wid, hgt, (GXTexFmt)w[1], (GXTexWrapMode)w[3], (GXTexWrapMode)w[4],
                      maxL > minL);
    fe10_GXInitTexObjLOD(obj, (GXTexFilter)w[5], (GXTexFilter)w[6], (float)minL, (float)maxL, bias, GX_FALSE,
                         edge ? GX_TRUE : GX_FALSE, GX_ANISO_1);
}
}

extern "C" {
/* FE10_TRACE_TEXGEN=F0-F1: texture coordinate generation calls in that frame range (debugging) */
void fe10_GXSetTexCoordGen2(GXTexCoordID dst, GXTexGenType func, GXTexGenSrc src, u32 mtx, GXBool norm, u32 pt) {
    static const char* spec = getenv("FE10_TRACE_TEXGEN");
    if (spec) {
        int a = atoi(spec), b = strchr(spec, '-') ? atoi(strchr(spec, '-') + 1) : a;
        if (gFrameNo >= a && gFrameNo <= b) {
            Dl_info di;
            void* ra = __builtin_return_address(0);
            fprintf(stderr, "fe10: texgen f%d coord %d func %d src %d mtx %#x <- %s\n", gFrameNo, dst, func, src, mtx,
                    dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?");
        }
    }
    GXSetTexCoordGen2(dst, func, src, mtx, norm, pt);
}
}

/* FE10_TRACE_TEV=F0-F1: TEV setup calls in that frame range with their callers (debugging) */
namespace {
bool tevTrace() {
    static const char* spec = getenv("FE10_TRACE_TEV");
    if (!spec) return false;
    int a = atoi(spec), b = strchr(spec, '-') ? atoi(strchr(spec, '-') + 1) : a;
    return gFrameNo >= a && gFrameNo <= b;
}
const char* who(void* ra) {
    Dl_info di;
    return dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?";
}
}
#define TEV_TRACE(fmt, ...) \
    if (tevTrace()) fprintf(stderr, "fe10: tev f%d " fmt " <- %s\n", gFrameNo, __VA_ARGS__, who(__builtin_return_address(0)))
extern "C" {
void fe10_GXSetTevColorIn(GXTevStageID s, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d) {
    TEV_TRACE("colorIn %d %d %d %d %d", s, a, b, c, d);
    GXSetTevColorIn(s, a, b, c, d);
}
void fe10_GXSetTevAlphaIn(GXTevStageID s, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d) {
    TEV_TRACE("alphaIn %d %d %d %d %d", s, a, b, c, d);
    GXSetTevAlphaIn(s, a, b, c, d);
}
void fe10_GXSetTevOp(GXTevStageID s, GXTevMode m) {
    TEV_TRACE("op %d %d", s, m);
    GXSetTevOp(s, m);
}
void fe10_GXSetTevOrder(GXTevStageID s, GXTexCoordID c, GXTexMapID m, GXChannelID ch) {
    TEV_TRACE("order %d coord %d map %d chan %d", s, c, m, ch);
    GXSetTevOrder(s, c, m, ch);
}
void fe10_GXSetNumTevStages(u8 n) {
    TEV_TRACE("stages %d", n);
    GXSetNumTevStages(n);
}
void fe10_GXSetTevSwapMode(GXTevStageID s, GXTevSwapSel r, GXTevSwapSel t) {
    TEV_TRACE("swap %d ras %d tex %d", s, r, t);
    GXSetTevSwapMode(s, r, t);
}
}

/* FE10_TRACE_VM=1: every native call of the event script VM (rR scriptVmCallNative): function and
   arguments; an argument that is a Wii address of a string is shown as the string */
extern "C" void fe10_trace_vm(void* f, int argc, const int* a) {
    static int on = getenv("FE10_TRACE_VM") ? 1 : 0;
    if (!on) return;
    Dl_info di;
    const char* nm = dladdr(f, &di) && di.dli_sname ? di.dli_sname : "?";
    fprintf(stderr, "fe10: VM frame %d %s(", gFrameNo, nm);
    for (int i = 0; i < argc; i++) {
        uint32_t v = (uint32_t)a[i];
        if (v >= 0x80000000u && v < 0x81800000u) {
            const char* sp = (const char*)fe10_p32(v);
            int ok = 1;
            for (int k = 0; k < 24 && sp[k]; k++) if ((unsigned char)sp[k] < 0x20 || (unsigned char)sp[k] > 0x7E) { ok = 0; break; }
            if (ok && sp[0]) { fprintf(stderr, "%s\"%.40s\"", i ? ", " : "", sp); continue; }
        }
        fprintf(stderr, "%s%#x", i ? ", " : "", v);
    }
    fprintf(stderr, ")\n");
}

/* nodeOpCallOnce (proc script opcode "call") found a NULL function word: name the script */
extern "C" void fe10_proc_null_call(const void* p, const void* script, const void* cur) {
    Dl_info di{};
    const char* sn = dladdr(script, &di) && di.dli_sname ? di.dli_sname : "?";
    fprintf(stderr, "fe10: proc %p script %p (%s+%#lx) calls NULL at +%#lx\n", p, script, sn,
            di.dli_saddr ? (unsigned long)((const char*)script - (const char*)di.dli_saddr) : 0UL,
            (unsigned long)((const char*)cur - (const char*)script));
}

/* heapAllocFileCacheMode (heap alloc by current heap index) got an index or heap outside the table */
extern "C" void fe10_report_heap(int i, void* h, int size, void* ra) {
    Dl_info di{};
    fprintf(stderr, "fe10: heap alloc: current heap %d -> %p, size %#x, caller %s+%#lx\n", i, h, size,
            dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?", di.dli_saddr ? (unsigned long)((char*)ra - (char*)di.dli_saddr) : 0UL);
    static void** heaps = (void**)dlsym(RTLD_DEFAULT, "lbl_803CD868");
    if (heaps)
        for (int k = 0; k < 18; k++) fprintf(stderr, "  heap[%d] = %p\n", k, heaps[k]);
}

/* openingLogoStart: show the Wii Remote notice pages at boot (off in the port) */
extern "C" int fe10_strap_screen(void) {
    const char* e = getenv("FE10_STRAP_SCREEN");
    return e && atoi(e) != 0;
}

/* FE10_TRACE_ALLOC=ADDR (Wii address of a game-heap block header): print the call stack of
   the allocation that returns it (heap-overrun hunting) */
#ifndef _WIN32
#include <execinfo.h>
#endif
extern "C" int fe10_hc_level;
extern "C" void fe10_heapcheck(int frame);
extern "C" void fe10_trace_alloc(void* blk, int n) {
    if (fe10_hc_level >= 3) fe10_heapcheck(-6);   /* FE10_HEAPCHECK=3: after every game-heap allocation */
    static uint32_t want = getenv("FE10_TRACE_ALLOC") ? (uint32_t)strtoul(getenv("FE10_TRACE_ALLOC"), nullptr, 0) : 0;
    if (!want) return;
    const uint32_t a = (uint32_t)(uintptr_t)blk;
    const bool hit = want < 0x10000 ? (uint32_t)n >= want && (uint32_t)n < want + 0x100 : want >= a && want < a + (uint32_t)n + 0x40;
    if (!hit) return;
    fprintf(stderr, "fe10: alloc %#x size %#x at frame %d:\n", a, n, gFrameNo);
    void* bt[24];
#ifdef _WIN32
    USHORT k = CaptureStackBackTrace(0, 24, bt, nullptr);
    for (USHORT fi = 0; fi < k; fi++) fprintf(stderr, "  #%u %p\n", (unsigned)fi, bt[fi]);
#else
    int k = backtrace(bt, 24);
    backtrace_symbols_fd(bt, k, 2);
#endif
}

/* FE10_WATCH=ADDR (window offset): report the first process function after which the 8-byte
   word there holds a host pointer (upper half = window base) */
extern "C" int fe10_watch_on = getenv("FE10_WATCH") ? 1 : 0;
extern "C" void fe10_watch_check(const void* script, const void* fn) {
    static uint32_t a = (uint32_t)strtoul(getenv("FE10_WATCH"), nullptr, 0);
    const uint64_t v = *(const uint64_t*)(0x500000000000ull + a);
    if ((v >> 32) != 0x5000) return;
    Dl_info d1{}, d2{};
    fprintf(stderr, "fe10: WATCH %#x = %#llx after %s (script %s) frame %d\n", a, (unsigned long long)v,
            dladdr(fn, &d1) && d1.dli_sname ? d1.dli_sname : "?", dladdr(script, &d2) && d2.dli_sname ? d2.dli_sname : "?", gFrameNo);
    fe10_watch_on = 0;
}

/* FE10_TRACE_VAT=F: log GXSetVtxAttrFmt calls of frame F (shim; same ABI) */
extern "C" void fe10_GXSetVtxAttrFmt(GXVtxFmt f, GXAttr a, GXCompCnt c, GXCompType t, u8 frac) {
    static const char* spec = getenv("FE10_TRACE_VAT");
    if (spec && gFrameNo == atoi(spec)) {
        Dl_info di{};
        fprintf(stderr, "fe10: vat f%d fmt %d attr %d cnt %d type %d frac %d <- %s\n", gFrameNo, f, a, c, t, frac,
                dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?");
    }
    GXSetVtxAttrFmt(f, a, c, t, frac);
}

/* FE10_TRACE_TEXMTX=F: log GXLoadTexMtxImm of frame F */
extern "C" void fe10_GXLoadTexMtxImm(const void* m, u32 id, GXTexMtxType t) {
    static const char* spec = getenv("FE10_TRACE_TEXMTX");
    if (spec && gFrameNo == atoi(spec)) {
        const float* f = (const float*)m;
        Dl_info di{};
        fprintf(stderr, "fe10: texmtx f%d id %u type %d [%g %g %g %g | %g %g %g %g] <- %s\n", gFrameNo, id, t, f[0], f[1], f[2], f[3], f[4],
                f[5], f[6], f[7], dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?");
    }
    GXLoadTexMtxImm((const f32(*)[4])m, id, t);
}
extern "C" void fe10_GXSetVtxAttrFmtv(GXVtxFmt f, const GXVtxAttrFmtList* l) {
    static const char* spec = getenv("FE10_TRACE_VAT");
    if (spec && gFrameNo == atoi(spec)) {
        Dl_info di{};
        const char* who = dladdr(__builtin_return_address(0), &di) && di.dli_sname ? di.dli_sname : "?";
        for (const GXVtxAttrFmtList* p = l; p && p->attr != GX_VA_NULL; p++)
            fprintf(stderr, "fe10: vatv f%d fmt %d attr %d cnt %d type %d frac %d <- %s\n", gFrameNo, f, p->attr, p->cnt, p->type, p->frac, who);
    }
    GXSetVtxAttrFmtv(f, l);
}

/* diagnostics: dump a process (Wii layout) */
extern "C" void fe10_report_proc(const char* what, const void* p) {
    const uint8_t* q = (const uint8_t*)p;
    Dl_info di{};
    uint32_t script = *(const uint32_t*)q;
    const void* sp = (const void*)(0x500000000000ull + script);
    fprintf(stderr, "fe10: %s: proc %p script %#x (%s)\n", what, p, script, dladdr(sp, &di) && di.dli_sname ? di.dli_sname : "?");
    for (int i = 0; i < 0x70; i += 16) {
        fprintf(stderr, "   +%02x:", i);
        for (int j = 0; j < 16; j += 4) fprintf(stderr, " %08x", *(const uint32_t*)(q + i + j));
        fprintf(stderr, "\n");
    }
}
extern "C" void fe10_report_msg(const char* name, const void* p) {
    Dl_info di{};
    void* ra = __builtin_return_address(1);
    fprintf(stderr, "fe10: message '%s' -> %p (caller %s)\n", name, p, dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?");
}

/* MenuDef::v44 returned a small integer instead of an item: name the menu (Wii address) */
struct fe10_data_ent2 { unsigned wii, win, size; };
extern "C" const fe10_data_ent2 fe10_data_table[];
extern "C" const unsigned fe10_data_count;
extern "C" void fe10_report_menu(const void* def, int i, uintptr_t r) {
    uint32_t w = (uint32_t)((uintptr_t)def - 0x500000000000ull);
    unsigned wii = 0;
    for (unsigned k = 0; k < fe10_data_count; k++)
        if (w >= fe10_data_table[k].win && w < fe10_data_table[k].win + fe10_data_table[k].size) wii = fe10_data_table[k].wii + (w - fe10_data_table[k].win);
    fprintf(stderr, "fe10: menu %p (Wii %#x) item %d -> %#lx\n", def, wii, i, (unsigned long)r);
    { const uint32_t* d = (const uint32_t*)def; fprintf(stderr, "fe10: menu def words %08x %08x %08x\n", d[0], d[1], d[2]);
      if (d[0] >= 0x80000000u && d[0] < 0x81800000u) { const uint32_t* vt = (const uint32_t*)fe10_p32(d[0]); fprintf(stderr, "fe10: menu vt +0x44 %08x +0x40 %08x +0x48 %08x\n", vt[0x44/4], vt[0x40/4], vt[0x48/4]); } }
}
extern "C" void fe10_trace_fill(int x, int y, int lim, void* ra) {
    static const bool on = getenv("FE10_TRACE_FILL") != nullptr;
    if (!on) return;
    Dl_info di{};
    fprintf(stderr, "fe10: fill f%d at %d,%d limit %d <- %s\n", gFrameNo, x, y, lim, dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?");
}

/* ---- eye and mouth sprites of portraits with MSAA (docs/port/P4_GFX.md "Dark lines across portraits") ----
   A portrait has see-through holes and the sprites are drawn exactly over them. With MSAA a sprite covers a pixel at
   its edge only in part, but the portrait's texture is read once, at the pixel's centre: there the hole, so the
   background showed as a thin line. The edges of these sprites go to the pixel edges, the UVs along with them, so that
   they cover exactly the pixels whose centre is inside, as without MSAA. */
namespace aurora::vi {
Vec2<uint32_t> configured_fb_size() noexcept;
}
/* the 2D command made last (rJ fn_8007DEE4.cpp CUR()) is such a sprite: free byte +6 of the command */
extern "C" uint8_t* lbl_804CB5C0;
extern "C" void fe10_prim_over_hole(void) {
    const uint8_t* node = (const uint8_t*)fe10_p32(*(const uint32_t*)(lbl_804CB5C0 + 0xC));
    ((uint8_t*)fe10_p32(*(const uint32_t*)(node + 4)))[6] = 1;
}
static const float* gPrimMtx;   /* 3x4 position matrix of the 2D node being drawn */
extern "C" void fe10_prim_mtx(const float* m) { gPrimMtx = m; }
/* one axis: positions q[0] and q[4], their UVs q[2] and q[6]; pixel = k * position + c */
static void snapAxis(float* q, float k, float c) {
    const float p0 = q[0], p1 = q[4], u0 = q[2], u1 = q[6];
    if (k == 0.f || p0 == p1) return;
    const float n0 = (std::ceil(k * p0 + c - 0.5f) - c) / k, n1 = (std::ceil(k * p1 + c - 0.5f) - c) / k;
    if (std::fabs(k * (n1 - n0)) < 0.5f) return;   /* thinner than a pixel */
    const float du = (u1 - u0) / (p1 - p0);
    q[0] = n0, q[4] = n1;
    q[2] = u0 + (n0 - p0) * du, q[6] = u1 + (n1 - p1) * du;
}
/* q: x0 y0 u0 v0 x1 y1 u1 v1 */
extern "C" void fe10_prim_snap(float* q) {
    if (!gActive || !gPrimMtx || fe10_mods_msaa() <= 1) return;
    const float* m = gPrimMtx;
    float p[7], vp[6];
    GXGetProjectionv(p);
    GXGetViewportv(vp);
    if (p[0] == 0.f || m[1] != 0.f || m[4] != 0.f) return;   /* perspective or rotated */
    const AuroraWindowSize ws = aurora_get_window_size();
    const auto fb = aurora::vi::configured_fb_size();
    if (!fb.x || !fb.y) return;
    const float sx = (float)ws.fb_width / fb.x, sy = (float)ws.fb_height / fb.y;
    const float hx = vp[2] / 2 * sx, hy = -vp[3] / 2 * sy;
    snapAxis(q, hx * p[1] * m[0], hx * (p[1] * m[3] + p[2] + 1.f) + vp[0] * sx);
    snapAxis(q + 1, hy * p[3] * m[5], hy * (p[3] * m[7] + p[4] - 1.f) + vp[1] * sy);
}

/* The dark line that the game draws around the characters (rR textureRectBlurDraw) marks where two readings of the
   picture's alpha, half a console pixel apart, differ, so it grew wide and jagged with the resolution. The factors make the
   distance half a pixel of the real frame buffer: the line is about one pixel wide at every resolution. */
extern "C" void fe10_outline_step(float* sx, float* sy) {
    *sx = *sy = 1.f;
    const AuroraWindowSize ws = aurora_get_window_size();
    const auto fb = aurora::vi::configured_fb_size();
    if (!fb.x || !fb.y || !ws.fb_width || !ws.fb_height) return;
    *sx = std::min(1.f, (float)fb.x / ws.fb_width);
    *sy = std::min(1.f, (float)fb.y / ws.fb_height);
}

/* Depth under the sun, for its lens flare (rG lensFlareDraw, the only GXPeekZ of the game). The value comes from a capture
   of an earlier frame. Where the GPU cannot read depth back (4x MSAA), only the sun's position decides, as if nothing
   stood in front of it. */
extern "C" uint32_t fe10_peek_z(uint16_t x, uint16_t y) {
    static AuroraReadbackStream stream;
    static uint32_t last = 0xFFFFFF;
    if (!gActive) return 0xFFFFFF;
    if (!stream) stream = AuroraReadbackCreateStream();
    AuroraReadbackDest d{0, &last, sizeof last, GX_FALSE};
    AuroraReadbackGet(stream, &d, 1);
    const AuroraReadbackPeekRequest rq{0, AURORA_READBACK_PEEK_Z, x, y};
    if (!AuroraReadbackCapturePeeks(stream, &rq, 1)) last = 0xFFFFFF;
    return last;
}
