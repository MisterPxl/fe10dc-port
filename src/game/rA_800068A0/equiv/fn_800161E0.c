#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): gParticleGroupsCopy. Self-contained. fn_800148C0.c with exported bodies removed plus the draft from wip/fn_800161E0.c. Moved (harmless): in the unrolled u16 pair copy the two lhz of each pair are loaded in the other order (both before either sth). */
#include "game/rA_800068A0/types.h"

/* GMaterial hook slots and GActor particle copy. */

extern char lbl_80360D24[];
extern void* heapAllocActive(u32, const char*, u32);

#if TARGET_PC
typedef struct MatHook { u8 type; u8 b1; u16 h2; FE10_P32(void) func; } MatHook;
#else
typedef struct MatHook { u8 type; u8 b1; u16 h2; void* func; } MatHook;
#endif
#if TARGET_PC
typedef struct GMat { u8 pad[7]; u8 flags; u8 pad8[0x10]; FE10_P32(MatHook) hooks; } GMat;
#else
typedef struct GMat { u8 pad[7]; u8 flags; u8 pad8[0x10]; MatHook* hooks; } GMat;
#endif
void gMaterialHookAdd(GMat* m, void* func, u8 type);


typedef struct W3 { u32 a, b, c; } W3;
typedef struct H2 { u16 a, b; } H2;
typedef struct PartC {
    W3 p;
    W3 v;
    f32 f18, f1C, f20, f24, f28;
    u8 c0, c1, c2, c3;
    H2 h30, h34, h38, h3C, h40, h44;
    u8 b48, b49;
    s16 s4A;
} PartC;
#if TARGET_PC
typedef struct BufC { u8 pad[0xC]; FE10_P32(PartC) parts; u8 pad10[4]; } BufC;
#else
typedef struct BufC { u8 pad[0xC]; PartC* parts; u8 pad10[4]; } BufC;
#endif
typedef struct SegC { u8 pad[0x1E]; u16 count; u8 pad20[0x14]; } SegC;
typedef struct InfoC { u8 pad[6]; u16 n; SegC segs[1]; } InfoC;
#if TARGET_PC
typedef struct StC { u8 pad[0x30]; FE10_P32(InfoC) info; FE10_P32(BufC) buf; } StC;
#else
typedef struct StC { u8 pad[0x30]; InfoC* info; BufC* buf; } StC;
#endif
#if TARGET_PC
typedef struct ActC { u8 pad[0x54]; FE10_P32(StC) st; } ActC;
#else
typedef struct ActC { u8 pad[0x54]; StC* st; } ActC;
#endif

static inline void copyPart(PartC* r, PartC* q) {
    r->p = q->p;
    r->v = q->v;
    r->f18 = q->f18;
    r->f1C = q->f1C;
    r->f20 = q->f20;
    r->f24 = q->f24;
    r->f28 = q->f28;
    r->c0 = q->c0;
    r->c1 = q->c1;
    r->c2 = q->c2;
    r->c3 = q->c3;
    { u16 y; u16 x; y = q->h30.a; x = q->h30.b; r->h30.a = y; r->h30.b = x; }
    { u16 y; u16 x; y = q->h34.a; x = q->h34.b; r->h34.a = y; r->h34.b = x; }
    { u16 y; u16 x; y = q->h38.a; x = q->h38.b; r->h38.a = y; r->h38.b = x; }
    { u16 y; u16 x; y = q->h3C.a; x = q->h3C.b; r->h3C.a = y; r->h3C.b = x; }
    { u16 y; u16 x; y = q->h40.a; x = q->h40.b; r->h40.a = y; r->h40.b = x; }
    { u16 y; u16 x; y = q->h44.a; x = q->h44.b; r->h44.a = y; r->h44.b = x; }
    r->b48 = q->b48;
    r->b49 = q->b49;
    r->s4A = q->s4A;
}

void gParticleGroupsCopy(ActC* a, ActC* b);

#pragma use_lmw_stmw off
/* ---- from rA_800068A0/wip/fn_800161E0.c ---- */
/* gParticleGroupsCopy: near miss, 24 of 98 words differ. Depends on types and helpers from ../fn_800148C0.c; goes there in address order. */
void gParticleGroupsCopy(ActC* a, ActC* b) {
    StC* s = a->st;
    StC* d = b->st;
    InfoC* info;
    SegC* seg;
    int i, j;
    if (s == 0 || d == 0) {
        return;
    }
    info = s->info;
    seg = info->segs;
    for (i = 0; i < info->n; i++, seg++) {
        for (j = 0; j < seg->count; j++) {
            copyPart(&d->buf[i].parts[j], &s->buf[i].parts[j]);
        }
    }
}