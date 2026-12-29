/* P4 audio: the nw4r::snd / AX / AI entry points the game calls, on the host sound engine
   (snd_engine.cpp). gen_data.py forwards each Wii function `fn_X` whose SDK name is N to
   `fe10_N` when that exists (a tail branch, so the game's arguments arrive unchanged).
   Replaces snd_null.cpp. docs/port/P4_SOUND.md.

   Objects the game owns (DvdSoundArchive, SoundArchivePlayer, SoundHeap, Sound3D*, Fx*,
   handles) live in Wii-layout game memory; only a few fields of them are read by the game,
   and those are filled in here. A sound (nw4r BasicSound) is a small proxy block in the
   window: SoundHandle slots (4 bytes, Wii address) point to it, and the game reads its
   ambient parameters at +0x30 (BasicSound::mAmbientParam: volume, pitch, pan, ...).

   Arguments that are object pointers may arrive as host pointers or as 32-bit Wii
   addresses (game code that keeps them in u32 slots); hp() accepts both. */
#include "snd_engine.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "fe10/disc_image.h"
#include "fe10/endian.h"
#include "fe10/host.h"
#include "fe10/names.h"

extern "C" const char* fe10_files_root(void);   /* dvd_folder.cpp */
extern "C" void fe10_snd_ai_dma(const void* p, uint32_t len);

namespace {
using snd::Sound;

inline void* hp(uintptr_t v) {
    if (v == 0) return nullptr;
    if (v < 0x100000000ull) return (void*)(fe10_win + (uint32_t)v);
    return (void*)v;
}
#define HP(x) hp((uintptr_t)(x))

constexpr uint32_t kMagic = 0x46534E44;   /* 'FSND' */
constexpr int kProxies = 256;
constexpr size_t kProxySize = 0x80;

struct Proxy {
    uint8_t* mem = nullptr;       /* window block */
    Sound* s = nullptr;
    uint32_t* handle = nullptr;   /* SoundHandle slot (general handle) */
    uint32_t* seqHandle = nullptr;
    uint32_t* waveHandle = nullptr;
};
Proxy gProxy[kProxies];
uint8_t* gPlayers = nullptr;      /* 8 SoundPlayer blocks of 0x40 */
uint8_t* gAxManager = nullptr;
bool gInit = false;
int gHeapLevel = 0;
int gOutputMode = 0;
std::unordered_set<void*> gActors;
std::unordered_map<void*, uint8_t*> gFxParam;
bool gTrace = false;
#define TRACE(...) do { if (gTrace) fprintf(stderr, "fe10-snd: " __VA_ARGS__); } while (0)

void initOnce() {
    if (gInit) return;
    gInit = true;
    gTrace = getenv("FE10_TRACE_SND") != nullptr;
    uint8_t* block = (uint8_t*)fe10_alloc(kProxySize * kProxies, 32);
    for (int i = 0; i < kProxies; i++) gProxy[i].mem = block + kProxySize * i;
    gPlayers = (uint8_t*)fe10_alloc(0x40 * 8, 32);
    gAxManager = (uint8_t*)fe10_alloc(0x100, 32);
}

uint32_t wiiOf(const void* p) { return (uint32_t)((uintptr_t)p - fe10_win); }

Proxy* proxyOf(void* p) {
    if (!p) return nullptr;
    uint8_t* m = (uint8_t*)p;
    if (!gProxy[0].mem || m < gProxy[0].mem || m >= gProxy[0].mem + kProxySize * kProxies) return nullptr;
    size_t i = (size_t)(m - gProxy[0].mem) / kProxySize;
    Proxy* x = &gProxy[i];
    return x->s ? x : nullptr;
}
Sound* soundOf(uintptr_t v) {
    Proxy* x = proxyOf(hp(v));
    return x ? x->s : nullptr;
}

Proxy* newProxy(Sound* s) {
    for (auto& x : gProxy) {
        if (!x.s) {
            memset(x.mem, 0, kProxySize);
            uint32_t* w = (uint32_t*)x.mem;
            w[1] = kMagic;
            float* amb = (float*)(x.mem + 0x30);
            amb[0] = 1.0f;   /* volume */
            amb[1] = 1.0f;   /* pitch */
            x.s = s;
            x.handle = x.seqHandle = x.waveHandle = nullptr;
            snd::setUserData(s, &x);
            return &x;
        }
    }
    return nullptr;
}

void clearSlot(uint32_t*& slot, Proxy* x) {
    if (slot && *slot == wiiOf(x->mem)) *slot = 0;
    slot = nullptr;
}

void finished(Sound* s, void*) {
    Proxy* x = (Proxy*)snd::userData(s);
    if (!x) return;
    TRACE("sound ended (proxy %08X)\n", wiiOf(x->mem));
    clearSlot(x->handle, x);
    clearSlot(x->seqHandle, x);
    clearSlot(x->waveHandle, x);
    x->s = nullptr;
}

void readAmbient(Sound* s, void*) {
    Proxy* x = (Proxy*)snd::userData(s);
    if (!x) return;
    const float* a = (const float*)(x->mem + 0x30);
    snd::setAmbient(s, a[0], a[1], a[2], a[4], a[5]);
}

void detachHandle(uint32_t* slot) {
    if (!slot || !*slot) return;
    Proxy* x = proxyOf(hp(*slot));
    if (x && x->handle == slot) x->handle = nullptr;
    *slot = 0;
}

std::string brsarPath(const char* path) {
    std::string p = path ? path : "";
    while (!p.empty() && (p[0] == '/' || p[0] == '\\')) p.erase(0, 1);
    const char* root = fe10_files_root();
    return std::string(root && *root ? root : ".") + "/" + p;
}

/* prepare a sound into a SoundHandle slot; returns nw4r StartResult (0 success) */
int prepareInto(void* startable, uint32_t* handle, uint32_t id) {
    initOnce();
    detachHandle(handle);
    void* actor = gActors.count(startable) ? startable : nullptr;
    Sound* s = snd::prepare(id, nullptr, actor);
    if (!s) return 2;   /* START_ERR_LOW_PRIORITY / invalid: the game treats != 0 as failure */
    Proxy* x = newProxy(s);
    if (!x) {
        snd::stop(s, 0);
        return 2;
    }
    if (handle) {
        *handle = wiiOf(x->mem);
        x->handle = handle;
    }
    return 0;
}
}  // namespace

extern "C" {

/* ---------------------------------------------------------------- SoundSystem / AX / AI */
void fe10_InitSoundSystem__Q34nw4r3snd11SoundSystemFll(int, int) { initOnce(); }
void fe10_ShutdownSoundSystem__Q34nw4r3snd11SoundSystemFv(void) {
    std::lock_guard<std::mutex> g(snd::lock());
    snd::stopAll();
}
void fe10_WaitForResetReady__Q34nw4r3snd11SoundSystemFv(void) {}
void fe10_AXInit(void) {}

static void (*gAiCallback)(void) = nullptr;
void fe10_AIInit(void*) {}
void* fe10_AIRegisterDMACallback(void (*cb)(void)) {
    void* old = (void*)gAiCallback;
    gAiCallback = cb;
    fe10_snd_ai_callback(cb);
    return old;
}
static uintptr_t gAiAddr = 0;
void fe10_AIInitDMA(uintptr_t addr, uint32_t len) {
    void* p;
    if (addr >= 0x100000000ull) p = (void*)addr;
    else p = hp((uint32_t)addr < 0x80000000u ? (uint32_t)addr + 0x80000000u : (uint32_t)addr);
    gAiAddr = (uintptr_t)p;
    fe10_snd_ai_dma(p, len);
    fe10_snd_output_start();
}
void fe10_AIStartDMA(void) { fe10_snd_ai_start(1); }
void fe10_AIStopDMA(void) { fe10_snd_ai_start(0); }
uint32_t fe10_AIGetDMAStartAddr(void) {
    if (!gAiAddr) return 0;
    return (wiiOf((void*)gAiAddr)) & 0x1FFFFFFFu;   /* physical, the game adds 0x80000000 */
}
uint32_t fe10_AIGetDSPSampleRate(void) { return 0; }   /* AI_SAMPLERATE_32KHZ */

void* fe10_GetInstance__Q44nw4r3snd6detail9AxManagerFv(void) {
    initOnce();
    return gAxManager;
}
static std::unordered_map<void*, int> gFxKind;   /* effect object -> 1 reverb, 2 chorus */
int fe10_AppendEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusPQ34nw4r3snd6FxBase(void*, int bus, void* fx) {
    std::lock_guard<std::mutex> g(snd::lock());
    auto it = gFxKind.find(HP(fx));
    snd::setBusEffect(bus, it != gFxKind.end() ? it->second : 0);
    TRACE("AppendEffect bus %d kind %d\n", bus, it != gFxKind.end() ? it->second : 0);
    return 1;
}
void fe10_ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(void*, int bus, int) {
    std::lock_guard<std::mutex> g(snd::lock());
    snd::setBusEffect(bus, 0);
}
void fe10_SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(void*, int m) {
    std::lock_guard<std::mutex> g(snd::lock());
    gOutputMode = m;   /* 0 stereo, 2 Dolby Pro Logic II (played as stereo), 3 mono */
    snd::setMono(m == 3);
}
int fe10_GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(void*) { return gOutputMode; }
void fe10_PrepareReset__Q44nw4r3snd6detail9AxManagerFv(void*) {}

/* effects: reverb (AUX A) and chorus (AUX B) run in snd_fx.cpp */
static uint8_t* fxParam(void* fx) {
    auto it = gFxParam.find(fx);
    if (it != gFxParam.end()) return it->second;
    uint8_t* p = (uint8_t*)fe10_alloc(0x40, 32);
    gFxParam[fx] = p;
    return p;
}
void* fe10___ct__Q34nw4r3snd10FxReverbHiFv(void* fx) {
    std::lock_guard<std::mutex> g(snd::lock());
    gFxKind[HP(fx)] = 1;
    return fx;
}
void* fe10___ct__Q34nw4r3snd8FxChorusFv(void* fx) {
    std::lock_guard<std::mutex> g(snd::lock());
    gFxKind[HP(fx)] = 2;
    return fx;
}
uint32_t fe10_GetRequiredMemSize__Q34nw4r3snd10FxReverbHiFv(void*) { return 0x100; }
uint32_t fe10_GetRequiredMemSize__Q34nw4r3snd8FxChorusFv(void*) { return 0x100; }
int fe10_AssignWorkBuffer__Q34nw4r3snd10FxReverbHiFPvUl(void*, void*, uint32_t) { return 1; }
int fe10_AssignWorkBuffer__Q34nw4r3snd8FxChorusFPvUl(void*, void*, uint32_t) { return 1; }
void fe10_ReleaseWorkBuffer__Q34nw4r3snd10FxReverbHiFv(void*) {}
void fe10_ReleaseWorkBuffer__Q34nw4r3snd8FxChorusFv(void*) {}
int fe10_SetParam__Q34nw4r3snd10FxReverbHiFRCQ44nw4r3snd10FxReverbHi13ReverbHiParam(void* fx, const void* p) {
    memcpy(fxParam(HP(fx)), HP(p), 0x2C);
    std::lock_guard<std::mutex> g(snd::lock());
    snd::setReverb(HP(p));
    return 1;
}
int fe10_SetParam__Q34nw4r3snd8FxChorusFRCQ44nw4r3snd8FxChorus11ChorusParam(void* fx, const void* p) {
    memcpy(fxParam(HP(fx)), HP(p), 0x14);
    std::lock_guard<std::mutex> g(snd::lock());
    snd::setChorus(HP(p));
    return 1;
}
const void* fe10_GetParam__Q34nw4r3snd8FxChorusCFv(void* fx) { return fxParam(HP(fx)); }

/* ---------------------------------------------------------------- heap (groups always resident) */
void* fe10___ct__Q34nw4r3snd9SoundHeapFv(void* h) { return h; }
void* fe10___dt__Q34nw4r3snd9SoundHeapFv(void* h, int) { return h; }
int fe10_Create__Q34nw4r3snd9SoundHeapFPvUl(void*, void*, uint32_t) { return 1; }
int fe10_SaveState__Q34nw4r3snd9SoundHeapFv(void*) { return ++gHeapLevel; }
void fe10_LoadState__Q34nw4r3snd9SoundHeapFi(void*, int level) { gHeapLevel = level < 0 ? 0 : level; }
int fe10_GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(void*) { return gHeapLevel; }

/* ---------------------------------------------------------------- archive */
void* fe10___ct__Q34nw4r3snd15DvdSoundArchiveFv(void* a) { return a; }
void* fe10___dt__Q34nw4r3snd15DvdSoundArchiveFv(void* a, int) { return a; }
int fe10_Open__Q34nw4r3snd15DvdSoundArchiveFPCc(void* arc, const char* path) {
    initOnce();
    const char* p = (const char*)HP(path);
    std::lock_guard<std::mutex> g(snd::lock());
    snd::gSource = {fe10_disc_find, fe10_disc_read};
    if (!snd::init(brsarPath(p).c_str())) return 0;
    /* the game reads the RSAR header copy at +0x108 (SYMB size at +0x11C, INFO size at
       +0x124) to size the buffers it hands to LoadHeader / LoadLabelStringData */
    uint8_t* a = (uint8_t*)HP(arc);
    const uint32_t* h = snd::archive()->hdr;
    for (int i = 4; i < 10; i++) memcpy(a + 0x108 + 4 * i, &h[i], 4);
    return 1;
}
int fe10_LoadHeader__Q34nw4r3snd15DvdSoundArchiveFPvUl(void*, void*, uint32_t) { return 1; }
int fe10_LoadLabelStringData__Q34nw4r3snd15DvdSoundArchiveFPvUl(void*, void*, uint32_t) { return 1; }

uint32_t fe10_ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(void*, uintptr_t label) {
    std::lock_guard<std::mutex> g(snd::lock());
    snd::Archive* a = snd::archive();
    const char* l = (const char*)hp(label);
    uint32_t id = a ? a->soundId(l) : 0xFFFFFFFFu;
    if (id == 0xFFFFFFFFu) TRACE("unknown sound label %s\n", l ? l : "(null)");
    return id;
}
uint32_t fe10_ConvertLabelStringToGroupId__Q34nw4r3snd12SoundArchiveCFPCc(void*, uintptr_t label) {
    std::lock_guard<std::mutex> g(snd::lock());
    snd::Archive* a = snd::archive();
    return a ? a->groupId((const char*)hp(label)) : 0xFFFFFFFFu;
}

/* ---------------------------------------------------------------- archive player */
void* fe10___ct__Q34nw4r3snd18SoundArchivePlayerFv(void* p) { return p; }
void* fe10___dt__Q34nw4r3snd18SoundArchivePlayerFv(void* p, int) { return p; }
uint32_t fe10_GetRequiredMemSize__Q34nw4r3snd18SoundArchivePlayerFPCQ34nw4r3snd12SoundArchive(void*, void*) { return 0x100; }
uint32_t fe10_GetRequiredStrmBufferSize__Q34nw4r3snd18SoundArchivePlayerFPCQ34nw4r3snd12SoundArchive(void*, void*) { return 0x100; }
int fe10_Setup__Q34nw4r3snd18SoundArchivePlayerFPCQ34nw4r3snd12SoundArchivePvUlPvUl(void*, void*, void*, uint32_t, void*, uint32_t) {
    initOnce();
    fe10_snd_output_start();
    return 1;
}
int fe10_LoadGroup__Q34nw4r3snd18SoundArchivePlayerFUlPQ34nw4r3snd22SoundMemoryAllocatableUl(void*, unsigned id, void*, unsigned) {
    TRACE("LoadGroup %u\n", id);
    return 1;   /* the whole archive is mapped: every group is resident */
}
void* fe10_GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(void*, uint32_t idx) {
    initOnce();
    return gPlayers + 0x40 * (idx & 7);
}
void fe10_SetVolume__Q34nw4r3snd11SoundPlayerFf(void* sp, float v) {
    uint8_t* p = (uint8_t*)HP(sp);
    if (!gPlayers || p < gPlayers || p >= gPlayers + 0x40 * 8) return;
    std::lock_guard<std::mutex> g(snd::lock());
    snd::setPlayerVolume((int)((p - gPlayers) / 0x40), v);
}
/* FE10_SND_TEST=LABEL[,LABEL...]: after 2 s of sound updates, play these game sound labels
   through the game's own sound manager (BGM_* into BGM slot 0, others as SE). A bring-up aid
   until the game reaches its title screen. */
int soundBgmStartInSlot(int slot, const char* name, float ms);   /* game: play into a pool A slot */
int soundEnvStart(const char* name, float ms);             /* game: play into a free pool B slot */
static void soundTest(unsigned frame) {
    static const char* list = getenv("FE10_SND_TEST");
    if (!list || frame != 120) return;
    std::string all = list;
    size_t i = 0;
    while (i <= all.size()) {
        size_t j = all.find(',', i);
        if (j == std::string::npos) j = all.size();
        std::string lab = all.substr(i, j - i);
        i = j + 1;
        if (lab.empty()) continue;
        /* the game keeps labels in its heap; a window copy keeps them 32-bit addressable */
        char* w = (char*)fe10_alloc(lab.size() + 1, 4);
        memcpy(w, lab.c_str(), lab.size() + 1);
        int r = lab.compare(0, 3, "BGM") == 0 ? soundBgmStartInSlot(0, w, 0.0f) : soundEnvStart(w, 0.0f);
        fprintf(stderr, "fe10-snd: test %s -> slot %d\n", w, r);
    }
}

void fe10_Update__Q34nw4r3snd18SoundArchivePlayerFv(void*) {
    static unsigned frames = 0;
    if (++frames % 600 == 0) TRACE("update %u\n", frames);
    soundTest(frames);
    std::lock_guard<std::mutex> g(snd::lock());
    snd::forEach(readAmbient, nullptr);
    snd::update(finished, nullptr);
}

int fe10_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* st, void* handle, uint32_t id, const void*) {
    std::lock_guard<std::mutex> g(snd::lock());
    int r = prepareInto(HP(st), (uint32_t*)HP(handle), id);
    TRACE("PrepareSound id %u -> %d\n", id, r);
    return r;
}
int fe10_detail_SetupSound__Q34nw4r3snd18SoundArchivePlayerFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pl, void* handle, uint32_t id, int, const void*) {
    std::lock_guard<std::mutex> g(snd::lock());
    return prepareInto(HP(pl), (uint32_t*)HP(handle), id);
}

/* ---------------------------------------------------------------- handles */
void fe10_DetachSound__Q34nw4r3snd11SoundHandleFv(void* h) {
    std::lock_guard<std::mutex> g(snd::lock());
    detachHandle((uint32_t*)HP(h));
}
void* fe10___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(void* sh, void* h) {
    std::lock_guard<std::mutex> g(snd::lock());
    uint32_t* slot = (uint32_t*)HP(sh);
    uint32_t* hs = (uint32_t*)HP(h);
    *slot = 0;
    if (hs && *hs) {
        Proxy* x = proxyOf(hp(*hs));
        if (x && snd::typeOf(x->s) == snd::kSeq) {
            if (x->seqHandle) *x->seqHandle = 0;
            *slot = *hs;
            x->seqHandle = slot;
        }
    }
    return sh;
}
void fe10_DetachSound__Q34nw4r3snd14SeqSoundHandleFv(void* sh) {
    std::lock_guard<std::mutex> g(snd::lock());
    uint32_t* slot = (uint32_t*)HP(sh);
    if (!slot || !*slot) return;
    Proxy* x = proxyOf(hp(*slot));
    if (x && x->seqHandle == slot) x->seqHandle = nullptr;
    *slot = 0;
}
void* fe10___ct__Q34nw4r3snd15WaveSoundHandleFPQ34nw4r3snd11SoundHandle(void* wh, void* h) {
    std::lock_guard<std::mutex> g(snd::lock());
    uint32_t* slot = (uint32_t*)HP(wh);
    uint32_t* hs = (uint32_t*)HP(h);
    *slot = 0;
    if (hs && *hs) {
        Proxy* x = proxyOf(hp(*hs));
        if (x && snd::typeOf(x->s) == snd::kWave) {
            if (x->waveHandle) *x->waveHandle = 0;
            *slot = *hs;
            x->waveHandle = slot;
        }
    }
    return wh;
}
void fe10_DetachSound__Q34nw4r3snd15WaveSoundHandleFv(void* wh) {
    std::lock_guard<std::mutex> g(snd::lock());
    uint32_t* slot = (uint32_t*)HP(wh);
    if (!slot || !*slot) return;
    Proxy* x = proxyOf(hp(*slot));
    if (x && x->waveHandle == slot) x->waveHandle = nullptr;
    *slot = 0;
}

/* ---------------------------------------------------------------- BasicSound */
#define SND(p) Sound* s = soundOf((uintptr_t)(p)); if (!s) return
void fe10_StartPrepared__Q44nw4r3snd6detail10BasicSoundFv(void* p) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::start(s);
}
void fe10_Stop__Q44nw4r3snd6detail10BasicSoundFi(void* p, int frames) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::stop(s, frames);
}
void fe10_Pause__Q44nw4r3snd6detail10BasicSoundFbi(void* p, int on, int frames) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::pause(s, (on & 0xFF) != 0, frames);
}
void fe10_FadeIn__Q44nw4r3snd6detail10BasicSoundFi(void* p, int frames) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::fadeIn(s, frames);
}
int fe10_IsPause__Q44nw4r3snd6detail10BasicSoundCFv(void* p) {
    std::lock_guard<std::mutex> g(snd::lock());
    Sound* s = soundOf((uintptr_t)p);
    return s && snd::isPaused(s);
}
void fe10_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi(void* p, float v, int frames) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setVolume(s, v, frames);
}
void fe10_SetPitch__Q44nw4r3snd6detail10BasicSoundFf(void* p, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setPitch(s, v);
}
void fe10_SetPan__Q44nw4r3snd6detail10BasicSoundFf(void* p, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setPan(s, v);
}
void fe10_SetSurroundPan__Q44nw4r3snd6detail10BasicSoundFf(void* p, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setSurroundPan(s, v);
}
void fe10_SetLpfFreq__Q44nw4r3snd6detail10BasicSoundFf(void* p, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setLpf(s, v);
}
void fe10_SetMainSend__Q44nw4r3snd6detail10BasicSoundFf(void* p, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setMainSend(s, v);
}
void fe10_SetFxSend__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd6AuxBusf(void* p, int bus, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setFxSend(s, bus, v);
}
void fe10_SetTempoRatio__Q44nw4r3snd6detail8SeqSoundFf(void* p, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setTempoRatio(s, v);
}
void fe10_SetChannelPriority__Q44nw4r3snd6detail9WaveSoundFi(void* p, int v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setChannelPriority(s, v);
}
/* 0x802AA2CC is SeqSound::SetChannelPriority(int) (decomp symbols since round m30; the older
   symbols.txt called it SetTempoRatio(float)). The players' mix update (fn_80259718.cpp hsetA)
   passes a channel priority here; under the old name the host read a stale float register as the
   sequence tempo. */
void fe10_SetChannelPriority__Q44nw4r3snd6detail8SeqSoundFi(void* p, int v) {
    std::lock_guard<std::mutex> g(snd::lock());
    SND(p);
    snd::setChannelPriority(s, v);
}
/* Names the m30 symbols.txt gives to addresses the port's C still defines as fn_X
   (fn_8025EEF0.cpp) or that are empty in the original (FxBase's default virtual, a blr). */
void* fn_8025F2A0(void* self, int del);
void* fn_8025F31C(void* self, int del);
void* __dt__Q34nw4r3snd10FxReverbHiFv(void* self, int del) { return fn_8025F2A0(self, del); }
void* __dt__Q34nw4r3snd8FxChorusFv(void* self, int del) { return fn_8025F31C(self, del); }
void OnChangeOutputMode__Q34nw4r3snd6FxBaseFv(void*) {}
int fe10_ReadVariable__Q44nw4r3snd6detail8SeqSoundCFiPs(void* p, int idx, int16_t* out) {
    std::lock_guard<std::mutex> g(snd::lock());
    Sound* s = soundOf((uintptr_t)p);
    return s && snd::readVariable(s, idx, (int16_t*)HP(out));
}
int fe10_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis(void* p, int idx, int v) {
    std::lock_guard<std::mutex> g(snd::lock());
    Sound* s = soundOf((uintptr_t)p);
    return s && snd::writeVariable(s, idx, (int16_t)v);
}
int fe10_ReadGlobalVariable__Q44nw4r3snd6detail8SeqSoundFiPs(int idx, int16_t* out) {
    std::lock_guard<std::mutex> g(snd::lock());
    return snd::readGlobalVariable(idx, (int16_t*)HP(out));
}
int fe10_WriteGlobalVariable__Q44nw4r3snd6detail8SeqSoundFis(int idx, int v) {
    std::lock_guard<std::mutex> g(snd::lock());
    return snd::writeGlobalVariable(idx, (int16_t)v);
}

/* ---------------------------------------------------------------- 3D */
void* fe10___ct__Q34nw4r3snd14Sound3DManagerFv(void* m) { return m; }
void* fe10___dt__Q34nw4r3snd14Sound3DManagerFv(void* m, int) { return m; }
uint32_t fe10_GetRequiredMemSize__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchive(void*, void*) { return 0x20; }
int fe10_Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(void*, void*, void*, uint32_t) { return 1; }
void* fe10___ct__Q34nw4r3snd15Sound3DListenerFv(void* l) { return l; }
void fe10_SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34(void*, const float* m) {
    std::lock_guard<std::mutex> g(snd::lock());
    snd::setListener((const float*)HP(m));
}
static float gInterior = 1.0f, gMaxVol = 1.0f, gUnit = 1.0f;
void fe10_SetInteriorSize__Q34nw4r3snd15Sound3DListenerFf(void*, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    gInterior = v;
    snd::setListenerParams(gInterior, gMaxVol, gUnit);
}
void fe10_SetMaxVolumeDistance__Q34nw4r3snd15Sound3DListenerFf(void*, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    gMaxVol = v;
    snd::setListenerParams(gInterior, gMaxVol, gUnit);
}
void fe10_SetUnitDistance__Q34nw4r3snd15Sound3DListenerFf(void*, float v) {
    std::lock_guard<std::mutex> g(snd::lock());
    gUnit = v;
    snd::setListenerParams(gInterior, gMaxVol, gUnit);
}
void* fe10___ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(void* a, void*, void*) {
    std::lock_guard<std::mutex> g(snd::lock());
    gActors.insert(HP(a));
    return a;
}
void* fe10___dt__Q34nw4r3snd12Sound3DActorFv(void* a, int) {
    std::lock_guard<std::mutex> g(snd::lock());
    gActors.erase(HP(a));
    snd::actorGone(HP(a));
    return a;
}
void fe10_SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(void* a, const float* v) {
    std::lock_guard<std::mutex> g(snd::lock());
    snd::setActorPos(HP(a), (const float*)HP(v));
}

/* ---------------------------------------------------------------- ut::LinkList (listener list) */
void fe10_Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(void*, uint32_t, void*) {}
void* fe10___dt__Q44nw4r2ut6detail12LinkListImplFv(void* l, int) { return l; }

}  // extern "C"
