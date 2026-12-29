#include "game/names.h"
/* Team/ally pair lists, 80112C84..8011337C. */
#include "game/rH_80112B48/map.h"
#pragma auto_inline off

extern "C" {

extern u8* personRecordByName(void*);
extern void* personRecordById(int);
extern void streamWriteU32Be(void*, int);
extern void streamWriteU16(void*, int);
extern void streamWriteU8(void*, int);
extern int streamReadU32Be(void*);
extern int streamReadU16Be(void*);
extern int streamReadU8(void*);
extern void* nameRegistryPidName(void*, int);
extern void* lbl_804CBFC8;
extern void mapUnitsAndFogRefresh(Map*);
extern void mapPlaneFill(Map*, int, int);
extern u8* sceneryRootGet(void);
extern int sceneryMapBorderGet(u8*);
extern void sceneryRefreshTerrainAfterChange(u8*, int);
extern Map lbl_803EC898;

#if TARGET_PC
/* host: KiznaData records used in place in the file: big-endian pointer fields */
struct PairEnt {
    FE10_BP32(void) a;
    FE10_BP32(void) b;
    u8 c;
    u8 d;
};
#else
struct PairEnt {
    void* a;
    void* b;
    u8 c;
    u8 d;
};
#endif

#if TARGET_PC
/* lbl_803EC418 is a runtime array with native 32-bit slots (fn_80112F64.cpp), not file data */
struct PairEntR { FE10_P32(void) a; FE10_P32(void) b; u8 c; u8 d; };
#else
#define PairEntR PairEnt
#endif
extern PairEnt* lbl_804CB7E4;
extern PairEntR lbl_803EC418[];
extern int lbl_804CB800;

#if TARGET_PC
struct UnitH {
    u8 pad0[0xEC];
    FE10_P32(void) ec;
};
#else
struct UnitH {
    u8 pad0[0xEC];
    void* ec;
};
#endif

void entryListResolveRecords(void) {
    PairEnt* e;
    for (e = lbl_804CB7E4; e->a; e++) {
        e->a = personRecordByName(e->a);
        e->b = personRecordByName(e->b);
    }
}

void bondRecordsWrite(void* w) {
    PairEntR* e;
    int i;
    streamWriteU32Be(w, lbl_804CB800);
    e = lbl_803EC418;
    for (i = 0; i < lbl_804CB800; i++) {
        streamWriteU16(w, *(u16*)((u8*)e->a + 0x1c));
        streamWriteU16(w, *(u16*)((u8*)e->b + 0x1c));
        streamWriteU8(w, e->c);
        streamWriteU8(w, e->d);
        e++;
    }
}

static inline void* PairMap(void* map, int id) {
    return personRecordByName(nameRegistryPidName(map, (u16)id));
}

void bondRecordsRead(void* r) {
    PairEntR* e;
    void* map = lbl_804CBFC8;
    int i;
    lbl_804CB800 = streamReadU32Be(r);
    e = lbl_803EC418;
    for (i = 0; i < lbl_804CB800; i++) {
        if (map) {
            e->a = PairMap(map, streamReadU16Be(r));
            e->b = PairMap(map, streamReadU16Be(r));
        } else {
            e->a = personRecordById((u16)streamReadU16Be(r));
            e->b = personRecordById((u16)streamReadU16Be(r));
        }
        e->c = streamReadU8(r);
        e->d = streamReadU8(r);
        e++;
    }
}

void scriptMapStep(void) {
    mapUnitsAndFogRefresh(&lbl_803EC898);
}

void mapGridInitFromScenery(Map* m) {
    u8* g = sceneryRootGet();
    m->w = g[0x4c];
    m->h = g[0x4d];
    m->x0 = sceneryMapBorderGet(g);
    m->x1 = m->w - sceneryMapBorderGet(g);
    m->y0 = sceneryMapBorderGet(g);
    m->y1 = m->h - sceneryMapBorderGet(g);
    m->cur = m->cost;
    mapPlaneFill(m, 0, 0);
    sceneryRefreshTerrainAfterChange(g, 1);
}

}
