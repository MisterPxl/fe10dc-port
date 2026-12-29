#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gModelLayerDrawByMode(int, char *);
#else
M2C_UNK gModelLayerDrawByMode();
#endif

void gModelDrawAllLayers(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    gModelLayerDrawByMode(-1, arg0);
}
