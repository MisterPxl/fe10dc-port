#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void boonCureEffect(void *, void*); extern u8 boonCureClearStatuses[0x60];
#else
void boonCureEffect(int, void*); extern u8 boonCureClearStatuses[0x60];
#endif
void boonCureEffectStart(int a){ boonCureEffect(FE10_I2P(a), boonCureClearStatuses); }
