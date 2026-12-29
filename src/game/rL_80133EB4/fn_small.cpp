#include "game/names.h"
/* Small leaf functions and one-line wrappers across the region. */
#include "game/rL_80133EB4/types.h"
#pragma auto_inline off

extern "C" {

struct Color { u8 r, g, b, a; };
extern u8 lbl_804CB830;
extern u8 lbl_804CB839;
extern u8 lbl_804CB83A;
extern u8 lbl_804CB83B;
extern Color lbl_804CB83C;
extern u8 lbl_804CB834;
extern u32 lbl_804CB700;

struct Sc;
extern Sc* lbl_804CB860;
#if TARGET_PC
#if TARGET_PC
extern FE10_PROTO int sceneryCollectAdjacent(void*, void*, void*, int);
#else
extern FE10_PROTO void sceneryCollectAdjacent(void*, p32arg, p32arg, int);
#endif
#else
extern void sceneryCollectAdjacent(void*, int, int, int);
#endif
extern void zmapReleaseResources(Sc*);
extern void gameHeapFree(void*);
extern void buildRockStep2(void*);
extern void procBuildRockBoulderStep(void*);
extern void rockBreak(void*);
extern void mapShaderHooksInstall(void*);
extern void sandStormLayersUpdate(void*);
extern void particlePoolStep(void*);
extern void rainEffectStep(void*);
extern void nodeDestroyChildren(void*);
extern void unitsRefreshMapPositionsActiveArmies(void);
extern void mapQuakeCameraShakeStep(void*);
extern void nodeDestroy(void*);
#if TARGET_PC
extern FE10_PROTO void* procCreate(void*, p32arg);
#else
extern void* procCreate(void*, int);
#endif
extern void nodeTableDestroyByScript(void*);
extern void procScriptGotoState(void*, int);
extern void* procChildSpawnByPriority(void*, void*);
extern void effectRecordPreload(void*);
extern void sceneryRefreshTerrainAfterChange(Sc*, int);
extern void weatherNodeSetKind(void*, int);
extern void weatherSparksFromLamps(void*);
#if TARGET_PC
extern FE10_PROTO void sceneryTerrainRebuildRoofsOpen(void*, ptr32<const void>);
#else
extern void sceneryTerrainRebuildRoofsOpen(void*, void*);
#endif
extern void sceneryEntryDoorOpenInstant(void*, int);
extern void sceneryEntryDoorCloseInstant(void*, int);
extern void sceneCallbackRegister(int, int, void*, void*);
extern void mapTerrainOverlayDraw(void);
extern void cursorPathArrowDraw(void*);
extern void cursorPathSelectTile(void*, int, int);
#if TARGET_PC
extern FE10_PROTO void cursorPathToDirections(void*, p32arg);
#else
extern void cursorPathToDirections(void*, int);
#endif
extern void moveTrailRebase(void*, int);
extern void gLightsUploadCacheInvalidate(void);
#if TARGET_PC
extern FE10_PROTO void gLightsUpload(p32arg);
#else
extern void gLightsUpload(int);
#endif
extern int gMaterialTevStageLastTaken(void);
#if TARGET_PC
extern FE10_PROTO void mapWarpTextureSetup(p32arg);
#else
extern void mapWarpTextureSetup(int);
#endif
extern void sheetHandleRelease(void*);
#if TARGET_PC
extern FE10_PROTO void sceneryEntriesRemoveHook(Sc*, p32arg, void*);
#else
extern void sceneryEntriesRemoveHook(Sc*, int, void*);
#endif
extern void mapCloudDraw(void);
extern void textureBuffersBlend(int);
extern void* procFindByScript(void*);
extern void tplLoadAndBindFlags(void*, void*, int);
extern void filePreloadByName(void*, int);
extern void fileTableIsReady(void*);
extern void fadeOverlayStartMapped(u8, int);

extern u8 lbl_80386158[];
extern u8 lbl_80386174[];
extern u8 lbl_803861A0[];
extern u8 lbl_803697B4[];
extern u8 lbl_80386320[];
extern u8 lbl_8038634C[];
extern u8 lbl_80386378[];
extern u8 lbl_803863E8[];
extern u8 lbl_80386468[];
extern u8 lbl_80386698[];
extern u8 lbl_803866C0[];
extern u8 lbl_80369BBC[];
extern void* lbl_804CB868;
extern void* lbl_804CB86C;
extern void* lbl_804CB880;
extern f32 lbl_804CB854;
extern f32 lbl_804CB858;

struct Cam { u8 pad0[8]; f32 x8; u8 padC[4]; f32 x10; };
extern Cam* lbl_804CB85C;

void mapSightSet(u8 x) { lbl_804CB830 = x; }

void mapHazeSet(
#if TARGET_PC
u8 a, u8 b, u8 c, Color d
#else
u8 a, u8 b, u8 c, const Color& d
#endif
) {
    lbl_804CB839 = a;
    lbl_804CB83A = b;
    lbl_804CB83B = c;
    lbl_804CB83C = d;
}

#if TARGET_PC
struct T50 { u8 pad0[8]; FE10_P32(struct N50) n; u8 padC[0x50 - 0xC]; s16 cnt; s16 cnt52; };
#else
struct T50 { u8 pad0[8]; struct N50* n; u8 padC[0x50 - 0xC]; s16 cnt; s16 cnt52; };
#endif
struct N50 { u8 pad0[0xB8]; u32 flags; u8 padBC[4]; };

u8 sceneryMapBorderGet(u8* p) { return p[0xB0]; }

int sceneryAnyEntryHasFlags(T50* p, u32 m) {
    int i;
    N50* n = p->n;
    for (i = 0; i < p->cnt; i++) {
        if (n->flags & m) return 1;
        n++;
    }
    return 0;
}

#if TARGET_PC
int sceneryCollectAdjacentFresh(void* a, void* b, void* c) { return sceneryCollectAdjacent(a, b, c, 0); }
#else
void sceneryCollectAdjacentFresh(void* a, int b, int c) { sceneryCollectAdjacent(a, b, c, 0); }
#endif

f32 mapOverviewPixelsPerTile(void) {
    Cam* c = lbl_804CB85C;
    f32 n = c->x10;
    f32 d = c->x8;
    return n / d;
}

#if TARGET_PC
struct E18 { u8 pad0[0x14]; FE10_P32(void) key; };
#else
struct E18 { u8 pad0[0x14]; void* key; };
#endif
struct T114 { u8 pad0[0x114]; E18 e[16]; };

E18* sceneryFindSoundSlotByEntry(T114* t, void* key) {
    E18* e;
    int i;
    if (key) {
        e = t->e;
        for (i = 0; i < 16; i++) {
            if (e->key == key) return &t->e[i];
            e++;
        }
    }
    return 0;
}

#if TARGET_PC
struct T1C { u8 pad0[0x1C]; FE10_P32(void) tbl[8]; u32 w[4]; };
#else
struct T1C { u8 pad0[0x1C]; void* tbl[8]; u32 w[4]; };
#endif

void sceneryReflectModelsClear(T1C* t) {
    int i;
    for (i = 0; i < 8; i++) t->tbl[i] = 0;
}

void sceneryReflectModelAdd(T1C* t, void* x) {
    int i;
    for (i = 0; i < 8; i++) {
        if (t->tbl[i] == x) return;
        if (t->tbl[i] == 0) {
            t->tbl[i] = x;
            return;
        }
    }
}

void* sceneryReflectModelGet(T1C* t, int i) { return t->tbl[i]; }

void sceneryClearEffectHandles(T1C* t) {
    int i;
    for (i = 0; i < 4; i++) t->w[i] = 0;
}

struct M0D { u8 pad0[0x14]; u32 flags; u8 pad18[0xD0 - 0x18]; };
#if TARGET_PC
struct T0D { u8 pad0[0xC]; FE10_P32(M0D) m; u8 pad10[0x52 - 0x10]; s16 n; };
#else
struct T0D { u8 pad0[0xC]; M0D* m; u8 pad10[0x52 - 0x10]; s16 n; };
#endif

void sceneryToggleEntryFlags(T0D* t, u32 x) {
    M0D* m = t->m;
    int i;
    for (i = 0; i < t->n; i++) {
        m->flags ^= x;
        m++;
    }
}

struct O31 { u8 pad0[0x31]; u8 x31; };
#if TARGET_PC
struct H18 { u8 pad0[0x18]; FE10_P32(O31) o; };
#else
struct H18 { u8 pad0[0x18]; O31* o; };
#endif

static inline void O31Draw(O31* o, int mode) {
    if (mode != o->x31) weatherNodeSetKind(o, mode);
    weatherSparksFromLamps(o);
}

void sceneryRootFree(void) {
    zmapReleaseResources(lbl_804CB860);
    gameHeapFree(lbl_804CB860);
    lbl_804CB860 = 0;
}

Sc* sceneryRootGet(void) { return lbl_804CB860; }

#if TARGET_PC
struct Sc { u8 pad0[0x10]; u32 x10; u8 pad14[0x60 - 0x14]; u8 x60; u8 pad61[0xB4 - 0x61]; u32 : 30; u32 bit30 : 1; u32 pad_b0_bit31 : 1; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Sc { u8 pad0[0x10]; u32 x10; u8 pad14[0x60 - 0x14]; u8 x60; u8 pad61[0xB4 - 0x61]; u32 pad_b0_bit31 : 1; u32 bit30 : 1; };
#endif

u32 sceneryMapProcGet(void) {
    Sc* s = lbl_804CB860;
    if (s == 0) return 0;
    return s->x10;
}

u32 sceneryIsLoaded(void) {
    Sc* s = lbl_804CB860;
    if (s == 0) return 0;
    return s->bit30;
}

void procMapRoofDtor(void) {
    Sc* s = sceneryRootGet();
    if (s) sceneryRefreshTerrainAfterChange(s, 0);
}

void mapRoofProcStart(void* x, int parent) {
    if (parent == 0) parent = 3;
    sceneryTerrainRebuildRoofsOpen(procCreate(lbl_80386158, parent), x);
}

void procMapRoofKill(void) { nodeTableDestroyByScript(lbl_80386158); }

void procMapQuakeUpdate(void* p) { mapQuakeCameraShakeStep(p); }

void procMapQuakeKill(void) { nodeTableDestroyByScript(lbl_80386174); }

#if TARGET_PC
struct P18 { u8 pad0[0x18]; FE10_P32(void) x18; };
#else
struct P18 { u8 pad0[0x18]; void* x18; };
#endif
void procBuildEventSkipUpdate(P18* p) {
    if (lbl_804CB700 & 0x8001) nodeDestroy(p->x18);
}

void procBuildEventSkipSpawn(int parent) { procCreate(lbl_803861A0, parent); }

void effectPreloadPitfall(void) { effectRecordPreload(lbl_803697B4 + 0x10); }

int rockFallStepDone(void* p) {
    procScriptGotoState(p, 1);
    return 1;
}

void procBuildRockStepThunk(void* p) { buildRockStep2(p); }
void procBuildRockUpdate(void* p) { procBuildRockBoulderStep(p); }
void procBuildRockBreakThunk(void* p) { rockBreak(p); }

#if TARGET_PC
struct W70 { u8 pad0[0x30]; FE10_P32(u8) w[16]; int n; u32 x74; };
#else
struct W70 { u8 pad0[0x30]; u8* w[16]; int n; u32 x74; };
#endif
void procBuildRoofCloseStep(W70* p) {
    int i;
    p->x74 = 0;
    for (i = 0; i < p->n; i++) {
        p->w[i][0] &= ~0xC;
    }
}

#if TARGET_PC
struct P30 { u8 pad0[0x30]; FE10_P32(void) x30; };
#else
struct P30 { u8 pad0[0x30]; void* x30; };
#endif

void procBuildDoorOpenDtor(P30* p) {
    if (sceneryIsLoaded()) sceneryEntryDoorOpenInstant(p->x30, 1);
}

void procBuildDoorOpenSpawn(void* x, void* parent) { ((P30*)procChildSpawnByPriority(lbl_80386320, parent))->x30 = x; }

void procBuildDoorCloseDtor(P30* p) {
    if (sceneryIsLoaded()) sceneryEntryDoorCloseInstant(p->x30, 1);
}

void procBuildDoorCloseSpawn(void* x, void* parent) { ((P30*)procChildSpawnByPriority(lbl_8038634C, parent))->x30 = x; }

void buildTBoxEffectPreload(void) { effectRecordPreload(lbl_803697B4 + 0xA4); }

void procBuildTBoxSpawn(void* x, void* parent) { ((P30*)procChildSpawnByPriority(lbl_80386378, parent))->x30 = x; }

void procMoveLimitViewDtor(void) {}

void moveLimitViewStart(void) {
    P30* p = (P30*)procCreate(lbl_803863E8, 4);
    p->x30 = 0;
    lbl_804CB700 |= 0x400;
}

void moveLimitViewStop(void) {
    nodeTableDestroyByScript(lbl_803863E8);
    lbl_804CB700 &= ~0x400;
}

void mapTerrainOverlayRegister(void) { sceneCallbackRegister(3, 0x91, mapTerrainOverlayDraw, 0); }

extern u8 lbl_80413C48[];

void cursorPathBegin(u8 a, u8 b, u8 c) {
    lbl_80413C48[0] = a;
    lbl_80413C48[0x40] = b;
    lbl_80413C48[0x80] = c;
    lbl_80413C48[0xC0] = 0x14;
    lbl_80413C48[0x100] = 0;
}

void cursorPathSelectTileThunk(s8 a, s8 b) { cursorPathSelectTile(lbl_80413C48, a, b); }

void cursorPathArrowDrawRegister(void) { sceneCallbackRegister(3, 0x92, cursorPathArrowDraw, lbl_80413C48); }

void cursorPathToDirectionsThunk(int a) { cursorPathToDirections(lbl_80413C48, a); }

void cursorPathShiftEntriesThunk(s8 a) { moveTrailRebase(lbl_80413C48, a); }

void markingEffectsDestroy(void) {
    if (lbl_804CB868) {
        nodeDestroy(lbl_804CB868);
        lbl_804CB868 = 0;
    }
    if (lbl_804CB86C) {
        nodeDestroy(lbl_804CB86C);
        lbl_804CB86C = 0;
    }
}

#if TARGET_PC
struct P14 { u8 pad0[0x14]; FE10_P32(u8) x14; };
#else
struct P14 { u8 pad0[0x14]; u8* x14; };
#endif
void mapFieldLightsUpload(void) {
    gLightsUploadCacheInvalidate();
    gLightsUpload(0);
}

void mapWarpStageAddIfEnabled(void) {
    Sc* s = sceneryRootGet();
    if (s && (s->x60 & 1)) {
        mapWarpTextureSetup(gMaterialTevStageLastTaken());
    }
}

void procMapShaderStep(void* p) { mapShaderHooksInstall(p); }

void
#if TARGET_PC
*
#endif
procMapShaderSpawn(
#if TARGET_PC
void* parent
#else
int parent
#endif
) {
#if TARGET_PC
return procCreate(lbl_80386468, parent);
#else
procCreate(lbl_80386468, parent);
#endif
}

#if TARGET_PC
struct P38 { u8 pad0[0x38]; FE10_P32(void) x38; };
#else
struct P38 { u8 pad0[0x38]; void* x38; };
#endif
void procMapCloudDtor(P38* p) {
    sceneryEntriesRemoveHook(sceneryRootGet(), 0, mapCloudDraw);
    sheetHandleRelease(p->x38);
}

void sandStormLayersUpdateThunk(void* p) { sandStormLayersUpdate(p); }
void procMapSnowUpdate(void* p) { particlePoolStep(p); }
void procKanekoRainUpdate(void* p) { rainEffectStep(p); }

void procMapWaveDtor(P30* p) {
    if (p->x30) nodeDestroy(p->x30);
}

void procMapWeatherDtor(void* p) { nodeDestroyChildren(p); }
void procMapWeatherUpdate(void) {}

struct P3C { u8 pad0[0x3C]; u32 x3C; };
void procWeatherAlphaStep(P3C* p) { p->x3C = 0; }

struct Q58 { u8 pad0[0x31]; u8 x31; u8 pad32[0x58 - 0x32]; f32 x58; u8 pad5C[0x64 - 0x5C]; f32 x64; };
void weatherSpawnHeightShift(Q58* q, f32 d) {
    switch (q->x31) {
    case 7:
    case 8:
    case 9:
    case 0x13:
        q->x58 += d;
        q->x64 += d;
    }
}

#if TARGET_PC
struct PA4 { u8 pad0[0x30]; FE10_P32(struct PA4b) p; };
#else
struct PA4 { u8 pad0[0x30]; struct PA4b* p; };
#endif
#if TARGET_PC
struct PA4b { u8 pad0[0xA4]; FE10_P32(struct PA4c) c; };
#else
struct PA4b { u8 pad0[0xA4]; struct PA4c* c; };
#endif
struct PA4c { u8 pad0[0x4C]; u32 x4C; };
void phaseEffectClearLink(PA4* p) { p->p->c->x4C = 0; }

void procMapSightChangedDtor(void) { textureBuffersBlend(0x80); }

struct P60 { u8 pad0[0x60]; u32 x60; };
void procFrameCounterReset(P60* p) { p->x60 = 0; }

void procUnitSightChangedDtor(void) { unitsRefreshMapPositionsActiveArmies(); }

int visionRefreshPending(void) {
    if (procFindByScript(lbl_80386698)) return 1;
    return procFindByScript(lbl_803866C0) != 0;
}

void* talkTplGet(void) { return lbl_804CB880; }

void talkTplLoad(void) { tplLoadAndBindFlags(&lbl_804CB880, lbl_80369BBC, 0x80); }
void talkTplPreload(void) { filePreloadByName(lbl_80369BBC, 0x80); }
void talkTplIsReady(void) { fileTableIsReady(lbl_80369BBC); }

struct S2 { u8 pad0[0x1C]; u8 pad1C[0x19C - 0x1C]; s8 x19c[0x200 - 0x19C]; s8 x200; u8 pad201[7]; u32 x208[5]; u32 x21C[9]; u32 x240; };

u32 talkCurrentSlotObject(u8* p) {
    int i = (s8)p[0x200];
    if (i < 0) return 0;
    i = (s8)(p + i)[0x19C];
    if (i < 0) return 0;
    return *(u32*)(p + 0x208 + i * 4);
}

u32 talkActiveSlotObjectOrDefault(u8* p) {
    if (p[0x1E8] != 0) return *(u32*)(p + 0x21C);
    if (*(u32*)(p + 0x240) == 0) return *(u32*)(p + 0x21C);
    return *(u32*)(p + 0x240);
}

void messageCmdSelectSlot(u8* p, int i) {
    if (p[0x1E8] != 0) return;
    *(u32*)(p + 0x240) = *(u32*)(p + 0x21C + i * 4);
}

u8* talkSlotRecordAddress(u8* p) { return p + (s8)p[0x200] * 0x18 + 0x1C; }

extern u8 lbl_804181AC[];
void talkFadeModeApply(void) { fadeOverlayStartMapped(lbl_804181AC[0x1F2], 0x320); }

u32 talkBackgroundGet(void) { return *(u32*)(lbl_804181AC + 0x14); }

void talkHookNop(void) {}
void talkSubsystemInitNop(void) {}

} /* extern "C" */
