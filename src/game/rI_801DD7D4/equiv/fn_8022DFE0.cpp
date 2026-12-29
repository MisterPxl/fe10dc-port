#include "game/names.h"
/* forgeShopHelpBarBuild (round 19): builds the help bar (0x68 widget, id -0x1000) and the 0x48 funds box of a shop
   screen, sets the help text from the screen data and the text scale (halved in one display mode). */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038C1C0[], lbl_8038E070[];
extern char lbl_80372600[];
extern char lbl_80390B3C[];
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
struct Dat { u8 p[0xa0]; FE10_P32(const char) xa0; };
#else
struct Dat { u8 p[0xa0]; const char* xa0; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x74]; FE10_P32(G3) a74; u8 p78[8]; u8 a80; u8 p81[3]; f32 a84; FE10_P32(Dat) a88; };
#else
struct Sc { u8 p[0x74]; G3* a74; u8 p78[8]; u8 a80; u8 p81[3]; f32 a84; Dat* a88; };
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
extern "C" void forgeShopHelpBarBuild(Sc* s) {
    {
        WB* b = newB();
        b->w.id = -0x1000;
        b->a4c = 1;
        b->a64 = lbl_80372600;
        b->w.flags |= 0x10;
        b->a60 = 0;
        b->w.a28 = 8;
        uiSlideTaskInsertEntry(s, b);
    }
    {
        G3* g = newG();
        s->a74 = g;
        if (g != NULL) g->w.rc++;
    }
    s->a74->w.id = 5;
    s->a74->w.a28 = 8;
    s->a74->a40 = messageTextResolve(lbl_80372600 + 1);
    s->a74->a44 = shopMessageByKind(s->a80);
    uiSlideTaskInsertEntry(s, s->a74);
    setHelp(s, s->a88->xa0);
    s->a84 = 1.0f;
    if (shopItemOwnedCheck(itemRecordByName(lbl_80390B3C))) s->a84 *= 0.5f;
}
