#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void centeredCaptionStackDraw(int, int, char *, char *, char *);
FE10_PROTO int gameDataHasConvoy(void *);
FE10_PROTO void dialogFrameDraw(void *, void *, int);
#else
M2C_UNK centeredCaptionStackDraw();
s32 gameDataHasConvoy();
void dialogFrameDraw(int,int,int);
#endif
extern u8 lbl_803CAB38[0x988];
extern u8 lbl_804CA0E8[0x6];
extern u8 lbl_804CA0F0[0x6];
extern u8 lbl_804CA0F8[0x6];
extern u8 lbl_804CA100[0x6];
extern u8 lbl_804CA108[0x6];
extern u8 lbl_804CA110[0x6];

void inventoryFullMenuSlot10CaptionDraw(int a, int b) {
#if TARGET_PC
    dialogFrameDraw(fe10_i2p(a), fe10_i2p(b), 0);
#else
    dialogFrameDraw(a, b, 0);
#endif
    if (gameDataHasConvoy(lbl_803CAB38) != 0) {
        centeredCaptionStackDraw(0x138, 0xA0, lbl_804CA110, lbl_804CA108, lbl_804CA100);
        return;
    }
    centeredCaptionStackDraw(0x138, 0xA0, lbl_804CA0F8, lbl_804CA0F0, lbl_804CA0E8);
}

