#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO unsigned char widescreenFlagGet(void);
#else
s32 widescreenFlagGet();
#endif
#if TARGET_PC
FE10_PROTO s32 fileTableIsReady(void *, ...);
#else
s32 fileTableIsReady(s32, void*);
#endif
u8* saveSystemBlockAddress();
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
#else
void nodeUnblock(s32);
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_80381300[6][2];
#else
extern u8 lbl_80381300[0x30];
#endif
#if TARGET_PC
void vIAdjustmentProcUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void vIAdjustmentProcUpdate(s32 arg0)
#endif
{
    s32 t = widescreenFlagGet();
#if TARGET_PC
    if (fileTableIsReady(lbl_80381300[(s8) saveSystemBlockAddress()[0x1BC8]][t], lbl_80381300) != 0) {
        nodeUnblock(arg0);
    }
#else
    if (fileTableIsReady(*(s32*)((t * 4) + (lbl_80381300 + ((s8) saveSystemBlockAddress()[0x1BC8] * 8))), lbl_80381300) != 0) {
        nodeUnblock(arg0);
    }
#endif
}
