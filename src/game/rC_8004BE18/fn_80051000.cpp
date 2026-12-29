#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuIsActiveTalk(void) {
    if (lbl_803CA870.b28 & 1) {
        return 3;
    }
    if (lbl_803CA870.b16) {
        return 3;
    }
    talkTargetsScan(lbl_803CA870.unit);
    if (lbl_803E7320.i0 == 0) {
        return 3;
    }
    return unitPairBothFreeToAct(lbl_803CA870.unit, 0) ? 0 : 2;
}

extern "C" const char* menuHelpTalk(void) {
    return messageTextResolve(lbl_8037D778);
}

extern "C" const char* menuCaptionTalk(void) {
    return messageTextResolve(lbl_8037D76C);
}

extern "C" int menuSelectExtinction(void) {
    extinctionTargetsScan(lbl_803CA870.unit);
    {
        Pos8* p = recordListAt(&lbl_803E7320, 0);
        u8 y = p->y;
        u8 x = p->x;
        lbl_803CA870.pos13.x = x;
        lbl_803CA870.pos13.y = y;
    }
    actionStateSet(&lbl_803CA870, 0x3b);
    return 5;
}

extern "C" int menuIsActiveExtinction(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    extinctionTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 == 0 ? 3 : 0;
}

extern "C" const char* menuHelpExtinction(void) {
    return messageTextResolve(lbl_8037D798);
}

extern "C" const char* menuCaptionExtinction(void) {
    return messageTextResolve(lbl_8037D784);
}

extern "C" int menuSelectTorch(void) {
    torchTargetsScan(lbl_803CA870.unit);
    {
        Pos8* p = recordListAt(&lbl_803E7320, 0);
        u8 y = p->y;
        u8 x = p->x;
        lbl_803CA870.pos13.x = x;
        lbl_803CA870.pos13.y = y;
    }
    actionStateSet(&lbl_803CA870, 0x37);
    return 5;
}

extern "C" int menuIsActiveTorch(Bytes8* a) {
    u8 k;
    if (lbl_803CA870.b16) {
        return 3;
    }
    torchTargetsScan(lbl_803CA870.unit);
    if (lbl_803E7320.i0 == 0) {
        return 3;
    }
    k = a->b[4] = pairListFirstTerrainGroup(&lbl_803E7320);
    switch (k) {
    case 0xaa:
        if (lbl_803CA870.unit->f4->b8 != 0) {
            return 3;
        }
        break;
    case 0x80:
        if (lbl_803CA870.unit->f4->b8 == 0) {
            return 3;
        }
        break;
    case 0x2c:
        break;
    }
    return 0;
}

extern "C" const char* menuHelpTorch(void) {
    return messageTextResolve(lbl_8037D7B4);
}

extern "C" const char* menuCaptionTorch(void) {
    return messageTextResolve(lbl_8037D7A8);
}
