#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void blessingHealEffect(void *, void*);
#else
void blessingHealEffect(int, void*);
#endif
extern u8 blessingHealListedUnits[0x70];
void blessingHealEffectStart(int a) { blessingHealEffect(FE10_I2P(a), blessingHealListedUnits); }
