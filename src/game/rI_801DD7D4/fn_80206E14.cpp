#include "game/names.h"
#pragma auto_inline off
extern "C" {
#include "game/rI_801DD7D4/fn_shop.h"
#ifndef FE10_SLOT   /* MWCC: the plain slot read (fe10/endian.h has the host one) */
#define FE10_SLOT(T, lv) *(T**)&lv
#endif
#if TARGET_PC   /* `it` is the 32-bit Wii address of an item slot: no sign extension */
#define FE10_ITEMP(v) fe10_p32((u32)(v))
#else
#define FE10_ITEMP(v) (v)
#endif
#define BODY_fn_80206E14(FN, AT) \
void FN(Sc* o) { \
    VL* w; \
    int** p; \
    int it; \
    int k; \
    int pr; \
    W* h; \
    w = FE10_SLOT(VL, o->x4c); \
    p = (int**)AT(w, w->v34()); \
    ((W*)w)->x51 = 1; \
    uiTaskWindowUpdateFirst(o); \
    if (p != (int**)AT(w, w->v34())) { \
        p = (int**)AT(w, w->v34()); \
        if (helpWindowIsOpen(lbl_8041EB20) != 0) { \
            if (p != NULL) { \
                Pt q = mk(((VS*)w)->v48()); \
                helpWindowShowItem(lbl_8041EB20, (int)*p, q.x, q.y); \
            } else { \
                helpWindowClose(lbl_8041EB20); \
            } \
        } \
    } \
    h = uiTaskWindowFindById(o, 1, 0); \
    *(int*)((u8*)h + 0x40) = p != NULL ? (int)*p : 0; \
    if (((W*)w)->x50 == 0 && !inputBlocked()) { \
        k = ((VS*)lbl_804CB5B8)->v48(); \
        if ((k & 0x400) && p != NULL && helpWindowIsOpen(lbl_8041EB20) == 0) { \
            it = (int)*p; \
            pr = PRICE(o, it); \
            if (pr > gameDataMoneyGet(lbl_803CAB38)) { \
                SND(0x74); \
                talkWindowResetForMessage(o->x64->x34); \
                HELP(o, x74); \
                o->x5e = 4; \
                procScriptGotoState(o, 0x13); \
            } else { \
                SND(0x82); \
                if (((Item*)FE10_ITEMP(it))->x26 == 0xff) { \
                    procScriptGotoState(o, 7); \
                } else { \
                    procScriptGotoState(o, 0xa); \
                } \
            } \
        } else if ((k & 0x2000) && helpWindowIsOpen(lbl_8041EB20) == 0 && p != NULL) { \
            Pt q = mk(((VS*)w)->v48()); \
            helpWindowOpenForItem(lbl_8041EB20, o, (int)*p, q.x, q.y); \
            *(u32*)lbl_8041EB20 |= 2; \
        } else if ((k & 0x2800) && helpWindowIsOpen(lbl_8041EB20) != 0) { \
            helpWindowClose(lbl_8041EB20); \
        } else if ((k & 0x800) && helpWindowIsOpen(lbl_8041EB20) == 0) { \
            ((W*)w)->x51 = 0; \
            mvx(o, h, 0x1a2); \
            procScriptGotoState(o, 0x1a); \
            SND(0x92); \
        } \
    } \
}
BODY_fn_80206E14(shopListInputHandle, atA)
BODY_fn_80206E14(shopListInputHandleSecond, atB)
}
