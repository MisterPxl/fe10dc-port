#include "game/names.h"
/* Round 19, not creditable by the tools: unitSupportPartnerAt compiles to the original words plus one dead `blr`.
   That blr IS in the original: symbols.txt splits it off as the 4-byte "function" fn_8012E888 (matched as an
   empty function in fn_empty.cpp). So this source reproduces unitSupportPartnerAt+fn_8012E888 byte for byte, but check_func.py
   compares by symbol size and reports a size mismatch. fn_8012E888 is not a real function. */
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
u8 unitSupportPartnerCount(Unit* u);


static inline void* SupPid(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return SupOf(u->person)->e[i].pid;
}
void unitSetSupportPoints(Unit* u, int i, u8 v);

u8 unitGetSupportPoints(Unit* u, int i);


static inline u32 SupVal(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return u->sup[i];
}
int unitSupportRankAt(Unit* u, int i);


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
void unitAddSupportPoint(Unit* u, int i);

void unitClearSupportBytes(Unit* u);

void unitClearSupportPoints(Unit* u, int i);


}

/* ---- from build/tmp/r19hpbs/frag_he854.cpp ---- */
extern "C" {
Unit* unitSupportPartnerAt(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return unitFindByPersonId(SupPid(u, i));
}
}
