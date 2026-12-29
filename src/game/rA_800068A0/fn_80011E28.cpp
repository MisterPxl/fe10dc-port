#include "game/names.h"
#include "game/rA_800068A0/types.h"
#include "game/rA_800068A0/gmtab.h"

/* GMaterial.c: allocators for the GX TEV stage / tex map / tex coord / tex mtx
 * / channel / indirect resources used by one material, and texture binding.
 * lbl_80360D24 is the assert string pool ("GMaterial.c" + messages). */

extern "C" {

extern char lbl_80360D24[];
extern void gAssertStub(const char* file, int line, const char* msg);

extern u8 lbl_804CB098;
extern u8 lbl_804CB099;
extern u8 lbl_804CB09A;
extern u8 lbl_804CB09B;
extern u8 lbl_804CB09C;
extern u8 lbl_804CB09D;
extern u8 lbl_804CB09E;

/* GMaterial_AllocTevStage */
u32 gMaterialTevStageAlloc(void) {
    if (lbl_804CB098 >= 0x10) {
        gAssertStub(lbl_80360D24, 0x31, lbl_80360D24 + 0xC);
    }
    return sTev[lbl_804CB098++];
}

/* GMaterial_LastTevStage */
u32 gMaterialTevStageLastTaken(void) {
    if (lbl_804CB098 == 0) {
        return 0x10;
    }
    return sTev[lbl_804CB098 - 1];
}

u32 gMaterialTevStageCount(void) {
    return lbl_804CB098;
}

/* GMaterial_AllocTexMap */
u32 gMaterialTexMapAlloc(void) {
    if (lbl_804CB099 >= 8) {
        gAssertStub(lbl_80360D24, 0x55, lbl_80360D24 + 0x28);
    }
    return sTexMap[lbl_804CB099++];
}

/* GMaterial_LastTexMap */
u32 gMaterialTexMapLastTaken(void) {
    if (lbl_804CB099 == 0) {
        return 0xFF;
    }
    return sTexMap[lbl_804CB099 - 1];
}

/* GMaterial_AllocTexCoord */
u32 gMaterialTexCoordAlloc(void) {
    if (lbl_804CB09A >= 8) {
        gAssertStub(lbl_80360D24, 0x76, lbl_80360D24 + 0x40);
    }
    return sTexCoord[lbl_804CB09A++];
}

/* GMaterial_LastTexCoord */
u32 gMaterialTexCoordLastTaken(void) {
    if (lbl_804CB09A == 0) {
        return 0xFF;
    }
    return sTexCoord[lbl_804CB09A - 1];
}

u32 gMaterialTexCoordCount(void) {
    return lbl_804CB09A;
}

/* GMaterial_AllocTexMtx */
u32 gMaterialTexMatrixAlloc(void) {
    if (lbl_804CB09B >= 0x3C) {
        gAssertStub(lbl_80360D24, 0x9C, lbl_80360D24 + 0x5A);
    }
    return sTexMtx[lbl_804CB09B++];
}

/* GMaterial_LastTexMtx */
u32 gMaterialTexMatrixLastTaken(void) {
    if (lbl_804CB09B == 0) {
        return 0x3C;
    }
    return sTexMtx[lbl_804CB09B - 1];
}

u32 gMaterialIndStageAlloc(void) {
    if (lbl_804CB09C >= 4) {
        gAssertStub(lbl_80360D24, 0xBB, lbl_80360D24 + 0x73);
    }
    return sInd[lbl_804CB09C++];
}

u32 gMaterialIndStageLastTaken(void) {
    if (lbl_804CB09C == 0) {
        return 4;
    }
    return sInd[lbl_804CB09C - 1];
}

u32 gMaterialIndStageCount(void) {
    return lbl_804CB09C;
}

u32 gMaterialTevRegisterAlloc(void) {
    if (lbl_804CB09D >= 3) {
        gAssertStub(lbl_80360D24, 0xDD, lbl_80360D24 + 0x88);
    }
    return sD[lbl_804CB09D++];
}

u32 gMaterialTevRegisterInput(s32 i) {
    switch (i) {
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 6;
    default:
        return 0;
    }
}

u32 gMaterialKonstRegisterAlloc(void) {
    if (lbl_804CB09E >= 4) {
        gAssertStub(lbl_80360D24, 0x11B, lbl_80360D24 + 0xA0);
    }
    return sE[lbl_804CB09E++];
}

u32 gMaterialKonstColourSelect(s32 i) {
    switch (i) {
    case 0:
        return 0xC;
    case 1:
        return 0xD;
    case 2:
        return 0xE;
    case 3:
        return 0xF;
    default:
        return 0xC;
    }
}

u32 gMaterialKonstAlphaSelect(s32 i) {
    switch (i) {
    case 0:
        return 0x1C;
    case 1:
        return 0x1D;
    case 2:
        return 0x1E;
    case 3:
        return 0x1F;
    default:
        return 0x1C;
    }
}

extern void fn_80306B24(u32 stage);
extern void gfxSetIndirectStageCountCached(u32 n);

/* GMaterial_Reset */
void gMaterialResourcesReset(void) {
    u32* p;
    int i;
    lbl_804CB098 = 0;
    lbl_804CB099 = 0;
    lbl_804CB09A = 0;
    lbl_804CB09B = 0;
    lbl_804CB09D = 0;
    lbl_804CB09E = 0;
    if (lbl_804CB09C != 0) {
        p = sTev;
        for (i = 0; i < 8; i++) {
            fn_80306B24(*p);
            p++;
        }
        gfxSetIndirectStageCountCached(0);
        lbl_804CB09C = 0;
    }
}

typedef struct GXTexObj {
    u32 data[8];
} GXTexObj;

typedef struct GXTlutObj {
    u32 data[3];
} GXTlutObj;

#if TARGET_PC
typedef struct GTexPair {   /* TPL file data: native after relocation (fn_800068A0.c) */
    FE10_P32(void) tex;
    FE10_P32(void) tlut;
} GTexPair;
#else
typedef struct GTexPair {
    void* tex;
    void* tlut;
} GTexPair;
#endif

#if TARGET_PC
typedef struct GTexRes {
    u32 x0;
    u32 x4;
    FE10_P32(GTexPair) table;    /* 0x08 */
} GTexRes;
#else
typedef struct GTexRes {
    u32 x0;
    u32 x4;
    GTexPair* table;    /* 0x08 */
} GTexRes;
#endif

typedef struct GTexDesc {
    u16 flags;          /* bit 5: rebuild with mip off and repeat wrap */
    u16 x2;
    u16 index;          /* 0x04 */
} GTexDesc;

#if TARGET_PC
typedef struct GTexCache {
    FE10_P32(GTexRes) res;
    FE10_P32(GTexDesc) desc;
    GXTexObj obj;
} GTexCache;
#else
typedef struct GTexCache {
    GTexRes* res;
    GTexDesc* desc;
    GXTexObj obj;
} GTexCache;
#endif

extern GTexCache lbl_803B7850;

/* GMaterial_ClearTexCache */
void gMaterialTextureCacheReset(void) {
    lbl_803B7850.res = NULL;
    lbl_803B7850.desc = NULL;
}

extern void tplGetTextureObject(GTexRes* res, GXTexObj* obj, u16 index);
extern void tplGetCiTextureAndPalette(GTexRes* res, GXTexObj* obj, GXTlutObj* tlut, u32 name, u32 index);
extern u8 fn_80305E40(GXTexObj* obj);   /* GXGetTexObjMipMap */
extern u32 fn_80305E20(GXTexObj* obj);   /* GXGetTexObjFmt */
extern u16 fn_80305E0C(GXTexObj* obj);   /* GXGetTexObjHeight */
extern u16 fn_80305DF8(GXTexObj* obj);   /* GXGetTexObjWidth */
extern void* fn_80305DEC(GXTexObj* obj); /* GXGetTexObjData */
extern void fn_80305A40(GXTexObj* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrapS, u32 wrapT, u8 mip); /* GXInitTexObj */
extern void fn_80306054(GXTlutObj* tlut, u32 name); /* GXLoadTlut */

#pragma use_lmw_stmw on
/* GMaterial_GetTexObj: caches the last res/desc pair */
GXTexObj* gMaterialTextureObjectLoad(GTexRes* res, GTexDesc* desc) {
    GXTlutObj tlut;
    GXTexObj* obj;
    if (lbl_803B7850.res == res && lbl_803B7850.desc == desc) {
        return &lbl_803B7850.obj;
    }
    lbl_803B7850.res = res;
    obj = &lbl_803B7850.obj;
    lbl_803B7850.desc = desc;
    if (res != NULL) {
        tplGetTextureObject(res, obj, desc->index);
        if (desc->flags & 0x20) {
            fn_80305A40(obj, fn_80305DEC(obj), fn_80305DF8(obj), fn_80305E0C(obj), fn_80305E20(obj), 1, 1, fn_80305E40(obj));
        }
        if (res->table[desc->index].tlut != NULL) {
            tplGetCiTextureAndPalette(res, obj, &tlut, 0, desc->index);
            fn_80306054(&tlut, 0);
        }
    }
    return obj;
}
#pragma use_lmw_stmw off

typedef struct GMatLayer {
    u16 flags;          /* 0x00: bit 7 keeps the stored stage */
    u8 stage;           /* 0x02 */
    u8 type;            /* 0x03 */
    u8 x4[0x1C - 4];
} GMatLayer;

#if TARGET_PC
typedef struct GMatHook {
    u8 type;
    u8 pad[3];
    FE10_P32(void(void* a, void* b, struct GMaterial* m, void* d)) func;
} GMatHook;
#else
typedef struct GMatHook {
    u8 type;
    u8 pad[3];
    void (*func)(void* a, void* b, struct GMaterial* m, void* d);
} GMatHook;
#endif

#if TARGET_PC
typedef struct GMaterial {
    u32 x0;
    u16 x4;
    u8 nLayers;         /* 0x06 */
    u8 flags;           /* 0x07 */
    u8 r, g, b;         /* 0x08 */
    u8 xB;
    u8 xC, xD, xE;
    u8 xF[0x13 - 0xF];
    u8 x13;
    FE10_P32(GMatLayer) layers;  FE10_P32(GMatHook) hooks;    /* 0x18 */
} GMaterial;
#else
typedef struct GMaterial {
    u32 x0;
    u16 x4;
    u8 nLayers;         /* 0x06 */
    u8 flags;           /* 0x07 */
    u8 r, g, b;         /* 0x08 */
    u8 xB;
    u8 xC, xD, xE;
    u8 xF[0x13 - 0xF];
    u8 x13;
    GMatLayer* layers;  /* 0x14 */
    GMatHook* hooks;    /* 0x18 */
} GMaterial;
#endif

/* GMaterial_Fixup */
void materialNodeFinalize(GMaterial* m) {
    int r = 1.25f * m->r;
    int g = 1.25f * m->g;
    int b = 1.25f * m->b;
    int i;
    if (r > 0xFF) {
        r = 0xFF;
    }
    if (g > 0xFF) {
        g = 0xFF;
    }
    if (b > 0xFF) {
        b = 0xFF;
    }
    m->r = r;
    m->g = g;
    m->b = b;
    if (m->nLayers > 1) {
        m->flags |= 0x20;
    }
    for (i = 0; i < m->nLayers; i++) {
        GMatLayer* l = &m->layers[i];
        if (l->type == 5) {
            m->flags |= 0x40;
        }
        if (l->type == 6) {
            m->flags |= 0x80;
        }
        if (l->type == 0) {
            m->flags &= ~0x20;
        }
        if (!(l->flags & 0x80)) {
            l->stage = i + 4;
        }
    }
    if (m->x4 & 0x6000) {
        m->x4 |= 8;
    }
    m->xC = 0;
    m->xD = 0;
    m->xE = 0;
    m->x13 = 0;
}

extern BOOL gMaterialTexEntryStageEmit(void* a, void* b, void* c, GMatLayer* l, void* e);
extern void drawTevStagesSetup(void* a, void* b, void* c, GMaterial* m, void* e);

#pragma use_lmw_stmw on
/* GMaterial_SetupLayers */
void gMaterialTexEntriesEmit(void* a, void* b, void* c, GMaterial* m, void* e) {
    GMatLayer* l;
    int i;
    i = 0;
    for (l = m->layers; i < m->nLayers; i++, l++) {
        if (l->type != 6) {
            if (!gMaterialTexEntryStageEmit(a, b, c, l, e)) {
                return;
            }
        }
    }
}

/* GMaterial_SetupAll */
void gMaterialTexEntriesEmitAndSetup(void* a, void* b, void* c, GMaterial* m, void* e) {
    int i;
    GMatLayer* l;
    i = 0;
    for (l = m->layers; i < m->nLayers; i++, l++) {
        if (l->type != 6) {
            if (!gMaterialTexEntryStageEmit(a, b, c, l, e)) {
                break;
            }
        }
    }
    drawTevStagesSetup(a, b, c, m, e);
}
#pragma use_lmw_stmw off

extern void gfxSetCullModeCached(int mode);

/* GMaterial_SetCull: chooses the cull mode from the object and draw flags */
void gMaterialCullModeSet(u32* obj, GMaterial* m) {
    int t[3] = {1, 2, 0};
    switch ((int)(*obj & 0x18000000)) {
    case 0x08000000:
        t[0] = 2;
        t[1] = 1;
        break;
    case 0x10000000:
        t[2] = 2;
        t[1] = 2;
        t[0] = 2;
        break;
    case 0x18000000:
        t[2] = 1;
        t[1] = 1;
        t[0] = 1;
        break;
    }
    switch (*(u16*)((u8*)m + 8) & 0x1800) {
    case 0x800:
        gfxSetCullModeCached(t[0]);
        return;
    case 0x1000:
        gfxSetCullModeCached(t[1]);
        return;
    case 0x1800:
        gfxSetCullModeCached(t[2]);
        return;
    default:
        gfxSetCullModeCached(t[1]);
        return;
    }
}

#pragma use_lmw_stmw on
/* GMaterial_RunHooks1 */
BOOL gMaterialOverrideHooksRun(u32* a, void* b, GMaterial* m, void* d) {
    int i;
    GMatHook* h;
    if (!(m->flags & 1)) {
        return FALSE;
    }
    if (*a & 0x8000) {
        return FALSE;
    }
    h = m->hooks;
    if (h == NULL) {
        return FALSE;
    }
    for (i = 0; i < 8; i++) {
        if (h->func == NULL) {
            break;
        }
        if (h->type == 1) {
            h->func(a, b, m, d);
        }
        h++;
    }
    return TRUE;
}

/* GMaterial_RunHooks2 */
BOOL gMaterialStageHooksRun(u32* a, void* b, GMaterial* m, void* d) {
    int i;
    GMatHook* h;
    if (!(m->flags & 2)) {
        return FALSE;
    }
    if (*a & 0x8000) {
        return FALSE;
    }
    h = m->hooks;
    if (h == NULL) {
        return FALSE;
    }
    for (i = 0; i < 8; i++) {
        if (h->func == NULL) {
            break;
        }
        if (h->type == 2) {
            h->func(a, b, m, d);
        }
        h++;
    }
    return TRUE;
}

/* GMaterial_RunHooks4 */
BOOL gMaterialPostHooksRun(u32* a, void* b, GMaterial* m, void* d) {
    int i;
    GMatHook* h;
    if (!(m->flags & 4)) {
        return FALSE;
    }
    if (*a & 0x8000) {
        return FALSE;
    }
    h = m->hooks;
    for (i = 0; i < 8; i++) {
        if (h->func == NULL) {
            break;
        }
        if (h->type == 4) {
            h->func(a, b, m, d);
        }
        h++;
    }
    return TRUE;
}
#pragma use_lmw_stmw off

#if TARGET_PC
typedef struct GMatEntry {
    FE10_P32(const char) name;
    u16 flags;
    u8 x6[0x20 - 6];
} GMatEntry;
#else
typedef struct GMatEntry {
    const char* name;
    u16 flags;
    u8 x6[0x20 - 6];
} GMatEntry;
#endif

#if TARGET_PC
typedef struct GMatSet {
    u8 x0[0x34];
    FE10_P32(GMatEntry) entries; /* 0x34 */
    u8 x38[0x54 - 0x38];
    u16 count;          /* 0x54 */
} GMatSet;
#else
typedef struct GMatSet {
    u8 x0[0x34];
    GMatEntry* entries; /* 0x34 */
    u8 x38[0x54 - 0x38];
    u16 count;          /* 0x54 */
} GMatSet;
#endif

static inline BOOL NameStartsWith(const char* a, const char* b) {
    while (*a != 0) {
        if (*b == 0) {
            break;
        }
        if (*a != *b) {
            return FALSE;
        }
        a++;
        b++;
    }
    return TRUE;
}

/* GMatSet_Find: index of the first entry with the name and any mask bit */
int gModelMaterialIndexByName(GMatSet* s, const char* name, u32 mask) {
    if (s != NULL) {
        GMatEntry* e = s->entries;
        int i;
        for (i = 0; i < s->count; i++, e++) {
            if (mask == 0 || (e->flags & mask)) {
                if (name == NULL || NameStartsWith(e->name, name)) {
                    return i;
                }
            }
        }
    }
    return -1;
}

/* GMatSet_Count: entries with any mask bit */
int gModelMaterialCountWithFlags(GMatSet* s, u32 mask) {
    int n = 0;
    if (s != NULL) {
        GMatEntry* e = s->entries;
        int i;
        for (i = 0; i < s->count; i++) {
            if (e->flags & mask) {
                n++;
            }
            e++;
        }
    }
    return n;
}

#if TARGET_PC
extern FE10_PROTO void gMaterialHookAdd(GMatEntry* e, void* a, ptr32<const void>);
#else
extern void gMaterialHookAdd(GMatEntry* e, void* a, void* b);
#endif
extern void gMaterialHookRemove(GMatEntry* e, void* a);
extern GMatEntry* residentSymbolFind(const char* name);

#pragma use_lmw_stmw on
/* GMatSet_ForEachName3: name NULL = all, set NULL = global lookup */
BOOL gModelMaterialHookAddByName(GMatSet* s, const char* name, void* a, void* b) {
    int i;
    GMatEntry* found = NULL;
    if (s != NULL && name == NULL) {
        for (i = 0; i < s->count; i++) {
            gMaterialHookAdd(&s->entries[i], a, b);
        }
        return TRUE;
    }
    if (s == NULL) {
        found = residentSymbolFind(name);
        if (found != NULL) {
            gMaterialHookAdd(found, a, b);
        }
    } else {
        for (i = 0; i < s->count; i++) {
            GMatEntry* e = &s->entries[i];
            if (NameStartsWith(e->name, name)) {
                found = e;
                gMaterialHookAdd(e, a, b);
            }
        }
    }
    return found != NULL;
}

/* GMatSet_ForEachName2 */
void gModelMaterialHookRemoveByName(GMatSet* s, const char* name, void* a) {
    int i;
    if (s != NULL && name == NULL) {
        for (i = 0; i < s->count; i++) {
            gMaterialHookRemove(&s->entries[i], a);
        }
        return;
    }
    if (s == NULL) {
        gMaterialHookRemove(residentSymbolFind(name), a);
    } else {
        for (i = 0; i < s->count; i++) {
            GMatEntry* e = &s->entries[i];
            if (NameStartsWith(e->name, name)) {
                gMaterialHookRemove(e, a);
            }
        }
    }
}
#pragma use_lmw_stmw off

/* GMatSet_Filter: hides entries failing the masks, returns the visible count */
int gModelMaterialsSelect(GMatSet* s, u32 need, u32 reject) {
    int n = 0;
    GMatEntry* e = s->entries;
    int i;
    for (i = 0; i < s->count; i++, e++) {
        ((u8*)e)[7] &= ~0x10;
        if (need != 0 && !(e->flags & need)) {
            ((u8*)e)[7] |= 0x10;
        } else if (reject != 0 && (e->flags & reject)) {
            ((u8*)e)[7] |= 0x10;
        } else {
            n++;
        }
    }
    return n;
}

#if TARGET_PC
extern FE10_PROTO ptr32<void> gSceneCaptureTexturesSize(void);
#else
extern void* gSceneCaptureTexturesSize(void);
#endif
#if TARGET_PC
extern FE10_PROTO ptr32<void> gSceneWarpTextureSize(void);
#else
extern void* gSceneWarpTextureSize(void);
#endif
#if TARGET_PC
extern FE10_PROTO void gSceneCaptureBufferReserve(i32arg);
#else
extern void gSceneCaptureBufferReserve(void* p);
#endif
extern void gSceneCaptureBufferReleaseDeferred(void);

void gModelMaterialCaptureBuffersReserve(GMatSet* s) {
    GMatEntry* e = s->entries;
    int i = 0;
    for (; i < s->count; i++, e++) {
        if (e->flags & 0x400) {
            gSceneCaptureBufferReserve(gSceneCaptureTexturesSize());
        }
        if (e->flags & 0x40) {
            gSceneCaptureBufferReserve(gSceneWarpTextureSize());
        }
    }
}

void gModelMaterialCaptureBuffersRelease(GMatSet* s) {
    GMatEntry* e = s->entries;
    int i = 0;
    for (; i < s->count; i++, e++) {
        if (e->flags & 0x400) {
            gSceneCaptureBufferReleaseDeferred();
        }
        if (e->flags & 0x40) {
            gSceneCaptureBufferReleaseDeferred();
        }
    }
}

typedef struct GRelocEntry {
    u32 x0;
    u8 x4[0x20 - 4];
    u32 x20, x24, x28, x2C;
    u8 x30[4];
} GRelocEntry;

typedef struct GRelocHdr {
    u32 x0;
    u16 flags;          /* 0x04: 0x8000 = relocated */
    u16 count;          /* 0x06 */
    GRelocEntry entries[1];
} GRelocHdr;

/* GReloc_Apply */
void gParticleResourceRelocate(u32 base, GRelocHdr* h) {
    GRelocEntry* e;
    int i;
    if (h->flags & 0x8000) {
        return;
    }
    e = h->entries;
    for (i = 0; i < h->count; i++, e++) {
        if (e->x0 != 0) {
            e->x0 = e->x0 + base;
        }
        if (e->x20 != 0) {
            e->x20 = e->x20 + base;
        }
        if (e->x24 != 0) {
            e->x24 = e->x24 + base;
        }
        if (e->x28 != 0) {
            e->x28 = e->x28 + base;
        }
        if (e->x2C != 0) {
            e->x2C = e->x2C + base;
        }
    }
    h->flags |= 0x8000;
}

extern void gameHeapFree(void* p); /* free */

#if TARGET_PC
typedef struct GBufEntry {
    u8 x0[0xC];
    FE10_P32(void) xC;
    FE10_P32(void) x10;
} GBufEntry;
#else
typedef struct GBufEntry {
    u8 x0[0xC];
    void* xC;
    void* x10;
} GBufEntry;
#endif

typedef struct GBufHdr {
    u8 x0[6];
    u16 count;
} GBufHdr;

#if TARGET_PC
typedef struct GBufSet {
    u8 x0[0x30];
    FE10_P32(GBufHdr) hdr;       FE10_P32(GBufEntry) entries; /* 0x34 */
} GBufSet;
#else
typedef struct GBufSet {
    u8 x0[0x30];
    GBufHdr* hdr;       /* 0x30 */
    GBufEntry* entries; /* 0x34 */
} GBufSet;
#endif

#if TARGET_PC
typedef struct GBufOwner {
    u8 x0[0x54];
    FE10_P32(GBufSet) set;       /* 0x54 */
} GBufOwner;
#else
typedef struct GBufOwner {
    u8 x0[0x54];
    GBufSet* set;       /* 0x54 */
} GBufOwner;
#endif

#pragma use_lmw_stmw on
/* GBufOwner_Free */
void gParticleStateFree(GBufOwner* o) {
    GBufSet* set = o->set;
    if (set != NULL) {
        int i;
        GBufHdr* h;
        GBufEntry* e;
        e = set->entries;
        h = set->hdr;
        if (e != NULL) {
            for (i = 0; i < h->count; i++, e++) {
                if (e->xC != NULL) {
                    gameHeapFree(e->xC);
                    e->xC = NULL;
                }
                if (e->x10 != NULL) {
                    gameHeapFree(e->x10);
                    e->x10 = NULL;
                }
            }
            gameHeapFree(set->entries);
            set->entries = NULL;
        }
        gameHeapFree(o->set);
        o->set = NULL;
    }
}
#pragma use_lmw_stmw off

}
