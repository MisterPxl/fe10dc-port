#include "game/names.h"
/* EXACT (round m8): unitHeronBlissEffectId, unitHeronSorrowEffectId. Lever: hand-expanded flags `r`/`mid` as function-level locals; declaration order (mid, r, v) puts r in r3 and mid in r4. */
/* Laguz transform sprite ids at middle gauge, 80120F50 and 80121080. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern void* personRecordByName(void*);
extern void* lbl_804CA5C4;
extern void* lbl_804CA4EC;
extern char lbl_80369010[];
static inline BOOL GaugeMid(Unit* u) {
    s8 v = u->gauge;
    return v >= 15 && v < 30;
}
static inline BOOL IsLaguz(Unit* u) {
    int mid;
    BOOL r;
    s8 v;
    if (!skillTableHasName(u->skills, lbl_804CA5C4)) {
        r = 0;
    } else {
        r = 1;
        mid = 0;
        v = u->gauge;
        if (v >= 15 && v < 30) mid = 1;
        if (!mid && u->gauge < 30) r = 0;
    }
    return r;
}
static inline int HeroId(Unit* u, int a, int b, int c, int d) {
    Person* p = u->person;
    char* pool = lbl_80369010;
    if (p == personRecordByName(pool + 0x2e)) {
        return skillTableHasName(u->skills, lbl_804CA4EC) ? b : a;
    }
    p = u->person;
    if (p == personRecordByName(pool + 0x3b)) {
        skillTableHasName(u->skills, lbl_804CA4EC);
        return c;
    }
    p = u->person;
    if (p == personRecordByName(pool + 0x46)) {
        skillTableHasName(u->skills, lbl_804CA4EC);
        return d;
    }
    return a;
}
int unitHeronBlissEffectId(Unit* u) {
    if (!IsLaguz(u)) {
        return -1;
    }
    return HeroId(u, 0x42, 0x44, 0x43, 0x44);
}
int unitHeronSorrowEffectId(Unit* u) {
    if (!IsLaguz(u)) {
        return -1;
    }
    return HeroId(u, 0x45, 0x47, 0x46, 0x47);
}
}
