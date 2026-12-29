#include "game/names.h"
/* NOT MATCHING, not compiled. unitMeetsRequirement: 3 words: the case 10 result wants r30. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern void armyRelationTableBuild(u8*, int);
extern int skillTableHasName(void*, void*);
extern void* lbl_804CA4E8;
extern u8 idPrefixKindFromString(void*);
extern void* personRecordByName(void*);
extern void* jobRecordByName(void*);
extern void* itemRecordByName(void*);
extern void* convoyListForCurrentArmy(void);
extern int itemListFindItemByName(void*, void*);
extern s8 unitIndexOfItem(Unit*, void*);
extern int classTagsHaveByName(void*, void*);
static inline BOOL PersonIs(Unit* u, void* x) { Person* q = u->person; return q == personRecordByName(x); }
static inline BOOL JobHas(Unit* u, u8* promo, void* x) { BOOL r = 0;
        if (classTagsHaveByName((u8*)u->job + 0xee, x) || (promo && classTagsHaveByName(promo + 0xee, x))) {
            r = 1;
        }
        return r;
 }
#pragma push
#pragma use_lmw_stmw on
BOOL unitMeetsRequirement(Unit* u, void* x) {
    /*P*/
    BOOL r;
    Person* p;
    Job* j;
    u8* promo;
    BOOL t;
    int i;
    Unit* v;
/*E*/
    u8 tbl[0x18];
    promo = 0;
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        promo = (u8*)u->job->promoted;
    }
    switch ((u8)idPrefixKindFromString(x)) {
    case 1: {
        return PersonIs(u, x);
    }
    case 2: {
        j = u->job;
        r = 1;
        if (j != jobRecordByName(x)) {
            t = 0;
            if (promo && promo == jobRecordByName(x)) {
                t = 1;
            }
            if (!t) {
                r = 0;
            }
        }
        return r;
    }
    case 3: {
        if (convoyListForCurrentArmy() && itemListFindItemByName(convoyListForCurrentArmy(), x) >= 0) {
            return 1;
        }
        armyRelationTableBuild(tbl, 4);
        for (i = 1; i <= 0xfe; i++) {
            v = UnitGet(i);
            if (v->person && tbl[v->team[8]]) {
                if ((s8)unitIndexOfItem(v, itemRecordByName(x)) >= 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    case 9:
        return skillTableHasName(u->skills, x);
    case 10: {
t = 0;
        if (classTagsHaveByName((u8*)u->job + 0xee, x) || (promo && classTagsHaveByName(promo + 0xee, x))) {
            t = 1;
        }
        return t;
    }
    }
    return 0;
}
#pragma pop
}
