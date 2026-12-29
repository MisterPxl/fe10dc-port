#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectOrderModePick(Cmd0* c) {
    lbl_803CA870.i18 = (u8)c->v58();
    noticePopupAdd(c->vC(), 0, 0x28, 0);
    return 6;
}
