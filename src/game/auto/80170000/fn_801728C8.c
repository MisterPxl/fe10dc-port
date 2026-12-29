#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 kind8NodePairExists();
#if TARGET_PC
FE10_PROTO void * recordListAppendInit(void *, char, char, unsigned char, void *);
FE10_PROTO s32 unitPairBothFreeToAct(void *, void *);
#else
M2C_UNK recordListAppendInit();
s32 unitPairBothFreeToAct(s32, void *);
#endif
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803E7320[0x1208];

void aiPairUnitCallbackAdd(s8 *arg0, s8 *arg1) {
#if TARGET_PC
    /* host: the functor is clang layout; builder aiTalkNeighboursCollect {void* vt; Unit* u}: u is a host pointer at +8 */
    if (unitPairBothFreeToAct(M2C_FIELD(arg0, s8 **, 8), arg1) != 0) {
#else
    if (unitPairBothFreeToAct(M2C_FIELD(arg0, s32 *, 4), arg1) != 0) {
#endif
#if TARGET_PC
        M2C_FIELD(lbl_803CA870, u32 *, 4) = fe10_c32((const void*)(arg1));
#else
        M2C_FIELD(lbl_803CA870, s8 **, 4) = arg1;
#endif
        if (kind8NodePairExists(lbl_803CA870) != 0) {
            recordListAppendInit(lbl_803E7320, (s8) M2C_FIELD(arg1, u8 *, 0x102), (s8) M2C_FIELD(arg1, u8 *, 0x103), M2C_FIELD(arg1, u8 *, 0xFC), 0);
        }
    }
}
