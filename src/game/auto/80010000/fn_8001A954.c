#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s8* gActorOwnerMeshData(void*); void sceneCallbackRegister(int, int, void*, void*); s32 gModelMaterialCountWithFlags(s8*, int);
extern u8 gShapeShadowDraw[0x310];
void gModelQueueShadowDraw(s8 *a){ if (*(u8*)(a+0xB) != 0) { if (gModelMaterialCountWithFlags(gActorOwnerMeshData(a), 0x100) != 0) sceneCallbackRegister(3, *(u8*)(a+0x82), gShapeShadowDraw, a); } }
