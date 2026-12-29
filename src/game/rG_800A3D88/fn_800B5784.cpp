#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

extern "C" {

#if TARGET_PC
struct Eff {
    u8 pad[0x38];
    FE10_P32(void) m38;
};
#else
struct Eff {
    u8 pad[0x38];
    void* m38;
};
#endif

int fxWeaponKindForMode(Eff*, int);

#if TARGET_PC
struct ChrE {
    u8 pad[0x3C];
    FE10_P32(Eff) e[2];
};
#else
struct ChrE {
    u8 pad[0x3C];
    Eff* e[2];
};
#endif

/* Finds the first effect slot in state != 0xF; self-recursion unrolled by the inliner. */
#pragma push
#pragma inline_depth(3)
#pragma use_lmw_stmw on
Eff* modelChildSlotGet(ChrE* c, int i) {
    if (i < 0) {
        for (int j = 0; j < 2; j++) {
            Eff* x = modelChildSlotGet(c, j);
            if (x != NULL && x->m38 != NULL && fxWeaponKindForMode(x, -1) != 0xF) {
                return x;
            }
        }
        return NULL;
    }
    return c->e[i];
}
#pragma pop

} // extern "C"
