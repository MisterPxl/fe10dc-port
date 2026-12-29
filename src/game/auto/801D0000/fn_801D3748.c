#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
#else
M2C_UNK nodeUnblock();
#endif
void procScriptGotoState(s8*, int);
#if TARGET_PC
FE10_PROTO void procChildCountDec(void *);
FE10_PROTO void * uiTaskWindowFindById(void *, int, int);
#else
M2C_UNK procChildCountDec();
s8 * uiTaskWindowFindById();
#endif
extern u8 lbl_8038C17C[0x13];
extern u8 lbl_803CA870[0x130];

void basesConfirmExitAnswer(s8 *arg0) {
    s8 *temp_r3;

    switch ((s32) M2C_FIELD(lbl_803CA870, u8 *, 0xC)) { /* irregular */
    case 0x81:
        procScriptGotoState(arg0, 0x19);
        return;
    case 0x80:
#if TARGET_PC
        procChildCountDec(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x4C)));
#else
        procChildCountDec(M2C_FIELD(arg0, s32 *, 0x4C));
#endif
        temp_r3 = uiTaskWindowFindById(arg0, -0x1000, 0);
        if (temp_r3 != NULL) {
#if TARGET_PC
            M2C_FIELD(temp_r3, u32 *, 0x64) = fe10_c32((const void*)(lbl_8038C17C));
#else
            M2C_FIELD(temp_r3, M2C_UNK **, 0x64) = lbl_8038C17C;
#endif
        }
        nodeUnblock(arg0);
        return;
    }
}

