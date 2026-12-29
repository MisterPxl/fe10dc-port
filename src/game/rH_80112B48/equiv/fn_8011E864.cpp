#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. unitLeaveField: (a) stale r10 before unitSetTilePosition (reads r3-r5). See
   docs/SCHED_REVIEW.md. */
/* EQUIVALENT (sched, round 19b): unitLeaveField. Moved instructions (checked with dd.py): prologue stw r29 vs mr, and li 0 / extsb / mr placed one slot apart. From wip/r14_fn_8011E864.cpp. */
/* NOT MATCHING, not compiled. unitLeaveField: 71 words, all ranks: want v r31, t r30, u r29; every release form scores the same. */
/* Unit leaves the map: rescue pair release and list moves, 8011E864. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern u8* lbl_804CB814;
extern void unitModelStop(Unit*, int);
extern void armyListRemove(u8*, Unit*);
extern void armyListAddFront(void*, Unit*);
extern void armyListAddBack(void*, Unit*);
extern void unitClearAllSupports(Unit*);
extern void unitIsDuplicateOfOther(Unit*);
extern void unitRecordReset(Unit*, int);
extern void unitSetTilePosition(Unit*, int, int);
extern void unitRemoveTemporaryItems(Unit*);
extern void unitClearDropMarks(Unit*);
BOOL unitLeaveField(Unit* u);
static inline BOOL IsRanged(int k) {
    switch (k) {
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        return 1;
    case 6:
    default:
        return 0;
    }
}
static inline BOOL TeamIs0(Unit* u) {
    switch (u->team[8]) {
    case 0:
        return 1;
    default:
        return 0;
    }
}
static inline void Drop(Unit* a, Unit* b, s8 x, s8 y) {
    a->flags &= ~(u64)2;
    b->flags &= ~(u64)4;
    a->actor = 0;
    b->actor = 0;
    unitSetTilePosition(b, x, y);
    b->flags10C |= 1;
}
static inline void Rel(Unit* u) { Unit* v; Unit* t = (Unit*)u->actor;
    if (t) {
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
    }
}
static inline void Rel2(Unit* u, Unit* t) { Unit* v;
    if (t) {
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
    }
}
static inline void Rel3(Unit* u, Unit*& t, Unit*& v) { t = (Unit*)u->actor;
    if (t) {
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
    }
}
static inline void Rel4(Unit* u, Unit* t) { 
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            Unit* v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
}
static inline void Rel5(Unit* u, Unit* t, Unit*& v) { 
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
}
#if TARGET_PC
void fe10_scripts_unit_side(void* unit, int from, int to, int dead); /* port/mods */
#define SIDE(k) fe10_scripts_unit_side(u, u->team ? u->team[8] : -1, k, 0); /* fe10.units on_side */
#else
#define SIDE(k)
#endif
BOOL unitLeaveField(Unit* u) {
    /*P*/
    Unit* v;
    Unit* t;
    int k;
/*E*/
    t = (Unit*)u->actor;
    if (t) {
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
    }
    unitModelStop(u, 1);
    if (!(u->flags10C & 0x20000000)) {
        if (IsRanged(u->b380)) {
            unitRemoveTemporaryItems(u);
            k = u->b380;
            switch (k) {
            case 0:
            case 2:
            case 3:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
                unitClearDropMarks(u);
                u->flags &= ~(u64)0x10000000;
                break;
            case 1:
            case 4:
            case 6:
                break;
            }
            SIDE(k)
            armyListRemove(u->team, u);
            armyListAddFront(lbl_804CB814 + k * 0xc, u);
            u->flags10C |= 0x4000;
            return 0;
        }
        if (TeamIs0(u)) {
            unitClearDropMarks(u);
            u->flags &= ~(u64)0x10000000;
            SIDE(5)
            armyListRemove(u->team, u);
            armyListAddFront(lbl_804CB814 + 0x3c, u);
            u->flags10C |= 0x4000;
            return 0;
        }
        unitClearAllSupports(u);
    }
    unitIsDuplicateOfOther(u);
    SIDE(4)
    armyListRemove(u->team, u);
    unitRecordReset(u, -1);
    armyListAddBack(lbl_804CB814 + 0x30, u);
    return 1;
}
}