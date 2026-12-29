#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

static inline int rk(int v, u8* t) {
    int r = 0x45;
    if (v <= t[3]) {
        r = 0x44;
        if (v <= t[2]) {
            r = 0x43;
            if (v <= t[1]) {
                r = 0x42;
                if (v <= t[0]) {
                    r = 0x41;
                }
            }
        }
    }
    return r;
}
extern "C" int chapterGradeByLosses(RankData* g) {
    int n;
    Unit2* u;
    if (g->b10 < 0x5a) {
        return 0x2d;
    }
    n = 0;
#if TARGET_PC
    u = ((Unit2*)fe10_p32(*(u32*)(lbl_804CB814 + 0x48)));
#else
    u = *(Unit2**)(lbl_804CB814 + 0x48);
#endif
    while (u) {
        u64 f = u->flags108;
        u = u->next;
        if (f & 0x8000) {
            n++;
        }
    }
    {
        u8* t = chapterDataFind(g->b10)->aAC;
        return rk(n, t);
    }
}
