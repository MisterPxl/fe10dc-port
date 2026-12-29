#include "game/names.h"
/* EQUIVALENT (sched, round 19b): supportBonusIndexForPartner. Moved instruction (checked with dd.py): the lbz 0xd(r4) load sits two slots later in the prologue (and goes straight to r30). From wip/r16_fn_801197F4.cpp. */
/* NOT MATCHING, not compiled. supportBonusIndexForPartner: 4 of 53 words: wants lbz r0 then extsb r30,r0 before the stw r29 save (ours loads straight into r30). The rest matches. */
#include "game/rH_80112B48/types.h"
extern "C" {
#if TARGET_PC
struct Pr { FE10_P32(void) a; FE10_P32(void) b; u8 c; };
#else
struct Pr { void* a; void* b; u8 c; };
#endif
extern Pr lbl_80412C18[0x60];
extern int lbl_804CB80C;
#if TARGET_PC
struct SEnt { FE10_BP32(void) pid; u8 pad4; u8 val; u8 pad6[2]; };  /* RelianceData: big-endian FE10Data record */
#else
struct SEnt { void* pid; u8 pad4; u8 val; u8 pad6[2]; };
#endif
#if TARGET_PC
struct SData { FE10_BP32(void) pid; FE10_BE32 n; SEnt e[1]; };
#else
struct SData { void* pid; u32 n; SEnt e[1]; };
#endif
extern void* personRecordByName(void*);
static inline u8 PairGet(void* a, void* b) {
    int i;
    void* t;
    Pr* e;
    int n;
    u8 r;
    n = lbl_804CB80C;
    e = lbl_80412C18;
    for (i = 0, r = 0; i < n; i++, e++) {
        t = e->a;
        if ((a == t && b == e->b) || (a == e->b && b == t)) {
            r = e->c;
            break;
        }
    }
    return r;
}
static inline int Clamp(int v) { if ((s8)v > 4) v = 4; if ((s8)v < 0) v = 0; return v; }
static inline int SV(SData* p, int i) { return (s8)p->e[i].val; }
static inline s8 SV2(SData* p, int i) { return p->e[i].val; }
int supportBonusIndexForPartner(SData* p, int i) {
    int v = *(s8*)&p->e[i].val;
    void* a = personRecordByName(p->pid);
    v -= PairGet(a, p->e[i].pid);
    if ((s8)v > 4) v = 4;
    if ((s8)v < 0) v = 0;
    return v;
}
}