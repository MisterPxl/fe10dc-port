#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void centeredCaptionStackDraw(int,int,void*,void*,void*);
#if TARGET_PC
FE10_PROTO void dialogFrameDraw(void *, void *, int);
#else
void dialogFrameDraw(int,int,int);
#endif
extern u8 lbl_804CA138[0x6];
extern u8 lbl_804CA140[0x6];
extern u8 lbl_804CA148[0x6];
void stealMenuSlot10CaptionDraw(int a, int b) {
#if TARGET_PC
    dialogFrameDraw(fe10_i2p(a), fe10_i2p(b), 0);
#else
    dialogFrameDraw(a, b, 0);
#endif
    centeredCaptionStackDraw(0x138, 0xA0, lbl_804CA148, lbl_804CA140, lbl_804CA138);
}
