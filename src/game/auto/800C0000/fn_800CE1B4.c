#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void tplRelease(void *);
#if TARGET_PC
FE10_PROTO void heapFreeAligned(void *);
#else
M2C_UNK heapFreeAligned();
#endif

void iconSheetRelease(s8 *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0) != 0) {
        tplRelease(arg0);
        if ((s32) M2C_FIELD(arg0, u8 *, 0x40) != 0) {
#if TARGET_PC
            heapFreeAligned(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x3C)));
#else
            heapFreeAligned(M2C_FIELD(arg0, s32 *, 0x3C));
#endif
            M2C_FIELD(arg0, s32 *, 0x3C) = 0;
        }
    }
}
