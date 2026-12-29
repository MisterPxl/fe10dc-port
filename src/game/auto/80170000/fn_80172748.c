#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int skillTableHasName(void *, void *);
FE10_PROTO s8 unitGetTransformGauge(void *);
#else
s32 skillTableHasName();
s8 unitGetTransformGauge(s32);
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
FE10_PROTO extern void *lbl_804CA4EC;
FE10_PROTO extern void *lbl_804CA5E0;
FE10_PROTO extern void *lbl_804CA650;
#else
extern s32 lbl_804CA4E8;
extern s32 lbl_804CA4EC;
extern s32 lbl_804CA5E0;
extern s32 lbl_804CA650;
#endif

s32 aiPickMetamorphoseKind(s32 arg0) {
    s32 var_r31;

    var_r31 = -1;
#if TARGET_PC
    if ((skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA4E8) != 0) && (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA4EC) == 0))
#else
    if ((skillTableHasName(arg0 + 0x12C, lbl_804CA4E8) != 0) && (skillTableHasName(arg0 + 0x12C, lbl_804CA4EC) == 0))
#endif
    {
#if TARGET_PC
        if (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA5E0) != 0)
#else
        if (skillTableHasName(arg0 + 0x12C, lbl_804CA5E0) != 0)
#endif
        {
            var_r31 = 0;
        }
#if TARGET_PC
        else if (unitGetTransformGauge(fe10_i2p(arg0)) >= 0x1E)
#else
        else if (unitGetTransformGauge(arg0) >= 0x1E)
#endif
        {
            var_r31 = 0;
        }
#if TARGET_PC
        else if (skillTableHasName(fe10_i2p(arg0 + 0x12C), lbl_804CA650) != 0)
#else
        else if (skillTableHasName(arg0 + 0x12C, lbl_804CA650) != 0)
#endif
        {
            var_r31 = 1;
        }
    }
    return var_r31;
}
