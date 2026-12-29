#include "game/names.h"
/* Unit list rebuild: reset the side lists, init all units, then sort units back into their side lists. */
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

void unitsLoadAll(void* r0) {
    /*P*/
    int i3;
    u8* g;
    int o1;
    int i1;
    int o2;
    int i2;
    void* r;
    int n;
    int i4;
    int o4;
    int i5;
    int o5;
    Unit* u;
/*E*/
    r = r0;
    g = saveGameBlockAddress();
    for (i1 = 0, o1 = 0; i1 < 0xb; i1++) {
        armyListInit((u8*)lbl_804CB814 + o1, (u8)i1);
        o1 += 0xc;
    }
    for (i2 = 0, o2 = 0; i2 < 0xfe; i2++) {
        unitRecordReset((Unit*)((u8*)lbl_804CB810 + o2), i2 + 1);
        armyListAddBack(&lbl_804CB814[4], (Unit*)((u8*)lbl_804CB810 + o2));
        o2 += 0x3f0;
    }
    n = 0xfe;
    if (*(u32*)(g + 0xc) < 0xb) {
        n = 0x9f;
    }
    for (i3 = 0; i3 < n; i3++) {
        armyListRemove(&lbl_804CB814[4], &lbl_804CB810[i3]);
        if (!unitLoadFromStream(&lbl_804CB810[i3], r)) {
            armyListAddBack(&lbl_804CB814[4], &lbl_804CB810[i3]);
        }
    }
    for (i4 = 0, o4 = 0; i4 < 0xb; i4++, o4 += 0xc) {
        if (i4 != 4) {
            armyListBuildFromUnits((u8*)lbl_804CB814 + o4);
        }
    }
    for (i5 = 0, o5 = 0; i5 < n; o5 += 0x3f0, i5++) {
        u = (Unit*)((u8*)lbl_804CB810 + o5);
        if (u->prev == 0 && u->next == 0) {
            armyListAddBack(&lbl_804CB814[u->team[8]], u);
        }
    }
}
}
