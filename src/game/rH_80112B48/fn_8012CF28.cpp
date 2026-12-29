#include "game/names.h"
/* Unit table loops: apply something to every unit of a side, 8012CC80..8012E3A4. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern void armyRelationTableBuild(void*, int);
extern void armyListRemove(void*, Unit*);
extern void armyListAddBack(void*, Unit*);
extern void armyListInit(void*, int);
extern void armyListBuildFromUnits(void*);
extern void unitChangeArmy(Unit*, int);
extern void unitSetTilePosition(Unit*, int, int);
extern void* residentSymbolFind(void*);
extern Unit* unitFindGroupLeader(Unit*);
extern void unitSaveToStream(Unit*, void*);
extern int unitLoadFromStream(Unit*, void*);
extern void unitRecordReset(Unit*, int);
extern u8* saveGameBlockAddress(void);
extern void unitModelFilesPreload(Unit*, int);
extern void unitModelStart(Unit*, int);
extern void unitModelStop(Unit*, int);
extern void unitMapPositionRefresh(Unit*);
extern void unitFigureMatrixUpdate(Unit*);
extern void unitModelAnimAdvance(Unit*);
extern void unitAnimTick(Unit*);
extern void unitFigureDraw(Unit*);
extern void unitFigureTintedDraw(Unit*);
extern void unitFadeLevelStep(void);
extern void unitShadowCallbackRegister(void);
extern void unitMarkerOverlayRegister(void);
extern void unitShadowBlobsRender(void);
#if TARGET_PC
extern FE10_PROTO void mapGlowCallbackRegister(p32arg);
#else
extern void mapGlowCallbackRegister(int);
#endif
extern int unitModelFilesReady(Unit*);
extern int unitAnimLowHpModeCheck(Unit*);
extern void* unitGetFaceId(Unit*);
extern void facePreloadForId(void*, int);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(Unit*, int, int, int, p32arg);
#else
extern void unitAnimRecordStart(Unit*, int, int, int, int);
#endif
extern void nodeUnblock(void*);
extern void* spriteCreateActive(void*, void*);
extern u64 savedTimestampGetStub(u64);
extern u32 lbl_804CB5F4;
extern u32 lbl_804CA710;
extern void* memset(void*, int, u32);
extern void* lbl_804CA4D8;
extern char lbl_80369258[];
extern u8 lbl_80385E20[];
extern u8 lbl_80385E44[];

#if TARGET_PC
struct Team {
    FE10_P32(Unit) head;
    FE10_P32(Unit) tail;
    int n;
};
#else
struct Team {
    Unit* head;
    Unit* tail;
    int n;
};
#endif

extern Team* lbl_804CB814;

static inline void SideSet(u8* tbl, const u8* a) {
    for (; *a != 0xff; a++) {
        tbl[*a] = 1;
    }
}

Unit* unitFindAtTile(int x, int y) {
    u8 tbl[0xb];
    int i;
    armyRelationTableBuild(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]] && !(v->flags & 0x80000001C) && x == v->x && y == v->y) {
            return v;
        }
    }
    return 0;
}

int unitsCountByArmyMask(u32 t) {
    u8 tbl[0xb];
    int n = 0;
    int i;
    armyRelationTableBuild(tbl, (u8)t);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            n++;
        }
    }
    return n;
}

Unit* armyGetFirstUnit(int i) {
    return lbl_804CB814[i].head;
}

Unit* armyFirstUnitGroupLeader(int i) {
    Unit* u = lbl_804CB814[i].head;
    if (u) {
        return unitFindGroupLeader(u);
    }
    return 0;
}

static inline Unit* FindUnit(Person* p) {
    if (p == 0) {
        return 0;
    }
    {
        Team* t = lbl_804CB814;
        int i;
        for (i = 0; i < 0xb; i++) {
            Unit* u;
            for (u = t->head; u; u = u->next) {
                if (u->person && u->person == p) {
                    return u;
                }
            }
            t++;
        }
    }
    return 0;
}

Unit* armyFindHeroUnit(int k) {
    Unit* h = FindUnit((Person*)residentSymbolFind(lbl_80369258));
    Unit* u;
    Unit* r = 0;
    for (u = lbl_804CB814[k].head; u; u = u->next) {
        if (skillTableHasName(u->skills, lbl_804CA4D8)) {
            r = u;
            if (u == h) {
                break;
            }
        }
    }
    return r;
}

void unitsSaveAll(void* w) {
    int off = 0;
    int i;
    for (i = 0; i < 0xfe; i++) {
        unitSaveToStream((Unit*)((u8*)lbl_804CB810 + off), w);
        off += 0x3f0;
    }
}

#define FOR_SIDE(n, body)                                  \
    {                                                      \
        u8 tbl[0xb];                                      \
        int i;                                             \
        armyRelationTableBuild(tbl, n);                               \
        for (i = 1; i <= 0xfe; i++) {                      \
            Unit* v = UnitGet(i);                          \
            if (v->person && tbl[v->team[8]]) {            \
                body;                                      \
            }                                              \
        }                                                  \
    }

void unitsLoadModelsActiveArmies(void) {
    FOR_SIDE(3, unitModelFilesPreload(v, 0));
}

void unitsStartModelsActiveArmies(void) {
    FOR_SIDE(3, unitModelStart(v, 0));
}

void unitsStopModelsAllArmies(void) {
    FOR_SIDE(5, unitModelStop(v, 0));
}

void unitsStopModelsArmies7To10(void) {
    u8 a[] = {7, 8, 9, 10, 0xff};
    u8 tbl[0xb];
    int i;
    memset(tbl, (u8)lbl_804CA710, 0xb);
    SideSet(tbl, a);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            unitModelStop(v, 0);
        }
    }
}

void unitsRefreshMapPositionsActiveArmies(void) {
    FOR_SIDE(3, unitMapPositionRefresh(v));
}

void unitsUpdateFigureMatricesActiveArmies(void) {
    if (savedTimestampGetStub(0x200)) {
        return;
    }
    FOR_SIDE(3, unitFigureMatrixUpdate(v));
}

void unitsStartModelsArmy5(void) {
    Unit* u = lbl_804CB814[5].head;
    while (u) {
        Unit* n = u->next;
        unitModelStart(u, 0);
        u = n;
    }
}

void unitsStopModelsArmy5(void) {
    Unit* u = lbl_804CB814[5].head;
    while (u) {
        Unit* n = u->next;
        unitModelStop(u, 0);
        u = n;
    }
}

void unitsStopModelsArmy6(void) {
    Unit* u = lbl_804CB814[6].head;
    while (u) {
        Unit* n = u->next;
        unitModelStop(u, 0);
        u = n;
    }
}

void unitsUpdateFigures(void) {
    if (savedTimestampGetStub(0x200)) {
        return;
    }
    if (lbl_804CB5F4 & 2) {
        FOR_SIDE(3, unitModelAnimAdvance(v));
        return;
    }
    {
        u8 tbl[0xb];
        int i;
        armyRelationTableBuild(tbl, 3);
        for (i = 1; i <= 0xfe; i++) {
            Unit* v = UnitGet(i);
            if (v->person && tbl[v->team[8]]) {
                unitModelAnimAdvance(v);
                unitAnimTick(v);
            }
        }
    }
}

void unitsDrawFigures(void) {
    if (savedTimestampGetStub(0x200)) {
        return;
    }
    if (lbl_804CB5F4 & 2) {
        return;
    }
    unitFadeLevelStep();
    unitShadowCallbackRegister();
    unitMarkerOverlayRegister();
    FOR_SIDE(3, unitFigureDraw(v));
    if (savedTimestampGetStub(0x800000)) {
        FOR_SIDE(3, unitFigureTintedDraw(v));
    }
    unitShadowBlobsRender();
    mapGlowCallbackRegister(2);
}

extern void mapPositionSet(Unit*, f32, f32);

void unitsSnapToTileCenters(void) {
    u8 tbl[0xb];
    int i;
    armyRelationTableBuild(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            f32 y = *(f32*)((u8*)v + 8);
            f32 x = *(f32*)((u8*)v + 4);
            mapPositionSet(v, 0.5f + (f32)(int)x, 0.5f + (f32)(int)y);
        }
    }
}

void unitsPreloadFaces(void) {
    FOR_SIDE(4, facePreloadForId(unitGetFaceId(v), 0x400));
}

void unitsRefreshAnimIfChanged(void) {
    u8 tbl[0xb];
    int i;
    armyRelationTableBuild(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            int s = unitAnimLowHpModeCheck(v); if (s != v->sC7) {
                unitAnimRecordStart(v, -1, 8, 0, 0);
            }
        }
    }
}

struct Proc {
    u8 pad0[0x60];
    int t;
};

void procDispLoadStep(Proc* p) {
    p->t = 0;
    FOR_SIDE(3, unitModelFilesPreload(v, 0));
}

static inline BOOL AllDone(void) {
    u8 tbl[0xb];
    int i;
    armyRelationTableBuild(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            if (!unitModelFilesReady(v)) {
                return 0;
            }
        }
    }
    return 1;
}

void procDispLoadUpdate(Proc* p) {
    p->t++;
    if (AllDone() || p->t > 0x4650) {
        nodeUnblock(p);
    }
}

void procDispLoadDtor(void) {
    FOR_SIDE(3, unitModelStart(v, 0));
}

void procDispLoadSpawn(void* p) {
    spriteCreateActive(lbl_80385E20, p);
}

void procDispLoadAbsentStep(Proc* p) {
    Unit* u;
    p->t = 0;
    u = lbl_804CB814[5].head;
    while (u) {
        Unit* n = u->next;
        unitModelFilesPreload(u, 0);
        u = n;
    }
}

static inline BOOL ListDone(void) {
    Unit* u = lbl_804CB814[5].head;
    while (u) {
        Unit* n = u->next;
        if (!unitModelFilesReady(u)) {
            return 0;
        }
        u = n;
    }
    return 1;
}

void procDispLoadAbsentUpdate(Proc* p) {
    p->t++;
    if (ListDone() || p->t > 0x4650) {
        nodeUnblock(p);
    }
}

void procDispLoadAbsentDtor(void) {
    Unit* u = lbl_804CB814[5].head;
    while (u) {
        Unit* n = u->next;
        unitModelStart(u, 0);
        u = n;
    }
}

void procDispLoadAbsentSpawn(void* p) {
    spriteCreateActive(lbl_80385E44, p);
}

#if TARGET_PC
struct UnitExt {
    u8 pad0[0x2FC];
    FE10_P32(void) p2FC;
};
#else
struct UnitExt {
    u8 pad0[0x2FC];
    void* p2FC;
};
#endif

void unitSetSupportTarget(UnitExt* u, void* p) {
    u->p2FC = p;
}

void* unitGetSupportTarget(UnitExt* u) {
    return u->p2FC;
}

void unitSetSupportPartner(UnitExt* u, Unit* v) {
    u->p2FC = v->person;
}

extern Unit* unitFindByPersonId(void*);

Unit* unitFindSupportTargetUnit(UnitExt* u) {
    return unitFindByPersonId(u->p2FC);
}

}
