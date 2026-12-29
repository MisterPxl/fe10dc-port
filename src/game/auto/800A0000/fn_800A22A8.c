#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO void * scriptVmStatus(void);
FE10_PROTO void scriptVmPushFrame(void *, unsigned char *);
FE10_PROTO int scriptVmRunAndPop(char *);
#else
M2C_UNK nodeUnblock();
s32 scriptVmStatus();
M2C_UNK scriptVmPushFrame();
M2C_UNK scriptVmRunAndPop();
#endif

void tutEventProcUpdate(s8 *arg0) {
    if ((s32) M2C_FIELD(arg0, u8 *, 0x58) != 0) {
        M2C_FIELD(arg0, u8 *, 0x58) = 0U;
#if TARGET_PC
        scriptVmPushFrame(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x54)), fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x50)));
#else
        scriptVmPushFrame(M2C_FIELD(arg0, s32 *, 0x54), M2C_FIELD(arg0, s32 *, 0x50));
#endif
    }
#if TARGET_PC
    scriptVmRunAndPop(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x54)));
#else
    scriptVmRunAndPop(M2C_FIELD(arg0, s32 *, 0x54));
#endif
    if (scriptVmStatus() != 6) {
        nodeUnblock(arg0);
    }
}
