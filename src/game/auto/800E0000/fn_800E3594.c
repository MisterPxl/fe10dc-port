#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void gActorSetAlpha(s8*, u8); void gModelDrawAllLayers(s8*); u8 gfxGetGlobalAlpha();
void effectApplyAlpha(s8 *a){ u8 t = *(u8*)(a+0xB); u8 v = (u8)((t * gfxGetGlobalAlpha())/255); if (v != 0) { gActorSetAlpha(a, v); gModelDrawAllLayers(a); gActorSetAlpha(a, t); } }
