#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gfxSetDepthModeCached(int, int, unsigned char);
FE10_PROTO void gfxSetNumChansCached(unsigned char);
FE10_PROTO void gfxSetBlendModeCached(int, int, int, int);
FE10_PROTO void gfxSetCombinerStageCountCached(int);
FE10_PROTO void gfxSetTextureGeneratorCountCached(int);
FE10_PROTO void gfxSetCombinerOrderCached(int, int, int, int);
#else
M2C_UNK gfxSetDepthModeCached();
M2C_UNK gfxSetNumChansCached();
M2C_UNK gfxSetBlendModeCached();
M2C_UNK gfxSetCombinerStageCountCached();
M2C_UNK gfxSetTextureGeneratorCountCached();
M2C_UNK gfxSetCombinerOrderCached();
#endif
M2C_UNK gfxSetCombinerOpCached();
#if TARGET_PC
FE10_PROTO void gfxSetCombinerSwapModeCached(int, int, int);
#else
M2C_UNK gfxSetCombinerSwapModeCached();
#endif
M2C_UNK fn_80306FD8();

void movieRestoreTextureState(void) {
    gfxSetDepthModeCached(1, 7, 0);
    gfxSetBlendModeCached(0, 1, 0, 0xF);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetNumChansCached(0);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0, 0xFF);
    gfxSetCombinerOpCached(0, 3);
    gfxSetCombinerSwapModeCached(0, 0, 0);
    gfxSetCombinerSwapModeCached(1, 0, 0);
    gfxSetCombinerSwapModeCached(2, 0, 0);
    gfxSetCombinerSwapModeCached(3, 0, 0);
    fn_80306FD8(0, 0, 1, 2, 3);
    fn_80306FD8(1, 0, 0, 0, 3);
    fn_80306FD8(2, 1, 1, 1, 3);
    fn_80306FD8(3, 2, 2, 2, 3);
}
