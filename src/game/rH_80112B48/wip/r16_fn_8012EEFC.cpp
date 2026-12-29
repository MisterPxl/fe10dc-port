#include "game/names.h"
/* NOT MATCHING, not compiled. unitClearAllSupports: 30 of 93 words, saved registers only: the hoisted 0 wants r28 and the unit r29 (ours 0 on top). Structure matches; SupIdxU reads o->person on every SupAt, which the volatile SupN makes possible. */
#pragma inline_max_size(4000)
/* Support links: index of a person in a unit's support list, 8012E944 and 8012E9B4. */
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
/* The volatile read keeps the original's reload of the list pointer on every test;
   the original probably reached it some other way. */
static inline u8 SupN(volatile SPer* p) {
    SupData* d = p->sup;
    if (d == 0) {
        return 0;
    }
    return d->n;
}
static inline void* SupAt(const SPer* p, int i) {
    if (i < 0) return 0;
    return p->sup->e[i].person;
}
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
static inline void* SupPid(const SPer* p, int i) {
    if (i < 0) return 0;
    return SupAt(p, i);
}
static inline u8 SupN2(SPer* p) { if (p->sup == 0) { return 0; } return p->sup->n; }
static inline void* SupPid2(SPer* p, int i) { if (i < 0) return 0; if (i < 0) return 0; return p->sup->e[i].person; }
static inline void* SupAtU(const SUnit* u, int i) { if (i < 0) return 0; return u->person->sup->e[i].person; }
static inline void* SupAtU2(SUnit* u, int i) { if (i < 0) return 0; return SupAt(u->person, i); }
static inline u8 SupNU(SUnit* u) { return SupN(u->person); }
static inline s8 SupIdxU(SUnit* u, void* who) {
    s8 r = -1;
    int i;
    for (i = 0; i < SupN(u->person); i++) {
        if (SupAtU(u, i) == who) {
            r = i;
            break;
        }
    }
    return r;
}
static inline void SetSup(SUnit* u, int i, u8 v) {
    if (i >= 0) u->sup[i] = v;
}
static inline void Brk(SUnit* u) {
    if (u->person->sup) {
        int i;
        u->pair = 0;
        for (i = 0; i < SupN2(u->person); i++) {
            SUnit* o = unitFindByPersonId(SupPid2(u->person, i));
            if (o) {
                s8 b = SupIdxU(o, u->person);
                if (b >= 0) {
                    SetSup(u, i, 0);
                    SetSup(o, b, 0);
                    if (o->pair == u->person) o->pair = 0;
                }
            }
        }
    }
}
void unitClearAllSupports(SUnit* u) { Brk(u); }
}
