#include "game/names.h"
/* Unit support levels (Unit +0x300), 8012E830..8012EDA0. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern Unit* unitFindByPersonId(void*);
extern void* divineRecordAt(int);
extern s8 supportBonusIndexForPartner(void*, int);

#if TARGET_PC   /* RelianceData: big-endian FE10Data records (as supportResolvePartners) */
struct SupItem {
    FE10_BP32(void) pid;
    u8 flag;
    u8 val;
};
#else
struct SupItem {
    void* pid;
    u8 flag;
    u8 val;
};
#endif

#if TARGET_PC
struct SupData {
    FE10_BP32(void) pid;
    FE10_BE32 count;
    SupItem e[1];
};
#else
struct SupData {
    void* pid;
    int count;
    SupItem e[1];
};
#endif

struct SupCfg {
    u8 lv[4];
    u8 pad4[7];
    s8 add[4];
};

extern SupCfg* lbl_804CB808;

static inline SupData* SupOf(Person* p) {
#if TARGET_PC
    return ((SupData*)fe10_p32(*(uint32_t*)((u8*)p + 0xdc)));
#else
    return *(SupData**)((u8*)p + 0xdc);
#endif
}

u8 unitSupportPartnerCount(Unit* u) {
    SupData* d = SupOf(u->person);
    if (d == 0) {
        return 0;
    }
    return d->count;
}

static inline void* SupPid(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return SupOf(u->person)->e[i].pid;
}

void unitSetSupportPoints(Unit* u, int i, u8 v) {
    if (i >= 0) {
        u->sup[i] = v;
    }
}

u8 unitGetSupportPoints(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return u->sup[i];
}

static inline u32 SupVal(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return u->sup[i];
}

int unitSupportRankAt(Unit* u, int i) {
    SupCfg* c;
    SupItem* e;
    u32 v;
    if (i < 0) {
        return 0;
    }
    c = lbl_804CB808;
    e = &SupOf(u->person)->e[i];
    if (e == 0) {
        return 0;
    }
    v = SupVal(u, i);
    if (v <= c->lv[0]) {
        return 0;
    }
    if (v <= c->lv[1]) {
        return 1;
    }
    return v <= c->lv[2] ? 2 : 3;
}

static inline u8 SupCount(Person* p) {
    SupData* d = SupOf(p);
    if (d == 0) {
        return 0;
    }
    return d->count;
}

static inline void* SupAt(Person* p, int i) {
    if (i < 0) {
        return 0;
    }
    return SupOf(p)->e[i].pid;
}

static inline int SupIdx(Person* p, void* pid) {
    int r = -1;
    int i;
    for (i = 0; i < SupCount(p); i++) {
        if (SupAt(p, i) == pid) {
            r = (s8)i;
            break;
        }
    }
    return r;
}

void unitAddSupportPoint(Unit* u, int i) {
    if (i >= 0) {
        u->sup[i]++;
    }
}

void unitClearSupportBytes(Unit* u) {
    int i;
    for (i = 0; i < 0x48; i++) {
        u->sup[i] = 0;
    }
}

void unitClearSupportPoints(Unit* u, int i) {
    if (i >= 0) {
        u->sup[i] = 0;
    }
}

}
