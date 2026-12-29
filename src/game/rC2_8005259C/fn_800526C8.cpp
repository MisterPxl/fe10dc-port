#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuOsDsModeValue4(void) {
    return 0x4;
}

extern "C" const char* menuHelpOsDs(void) {
    if (lbl_804CB3F8 == 0x33) {
        return messageTextResolve(lbl_804CA2D8);
    }
    return messageTextResolve(lbl_804CA2D0);
}

extern "C" const char* menuCaptionOsDs(void) {
    if (lbl_804CB3F8 == 0x33) {
        return messageTextResolve(lbl_804CA2C8);
    }
    return messageTextResolve(lbl_804CA2C0);
}

extern "C" int menuOmDmModeValue3(void) {
    return 0x3;
}

extern "C" const char* menuHelpOmDm(void) {
    if (lbl_804CB3F8 == 0x33) {
        return messageTextResolve(lbl_804CA2F8);
    }
    return messageTextResolve(lbl_804CA2F0);
}

extern "C" const char* menuCaptionOmDm(void) {
    if (lbl_804CB3F8 == 0x33) {
        return messageTextResolve(lbl_804CA2E8);
    }
    return messageTextResolve(lbl_804CA2E0);
}

extern "C" int menuOnDnModeValue0(void) {
    return 0x0;
}

extern "C" const char* menuHelpOnDn(void) {
    if (lbl_804CB3F8 == 0x33) {
        return messageTextResolve(lbl_804CA318);
    }
    return messageTextResolve(lbl_804CA310);
}

extern "C" const char* menuCaptionOnDn(void) {
    if (lbl_804CB3F8 == 0x33) {
        return messageTextResolve(lbl_804CA308);
    }
    return messageTextResolve(lbl_804CA300);
}

extern "C" int menuIsActiveDe(void) {
    return lbl_804CB3F8 == 0x34 ? 0 : 3;
}

extern "C" int menuDeModeValue1(void) {
    return 0x1;
}

extern "C" const char* menuHelpDe(void) {
    return messageTextResolve(lbl_804CA328);
}

extern "C" const char* menuCaptionDe(void) {
    return messageTextResolve(lbl_804CA320);
}

extern "C" int menuIsActiveOf(void) {
    return lbl_804CB3F8 == 0x33 ? 0 : 3;
}

extern "C" int menuOfModeValue2(void) {
    return 0x2;
}

extern "C" const char* menuHelpOf(void) {
    return messageTextResolve(lbl_804CA338);
}

extern "C" const char* menuCaptionOf(void) {
    return messageTextResolve(lbl_804CA330);
}

extern "C" void mapCursorStepWhenIdle(void) {
    if (mapVisualizeIsUnheld() && !(lbl_804CB700 & 0x80)) {
        mapCursorUpdate();
        mapCursorAnimateAndPlace();
    }
}

extern "C" void moveCursorPathStep(void) {
    s8 y;
    s8 x;
    mapCursorUpdate();
    mapCursorAnimateAndPlace();
    y = lbl_803CAB38.f938;
    x = lbl_803CAB38.f934;
    cursorPathSelectTileThunk(x, y);
    cursorPathArrowDrawRegister();
}
