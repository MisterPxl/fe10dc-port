#include "game/names.h"
/* NEAR MISS: chapterRecordApplyStartFlags, 7 of 78 words. Body in inline sweep: only a (wants r26) and i (wants r30) swap. */
/* Chapter grades: letters A..E as 0x41..0x45. */
#include "game/rC2_8005259C/base.h"
#pragma auto_inline off
struct CKind { u8 pad[8]; u8 b8; };
#if TARGET_PC
struct UX { u8 pad[0xec]; FE10_P32(void) ec; u8 pf0[4]; FE10_P32(CKind) f4; u8 pf8[0x10]; fe10_wii_u64 flags; u8 p[0x386 - 0x110]; u16 h386; u8 pe[0x3f0 - 0x388]; };
#else
struct UX { u8 pad[0xec]; void* ec; u8 pf0[4]; CKind* f4; u8 pf8[0x10]; u64 flags; u8 p[0x386 - 0x110]; u16 h386; u8 pe[0x3f0 - 0x388]; };
#endif
#if TARGET_PC
struct ChapD { u8 pad[0x8f]; u8 b8f; u8 p90[0x14]; FE10_BP32(void) a4;   /* chapter record (FE10Data): big-endian */ u8 a8; u8 a9; u8 aa; u8 ab; u8 pac[4]; u8 b0, b1, b2, b3; };
#else
struct ChapD { u8 pad[0x8f]; u8 b8f; u8 p90[0x14]; void* a4; u8 a8; u8 a9; u8 aa; u8 ab; u8 pac[4]; u8 b0, b1, b2, b3; };
#endif
struct GS { u8 pad[0x10]; u8 b10; u8 p11; s16 h12; };
extern "C" {
extern UX* lbl_804CB810;
extern GS lbl_803CAB38;
ChapD* chapterDataFind(u8);
void armyRelationTableBuild(void*, int);
u8 chapterGradeByLosses(GS*);
void* groupRecordAt(u8);
void unitSetBelong(UX*, u8);
UX* unitFindByPersonName(void*);
}
static inline UX* unitAt(u8 id) {
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
static inline int rkLow(int v, ChapD* c) {
    int r = 0x45;
    if (v >= c->b3) {
        r = 0x44;
        if (v >= c->b2) {
            r = 0x43;
            if (v >= c->b1) {
                r = 0x42;
                if (v >= c->b0) {
                    r = 0x41;
                }
            }
        }
    }
    return r;
}
static inline int rkHigh(int v, ChapD* c) {
    int r = 0x45;
    if (v <= c->ab) {
        r = 0x44;
        if (v <= c->aa) {
            r = 0x43;
            if (v <= c->a9) {
                r = 0x42;
                if (v <= c->a8) {
                    r = 0x41;
                }
            }
        }
    }
    return r;
}
static inline u8 gradeTurns(GS* g) {
    if (g->b10 < 0x5a) {
        return 0x2d;
    }
    return rkHigh(g->h12, chapterDataFind(g->b10));
}

extern "C" u8 chapterGradeFromKills(GS* g) {
    int sum;
    u8 buf[0x10];
    int i;
    if (g->b10 < 0x5a) {
        return 0x2d;
    }
    sum = 0;
    armyRelationTableBuild(buf, 4);
    for (i = 1; i < 0xff; i++) {
        UX* u = unitAt(i);
        if (u->ec && buf[u->f4->b8]) {
            sum += u->h386;
        }
    }
    return rkLow(sum, chapterDataFind(g->b10));
}

extern "C" u8 chapterGradeOverall(GS* g) {
    int sum;
    if (g->b10 < 0x5a) {
        return 0x2d;
    }
    sum = 0x45 - gradeTurns(g);
    sum += 0x45 - chapterGradeByLosses(g);
    sum += 0x45 - chapterGradeFromKills(g);
    return 0x45 - sum / 3;
}

static inline void sweep(u8 k, u8* p) {
    int i;
    for (i = 1; i <= 0xfe; i++) {
        UX* u = unitAt(i);
        if (u->ec && p[u->f4->b8]) {
            switch (u->f4->b8) {
            case 0:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
                unitSetBelong(u, k);
                u->flags &= ~0x100ULL;
                break;
            }
        }
    }
}
#pragma use_lmw_stmw on
extern "C" void chapterRecordApplyStartFlags(void) {
    ChapD* c = chapterDataFind(lbl_803CAB38.b10);
    if (c) {
        u8 k = c->b8f;
        void* a = c->a4;
        void* r = groupRecordAt(k);
        if (k && a && r) {
            u8 buf[0x10];
            armyRelationTableBuild(buf, 5);
            sweep(k, buf);
            {
                UX* x = unitFindByPersonName(a);
                if (x) {
                    *(u32*)&((u8*)x)[0x10c] |= 0x100;
                }
            }
        }
    }
}
