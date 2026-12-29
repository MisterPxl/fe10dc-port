#include "game/names.h"
/* Map model: tile data from roof panels, setup, teardown and per-frame environment. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern u8 lbl_804CB830;
extern u8 lbl_804CB834;
extern u8 lbl_803CB770[];
extern char lbl_803694D4[];

extern int sceneryEntryIsBlocking(Mesh*);
extern int sceneryEntryIsDoorClass(Mesh*);
extern int sceneryEntryIsClosed(Mesh*);
extern void sceneryStateReset(void);
extern void sceneryEntryReset(MapEntry18*);
extern int mapObjCountGet(void*);
extern void mapObjEffectDismiss(void*, int);
extern void nodeDestroy(void*);
extern void sceneryNodeTablesDestroy(void);
extern void sheetHandleRelease(void*);
extern void fileEntryRelease(const char*);
#if TARGET_PC
extern FE10_PROTO void sceneryEntrySoundStop(MapEntry18*, ptr32<const void>);
#else
extern void sceneryEntrySoundStop(MapEntry18*, void*);
#endif
extern void gameHeapFree(void*);
extern void fogBuffersRelease(void);
extern void disposFilesFree(const char*);
extern void soundBgmVolumeRamp(f32, f32, int);
extern void soundEnvVolumeRamp(f32, f32, int);
extern void gActorDestroy(void*);
extern void fn_80079210(void*);
extern void heapFreeMainTwin(void*);
extern void residentFileReleaseRef(void*);
#if TARGET_PC
extern FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
extern void fileTableReleaseByHandle(void*);
#endif
extern void fileCachePurgeMem1(void);
#if TARGET_PC
extern FE10_PROTO void gCameraSetDepthRange(f32, f32, p32arg);
#else
extern void gCameraSetDepthRange(f32, f32, int);
#endif
extern void gFogClearMode(void);
#if TARGET_PC
extern FE10_PROTO void gfxClearColourSet(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021754(a0) gfxClearColourSet(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
extern void gfxClearColourSet(void*);
#endif
extern void armyRelationTableBuild(u8*, int);

static inline BOOL InRect(Mesh* m, int x, int y) {
    int x0 = m->x0;
    int y0 = m->y0;
    int x1 = m->x1;
    int y1 = m->y1;
    return x >= x0 && x <= x1 && y >= y0 && y <= y1;
}

BOOL sceneryEntryCoversTile(MapModel* mm, int x, int y) {
    Mesh* m;
    int i;
    if (!(mm->flags & 0x10000000)) return 0;
    m = mm->mesh;
    for (i = 0; i < mm->nMesh; i++, m++) {
        if (sceneryEntryIsBlocking(m) && sceneryEntryIsDoorClass(m) == 0 && sceneryEntryIsClosed(m)) {
            int x0 = m->x0;
            int y0 = m->y0;
            int x1 = m->x1;
            int y1 = m->y1;
            if (x >= x0 && x <= x1 && y >= y0 && y <= y1) return 1;
        }
    }
    return 0;
}


void sceneryPickSightAndWeather(MapModel* mm) {
    switch (mm->flags & 0xC0000) {
    case 0x80000:
        lbl_804CB830 = 1;
        break;
    case 0xC0000:
        lbl_804CB830 = 2;
        break;
    case 0x40000:
        lbl_804CB830 = 3;
        break;
    default:
        lbl_804CB830 = 0;
        break;
    }
    switch (mm->flags & 0x1F00000) {
    case 0x000000: lbl_804CB834 = 0; break;
    case 0x100000: lbl_804CB834 = 1; break;
    case 0x1100000: lbl_804CB834 = 2; break;
    case 0x1500000: lbl_804CB834 = 3; break;
    case 0x200000: lbl_804CB834 = 4; break;
    case 0x300000: lbl_804CB834 = 5; break;
    case 0x400000: lbl_804CB834 = 6; break;
    case 0x500000: lbl_804CB834 = 7; break;
    case 0x600000: lbl_804CB834 = 8; break;
    case 0x700000: lbl_804CB834 = 9; break;
    case 0x1200000: lbl_804CB834 = 10; break;
    case 0x800000: lbl_804CB834 = 11; break;
    case 0x1300000: lbl_804CB834 = 12; break;
    case 0x900000: lbl_804CB834 = 13; break;
    case 0xA00000: lbl_804CB834 = 14; break;
    case 0xB00000: lbl_804CB834 = 15; break;
    case 0xC00000: lbl_804CB834 = 16; break;
    case 0xD00000: lbl_804CB834 = 17; break;
    case 0x1000000: lbl_804CB834 = 18; break;
    case 0xF00000: lbl_804CB834 = 19; break;
    case 0x1400000: lbl_804CB834 = 20; break;
    case 0xE00000: lbl_804CB834 = 21; break;
    default: lbl_804CB834 = 0; break;
    }
}

extern u8* lbl_804CB810;

static inline u8* UnitGet(int id) {
    u8 n = id;
    return n ? lbl_804CB810 + (n - 1) * 0x3F0 : 0;
}

static inline void Reset16(MapModel* mm) {
    int j;
    for (j = 0; j < 16; j++) sceneryEntrySoundStop(&mm->lights[j], 0);
}

static inline u32 MapLoaded(MapModel* mm) { return *(volatile u32*)&mm->flags & 0x40000000; }

/* the map model's handle words are 32-bit slots (Wii addresses on the host) */
#if TARGET_PC
#define FE10_PV(...) ((void*)fe10_p32((u32)(uintptr_t)(__VA_ARGS__)))
#else
#define FE10_PV(...) __VA_ARGS__
#endif
void zmapReleaseResources(MapModel* mm) {
    u32* p = (u32*)mm;
    if (MapLoaded(mm)) {
        int i;
        u32 z;
        u8 tbl[0xB];
        mm->flags &= ~0x40000000;
        for (i = 0; i < mapObjCountGet(lbl_803CB770); i++) {
#if TARGET_PC
            mapObjEffectDismiss(((u8*)fe10_p32(*(u32*)(lbl_803CB770))) + i * 8, 0);
#else
            mapObjEffectDismiss(*(u8**)lbl_803CB770 + i * 8, 0);
#endif
        }
        nodeDestroy(FE10_PV((void*)p[6]));
        nodeDestroy(FE10_PV((void*)p[5]));
        nodeDestroy(FE10_PV((void*)p[4]));
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        sceneryNodeTablesDestroy();
        sheetHandleRelease(FE10_PV((void*)p[0x1F]));
        fileEntryRelease(lbl_803694D4 + 0x17F);
        Reset16(mm);
        switch (mm->xb1) {
        case 0:
            if (p[0x2F]) {
                gameHeapFree(FE10_PV((void*)p[0x2F]));
                p[0x2F] = 0;
            }
            fogBuffersRelease();
            disposFilesFree(mm->name);
            soundBgmVolumeRamp(1.0f, 250.0f, 7);
            soundEnvVolumeRamp(1.0f, 250.0f, 7);
        }
        {
            int k;
            for (k = 0; k < mm->nMesh; k++) gActorDestroy(mm->mesh[k].pos14);
        }
        {
            int k;
            for (k = 0; k < mm->nGroup; k++) gActorDestroy((u8*)&mm->group[k] + 4);
        }
        if (mm->quad) {
            fn_80079210(mm->quad);
            mm->quad = 0;
        }
        if (mm->group) {
            heapFreeMainTwin(mm->group);
            mm->group = 0;
        }
        if (mm->mesh) {
            heapFreeMainTwin(mm->mesh);
            mm->mesh = 0;
        }
        if (mm->x04) {
            residentFileReleaseRef(mm->x04);
            mm->x04 = 0;
        }
        if (p[0]) {
            fileTableReleaseByHandle(FE10_PV((void*)p[0]));
            p[0] = 0;
        }
        mm->nMesh = 0;
        mm->nGroup = 0;
        sceneryStateReset();
        fileCachePurgeMem1();
        gCameraSetDepthRange(2.0f, 2000.0f, 0);
        gFogClearMode();
        z = 0;
        gfxClearColourSet(&z);
        armyRelationTableBuild(tbl, 5);
        for (i = 1; i < 0xFF; i++) {
            u8* u = UnitGet(i);
#if TARGET_PC
            if (((void*)fe10_p32(*(u32*)(u + 0xEC))) && tbl[*(((u8*)fe10_p32(*(u32*)(u + 0xF4))) + 8)]) *(u16*)(u + 0x37E) = 0;
#else
            if (*(void**)(u + 0xEC) && tbl[*(*(u8**)(u + 0xF4) + 8)]) *(u16*)(u + 0x37E) = 0;
#endif
        }
    }
}

#if TARGET_PC
extern FE10_PROTO ptr32<void> databaseTerrainIdFind(void*);
#else
extern void* databaseTerrainIdFind(void*);
#endif
extern void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(char*);
#else
extern int residentSymbolFind(char*);
#endif
extern u8* residentDataFindByName(char*);
extern u8 lbl_803EC898[];

struct MapH {
    u8 pad0[0x100D];
    s8 ter[64 * 64];     /* 0x100D */
    u8 pad200D[0x15422 - 0x200D];
    s16 hgt[0x4000];     /* 0x15422 */
    u8 pad1D422[0x1D42C - 0x1D422];
    s16 hgt2[0x4000];    /* 0x1D42C */
};

extern void sceneryQuadNodeReset(void*);
extern void sceneryQuadNodeDistribute(void*);
extern void sceneryQuadNodeHeightRange(void*);
extern void fn_80010BB0_(void);

} /* extern "C" */
