#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* map object init from the map stream */
typedef struct MDef { u8 pad[0xB8]; u32 fl; } MDef;
#if TARGET_PC
typedef struct MH { u32 fl; FE10_P32(void) x4; u8 pad[0x54]; f32 x5C; u8 pad60[0xC8 - 0x74]; } MH;
#else
typedef struct MH { u32 fl; void* x4; u8 pad[0x54]; f32 x5C; u8 pad60[0xC8 - 0x74]; } MH;
#endif
#if TARGET_PC
typedef struct MObj {
    u8 x0, x1, x2, x3; s8 x4, x5, x6, x7;
    u16 x8; s16 xA; f32 xC; FE10_P32(MDef) def;
    MH h;
    u32 xC8; u8 xCC, xCD, xCE, xCF;
} MObj;
#else
typedef struct MObj {
    u8 x0, x1, x2, x3; s8 x4, x5, x6, x7;
    u16 x8; s16 xA; f32 xC; MDef* def;
    MH h;
    u32 xC8; u8 xCC, xCD, xCE, xCF;
} MObj;
#endif
#if TARGET_PC
typedef struct MMap { u8 pad[8]; FE10_P32(u8) defs; u8 padC[0xB1 - 0xC]; u8 xB1; } MMap;
#else
typedef struct MMap { u8 pad[8]; u8* defs; u8 padC[0xB1 - 0xC]; u8 xB1; } MMap;
#endif
extern MMap* sceneryRootGet(void);
extern void gActorReset(void*);
extern u8 bufReadU8(void*);
extern u16 bufReadBE16(void*);
extern f32 bufReadF32(void*);
extern void gActorBuffersAllocate(void*);
extern void* gActorOwnerMeshData(void*);
extern void gActorSetDrawPriority(void*, int);
#if TARGET_PC
extern FE10_PROTO struct GEntry20 * gAnimAncestorFindEntry(void*, const char*);
#else
extern int gAnimAncestorFindEntry(void*, const char*);
#endif
extern int gModelMaterialIndexByName(void*, const char*, int);
extern int gModelMaterialCountWithFlags(void*, int);
extern u8* gActorOwnerClip(void*);
extern int gAnimEventEntriesWithId(void*, int, void*);
extern u32 randStir(void);
extern void gAnimSetTime(void*, f32);
extern void gActorPoseUpdate(void*);
extern int kind5NodeExists(int, int, int);
extern void gActorLightGroupSet(void*, int);
extern int gAnimEventCount(void*, int, u16*);
extern char lbl_8036E9AC[];

static inline void L4(MObj* o, int& any) { int y; int x; for (y = o->x5; y <= o->x7; y++) { for (x = o->x4; x <= o->x6; x++) { if (kind5NodeExists(9, (s8)x, (s8)y)) any = 1; } } }
void* sceneryEntryRead(MObj* o, void* st) {
    MMap* m = sceneryRootGet();
    MH* h = &o->h;

    u16 di;
    u8 rot;
    MDef* d;
    void* mdl;

    f32 sc;
    gActorReset(h);
    o->x0 = bufReadU8(&st);
    o->x1 = bufReadU8(&st);
    o->x2 = bufReadU8(&st);
    rot = bufReadU8(&st);
    o->xCE = bufReadU8(&st);
    o->xCF = bufReadU8(&st);
    di = bufReadBE16(&st);
    o->x4 = bufReadU8(&st);
    o->x5 = bufReadU8(&st);
    o->x6 = bufReadU8(&st);
    o->x7 = bufReadU8(&st);
    sc = bufReadF32(&st);
    o->x3 = bufReadU8(&st);
    bufReadU8(&st);
    bufReadU8(&st);
    bufReadU8(&st);
    d = (MDef*)(m->defs + di * 0xC0);
    o->x8 = 0;
    o->def = d;
    o->xC8 = 0;
    o->xCC = 0xFF;
    o->xCD = 0;
    o->xC = sc;
    o->xA = 64.0f * (f32)(0x168 - (rot * 0x168 >> 8));
    h->x4 = (u8*)d + 4;
    if (d->fl & 0x200) {
        h->fl |= 0x40000;
        gActorBuffersAllocate(h);
    }
    mdl = gActorOwnerMeshData(h);
    switch (m->xB1) {
    case 0:
        gActorSetDrawPriority(h, 0x81);
        if (d->fl & 0x10) gActorSetDrawPriority(h, 0x80);
        if (d->fl & 0x80) gActorSetDrawPriority(h, 0x8B);
        if (d->fl & 0x40) gActorSetDrawPriority(h, 0x8C);
        if (d->fl & 0x20000) gActorSetDrawPriority(h, 0x8A);
        if (d->fl & 0x2000) {
            gActorSetDrawPriority(h, 0x93);
            if (gAnimAncestorFindEntry(h, lbl_8036E9AC + 0x1D) == 0) h->fl |= 0x80, h->fl |= 0xA0000000;
        }
        if (d->fl & 0x800) gActorSetDrawPriority(h, 0x94);
        if (d->fl & 0x20) gActorSetDrawPriority(h, 0x95);
        break;
    case 1: case 2: case 3:
        gActorSetDrawPriority(h, 0x86);
        if (gModelMaterialIndexByName(mdl, lbl_8036E9AC + 0x27, 0) >= 0) gActorSetDrawPriority(h, 0x82);
        if (d->fl & 0x4000000) gActorSetDrawPriority(h, 0x93);
        if (d->fl & 0x20) gActorSetDrawPriority(h, 0x95);
        if (d->fl & 0x80) gActorSetDrawPriority(h, 0x8B);
        break;
    }
    if (d->fl & 0x40) h->fl |= 0x30000;
    if (d->fl & 0x40020000) o->x0 |= 4;
    if (gModelMaterialCountWithFlags(mdl, 0x400) > 0) o->x0 |= 2;
    if (d->fl & 0x800000) {
        MH* g = &o->h;
        u8* a = gActorOwnerClip(g);
        if (a != 0) {
            u32 len = *(int*)(a + 0x18) - *(int*)(a + 0x14);
            if (d->fl & 0x4000) {
                void* tbl[0x40];
                int n = gAnimEventEntriesWithId(gActorOwnerClip(g), 0x37, tbl);
                int v;
                if (n > 0) v = *(u16*)tbl[n - 1];
                else v = -1;
                if (v > 0) len = v - *(int*)(a + 0x14);
            }
            gAnimSetTime(g, (f32)(*(int*)(a + 0x14) + randStir() % len));
            gActorPoseUpdate(g);
        }
    }
    if (d->fl & 0x40000) {
        int any = 0;
        int i;
        int j;
        for (i = o->x4; i <= o->x6; i++) {
            if (kind5NodeExists(9, (s8)i, (s8)(o->x5 - 1))) any = 1;
            if (kind5NodeExists(9, (s8)i, (s8)(o->x7 + 1))) any = 1;
        }
        for (j = o->x5; j <= o->x7; j++) {
            if (kind5NodeExists(9, (s8)(o->x4 - 1), (s8)j)) any = 1;
            if (kind5NodeExists(9, (s8)(o->x6 + 1), (s8)j)) any = 1;
        }
        L4(o, any);
        if (!any) {
            gAnimSetTime(&o->h, -1.0f);
            gActorPoseUpdate(&o->h);
        }
    }
    gActorLightGroupSet(h, 0);
    {
    u8* a = gActorOwnerClip(h);
    if (a != 0) {
        u16 v;
        if (gAnimEventCount(a, 0x19, &v) && v != 0) h->x5C = (f32)v / 100.0f;
        gActorPoseUpdate(h);
    }
    }
    return st;
}
}
