#include "game/names.h"
/* glossaryTabsDraw: 10 words. st should be r30, the page-match flag r29; increments come y, then ofs. */
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void textDrawFormattedSized(s16 x, s16 y, u8 a, int b, int c, f32 s, f32 t, const char* f, ...);
void captionLabelDraw(int x, int y, int w, int h, int a, int b, int c);
void cursorArrowBounceDraw(int x, int y, int a);
const char* personDisplayName(void* p);
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawPulsedAt(f32 x, f32 y, int a, const char* s);

static inline u8 pageSel(DictState* st, int i) { return st->page - i == 0; }

#pragma push
#pragma use_lmw_stmw off
void glossaryTabsDraw(int x, int y) {
    DictState* st = lbl_804CC004;
    int ofs;
    int i;
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    i = 0;
    ofs = 0;
    do {
        int sel = i == st->page;
        textDrawFormattedSized(x, y, (u8)sel, 1, 0, 1.0f, 0.0f, messageTextResolve(*(const char**)((u8*)lbl_804306E8.t0 + ofs)));
        i++;
        y += 0x18;
        ofs += 8;
    } while (i < 2);
    if (lbl_804CC004->mode == 0) {
        gfxDepthAddInState(-1.0f);
        captionLabelDraw(st->m1A + 0x2E, st->m1C + 0xC, 0xB4, 0x17, 0x19, 0x4B, 1);
        gfxDepthAddInState(-1.0f);
        cursorArrowBounceDraw(st->m1A, st->m1C, 1);
        gfxDepthAddInState(2.0f);
    }
    gfxDepthAddInState(1.0f);
}
#pragma pop

