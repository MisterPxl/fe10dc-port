#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s8* gActorOwnerMeshData(void*); void sceneCallbackRegister(int, int, void*, void*); s32 gModelMaterialCountWithFlags(s8*, int);
extern u8 gModelCaptureMaterialsDraw[0xf4];
void gModelCaptureMaterialsQueue(s8 *a){ if (*(u8*)(a+0xB) != 0) { if (gModelMaterialCountWithFlags(gActorOwnerMeshData(a), 0x400) != 0) sceneCallbackRegister(4, *(u8*)(a+0x82), gModelCaptureMaterialsDraw, a); } }
