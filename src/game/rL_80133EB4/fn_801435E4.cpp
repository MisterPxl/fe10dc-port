#include "game/names.h"
/* Mostly process callbacks for map screens: phase banner, fades, weather, screen capture. */
#include "game/rL_80133EB4/map3d.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern u8 lbl_803CAB38[];
extern u8 lbl_80386540[];
extern u8 lbl_803865F0[];
extern u8 lbl_80386618[];
extern u8 lbl_80386670[];
extern u8 lbl_80386698[];
extern u8 lbl_803866C0[];
extern u8 lbl_80369AF8[];
extern char lbl_80369B30[];
extern u8 lbl_804CB830;
extern u8 lbl_804CB870;
extern u8 lbl_804CB871;
extern u16 lbl_804CB872;
extern u16 lbl_804CB874;
extern void* lbl_80413F00[3];

extern MapModel* sceneryRootGet(void);
extern u32 sceneryIsLoaded(void);
extern void sceneryEntriesRemoveHook(MapModel*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void sceneryEntriesSetHookByFlags(MapModel*, p32arg, void*, int, int, p32arg);
#else
extern void sceneryEntriesSetHookByFlags(MapModel*, int, void*, int, int, int);
#endif
extern void gameHeapFree(void*);
extern void sceneCallbackRegister(int, int, void*, void*);
extern void mapWaterRippleStep(void*);
extern void mapWaterReflectionRender(void);
extern void* procFindByScript(void*);
extern void nodeUnblock(void*);
extern void* procCreate(void*, void*);
extern void* spriteCreateActive(void*, void*);
extern void* procChildSpawnByPriority(void*, void*);
extern void nodeTableDestroyByScript(void*);
extern void sheetHandleRelease(void*);
extern void* sheetLoad(void*);
extern u8 lerpInt(int, int, int, int);
extern f32 lerpFloat(f32, f32, f32, f32);
extern f32 easeOutCurve(f32, f32, f32, f32, int);
extern void bgmStopByChapterName(int);
extern void bgmMuteFlagClearThunk(void);
extern void effectRecordPreload(const char*);
extern int effectRecordIsLoaded(const char*);
extern u8* gameDataSettingsPtr(void*);
extern void copyDoubleWords(void*, void*, u32);
extern void DCFlushRange(void*, u32);
extern void fogBufferRebuild(void);
extern void textureBuffersBlend(int);
extern void fogLayerRenderSetUp(void);

#if TARGET_PC
struct SndV {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
};
#else
struct SndV {
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(int);
};
#endif
extern SndV* soundEnvSlotGet(s8);

#if TARGET_PC
struct PA { u8 pad0[0x30]; u8 x30; s8 x31; u8 pad32[6]; FE10_P32(void) x38; FE10_P32(void) x3c; FE10_P32(void) x40; FE10_P32(void) x44; FE10_P32(void) x48; FE10_P32(void) x4c; FE10_P32(void) x50; FE10_P32(void) x54; FE10_P32(void) x58; FE10_P32(void) x5c; };
#else
struct PA { u8 pad0[0x30]; u8 x30; s8 x31; u8 pad32[6]; void* x38; void* x3c; void* x40; void* x44; void* x48; void* x4c; void* x50; void* x54; void* x58; void* x5c; };
#endif

void procMapShaderDtor(PA* p) {
    MapModel* mm = sceneryRootGet();
    if (mm) sceneryEntriesRemoveHook(mm, 0, 0);
    p->x3c = 0;
    p->x40 = 0;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
    p->x5c = 0;
    gameHeapFree(p->x38);
    p->x38 = 0;
    gameHeapFree(p->x44);
    p->x44 = 0;
}

#if TARGET_PC
struct PB { u8 pad0[0x30]; u32 t; f32 x34; u8 pad38[4]; FE10_P32(void) x3c; };
#else
struct PB { u8 pad0[0x30]; u32 t; f32 x34; u8 pad38[4]; void* x3c; };
#endif

void procMapShaderUpdate(PB* p) {
    MapModel* mm;
#if TARGET_PC
    if (fe10_calm_tick())   /* ripples */
#endif
    mapWaterRippleStep(p);
    if (p->x3c) sceneCallbackRegister(0, 0x42, mapWaterReflectionRender, 0);
    mm = sceneryRootGet();
    if (mm) {
#if TARGET_PC
        p->x34 += 0.01f * fe10_calm_tick();   /* scrolling water */
        p->t += ((u8*)mm)[0x65] * fe10_calm_tick();
#else
        p->x34 += 0.01f;
        p->t += ((u8*)mm)[0x65];
#endif
    }
}

#if TARGET_PC
struct PC { u8 pad0[0x30]; u8 x30; s8 x31; u8 pad32[2]; f32 x34; f32 x38; f32 x3c; f32 x40; f32 x44; f32 x48; f32 x4c; FE10_P32(void) x50; };
#else
struct PC { u8 pad0[0x30]; u8 x30; s8 x31; u8 pad32[2]; f32 x34; f32 x38; f32 x3c; f32 x40; f32 x44; f32 x48; f32 x4c; void* x50; };
#endif
struct WeatherProc { u8 pad0[0x30]; u8 x30; u8 x31; u8 x32; u8 x33; u8 x34; u8 pad35; u16 x36; f32 x38; f32 x3c; f32 x40; u8 pad44[0x54 - 0x44]; Vec v54; Vec v60; u8 pad6C[0x78 - 0x6C]; u8 c[4]; u32 x7c; };

void sandStormLayersDtor(PC* p) {
    sheetHandleRelease(p->x50);
    if (p->x31 >= 0) {
        SndV* s = soundEnvSlotGet(p->x31);
        if (s && s->v10()) s->v24(0);
    }
}

void procMapSnowDtor(PA* p) {
    SndV* s;
#if TARGET_PC   /* ParticleList: Wii layout, 32-bit slots */
    u32* b = (u32*)(void*)p->x3c;
    if (b) {
        if (b) {
            gameHeapFree(fe10_p32(b[0]));
            b[0] = 0;
            gameHeapFree(fe10_p32(b[1]));
            b[1] = 0;
            gameHeapFree(b);
        }
#else
    void** b = (void**)p->x3c;
    if (b) {
        if (b) {
            gameHeapFree(b[0]);
            b[0] = 0;
            gameHeapFree(b[1]);
            b[1] = 0;
            gameHeapFree(b);
        }
#endif
        p->x3c = 0;
    }
    sheetHandleRelease(p->x38);
    if (p->x31 >= 0) {
        s = soundEnvSlotGet(p->x31);
        if (s && s->v10()) s->v24(0);
    }
}

extern void heapFreeMainTwin(void*);
#if TARGET_PC
struct PD { u8 pad0[0x38]; s8 x38; u8 pad39[3]; FE10_P32(void) x3c; FE10_P32(void) x40; FE10_P32(void) x44; FE10_P32(void) x48; };
#else
struct PD { u8 pad0[0x38]; s8 x38; u8 pad39[3]; void* x3c; void* x40; void* x44; void* x48; };
#endif

void procKanekoRainDtor(PD* p) {
    heapFreeMainTwin(p->x48);
    heapFreeMainTwin(p->x44);
    heapFreeMainTwin(p->x40);
    sheetHandleRelease(p->x3c);
    if (p->x38 >= 0) {
        SndV* s = soundEnvSlotGet(p->x38);
        if (s && s->v10()) s->v24(0);
    }
}

#if TARGET_PC
struct PE { u8 pad0[0x30]; FE10_P32(u8) x30; };
#else
struct PE { u8 pad0[0x30]; u8* x30; };
#endif

void procMapWaveUpdate(PE* p) {
    WeatherProc* w = (WeatherProc*)procFindByScript(lbl_80386540);
    u8* o = p->x30;
    if (o) {
        if (w->x30) {
#if TARGET_PC
            *(u32*)(((u8*)fe10_p32(*(u32*)(o + 0x30))) + 0x18) &= ~0x10;
#else
            *(u32*)(*(u8**)(o + 0x30) + 0x18) &= ~0x10;
#endif
        } else {
#if TARGET_PC
            *(u32*)(((u8*)fe10_p32(*(u32*)(o + 0x30))) + 0x18) |= 0x10;
#else
            *(u32*)(*(u8**)(o + 0x30) + 0x18) |= 0x10;
#endif
        }
    }
}

extern struct Color4 { u8 r, g, b, a; } lbl_804CA720;
extern u8 lbl_804CA721;
extern u8 lbl_804CA722;
extern u8 lbl_804CA723;
struct Vec2I {
    int x, y, z;
    f32 fx() { return *(f32*)&x; }
    f32 fy() { return *(f32*)&y; }
    f32 fz() { return *(f32*)&z; }
};

static inline void SetC4(WeatherProc* w, const Color4& c) {
    w->c[0] = c.r;
    w->c[1] = c.g;
    w->c[2] = c.b;
    w->c[3] = c.a;
}

struct PF { u8 pad0[0x30]; int a; int b; int n; int t; };

void procWeatherAlphaUpdate(PF* p) {
    WeatherProc* w;
    p->t++;
    if (p->t > p->n) {
        p->t = p->n;
        nodeUnblock(p);
    }
    w = (WeatherProc*)procFindByScript(lbl_80386540);
    w->x34 = lerpInt(p->a, p->b, p->n, p->t);
}

void procWeatherAlphaSpawn(WeatherProc* w, int from, int to, int n) {
    if (n == 0) {
        w->x34 = to;
    } else {
        PF* p = (PF*)procCreate(lbl_803865F0, w);
        p->a = from;
        p->b = to;
        p->n = n;
        w->x34 = from;
    }
}

static inline const char* PhaseEid(void) {
    switch (lbl_803CAB38[0x11]) {
    case 0: return lbl_80369B30;
    case 1: return lbl_80369B30 + 0x10;
    case 2: return lbl_80369B30 + 0x1F;
    case 3: return lbl_80369B30 + 0x2E;
    }
    return 0;
}

void phaseBannerEffectPreload(void) {
    bgmStopByChapterName(0xFA);
    bgmMuteFlagClearThunk();
    effectRecordPreload(PhaseEid());
}

void phaseBannerSelectResource(void* p) {
    if (effectRecordIsLoaded(PhaseEid())) nodeUnblock(p);
}

extern void effectFadeOutStart(void*, int);

void procPhaseBannerWaitStep(u8* p) {
    int* t = (int*)(p + 0x48);
    *t -= 1;
    if (*t == 0) {
        nodeUnblock(p);
    } else if (lbl_804CB5B8->v48() & 0x400) {
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)(p + 0x4C)))) effectFadeOutStart(((void*)fe10_p32(*(u32*)(p + 0x4C))), 0x14);
#else
        if (*(void**)(p + 0x4C)) effectFadeOutStart(*(void**)(p + 0x4C), 0x14);
#endif
        nodeUnblock(p);
    }
}

void phaseChangeRumble(void) { lbl_804CB5B8->vA8(10); }

struct Banner { u8 pad0[0x30]; int t; int a; f32 x38; f32 x3c; u8 pad40[4]; int n; };

void procPhaseBannerFadeInStep(Banner* p) {
    p->t++;
    p->x38 = easeOutCurve(-256.0f, 0.0f, p->n, p->t, 2);
    p->a = lerpFloat(0.0f, 255.0f, p->n, p->t);
    if (p->t >= p->n) nodeUnblock(p);
}

void procPhaseBannerFadeOutStep(Banner* p) {
    p->t--;
    p->x38 = easeOutCurve(256.0f, 0.0f, p->n, p->t, 2);
    p->a = lerpFloat(0.0f, 255.0f, p->n, p->t);
    if (p->t <= 0) nodeUnblock(p);
}

extern u8* lbl_804CB814;

void procPhaseChangeSpawn(void* parent) {
#if TARGET_PC
    u8* u = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + lbl_803CAB38[0x11] * 0xC)));
#else
    u8* u = *(u8**)(lbl_804CB814 + lbl_803CAB38[0x11] * 0xC);
#endif
    while (u) {
        u32 f = *(u32*)(u + 0x10C);
#if TARGET_PC
        u = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
        u = *(u8**)(u + 0xE8);
#endif
        if (!(f & 4)) goto found;
    }
    return;
found:
    spriteCreateActive(lbl_80386618, parent);
    if ((*(u32*)gameDataSettingsPtr(lbl_803CAB38) & 3) == 2 && *(u32*)(gameDataSettingsPtr(lbl_803CAB38) + 4) >> 31) {
        procCreate(lbl_80386670, parent);
    }
}

void fogLayersSetUpAll(void) {
    if (lbl_804CB830 == 0) {
        sceneryEntriesRemoveHook(sceneryRootGet(), 0, fogLayerRenderSetUp);
    } else {
        sceneryEntriesSetHookByFlags(sceneryRootGet(), 0, fogLayerRenderSetUp, 0, 0, 2);
    }
}

struct PG { u8 pad0[0x60]; int t; };

void fogRingSyncAndRebuild(PG* p) {
    void* d;
    int i;
    p->t = 0;
    for (i = 1; i < 3; i++) {
        d = lbl_80413F00[(lbl_804CB871 + i) % 3];
        copyDoubleWords(d, lbl_80413F00[lbl_804CB871], 0x2000);
        DCFlushRange(d, 0x2000);
    }
    fogBufferRebuild();
    lbl_804CB871 = (u8)(lbl_804CB871 + 1) % 3;
}

void fogSightBlendUpdate(PG* p) {
    p->t++;
    textureBuffersBlend((u8)lerpFloat(0.0f, 128.0f, 16.0f, p->t));
    if (p->t == 0x10) nodeUnblock(p);
}

static inline BOOL IsShadowMode(void) { return lbl_804CB830 == 1 || lbl_804CB830 == 2; }

void procMapSightChangedSpawn(void* parent) {
    if (sceneryIsLoaded()) {
        if (IsShadowMode()) {
            procChildSpawnByPriority(lbl_80386698, parent);
            procChildSpawnByPriority(lbl_803866C0, parent);
        }
    }
}

void fogBuffersRelease(void) {
    int i;
    nodeTableDestroyByScript(lbl_803866C0);
    nodeTableDestroyByScript(lbl_80386698);
    for (i = 0; i < 3; i++) {
        gameHeapFree(lbl_80413F00[i]);
        lbl_80413F00[i] = 0;
    }
    lbl_804CB870 = 0;
}

} /* extern "C" */
