#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. forgeCardListLayout: (a) stale r4 before fn_80079150(size). See
   docs/SCHED_REVIEW.md. */
/* forgeCardListLayout: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
int* residentDataFindByName(const char*);
void randomStateSave(void*);
void randomStateRestore(void*);
u32 randomPercentRoll(void);
u32 randStir(void);
extern char lbl_80371974[];
extern u8 lbl_803CAB38[];
extern u8 lbl_8038F868[];
struct Card { u8 p[8]; u8 a8; u8 p9[3]; };
#if TARGET_PC
struct W4C { WF w; s8 a40; f32 a44; FE10_P32(void) a48; };
#else
struct W4C { WF w; s8 a40; f32 a44; void* a48; };
#endif
#if TARGET_PC
class SC { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } };
#else
class SC { public: virtual int v08(); virtual int v0C(void*, int); };
#endif
#if TARGET_PC
struct SO { WF w; u8 p40[0xc]; FE10_P32(W4C) a4c[5]; u8 p60; s8 a61; u8 a62[1]; };
#else
struct SO { WF w; u8 p40[0xc]; W4C* a4c[5]; u8 p60; s8 a61; u8 a62[1]; };
#endif
static inline void wfI(WF* w, s16 x, s16 a26) { wfInit(w, x, 0, x + 0x78, 0xb6, 0x78, 0xb6, a26, 0x10); }
static inline W4C* newC(SO* o, s16 x) {
    W4C* c = (W4C*)fn_80079150(0x4c);
    if (c != NULL) {
        wfI(&c->w, x, o->w.a26 - 1);
        c->w.vt = lbl_8038F868;
        c->a40 = -1;
        c->a44 = 0.0f;
        c->a48 = fn_80079150(0xc);
        ((Lst*)c)->v2C();
    }
    return c;
}
struct CD { int n; Card c[1]; };
static inline Card* at(CD* d, int i) { return &d->c[i]; }
static inline Card* at2(CD* d, int i) { Card* c = d->c; return &c[i]; }
static inline Card* at3(CD* d, int i) { return (Card*)((char*)d + 4) + i; }
static inline CD* cd() { return (CD*)residentDataFindByName(lbl_80371974 + 0x17d); }
void forgeCardListLayout(SO* o) {
#if TARGET_PC
    u8 st[8]; /* randomStateSave writes 6 bytes */
#else
    u8 st[4];
#endif
/*P*/
    s8 n;
    u8 r;
    u8 sum;
    int xo;
    int sel;
    int k;
    s8 i;
    W4C* c;
/*E*/
    int h=o->w.y1-o->w.y0; s16 ww=o->w.x1-o->w.x0; o->w.ix0 = 0; o->w.iy0 = 0; o->w.ix1 = ww; o->w.tx = 0; o->w.ty = 0; o->w.iy1 = h; o->w.a1c = (s16)h >> 1; o->w.a1a = (s16)ww >> 1;
#if TARGET_PC
    n = *(const FE10_BE32*)residentDataFindByName(lbl_80371974 + 0x17d);   /* FSHOP_CARD_DATA: BE card count */
#else
    n = *residentDataFindByName(lbl_80371974 + 0x17d);
#endif
    randomStateSave(st);
    randomStateRestore(lbl_803CAB38 + 0x94);
    r = randomPercentRoll();
    sum = 0;
    o->a61 = sum;
    for (i = 0; i < n; i++) {
        {Card* q=(Card*)((char*)cd()+4); q+=i; sum = sum + q->a8;}
        if (r < sum) { o->a61 = i; break; }
    }
    randomStateSave(o->a62);
    randomStateRestore(st);
    sel = randStir() % 5;
    xo = 0;
    for (k = 0; k < 5; k++, xo += 0x78) {
        if (o->a4c[k] != NULL) ((SC*)o)->v0C(o->a4c[k], 0);
        c = newC(o, xo);
        o->a4c[k] = c;
        c->w.a28 = 8;
        o->a4c[k]->w.sy = 0.0f;
        if (k == sel) {
            o->a4c[k]->a40 = o->a61;
        } else {
            s8 v;
            do {
                v = randStir() % (u32)n;
                if (v == o->a61) {
                    v = -1;
                } else {
                    for (int j = 0; j < k; j++) {
                        if (v == o->a4c[j]->a40) { v = -1; break; }
                    }
                }
            } while (v == -1);
            o->a4c[k]->a40 = v;
        }
        uiWindowAddChild(o, o->a4c[k]);
    }
}
}
