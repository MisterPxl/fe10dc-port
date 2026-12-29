#include "game/names.h"
/* mapOverviewTileToPoint (round 22, agent r22b): class `sched`, 4 masked words differ.
 * Proposed name: MiniMap::CellToTexel(x, y, out). Map cell (x, y) to minimap texture
 * coordinates: s = tw / w; out = s * (cell centre - (origin - half extent)), out->z = 0;
 * returns 0 when the point falls outside [0, tw] on either axis.
 * Built with tools/equiv/mkself.py from ../fn_801386AC.cpp and the wip/near.cpp section.
 * Differences: the two int-to-float conversions and the origin loads are scheduled a few
 * slots apart (same instructions per block). symcheck --anon --xargs: 7 blocks, 0 differ.
 */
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
void mapOverviewCopyToTexture(void);

void mapOverviewProcInit(u8* p);

void mapOverviewProcDtor(u8* p);

void mapOverviewCreateForMap(MapModel* mm, int a, int b, void* c);

void mapOverviewRelease(void);

void mapOverviewTextureInit(void* a, void* b);

void scenerySoundsStopAll(MapModel* mm, void* m);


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
void scenerySoundsPause(MapModel* mm, void* a);

void scenerySoundsResume(MapModel* mm, void* a);

void sceneryWaterLevelUpdate(MapModel* mm);


static inline int CountBlocks(MapModel* mm) {
    int n = 0;
    int i;
    for (i = 0; i < mm->nMesh; i++) {
        u32 f = mm->mesh[i].group->flags;
        if ((f & 0x10) == 0 && (f & 0x10000000) == 0x10000000) n++;
    }
    return n;
}
MapModel* sceneryCreate(u8 a);


} /* extern "C" */


/* ---- from build/tmp/r22b/fr_386b.cpp ---- */
extern "C" {
extern "C" {
BOOL mapOverviewTileToPoint(void* a, int x, int y, Vec* out) {
    f32 zero = 0.0f;
    MiniMap* m = lbl_804CB85C;
    f32 tw = m->tw;
    f32 s = tw / m->w;
    f32 fx = s * ((0.5f + x) - -(m->w * 0.5f - m->x));
    f32 fy = s * ((0.5f + y) - -(m->h * 0.5f - m->y));
    out->z = zero;
    out->x = fx;
    out->y = fy;
    if (fx < zero || fy < zero || fx > tw || fy > tw) return 0;
    return 1;
}
}
}
