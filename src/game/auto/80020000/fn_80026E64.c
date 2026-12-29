#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void equipClearIfFlagged(void *, void *);
FE10_PROTO void weaponSlotsSetAndCopy(void *, void *);
FE10_PROTO void * battleUnitUsableWeaponSlotOrDefault(void *);
FE10_PROTO void itemSlotClear(void *);
FE10_PROTO void * itemSlotAttrsPtr(void *);
FE10_PROTO int skillTableHasName(void *, void *);
#else
M2C_UNK equipClearIfFlagged();
M2C_UNK weaponSlotsSetAndCopy(void *, s32);
M2C_UNK battleUnitUsableWeaponSlotOrDefault();
M2C_UNK itemSlotClear(M2C_UNK);
s8 * itemSlotAttrsPtr();
s32 skillTableHasName();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA510;
#else
extern s32 lbl_804CA510;
#endif

void equipFlagsCheckAndSet(
#if TARGET_PC
s8 *arg0, void *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
    weaponSlotsSetAndCopy(arg0, arg1);
    if ((M2C_FIELD(itemSlotAttrsPtr(arg1), s32 *, 4) & 0x4000) && (skillTableHasName(arg0 + 0x12C, lbl_804CA510) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x15EC) = (s32) (M2C_FIELD(arg0, s32 *, 0x15EC) | 0x200);
        itemSlotClear(battleUnitUsableWeaponSlotOrDefault(arg0 + 0x4A0));
    }
    equipClearIfFlagged(arg0 + 0x4A0, arg0);
}
