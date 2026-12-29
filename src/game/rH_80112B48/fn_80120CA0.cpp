#include "game/names.h"
/* Laguz transform checks, 80120CA0..801212C0. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern void* personRecordByName(void*);
extern void* lbl_804CA5C4;
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F8;
extern void* lbl_804CA4FC;
extern char lbl_80369010[];

int unitHasHeronSongSkill(Unit* u) {
    return skillTableHasName(u->skills, lbl_804CA5C4);
}

static inline BOOL GaugeMid(Unit* u) {
    s8 v = u->gauge;
    return v >= 15 && v < 30;
}

static inline BOOL GaugeHi(Unit* u) {
    s8 v = u->gauge;
    return v >= 30;
}

static inline BOOL IsLaguz(Unit* u) {
    if (!skillTableHasName(u->skills, lbl_804CA5C4)) {
        return 0;
    }
    return GaugeMid(u) || u->gauge >= 30;
}

static inline BOOL fn_80120CAC_i(Unit* u) {
    BOOL r;
    if (!skillTableHasName(u->skills, lbl_804CA5C4)) {
        return 0;
    }
    r = 1;
    if (!GaugeMid(u) && u->gauge < 30) {
        r = 0;
    }
    return r;
}

BOOL unitHeronSongUnlocked(Unit* u) {
    return IsLaguz(u);
}

BOOL unitHeronSongAvailable(Unit* u) {
    return IsLaguz(u);
}

static inline BOOL IsLaguz2(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA5C4)) {
        return u->gauge >= 30;
    }
    return 0;
}

BOOL unitCanSingValiant(Unit* u) {
    return IsLaguz2(u);
}

static inline BOOL IsLaguz3(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA5C4)) {
 return u->gauge == u->job->fb;
    }
    return 0;
}

BOOL unitHeronSingerAtMaxLevel(Unit* u) {
    return IsLaguz3(u);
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

int unitHeronSongEffectId(Unit* u) {
    if (!skillTableHasName(u->skills, lbl_804CA5C4)) {
        return -1;
    }
    return HeroId(u, 0x12, 0x2c, 0x40, 0x2c);
}

int unitHeronSongIdAtLevel30(Unit* u) {
    if (!IsLaguz2(u)) {
        return -1;
    }
    return HeroId(u, 0x48, 0x4a, 0x49, 0x4a);
}

int unitHeronSongIdAtClassMax(Unit* u) {
    if (!IsLaguz3(u)) {
        return -1;
    }
    return HeroId(u, 0x4b, 0x4d, 0x4c, 0x4d);
}

BOOL unitIsBoss(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA4F8)) {
        return 1;
    }
    return skillTableHasName(u->skills, lbl_804CA4FC);
}

}
