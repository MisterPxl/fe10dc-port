#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int kind5NodeExists(int, int, int);
FE10_PROTO void * recordListAppendInit(void *, char, char, unsigned char, void *);
#else
s32 kind5NodeExists();
M2C_UNK recordListAppendInit();
#endif
extern u8 lbl_803E7320[0x1208];

#if TARGET_PC
/* host: the functor is clang layout (8-byte vptr at 0); builder: aiEventNodeAtOrAround / aiFindEventMoveTile {void* vt; u32 k}, k at +8 */
#define DF4_K(a) M2C_FIELD(a, s32 *, 8)
#else
#define DF4_K(a) M2C_FIELD(a, s32 *, 4)
#endif
void aiTileCallbackAddKeyedTile(s8 *arg0, s8 arg1, s8 arg2) {
    if (kind5NodeExists((u8) DF4_K(arg0), arg1, arg2) != 0) {
#if TARGET_PC
        recordListAppendInit(lbl_803E7320, arg1, arg2, 0, fe10_p32((u32)DF4_K(arg0)));
#else
        recordListAppendInit(lbl_803E7320, arg1, arg2, 0, M2C_FIELD(arg0, s32 *, 4));
#endif
    }
}
