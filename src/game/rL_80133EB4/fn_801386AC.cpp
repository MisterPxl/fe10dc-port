#include "game/names.h"
/* Map model: minimap render target, global object, sound and misc. queries. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

#if TARGET_PC
struct MiniMap {
    f32 x, y, w, h;  /* 0x00 */
    f32 tw, th;      /* 0x10 */
    u8 pad18[4];
    FE10_P32(void) tex;       /* 0x1C */
};
#else
struct MiniMap {
    f32 x, y, w, h;  /* 0x00 */
    f32 tw, th;      /* 0x10 */
    u8 pad18[4];
    void* tex;       /* 0x1C */
};
#endif

extern MiniMap* lbl_804CB85C;
extern MapModel* lbl_804CB860;
extern volatile u32 lbl_804CB5F4;
extern u8 lbl_804CB830;
extern char lbl_803694D4[];
extern u8 lbl_803EC898[];
extern u8 lbl_80386090[];

extern void screenRectCopyToTexture(int, int, int, int, int, int, void*, int, int);
#if TARGET_PC
extern FE10_PROTO void gCameraResetScreenRect(p32arg);
#else
extern void gCameraResetScreenRect(int);
#endif
extern void gLightsUploadCacheInvalidate(void);
extern void* gCameraGetActive(void);
extern void gCameraSetActive(void*);
extern void gCameraReset(void*);
extern void* heapAllocFileCacheMode(int, const char*, int);
extern void* heapAllocActive(int, const char*, int);
extern void gCameraRenderCommandsClear(void*);
extern void gameHeapFree(void*);
extern void fn_80079210(void*);
extern void nodeTableDestroyByScript(void*);
extern void sceneCallbackRegister(int, int, void*, void*);
#if TARGET_PC
extern FE10_PROTO void mapOverviewCameraSetup(void *);
#else
extern void mapOverviewCameraSetup(void);
#endif
extern void mapOverviewCopyToTexture(void);
extern void sceneryEntryUpdate(Mesh*, int, int);
extern void fn_80305A40(void*, void*, u16, u16, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
extern void mapOverviewCreate(MapModel*, void*, f32, f32, f32, f32, f32, f32);
extern void sceneryStateReset(void);
extern void sceneryEntryTableInit(MapModel*);
extern void sceneryEntryReset(MapEntry18*);
#if TARGET_PC
extern FE10_PROTO void sceneryEntrySoundStop(MapEntry18*, ptr32<const void>);
#else
extern void sceneryEntrySoundStop(MapEntry18*, void*);
#endif
extern void* sceneryEntrySoundSlotGet(MapEntry18*);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(const char*);
#else
extern int residentSymbolFind(const char*);
#endif
extern int* residentDataFindByName(const char*);
extern int fn_80291188(const char*, const char*);
extern void fn_80290DDC(char*, const char*, ...);
extern void* stringConcatShared(char*, const char*, const char*);
extern int fileTableFlagsOfName(void*);
#if TARGET_PC
extern FE10_PROTO void filePreloadByName(void*, ptr32<const void>);
#else
extern void filePreloadByName(void*, void*);
#endif
extern Mesh* sceneryNthEntryByFlags(MapModel*, int, u32, u32);
extern void sceneryEntrySetLampLevel(Mesh*, int, int);
extern void sceneryEntrySoundVolumeSet(void*, f32);

void mapOverviewCopyToTexture(void) {
    int w = (int)lbl_804CB85C->tw;
    int h = (int)lbl_804CB85C->th;
    screenRectCopyToTexture(0, 0, w, h, w, h, lbl_804CB85C->tex, 4, 1);
    gCameraResetScreenRect(0);
    gLightsUploadCacheInvalidate();
}

void mapOverviewProcInit(u8* p) {
    u8* v;
#if TARGET_PC
    *(u32*)(p + 0x54) = fe10_c32((const void*)(gCameraGetActive()));
#else
    *(void**)(p + 0x54) = gCameraGetActive();
#endif
    v = (u8*)heapAllocFileCacheMode(-0x150, lbl_803694D4 + 0x103, 0);
    gCameraSetActive(v);
    gCameraReset(v);
#if TARGET_PC
    *(u32*)(v + 0x120) = fe10_c32((const void*)(heapAllocFileCacheMode(-0x4000, lbl_803694D4 + 0x103, 0)));
#else
    *(void**)(v + 0x120) = heapAllocFileCacheMode(-0x4000, lbl_803694D4 + 0x103, 0);
#endif
    *(u16*)(v + 0x126) = 0x400;
    gCameraRenderCommandsClear(v);
#if TARGET_PC
    *(u32*)(p + 0x58) = fe10_c32((const void*)(v));
#else
    *(u8**)(p + 0x58) = v;
#endif
    lbl_804CB5F4 |= 8;
}

void mapOverviewProcDtor(u8* p) {
    u8* v;
#if TARGET_PC
    gCameraSetActive(((void*)fe10_p32(*(u32*)(p + 0x54))));
#else
    gCameraSetActive(*(void**)(p + 0x54));
#endif
#if TARGET_PC
    v = ((u8*)fe10_p32(*(u32*)(p + 0x58)));
#else
    v = *(u8**)(p + 0x58);
#endif
#if TARGET_PC
    gameHeapFree(((void*)fe10_p32(*(u32*)(v + 0x120))));
#else
    gameHeapFree(*(void**)(v + 0x120));
#endif
#if TARGET_PC
    *(u32*)(v + 0x120) = fe10_c32((const void*)(0));
#else
    *(void**)(v + 0x120) = 0;
#endif
    gameHeapFree(v);
    lbl_804CB5F4 &= ~8;
}

void mapOverviewCreateForMap(MapModel* mm, int a, int b, void* c) {
    mapOverviewCreate(mm, c, (s32)mm->x4c / 2.0f, (s32)mm->x4d / 2.0f, (s32)(mm->x4c - mm->xb0 * 2), (s32)(mm->x4d - mm->xb0 * 2), a, b);
}

void mapOverviewRelease(void) {
    if (lbl_804CB85C) {
        nodeTableDestroyByScript(lbl_80386090);
        gameHeapFree(lbl_804CB85C->tex);
        lbl_804CB85C->tex = 0;
        if (lbl_804CB85C) {
            fn_80079210(lbl_804CB85C);
            lbl_804CB85C = 0;
        }
    }
}

void mapOverviewTextureInit(void* a, void* b) {
    fn_80305A40(b, lbl_804CB85C->tex, (u16)lbl_804CB85C->tw, (u16)lbl_804CB85C->th, 4, 0, 0, 0);
    fn_80305C94(b, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
}

void scenerySoundsStopAll(MapModel* mm, void* m) {
    int i;
    for (i = 0; i < 16; i++) sceneryEntrySoundStop(&mm->lights[i], m);
}

#if TARGET_PC
class SndObj {   /* MWCC-layout object: 32-bit vptr at +0 (fe10/vcall.h) */
public:
    uint32_t fe10_vt;
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v28(void* a) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a); }
    void v2C(void* a) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a); }
};
#else
class SndObj {
public:
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28(void*);
    virtual void v2C(void*);
};
#endif

void scenerySoundsPause(MapModel* mm, void* a) {
    int i;
    for (i = 0; i < 16; i++) {
        SndObj* o = (SndObj*)sceneryEntrySoundSlotGet(&mm->lights[i]);
        if (o && o->v10()) o->v28(a);
    }
}

void scenerySoundsResume(MapModel* mm, void* a) {
    int i;
    for (i = 0; i < 16; i++) {
        SndObj* o = (SndObj*)sceneryEntrySoundSlotGet(&mm->lights[i]);
        if (o && o->v10()) o->v2C(a);
    }
}

void sceneryWaterLevelUpdate(MapModel* mm) {
    int i;
    *(f32*)((u8*)mm + 0x78) = 0.0f;
    if (mm->flags & 0x20) {
        for (i = 0; i < mm->nMesh; i++) {
            Mesh* m = MeshAt(mm, i);
            if (m->group->flags & 0x80) {
                f32 v = 0.0f;
                switch (mm->xb1) {
                case 0:
                    v = m->minz;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    v = m->maxy;
                    break;
                }
                *(f32*)((u8*)mm + 0x78) = v;
                return;
            }
        }
    }
}

static inline int CountBlocks(MapModel* mm) {
    int n = 0;
    int i;
    for (i = 0; i < mm->nMesh; i++) {
        u32 f = mm->mesh[i].group->flags;
        if ((f & 0x10) == 0 && (f & 0x10000000) == 0x10000000) n++;
    }
    return n;
}

MapModel* sceneryCreate(u8 a) {
    lbl_804CB860 = (MapModel*)heapAllocActive(0x294, lbl_803694D4 + 0x103, 0);
    sceneryEntryTableInit(lbl_804CB860);
    lbl_804CB860->xb1 = a;
    return lbl_804CB860;
}

} /* extern "C" */
