#include "game/names.h"
/* r19: copied from wip/fn_802662EC.cpp; `sched` level (same instructions per basic block, order differs). */
/* 17 words: x,y string registers and the hoisted 0x4330 take the wrong saved registers; hill.py stuck. */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

extern "C" {

f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
void gfxDepthAddInState(f32 v);
const char* controlGlyphA(void);
const char* controlGlyphB(void);
const char* controlGlyphY(void);
const char* controlGlyphL(void);
const char* controlGlyphLowerS(void);
void fn_80291110(char* a, const char* b);
void textDrawWithShadowThunk(const char* s, int a, int b, int c);

void relationChartHintLineDraw(void) {
    /*P*/
    int a;
    int b;
    u8 col;
    u8 al;
    char buf[0x60];
    char sub[0x20];
    /*E*/
    a = (int)easeValue(0.0f, 255.0f, lbl_804CC008->m52, 24.0f, 0);
    b = (int)easeValue(0.0f, 255.0f, lbl_804CC008->m50, 24.0f, 0);
    if (lbl_804CC008->m4C == 1) {
        lbl_804CC008->m50 += 2;
        if (lbl_804CC008->m50 > 0x18) {
            lbl_804CC008->m50 = 0x18;
        }
        lbl_804CC008->m52 += 1;
        if (lbl_804CC008->m52 > 0x18) {
            lbl_804CC008->m52 = 0x18;
        }
    } else {
        lbl_804CC008->m50 -= 2;
        if (lbl_804CC008->m50 < 0) {
            lbl_804CC008->m50 = 0;
        }
    }
    al = (u8)a < 0x5A ? 0 : (u8)a;
    col = al * (u8)b / 255;
    gfxDepthAddInState(-7.0f);
    {
    /*P*/
    const char* g;
    const char* f;
    const char* e;
    const char* d;
    const char* c;
    const char* y;
    const char* x;
    const char* s;
    /*E*/
    s = lbl_80372C90;
    x = messageTextResolve(s + 0x199);
    y = controlGlyphB();
    c = messageTextResolve(s + 0x24C);
    d = controlGlyphY();
    e = messageTextResolve(s + 0x242);
    f = controlGlyphL();
    g = messageTextResolve(s + 0x191);
    fn_80290DDC(buf, s + 0x22E, controlGlyphLowerS(), g, f, e, d, c, y, x);
    if (lbl_804CC008->m4E == 1) {
        g = messageTextResolve(s + 0x257);
        fn_80290DDC(sub, s + 0x1C2, controlGlyphA(), g);
        fn_80291110(buf, sub);
    }
    }
    textDrawWithShadowThunk(buf, col, (u8)b, 0);
    gfxDepthAddInState(7.0f);
}

}
