#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int skillTableHasName(void *, void *);
FE10_PROTO int unitCanChangeClass(void *, int, ...);
#else
s32 skillTableHasName();
s32 unitCanChangeClass();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E0;
FE10_PROTO extern void *lbl_804CA4E4;
#else
extern s32 lbl_804CA4E0;
extern s32 lbl_804CA4E4;
#endif

s32 unitCanUsePromoteItemBasic(s32 arg0) {
#if TARGET_PC
    if (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA4E0) != 0)
#else
    if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E0) != 0)
#endif
    {
        return 0;
    }
#if TARGET_PC
    if (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA4E4) != 0)
#else
    if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E4) != 0)
#endif
    {
        return 0;
    }
#if TARGET_PC
    return unitCanChangeClass(fe10_i2p(arg0), 1, 1);
#else
    return unitCanChangeClass(arg0, 1, 1);
#endif
}
