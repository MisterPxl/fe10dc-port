#include "game/names.h"
#include "game/rF_8017F400/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif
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
    u8 x0; s8 x1, x2; u8 x3; s8 x4, x5, x6, x7;
    s16 x8; s16 xA; f32 xC; FE10_P32(MDef) def;
    MH h;
    u32 xC8; u8 xCC, xCD; s8 xCE, xCF;
} MObj;
#else
typedef struct MObj {
    u8 x0; s8 x1, x2; u8 x3; s8 x4, x5, x6, x7;
    s16 x8; s16 xA; f32 xC; MDef* def;
    MH h;
    u32 xC8; u8 xCC, xCD; s8 xCE, xCF;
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


typedef struct Vc { f32 x, y, z; } Vc;
typedef struct C4 { u8 r, g, b, a; } C4;
extern void tplGetTextureObject(void*, void*, int);
extern void gfxLoadTextureObjectCached(void*, int);
extern void gfxSetCullModeCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void fn_803128AC(f32, f32, f32, void*);
extern void* sharedCameraViewMtx(void);
extern void fn_80312378(void*, void*, void*);
extern void fn_80307E48(void*, int);
extern void gfxSetCurrentMatrixCached(int);
extern void gfxSetDepthModeCached(int, int, int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetAlphaCompareCached(int, int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void objectLocalMatrixBuild(void*, void*);
extern void fn_80312DB4(void*, Vc*, Vc*);
extern void unitBuildAnimMatrix(f32, f32, f32, f32, f32, int, void*);
extern void fn_80307F10(void*, int, int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void mapSplatColourAtByRecord(f32, f32, C4, int);
extern void gSceneDrawPassSet(int);
extern const Vc lbl_8036E988;
extern void gAnimClockAdvance(void*);
extern int gActorHasEventId(void*, int);
extern void gActorSetAlpha(void*, u8);
extern void sceneryEntryMatrixUpdate(MObj*, f32, f32, f32, f32);
extern void sceneCallbackRegister(int, int, void*, void*);
extern void gModelQueueLayers(void*);
extern void gModelCaptureMaterialsQueue(void*);
extern void sceneryEntryNodeHeightUpdate(MObj*);
void overlay2dDraw(u8* o);

void overlay2dDraw(u8* o) {
    u8 tex[0x20];
    u8 m2[0x30];
    u8 m1[0x30];
    u8 mtx[0x30];
#if TARGET_PC
    tplGetTextureObject(((void*)fe10_p32(*(u32*)((u8*)sceneryRootGet() + 0x7C))), tex, 0);
#else
    tplGetTextureObject(*(void**)((u8*)sceneryRootGet() + 0x7C), tex, 0);
#endif
    gfxLoadTextureObjectCached(tex, 0);
    gfxSetCullModeCached(2);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetTextureGeneratorCountCached(1);
    fn_803128AC(0.0f, 0.0f, -0.01f, m1);
    fn_80312378(sharedCameraViewMtx(), m1, m2);
    fn_80307E48(m2, 0);
    gfxSetCurrentMatrixCached(0);
    gfxSetDepthModeCached(1, 3, 0);
    gfxSetBlendModeCached(1, 4, 5, 7);
    gfxSetAlphaCompareCached(7, 0, 1, 7, 0);
    gfxSetCombinerOpCached(0, 0);
    objectLocalMatrixBuild(o + 0x20, mtx);
    {
    Vc v = lbl_8036E988;
    f32 x, y;
    fn_80312DB4(mtx, &v, &v);
    x = v.x;
    y = v.y;
    {
    u8 a = o[0x1F];
    unitBuildAnimMatrix(x, y, 0.5f, 0.5f, 0.0f, 0, m2);
    fn_80307F10(m2, 0x1E, 0);
    gfxSetTextureCoordGenCached(0, 0, 0, 0x1E);
    {
    C4 c = {0xFF, 0xFF, 0xFF, a};
    mapSplatColourAtByRecord(x, y, c, 1);
    }
    }
    }
    gSceneDrawPassSet(-1);
}

int sceneryEntryUpdate(MObj* o, u32 need, u32 skip) {
    MDef* d = o->def;
    MH* h = &o->h;
    if (d->fl & skip) return 0;
    if (need != (need & d->fl)) return 0;
    if (o->x0 & 4) return 0;
    if ((d->fl & 0x400) && !(o->x0 & 0x10)) {
        if (o->x8 > 0) {
#if TARGET_PC
            o->x8 -= fe10_calm_tick();   /* pause between two sways */
#else
            o->x8--;
#endif
        } else {
#if TARGET_PC
            fe10_calm_step(h);   /* animated map props */
#else
            gAnimClockAdvance(h);
#endif
            if ((h->fl & 2) || gActorHasEventId(h, 0x37)) {
                u8* a = gActorOwnerClip(h);
                if (d->fl & 0x800000) {
                    void* tbl[0x40];
                    int n = gAnimEventEntriesWithId(gActorOwnerClip(h), 0x37, tbl);
                    if (d->fl & 0x4000) n--;
                    if (n > 0) {
                        gAnimSetTime(h, (int)*(u16*)tbl[randStir() % n]);
                        gActorPoseUpdate(h);
                    }
                }
                if (d->fl & 0x400000) {
                    int len = *(int*)(a + 0x18) - *(int*)(a + 0x14);
                    if (d->fl & 0x800000) {
                        int hl = len / 2;
                        len = hl + randStir() % hl;
                        o->xA = 64.0f * (f32)(randStir() % 0x168);
                        {
                        u8 s = 64.0f * ((f32)((randStir() & 0x1FF) + 0x200) / 1024.0f);
                        o->x3 = s;
                        }
                        sceneryEntryMatrixUpdate(o, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                    o->x8 = len;
                }
            }
        }
    }
    if (o->x0 & 0x60) return 0;
    if (d->fl & 0x10000000) {
        u8 v = o->xCD;
        gActorSetAlpha(&o->h, v);
        sceneryEntryMatrixUpdate(o, 0.0f, 0.0f, 0.0f, 0.0f);
        if (v == 0) return 0;
    }
    if (d->fl & 0x10000) sceneCallbackRegister(3, 0x84, (void*)overlay2dDraw, o);
    if (d->fl & 0x400) gActorPoseUpdate(h);
    gModelQueueLayers(h);
    if (o->x0 & 2) gModelCaptureMaterialsQueue(h);
    if (d->fl & 0x2000000) sceneryEntryNodeHeightUpdate(o);
    return 1;
}

}
