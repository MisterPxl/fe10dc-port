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
extern BOOL fn_800D6044(Handle*);
extern BOOL fn_800D5FC8(Handle*);
extern BOOL fn_801D04E4(BSeq*);
extern BOOL fn_801CFC58(BSeq*);
extern BOOL fn_801CFCE0(BSeq*);
extern BOOL fn_801CFC0C(BSeq*);
extern void fn_800EBB74(BtlProc*);
extern void fn_800EB988(BtlProc*);
extern void fn_800EBE80(BtlProc*);
extern void fn_800EFEB8(Handle*, int, BtlProc*);
extern Vec fn_800D5C44(Handle*);
extern void fn_800EE61C(const Vec&, int, BtlProc*);
extern void* fn_80103234(void*, int, int, void*);

static inline void* Act(Handle* h) { return h->obj ? h->obj->actor : 0; }
#if TARGET_PC
extern void fe10_bm_aim(void* attacker, void* target);   /* fn_800F7890.cpp: where an arrow flies */
#endif
static inline void Pop(const Vec& v, int n, BtlProc* p) {
    Vec w = v;
    fn_800EE61C(w, n, p);
}
static inline void Heal(BtlProc* p) {
    s16 n = p->h1->unkE;
    if (n) {
        fn_800EFEB8(p->h1, n, p);
        if (p->b40 != 2) Pop(fn_800D5C44(p->h1), n, p);
        fn_80103234(Act(p->h1), 1, 0x20, p);
    }
}
static inline void H2(BtlProc* p) { Heal(p); }
BOOL fn_800ED24C(BtlProc* p) {
#if TARGET_PC
    if ((Handle*)p->h1 && (Handle*)p->h2) fe10_bm_aim(Act(p->h1), Act(p->h2));
#endif
    switch (p->seq->kind) {
    case 0x6E:
    case 0x6F:
        if (fn_800D5FC8(p->h1)) {
            if (fn_801CFC58(p->seq)) {
                if (p->b45) {
                    Heal(p);
                    return 0;
                }
                fn_800EB988(p);
                return 1;
            }
            if (fn_801CFCE0(p->seq)) {
                fn_800EBB74(p);
            } else {
                fn_800EB988(p);
                if (fn_801CFC0C(p->seq)) {
                    H2(p);
                }
            }
            return 0;
        }
        break;
    case 0x70:
        if (p->b43) {
            if (fn_801D04E4(p->seq)) {
                if (fn_800D6044(p->h1)) {
                    fn_800EBB74(p);
                    return 0;
                }
            } else {
                if (fn_800D5FC8(p->h1)) {
                    fn_800EBB74(p);
                    return 0;
                }
            }
        } else {
            if (fn_800D6044(p->h1)) {
                fn_800EBE80(p);
                return 0;
            }
        }
        break;
    }
    return 1;
}
}
