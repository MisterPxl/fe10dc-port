#include "game/names.h"
/* shopHelpBarBuildSecond (round 19): builds the help bar and the funds box of a shop list screen (title depends on the
   buy/sell flag) and sets the text scale. Same shape as forgeShopHelpBarBuild. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038C1C0[], lbl_8038E070[];
extern char lbl_803711E8[];
extern char lbl_8038F468[];
void* uiTaskWindowFindById(void*, int, int);
const char* messageTextResolve(const char*);
int shopMessageByKind(int);
int shopItemOwnedCheck(int);
int itemRecordByName(const char*);
}
#if TARGET_PC
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; FE10_P32(const char) a64; };
#else
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; const char* a64; };
#endif
#if TARGET_PC
struct G3 { WF w; FE10_P32(const char) a40; int a44; };
#else
struct G3 { WF w; const char* a40; int a44; };
#endif
#if TARGET_PC
struct Dat { u8 p[0x70]; FE10_P32(const char) x70; };
#else
struct Dat { u8 p[0x70]; const char* x70; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x50]; FE10_P32(G3) a50; u8 p54[8]; u8 a5c; u8 a5d; u8 p5e[2]; f32 a60; FE10_P32(Dat) a64; };
#else
struct Sc { u8 p[0x50]; G3* a50; u8 p54[8]; u8 a5c; u8 a5d; u8 p5e[2]; f32 a60; Dat* a64; };
#endif
static inline WB* newB(void) {
    WB* b = (WB*)fn_80079150(0x68);
    if (b != NULL) {
        wfInit(&b->w, 0, 400, 0x260, 0x1c0, 0x260, 0x30, 0x78, 0x10);
        b->a40 = 0; b->a44 = 0; b->a48 = 0; b->a4c = 0;
        b->a50 = 1;
        b->a5a = 0; b->a5e = 0;
        b->w.vt = lbl_8038C1C0;
        b->a60 = 0; b->a64 = 0;
        b->a58 = 0x30; b->a5c = 0x30;
        b->a54 = 0.75f;
    }
    return b;
}
static inline G3* newG(void) {
    G3* g = (G3*)fn_80079150(0x48);
    if (g != NULL) {
        wfInit(&g->w, 0x14, 0x144, 0xe4, 0x194, 0xd0, 0x50, 0x46, 0x10);
        g->w.vt = lbl_8038E070;
        g->a40 = 0;
        g->a44 = 0;
        ((VO0N*)g)->v2C();
    }
    return g;
}
static inline void setHelp(void* s, const char* t) {
    WB* h = (WB*)uiTaskWindowFindById(s, -0x1000, 0);
    if (h != NULL) h->a64 = t;
}
extern "C" void shopHelpBarBuildSecond(Sc* s) {
    {
        WB* b = newB();
        b->w.id = -0x1000;
        b->a4c = 1;
        b->a64 = lbl_803711E8 + 0x45;
        b->w.flags |= 0x10;
        b->a60 = 0;
        b->w.a28 = 8;
        uiSlideTaskInsertEntry(s, b);
    }
    {
        G3* g = newG();
        s->a50 = g;
        if (g != NULL) g->w.rc++;
    }
    s->a50->w.id = 2;
    s->a50->w.a28 = 8;
    if (s->a5c == 0) {
        s->a50->a40 = messageTextResolve(lbl_803711E8 + 0x46);
    } else {
        s->a50->a40 = messageTextResolve(lbl_803711E8 + 0x51);
    }
    s->a50->a44 = shopMessageByKind(s->a5d);
    uiSlideTaskInsertEntry(s, s->a50);
    setHelp(s, s->a64->x70);
    s->a60 = 1.0f;
    if (shopItemOwnedCheck(itemRecordByName(lbl_8038F468))) s->a60 *= 0.5f;
}
