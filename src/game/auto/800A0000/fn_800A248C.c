#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK noticePopupKillAll();
M2C_UNK scriptDeleteNoticeFrame();
#if TARGET_PC
FE10_PROTO void nodeTableDestroyByName(char *);
#else
M2C_UNK nodeTableDestroyByName();
#endif
M2C_UNK unitsStopModelsAllArmies();
M2C_UNK moveLimitViewStop();
extern u8 lbl_80364C1C[0x424];

void eventNodesTearDown(void) {
    nodeTableDestroyByName(lbl_80364C1C + 0x14);
    nodeTableDestroyByName(lbl_80364C1C + 0x1B);
    nodeTableDestroyByName(lbl_80364C1C + 0x22);
    nodeTableDestroyByName(lbl_80364C1C + 0x2D);
    nodeTableDestroyByName(lbl_80364C1C + 5);
    nodeTableDestroyByName(lbl_80364C1C + 0x38);
    scriptDeleteNoticeFrame();
    moveLimitViewStop();
    noticePopupKillAll();
    unitsStopModelsAllArmies();
}
