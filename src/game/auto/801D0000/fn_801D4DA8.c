#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 conversationAnyAvailable();
extern u8 lbl_803CAB38[0x988];
s32 baseMenuRowStateConversation(u8 *arg0) {
    s32 r;
    s32 t;
    if (lbl_803CAB38[0x9D] != 0) {
        return 3;
    }
    t = conversationAnyAvailable();
    arg0[4] = t;
    r = 2;
    if (t != 0) {
        r = 0;
    }
    return r;
}
