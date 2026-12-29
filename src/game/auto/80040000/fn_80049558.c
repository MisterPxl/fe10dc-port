#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void battleResultsWriteBack(void *);
FE10_PROTO int unitHpIsZero(void *);
FE10_PROTO void unitAnimRecordStartOrReset(void *, int);
#else
M2C_UNK battleResultsWriteBack();
s32 unitHpIsZero();
M2C_UNK unitAnimRecordStartOrReset();
#endif
extern u8 lbl_803C8E80[0x1648];

void battleWriteBackAndRestartFighterAnims(void) {
    M2C_UNK *var_r29;
    s32 var_r28;
    s32 t;

    battleResultsWriteBack(lbl_803C8E80);
    var_r28 = 0;
    do {
        switch (var_r28) {                          /* irregular */
        case 0:
            var_r29 = lbl_803C8E80;
            break;
        case 1:
            var_r29 = lbl_803C8E80 + 0x4A0;
            break;
        case 2:
            var_r29 = lbl_803C8E80 + 0x940;
            break;
        default:
            var_r29 = NULL;
            break;
        }
        if ((unitHpIsZero(var_r29) == 0) && ((t = M2C_FIELD(var_r29, s32 *, 0x3F0)) != 0)) {
#if TARGET_PC
            unitAnimRecordStartOrReset(fe10_i2p(t), 0x10);
#else
            unitAnimRecordStartOrReset(t, 0x10);
#endif
        }
        var_r28 += 1;
    } while (var_r28 < 2);
}

