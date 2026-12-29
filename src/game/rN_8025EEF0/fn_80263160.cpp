#include "game/names.h"
/* Dictionary menu: list page draw */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

#pragma use_lmw_stmw on

extern "C" {

void windowFramePiecesDraw(void);
void glossaryTabsDraw(int x, int y);
void glossaryListBoxDraw(int x, int y);
void glossaryEntryNameDraw(int x, int y);
void glossaryEntryTextDraw(int x, int y);
void gfxDepthAddInState(f32 v);
const char* controlGlyphA(void);
const char* controlGlyphB(void);
const char* controlGlyphBar(void);
const char* controlGlyphMinus(void);
void fn_80291110(char* a, const char* b);
void textDrawWithShadowThunk(const char* s, int a, int b, int c);
void scrollbarSetScrollRow(void* p, int a);
void scrollbarSetTotalRows(void* p, int a);
void scrollbarSetPageRows(void* p, int a);
void scrollGaugeDraw(void* p);

#pragma push
#pragma use_lmw_stmw off
void glossaryScreenDraw(void) {
    char sub[0x60];
    char buf[0x60];
    const char* e1;
    const char* f1;
    const char* d1;
    const char* c1;
    const char* s;
    const char* b;
    const char* a;
    const char* c;
    const char* d;
    const char* e;
    const char* s1;
    const char* a1;
    DictState* pg;
    const char* b1;



    pg = DICT_PAGE(lbl_804CC004, lbl_804CC004->page);
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    windowFramePiecesDraw();
    glossaryTabsDraw(0x46, 0x42);
    glossaryListBoxDraw(0x18, 0x78);
    glossaryEntryNameDraw(0x199, 0x2A);
    glossaryEntryTextDraw(0xE8, 0x30);
    gfxDepthAddInState(-7.0f);
    switch (lbl_804CC004->mode) {
    case 0: {

        s = lbl_80372C90;
        a = messageTextResolve(s + 0x1A1);
        b = controlGlyphA();
        c = messageTextResolve(s + 0x199);
        d = controlGlyphB();
        e = messageTextResolve(s + 0x191);
        fn_80290DDC(buf, s + 0x180, controlGlyphBar(), e, d, c, b, a);
        textDrawWithShadowThunk(buf, 0xFF, 0, 0);
        break;
    }
    case 1: {

        s1 = lbl_80372C90;
        a1 = messageTextResolve(s1 + 0x1B6);
        b1 = controlGlyphB();
        c1 = messageTextResolve(s1 + 0x1AD);
        d1 = controlGlyphMinus();
        e1 = messageTextResolve(s1 + 0x191);
        fn_80290DDC(buf, s1 + 0x180, controlGlyphBar(), e1, d1, c1, b1, a1);
        DictState* st = lbl_804CC004;
        if (st->page == 0
#if TARGET_PC
            && (s16)fe10_ld16((u8*)st->list[st->cur] + 0xC) >= 0) {
#else
            && *(s16*)((u8*)st->list[st->cur] + 0xC) >= 0) {
#endif
            f1 = messageTextResolve(s1 + 0x1C8);
            fn_80290DDC(sub, s1 + 0x1C2, controlGlyphA(), f1);
            fn_80291110(buf, sub);
        }
        textDrawWithShadowThunk(buf, 0xFF, 0, 0);
        break;
    }
    }
    gfxDepthAddInState(7.0f);
    scrollbarSetScrollRow(lbl_804CC004->m78, (int)(28.0f * pg->f38));
    if (lbl_804CC004->listCount > 0) {
        scrollbarSetTotalRows(lbl_804CC004->m78, lbl_804CC004->listCount * 0x1C);
        if (lbl_804CC004->listCount < 9) {
            scrollbarSetPageRows(lbl_804CC004->m78, lbl_804CC004->listCount * 0x1C);
        } else {
            scrollbarSetPageRows(lbl_804CC004->m78, 0xFC);
        }
    } else {
        scrollbarSetTotalRows(lbl_804CC004->m78, 1);
        scrollbarSetPageRows(lbl_804CC004->m78, 1);
    }
    scrollGaugeDraw(lbl_804CC004->m78);
}
#pragma pop

}
