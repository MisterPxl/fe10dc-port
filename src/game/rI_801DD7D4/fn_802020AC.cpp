#include "game/names.h"
/* sellShopHelpLineBuild: builds the help bar (0x68 widget, id -0x1000) and a 0x48 info panel (id 3) holding a
   resource looked up by name and an icon for byte +0x44 of the screen, then sets the help text from the
   screen's context (+0x48)->+0x30.
   Exact (check_func.py --symbol-map sellShopHelpLineBuild.symbols.json --strict-references). */
#include "game/rI_801DD7D4/types.h"
#include "game/helpbar.h"

#if TARGET_PC
extern "C" char fe10_vt_infopanel[] FE10_ASM_SYM("lbl_8038E070");
#endif
/* 0x48 panel: HbWidget plus two pointers; its constructor calls slot 9 (vtable +0x2C). */
#if TARGET_PC
class HbInfoPanel : public HbWidget {   /* Wii layout (helpbar.h): game vtable, slot +0x2C = host slot 9 */
public:
    FE10_P32(void) a40; FE10_P32(void) a44;
    HbInfoPanel() : HbWidget(0x14, 0x13c, 0xe4, 0x18c, 0xd0, 0x50, 0x46, 0x10) {
        a40 = 0;
        a44 = 0;
        FE10_HB_VT(fe10_vt_infopanel);
        fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C);
    }
};
#else
class HbInfoPanel : public HbWidget {
public:
    void* a40; void* a44;
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9();
    HbInfoPanel() : HbWidget(0x14, 0x13c, 0xe4, 0x18c, 0xd0, 0x50, 0x46, 0x10) {
        a40 = 0;
        a44 = 0;
        v9();
    }
};
#endif

#if TARGET_PC
struct Ctx { u8 p[0x30]; FE10_P32(const char) x30; };
#else
struct Ctx { u8 p[0x30]; const char* x30; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x44]; u8 x44; u8 p45[3]; FE10_P32(Ctx) x48; };
#else
struct Sc { u8 p[0x44]; u8 x44; u8 p45[3]; Ctx* x48; };
#endif
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
extern char lbl_8036FBC0[];
void* messageTextResolve(const char*);
#if TARGET_PC
FE10_PROTO ptr32<void> shopMessageByKind(u8);
#else
void* shopMessageByKind(u8);
#endif
}
extern "C" void sellShopHelpLineBuild(Sc* o) {
    HbHelpBar* s;
    HbInfoPanel* g;
    s = new HbHelpBar;
    s->id = -0x1000;
    s->s.w[3] = 1;
    s->a64 = lbl_8036FBC0;
    s->flags |= 0x10;
    s->a60 = 0;
    s->a28 = 8;
    uiSlideTaskInsertEntry(o, s);
    g = new HbInfoPanel;
    g->id = 3;
    g->a28 = 0;
    g->a40 = messageTextResolve(lbl_8036FBC0 + 1);
    g->a44 = shopMessageByKind(o->x44);
    uiSlideTaskInsertEntry(o, g);
    {
        const char* m = o->x48->x30;
        HbHelpBar* w = (HbHelpBar*)uiTaskWindowFindById(o, -0x1000, 0);
        if (w) w->a64 = m;
    }
}
