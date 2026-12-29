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
FE10_PROTO extern void *lbl_804CA558;
#else
extern s32 lbl_804CA4E0;
extern s32 lbl_804CA558;
#endif

#if TARGET_PC
/* fn_801C6F48.c */
FE10_PROTO extern int (*fe10_promotes)(void *, void *);
#endif
s32 unitCanUsePromoteItemForItem(s32 arg0, s8 *arg1) {
#if TARGET_PC
    int own = fe10_promotes ? fe10_promotes(fe10_i2p(arg0), arg1) : -1;
    if (own == 0) return 0;
    if (own == 1) return unitCanChangeClass(fe10_i2p(arg0), 1, 1);
#endif
#if TARGET_PC
    if (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA4E0) == 0)
#else
    if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E0) == 0)
#endif
    {
        return 0;
    }
#if TARGET_PC
    if ((skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA558) != 0) && !(M2C_FIELD(arg1, s32 *, 0x3C) & 0x10000000))
#else
    if ((skillTableHasName(arg0 + 0x12C, lbl_804CA558) != 0) && !(M2C_FIELD(arg1, s32 *, 0x3C) & 0x10000000))
#endif
    {
        return 0;
    }
#if TARGET_PC
    if ((M2C_FIELD(arg1, s32 *, 0x3C) & 0x10000000) && (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA558) == 0))
#else
    if ((M2C_FIELD(arg1, s32 *, 0x3C) & 0x10000000) && (skillTableHasName(arg0 + 0x12C, lbl_804CA558) == 0))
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
