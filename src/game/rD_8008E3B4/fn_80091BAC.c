#include "game/names.h"
#include "game/rD_8008E3B4/types.h"

#pragma use_lmw_stmw on

/* Own file because unitGetSupportPoints takes a second argument here: `extsb. r4, r31` leaves ia in r4
 * for the call. fn_8008E3B4.c declares it with one argument. */
void* unitFindByPersonName(void* pid);
s8 unitSupportIndexOfUnit(void* a, void* b);
void unitGetSupportPoints(void* a, s8 i);
int unitSupportRankAt(void* a, s8 i);
#if TARGET_PC
FE10_PROTO void * unitGetSupportTarget(void* a);
#else
int unitGetSupportTarget(void* a);
#endif
#if TARGET_PC
void unitBreakSupportPair(void* a, void* v);
#else
void unitBreakSupportPair(void* a, int v);
#endif
void unitSetSupportPartner(void* a, void* b);
void unitSetSupportPoints(void* a, s8 i, u8 v);
extern u8* lbl_804CB808;

int scriptPersonGetYellLevel(void* pidA, void* pidB)
{
    u8* a = unitFindByPersonName(pidA);
    u8* b = unitFindByPersonName(pidB);
    s8 ia;
    s8 ib;
    if (a == NULL || b == NULL) {
        return -1;
    }
    ia = unitSupportIndexOfUnit(a, b);
    ib = unitSupportIndexOfUnit(b, a);
    if (ia < 0 || ib < 0) {
        return -1;
    }
    unitGetSupportPoints(a, ia);
    return (u8)unitSupportRankAt(a, ia);
}

/* PersonSetYellLevel */
int scriptPersonSetYellLevel(void* pidA, void* pidB, int level)
{
    u8* a = unitFindByPersonName(pidA);
    u8* b = unitFindByPersonName(pidB);
    int ia;
    int ib;
    u8 v;
    u8* t;
    if (a == NULL || b == NULL) {
        return -1;
    }
    if (unitGetSupportTarget(a) != 0) {
        unitBreakSupportPair(a, unitGetSupportTarget(a));
    }
    if (unitGetSupportTarget(b) != 0) {
        unitBreakSupportPair(b, unitGetSupportTarget(b));
    }
    ia = unitSupportIndexOfUnit(a, b);
    ib = unitSupportIndexOfUnit(b, a);
    if (ia < 0 || ib < 0) {
        return -1;
    }
    t = lbl_804CB808;
    v = 0;
    switch (level) {
    case 0:
        v = t[0];
        break;
    case 1:
        v = t[1];
        break;
    case 2:
        v = t[2];
        break;
    case 3:
        v = t[3];
        break;
    }
    if (level != 0) {
        unitSetSupportPartner(a, b);
        unitSetSupportPartner(b, a);
    }
    unitSetSupportPoints(a, ia, v);
    unitSetSupportPoints(b, ib, v);
    return v;
}
