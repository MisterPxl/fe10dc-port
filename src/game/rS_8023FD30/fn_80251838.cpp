#include "game/names.h"
#pragma inline_max_size(8192)
#pragma inline_max_total_size(30000)
#include "game/rS_8023FD30/sndmgr.h"
#if TARGET_PC
struct SndCfg {   /* big-endian file record (sound_data_*.cms) */
    FE10_BP32(const char) name;
    u8 pad04[4];
    u8 type;
    u8 pad09;
    fe10_sbe16 v0A;
    s8 v0C;
    u8 pad0D[8];
    s8 limit;      /* +0x15 */
    fe10_sbe16 rndA;      /* +0x16 */
    fe10_sbe16 rndB;      /* +0x18 */
    s8 v1A;
    s8 v1B;
    FE10_BE16 v1C;
};
#else
struct SndCfg {
    const char* name;
    u8 pad04[4];
    u8 type;
    u8 pad09;
    s16 v0A;
    s8 v0C;
    u8 pad0D[8];
    s8 limit;      /* +0x15 */
    s16 rndA;      /* +0x16 */
    s16 rndB;      /* +0x18 */
    s8 v1A;
    s8 v1B;
    u16 v1C;
};
#endif
#if TARGET_PC
#define SND_SETVT(p, v) FE10_SETVT(p, v)
#else
#define SND_SETVT(p, v) *(void**)p = v
#endif
#if TARGET_PC
class SndPlay {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isActive() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void start(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20, a0); }    void stop(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48f() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    void v58f() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); }
    void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); }
    void v60f() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); }
    void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); }
    void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); }
    void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); }
    void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); }
    void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); }
    void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); }
    void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); }
    void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); }
    void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); }
    void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); }
    void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); }
    void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); }
    void v9C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); }
    void vA0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); }
    void vA4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); }
    void vA8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8); }
    void vAC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xAC); }
    void setArg(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xB0, a0); }   /* +0xB0 */
    FE10_P32(void) groups;
    FE10_P32(void) mgr;
    FE10_P32(SndCfg) cfg;
    u32 v10, v14f;
    f32 a0, a1, a2, a3;
    f32 b0, b1, b2, b3, b4, b5;
    f32 vol;
    f32 pan;
    s8 v48;
    s8 countdown;
    u8 pad4A[6];
    s64 time;
    u32 v58;
    u32 handle;
    u8 v60[0x10];
};
#else
class SndPlay {
public:
    virtual void destroy(int);
    virtual void v0C();
    virtual int isActive();    /* +0x10 */
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void start(s32);    /* +0x20 */
    virtual void stop(s32);    /* +0x24 */
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48f();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58f();
    virtual void v5C();
    virtual void v60f();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void setArg(void*);   /* +0xB0 */
    void* groups;
    void* mgr;
    SndCfg* cfg;
    u32 v10, v14f;
    f32 a0, a1, a2, a3;
    f32 b0, b1, b2, b3, b4, b5;
    f32 vol;
    f32 pan;
    s8 v48;
    s8 countdown;
    u8 pad4A[6];
    s64 time;
    u32 v58;
    u32 handle;
    u8 v60[0x10];
};
#endif
extern "C" {
extern void* lbl_804CBFDC;
extern char lbl_80391780[];
extern char lbl_80391180[];
extern char lbl_80391600[];
extern char lbl_80391480[];
extern char lbl_80391300[];
int soundEnvFreeSlot(void);
int soundSfxFreeSlot(void);
int soundVoiceFreeSlot(void);
int soundSfxCountPlaying(const char*);
int soundVoiceCountPlaying(const char*);
int soundSfxOldestPlaying(const char*);
int soundVoiceOldestPlaying(const char*);
SndCfg* residentSymbolFind(const char*);
int soundEnvCountPlaying(const char*);
int soundEnvOldestPlaying(const char*);
#if TARGET_PC
FE10_PROTO void* fn_8030E344(ptr32<const void>, u32, s32);
#else
void* fn_8030E344(void*, u32, s32);
#endif
s32 fn_80290EAC(void);
f32 easeValue(s32, f32, f32, f32, f32);
#if TARGET_PC   /* float width of the definition: PowerPC registers hold both, host registers do not */
double fn_80295AA4(double, double);
#else
double fn_80295AA4(double, f32);
#endif
s64 OSGetTime(void);
void fn_802AB9E4(void*, void*, void*);
u32 fn_802AD3B0(void*, u32);
void fn_802B22B4(void*, void*, s32, s32);


#define POOL_FNS(X, POOL, N) \
static inline SndPlay* poolGet##X(SndLockable& m, s8 i) { \
    SndPlay* s; \
    m.lock(); \
    s = 0; \
    if (i >= 0 && i < N) { \
        s = (SndPlay*)POOL[i]; \
    } \
    m.unlock(); \
    return s; \
} \
static inline void poolSet##X(SndLockable& m, s8 i, SndPlay* v) { \
    m.lock(); \
    if (i >= 0 && i < N) { \
        POOL[i] = (SndPlayer*)v; \
    } \
    m.unlock(); \
}

POOL_FNS(A, sPoolA, 4)
POOL_FNS(B, sPoolB, 16)
POOL_FNS(C, sPoolC, 16)
POOL_FNS(D, sPoolD, 4)

static inline void* heapAlloc(u32 size) {
    SndGuard l(sMutex);
    return fn_8030E344(lbl_804CBFDC, size, 0x20);
}

#if TARGET_PC   /* rand() of the Wii library ends at 32767; on macOS and Linux it goes far beyond */
#define SND_RAND() (fn_80290EAC() & 0x7FFF)
#else
#define SND_RAND() fn_80290EAC()
#endif
static inline f32 randA(SndCfg* cfg) {
    return easeValue(0, cfg->rndB, cfg->rndA, SND_RAND(), 32767.0f);
}

static inline f32 randB(SndCfg* cfg) {
    return easeValue(0, cfg->v1B, cfg->v1A, SND_RAND(), 32767.0f);
}

static inline f32 pitchVar(SndCfg* cfg, f32 r) {
    f32 st = (f32)cfg->v0C / 12.0f;
    if (cfg->v0A >= 0) {
        return fn_80295AA4(2.0, st * (r / 8191.0f));
    } else {
        return fn_80295AA4(2.0, st * (r / 8192.0f));
    }
}

static inline f32 calcPitch(SndCfg* cfg) {
    if (cfg->rndA == 0 && cfg->rndB == 0) {
        return 1.0f;
    }
    return pitchVar(cfg, randA(cfg));
}

static inline f32 calcPan(SndCfg* cfg) {
    if (cfg->v1A == 0 && cfg->v1B == 0) {
        return 0.0f;
    }
    return randB(cfg) / 127.0f;
}


#define OBJ_BASE() \
    SND_SETVT(p, lbl_80391780); \
    p->groups = sGroups; \
    p->mgr = sEffect; \
    p->cfg = cfg; \
    p->v10 = 0; \
    p->v14f = 0; \
    p->a0 = 1.0f; \
    p->a1 = 1.0f; \
    p->a2 = 1.0f; \
    p->a3 = 1.0f; \
    p->b0 = 0.0f; \
    p->b1 = 0.0f; \
    p->b2 = 0.0f; \
    p->b3 = 0.0f; \
    p->b4 = 0.0f; \
    p->b5 = 0.0f; \
    p->vol = calcPitch(cfg); \
    p->pan = calcPan(cfg); \
    p->v48 = -1; \
    p->countdown = 0; \
    p->time = OSGetTime(); \
    p->v58 = cfg->v1C; \
    p->handle = 0;

#define OBJ_60(vt) \
    { \
        SndGuard l(sMutex); \
        p = (SndPlay*)fn_8030E344(lbl_804CBFDC, 0x60, 0x20); \
    } \
    if (p != 0) { \
        OBJ_BASE() \
        SND_SETVT(p, vt); \
        { \
            SndGuard g2(sMutex); \
            u32 id = fn_802AD3B0(sGroups, SND_CFG_LABEL(p->cfg)); \
            if (id != 0xFFFFFFFF) { \
                fn_802B22B4((u8*)p->mgr + 0xC, &p->handle, id, 0); \
            } \
        } \
    }

static inline SndPlay* create(SndCfg* cfg) {
    SndPlay* p = 0;
    if (cfg != 0) {
    switch (cfg->type) {
    case 0:
        OBJ_60(lbl_80391600)
        break;
    case 1:
        OBJ_60(lbl_80391480)
        break;
    case 2:
        OBJ_60(lbl_80391300)
        break;
    }
    }
    return p;
}

/* Evicts the oldest player when the sound's instance limit is reached. */
#define EVICT(X, COUNT, OLDEST) \
        if (cfg != 0) { \
            s8 lim = cfg->limit; \
            if (lim > 0 && lim <= COUNT(cfg->name)) { \
                s32 i = OLDEST(cfg->name); \
                m = (SndLockable*)&sMutex; \
                p = poolGet##X(*m, i); \
                p->stop(0); \
                m = (SndLockable*)&sMutex; \
                poolSet##X(*m, i, 0); \
                if (p) { \
                    if (p) { \
                        p->destroy(1); \
                    } \
                } \
            } \
        }

#define PUBLISH(X) \
        { \
            SndLockable* mm = (SndLockable*)&sMutex; \
            poolSet##X(*mm, r, p); \
        }

#define FAIL() \
            if (p) { \
                if (p) { \
                    p->destroy(1); \
                } \
            } \
            r = -1;

/* Plays a sound of any of the three kinds, into a free slot. */
#define PLAY_ANY(fn, X, FREE, COUNT, OLDEST) \
int fn(const char* name, f32 ms) { \
    SndCfg* cfg; \
    SndPlay* p; \
    s32 r; \
    SndLockable* m; \
    m = (SndLockable*)&sMutex; \
    SndGuard g(*m); \
    r = FREE(); \
    if ((s8)r >= 0) { \
        cfg = residentSymbolFind(name); \
        EVICT(X, COUNT, OLDEST) \
        p = create(cfg); \
        if (p != 0 && p->isActive()) { \
            p->start(ms); \
            PUBLISH(X) \
        } else { \
            FAIL() \
        } \
    } \
    return r; \
}

/* Plays a sound of the 0xE0-byte kind and hands it an argument. */
#define PLAY_ARG(fn, X, FREE, COUNT, OLDEST) \
int fn(const char* name, void* arg, f32 ms) { \
    SndCfg* cfg; \
    SndPlay* p; \
    s32 r; \
    SndLockable* m; \
    m = (SndLockable*)&sMutex; \
    SndGuard g(*m); \
    r = FREE(); \
    if ((s8)r >= 0) { \
        cfg = residentSymbolFind(name); \
        EVICT(X, COUNT, OLDEST) \
        p = 0; \
        if (cfg != 0) { \
            p = (SndPlay*)heapAlloc(0xE0); \
            if (p != 0) { \
                OBJ_BASE() \
                SND_SETVT(p, lbl_80391180); \
                fn_802AB9E4(p->v60, sEffect, sMember60); \
                { \
                    SndGuard g2(sMutex); \
                    u32 id = fn_802AD3B0(sGroups, SND_CFG_LABEL(p->cfg)); \
                    if (id != 0xFFFFFFFF) { \
                        fn_802B22B4(p->v60, &p->handle, id, 0); \
                    } \
                } \
            } \
        } \
        if (p != 0 && p->isActive()) { \
            p->start(ms); \
            PUBLISH(X) \
            p->setArg(arg); \
        } else { \
            FAIL() \
        } \
    } \
    return r; \
}

/* Replaces whatever is playing in a fixed slot. */
#define PLAY_SLOT(fn, X) \
int fn(s32 r, const char* name, f32 ms) { \
    SndCfg* cfg; \
    SndPlay* p; \
    SndPlay* old; \
    SndLockable* m; \
    m = (SndLockable*)&sMutex; \
    SndGuard g(*m); \
    old = poolGet##X(*m, r); \
    if (old) { \
        old->stop(0); \
        m = (SndLockable*)&sMutex; \
        poolSet##X(*m, r, 0); \
        if (old) { \
            if (old) { \
                old->destroy(1); \
            } \
        } \
    } \
    cfg = residentSymbolFind(name); \
    p = create(cfg); \
    if (p != 0 && p->isActive()) { \
        p->start(ms); \
        PUBLISH(X) \
    } else { \
        FAIL() \
    } \
    return r; \
}

PLAY_SLOT(fn_80251838, A)
PLAY_ANY(soundEnvStart, B, soundEnvFreeSlot, soundEnvCountPlaying, soundEnvOldestPlaying)
PLAY_ARG(soundEnvStartAt, B, soundEnvFreeSlot, soundEnvCountPlaying, soundEnvOldestPlaying)
PLAY_ANY(soundSfxStart, C, soundSfxFreeSlot, soundSfxCountPlaying, soundSfxOldestPlaying)
PLAY_ARG(soundSfxStartAt, C, soundSfxFreeSlot, soundSfxCountPlaying, soundSfxOldestPlaying)
PLAY_ANY(soundVoiceStart, D, soundVoiceFreeSlot, soundVoiceCountPlaying, soundVoiceOldestPlaying)
PLAY_SLOT(fn_80255E48, D)

}
