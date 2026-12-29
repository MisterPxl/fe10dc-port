#include "game/names.h"
/* Clear the enemy sides and rebuild their lists, 8012CC80. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
struct Team { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct Team { Unit* head; Unit* tail; int n; };
#endif
extern Team* lbl_804CB814;
extern u32 lbl_804CA710;
extern void armyRelationTableBuild(u8*, int);
extern void armyListInit(void*, int);
extern void armyListBuildFromUnits(void*);
extern void armyListAddBack(void*, Unit*);
extern void armyListRemove(void*, Unit*);
extern void unitRecordReset(Unit*, int);
extern void unitChangeArmy(Unit*, int);
extern void unitSetTilePosition(Unit*, int, int);
extern u8* saveGameBlockAddress(void);
extern int unitLoadFromStream(Unit*, void*);
extern void* memset(void*, int, u32);
static inline void SideSet(u8* tbl, const u8* a) {
    for (; *a != 0xff; a++) {
        tbl[*a] = 1;
    }
}
void unitsResetForChapter(void) {
    int off;
    Unit* p;
    int i;
    Unit* u;
    Unit* v;
    int j;
    Unit* w;
    u = lbl_804CB814[0].tail;
    while (u) {
        p = u->prev;
        unitChangeArmy(u, 5);
        u = p;
    }
    for (i = 0, off = 0; i < 0xfe; i++) {
        v = (Unit*)((u8*)lbl_804CB810 + off);
        if (v->person) {
            switch (v->team[8]) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                armyListRemove(&lbl_804CB814[v->team[8]], v);
                unitRecordReset(v, -1);
                armyListAddBack(&lbl_804CB814[4], v);
            }
        }
        off += 0x3f0;
    }
    {
    u8 a[] = {5, 7, 8, 9, 10, 0xff};
    u8 tbl[0xb];
        memset(tbl, (u8)lbl_804CA710, 0xb);
        SideSet(tbl, a);
        for (j = 1; j <= 0xfe; j++) {
            w = UnitGet(j);
            if (w->person && tbl[w->team[8]]) {
                unitSetTilePosition(w, 0, 0);
            }
        }
    }
    armyListInit(&lbl_804CB814[0], 0);
    armyListInit(&lbl_804CB814[1], 1);
    armyListInit(&lbl_804CB814[2], 2);
    armyListInit(&lbl_804CB814[3], 3);
}
}
