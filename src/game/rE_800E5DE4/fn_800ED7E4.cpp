#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BSeq { u8 pad[2]; s16 kind; } BSeq;
#if TARGET_PC
typedef struct BtlProc {
    u8 pad[0x30];
    FE10_P32(BSeq) seq;    FE10_P32(Handle) h1;   FE10_P32(Handle) h2;   FE10_P32(void) v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
} BtlProc;
#endif

extern "C" {
extern BOOL battleEventHasCode6dWithoutExtra(BSeq*);
extern BOOL battleEventCurrentRecordCheck(BSeq*);
extern void battleSeqNoDamageEffectSpawn(BtlProc*);
extern void battleSeqStrikeEffectSpawn(BtlProc*);
extern void battleSeqMissEffectSpawn(BtlProc*);
extern void onBtVaryNodeSpawn(Handle*, int, BtlProc*);
extern Vec effectActorUnitCentrePos(Handle*);
extern void numberPopupSpawn(const Vec&, int, BtlProc*);
extern void* unitFlashReplaceSpawn(void*, int, int, void*);

static inline void* HandleActorX(Handle* h) { return h->obj ? h->obj->actor : 0; }
static inline void Pop(const Vec& v, int n, BtlProc* p) {
    Vec w = v;
    numberPopupSpawn(w, n, p);
}

void battleSeqKindEffectEnd(BtlProc* p) {
    switch (p->seq->kind) {
    case 0x6E:
    case 0x6F:
        if (battleEventHasCode6dWithoutExtra(p->seq)) {
            battleSeqNoDamageEffectSpawn(p);
            break;
        }
        battleSeqStrikeEffectSpawn(p);
        if (battleEventCurrentRecordCheck(p->seq)) {
            s16 n = p->h1->unkE;
            if (n) {
                onBtVaryNodeSpawn(p->h1, n, p);
                if (p->b40 != 2) {
                    Pop(effectActorUnitCentrePos(p->h1), n, p);
                }
                unitFlashReplaceSpawn(HandleActorX(p->h1), 1, 0x20, p);
            }
        }
        break;
    case 0x70:
        battleSeqMissEffectSpawn(p);
        break;
    }
}
}
