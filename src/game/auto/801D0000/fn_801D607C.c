#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplRelease(void **);
#else
M2C_UNK tplRelease();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CBDF8;
FE10_PROTO extern void *lbl_804CBDFC;
FE10_PROTO extern void *lbl_804CBE00;
FE10_PROTO extern void *lbl_804CBE04;
FE10_PROTO extern void *lbl_804CBE08;
#else
extern u8 lbl_804CBDF8[0x4];
extern u8 lbl_804CBDFC[0x4];
extern u8 lbl_804CBE00[0x4];
extern u8 lbl_804CBE04[0x4];
extern u8 lbl_804CBE08[0x4];
#endif
extern s32 lbl_804CBE0C;

void baseCardSheetsRelease(void) {
    s32 temp_r0;

    temp_r0 = lbl_804CBE0C - 1;
    lbl_804CBE0C = temp_r0;
    if (temp_r0 == 0) {
#if TARGET_PC /* the slots, not their contents; the callee clears 32 bits only */
        tplRelease(&lbl_804CBDF8);
        lbl_804CBDF8 = 0;
        tplRelease(&lbl_804CBDFC);
        lbl_804CBDFC = 0;
        tplRelease(&lbl_804CBE00);
        lbl_804CBE00 = 0;
        tplRelease(&lbl_804CBE04);
        lbl_804CBE04 = 0;
        tplRelease(&lbl_804CBE08);
        lbl_804CBE08 = 0;
#else
        tplRelease(lbl_804CBDF8);
        tplRelease(lbl_804CBDFC);
        tplRelease(lbl_804CBE00);
        tplRelease(lbl_804CBE04);
        tplRelease(lbl_804CBE08);
#endif
    }
}
