#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BSeq { u8 pad[2]; s16 kind; } BSeq;
#if TARGET_PC
typedef struct BtlProc {
    u8 pad[0x30];
    FE10_P32(BSeq) seq;    FE10_P32(Handle) h1;   FE10_P32(Handle) h2;   FE10_P32(void) v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 pad41[2];
    u8 b43;       /* 0x43 */
    u8 pad44;
    u8 b45;       /* 0x45 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 pad41[2];
    u8 b43;       /* 0x43 */
    u8 pad44;
    u8 b45;       /* 0x45 */
} BtlProc;
#endif

extern "C" {
extern BOOL effectActorUnitHasNode1(Handle*);
extern BOOL effectActorUnitAtAnimEvent0(Handle*);
extern BOOL battleEventKindIsDamaging(BSeq*);
extern BOOL battleEventHasCode67WithRecord(BSeq*);
extern BOOL battleEventHasCode6dWithoutExtra(BSeq*);
extern BOOL battleEventCurrentRecordCheck(BSeq*);
extern void battleSeqNoDamageEffectSpawn(BtlProc*);
extern void battleSeqStrikeEffectSpawn(BtlProc*);
extern void battleSeqMissEffectSpawn(BtlProc*);
extern void onBtVaryNodeSpawn(Handle*, int, BtlProc*);
extern Vec effectActorUnitCentrePos(Handle*);
extern void numberPopupSpawn(const Vec&, int, BtlProc*);
extern void* unitFlashReplaceSpawn(void*, int, int, void*);

static inline void* Act(Handle* h) { return h->obj ? h->obj->actor : 0; }
#if TARGET_PC
extern void fe10_bm_aim(void* attacker, void* target);   /* fn_800F7890.cpp: where an arrow flies */
#endif
static inline void Pop(const Vec& v, int n, BtlProc* p) {
    Vec w = v;
    numberPopupSpawn(w, n, p);
}
static inline void Heal(BtlProc* p) {
    s16 n = p->h1->unkE;
    if (n) {
        onBtVaryNodeSpawn(p->h1, n, p);
        if (p->b40 != 2) Pop(effectActorUnitCentrePos(p->h1), n, p);
        unitFlashReplaceSpawn(Act(p->h1), 1, 0x20, p);
    }
}
static inline void H2(BtlProc* p) { Heal(p); }
BOOL battleSeqKindEffectStepCond(BtlProc* p) {
#if TARGET_PC
    if ((Handle*)p->h1 && (Handle*)p->h2) fe10_bm_aim(Act(p->h1), Act(p->h2));
#endif
    switch (p->seq->kind) {
    case 0x6E:
    case 0x6F:
        if (effectActorUnitAtAnimEvent0(p->h1)) {
            if (battleEventHasCode67WithRecord(p->seq)) {
                if (p->b45) {
                    Heal(p);
                    return 0;
                }
                battleSeqStrikeEffectSpawn(p);
                return 1;
            }
            if (battleEventHasCode6dWithoutExtra(p->seq)) {
                battleSeqNoDamageEffectSpawn(p);
            } else {
                battleSeqStrikeEffectSpawn(p);
                if (battleEventCurrentRecordCheck(p->seq)) {
                    H2(p);
                }
            }
            return 0;
        }
        break;
    case 0x70:
        if (p->b43) {
            if (battleEventKindIsDamaging(p->seq)) {
                if (effectActorUnitHasNode1(p->h1)) {
                    battleSeqNoDamageEffectSpawn(p);
                    return 0;
                }
            } else {
                if (effectActorUnitAtAnimEvent0(p->h1)) {
                    battleSeqNoDamageEffectSpawn(p);
                    return 0;
                }
            }
        } else {
            if (effectActorUnitHasNode1(p->h1)) {
                battleSeqMissEffectSpawn(p);
                return 0;
            }
        }
        break;
    }
    return 1;
}
}
