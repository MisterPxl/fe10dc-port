#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32* effectRecordAt(int);
s32
#if TARGET_PC
*
#endif
effectRecordForEntry(u8 *arg0) {
#if TARGET_PC
    /* ModelDef and the lbl_804CB7CC table are FE10Data file data: big-endian */
    s16 v = (s16)fe10_ld16(arg0 + 0x12);
#else
    s16 v = *(s16*)(arg0 + 0x12);
#endif
    s32 *t;
    if (v >= 0) {
        t = effectRecordAt(v);
        if (t != NULL) {
#if TARGET_PC
            return (s32*)fe10_p32(fe10_ld32(t + 1));
#else
            return t[1];
#endif
        }
    }
    return 0;
}
