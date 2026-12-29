#include "game/names.h"
/* NOT MATCHING, not compiled. unitBreakSupportPair: 15 of 87 words, volatile registers only (result flag and offset swapped in the first SupIdx, counter and result in the second). Structure, the volatile list reload and the SupIdx shape all match. */
#include "game/rH_80112B48/types.h"
extern "C" {
#if TARGET_PC   /* RelianceData: big-endian FE10Data records (person +0xdc, set by supportResolvePartners; as fn_8012E944.cpp) */
struct SupEnt {
    FE10_BP32(void) person;
    u8 pad4[4];
};
struct SupData {
    u8 pad0[4];
    FE10_BE32 n;
    SupEnt e[1];
};
#else
struct SupEnt {
    void* person;
    u8 pad4[4];
};
struct SupData {
    u8 pad0[4];
    u32 n;
    SupEnt e[1];
};
#endif
#if TARGET_PC
struct SPer {
    u8 pad0[0xdc];
    FE10_P32(SupData) sup;
};
#else
struct SPer {
    u8 pad0[0xdc];
    SupData* sup;
};
#endif
#if TARGET_PC
struct SUnit {
    u8 pad0[0xec];
    FE10_P32(SPer) person;
    u8 padF0[0x2fc - 0xf0];
    FE10_P32(SPer) pair;
    u8 sup[0x48];
};
#else
struct SUnit {
    u8 pad0[0xec];
    SPer* person;
    u8 padF0[0x2fc - 0xf0];
    SPer* pair;
    u8 sup[0x48];
};
#endif
extern SUnit* unitFindByPersonId(void*);
static inline u8 SupN(volatile SPer* p) { SupData* d = p->sup; if (d == 0) { return 0; } return d->n; }
static inline void* SupAt(const SPer* p, int i) { if (i < 0) return 0; return p->sup->e[i].person; }
static inline s8 SupIdx(SPer* const& p, void* who) {
    s8 r = -1;
    int i;
    for (i = 0; i < SupN(p); i++) {
        if (SupAt(p, i) == who) {
            r = i;
            break;
        }
    }
    return r;
}
static inline void Clr(SUnit* u, int a, SUnit* o, int b) { if (a >= 0) u->sup[a] = 0; if (b >= 0) o->sup[b] = 0; }
void unitBreakSupportPair(SUnit* u, void* pid) {
    /*P*/
    s8 a;
    s8 b;
    SPer* up;
    SPer* op;
/*E*/
    SUnit* o = unitFindByPersonId(pid);
    if (u->person->sup) {
        if (u->pair == o->person) {
            u->pair = 0;
            o->pair = 0;
        }
        op = o->person;
        up = u->person;
        a = SupIdx(up, op);
        b = SupIdx(op, up);
        if (a >= 0) u->sup[a] = 0;
        if (b >= 0) o->sup[b] = 0;
    }
}
}
