#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void dialogFrameDraw(void *, void *, int);
#else
void dialogFrameDraw(int, int, int);
#endif

void adjacentItemSlotsMenuSlot10Draw(int a, int b) {
#if TARGET_PC
    dialogFrameDraw(fe10_i2p(a), fe10_i2p(b), 0);
#else
    dialogFrameDraw(a, b, 0);
#endif
}
