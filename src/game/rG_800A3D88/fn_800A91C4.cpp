#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
struct ES { u8 p[0x30]; u8 m30; };
#if TARGET_PC
struct BC { u8 p[0x30]; FE10_P32(ES) m30; u8 p34[8]; FE10_P32(Chr) e[2]; u8 p44[9]; u8 m4d; u8 m4e; u8 m4f; int m50; };
#else
struct BC { u8 p[0x30]; ES* m30; u8 p34[8]; Chr* e[2]; u8 p44[9]; u8 m4d; u8 m4e; u8 m4f; int m50; };
#endif
#if TARGET_PC
struct GS { u8 p[0x30]; FE10_P32(BC) m30; };
#else
struct GS { u8 p[0x30]; BC* m30; };
#endif
void battleSceneBoundsCompute(BC*);
int fxEntityHasModel(Chr*);
void fxEntityEffectsUpdate(Chr*);
void* fn_8028C1A0(f32);
void fxEntityFlatGreyDraw(Chr*);
void fxEntityShadowDraw(Chr*);
void sceneCallbackRegister(int, int, void*, void*);
void screenFadeOutBehindScene(u8);
void screenFadeQuadSceneCallback();
void screenFadeQuadDrawRegister(int);
f32 battleSetupValue(const char*);
extern char lbl_803653B8[];
static inline Chr* At(BC* b, int i) { if (i < 0) return NULL; return b->e[i]; }
#pragma use_lmw_stmw on
static inline Chr* AtQ(BC* q, int i) { if (i < 0) return NULL; return q->e[0]; }
#define ADV(q) (q = (BC*)((u8*)q + 4))
void battleSceneBackdropUpdate(GS* g) {
    int n2;
    int i3;
    int i4;
    int i5;
    int i2;
    int i1;
    void* p;
    int n3;
    BC* q2;
    BC* b3;
    BC* b2;
    BC* b1;
    BC* q4;

    battleSceneBoundsCompute(g->m30);
    b1 = g->m30;
    if (b1->m30 != NULL && b1->m30->m30 != 0) {
        for (i1 = 0; i1 < 2; i1++, ADV(b1)) {
            if (fxEntityHasModel(AtQ(b1, i1))) fxEntityEffectsUpdate(AtQ(b1, i1));
        }
    }
    b2 = g->m30;
    n2 = 0;
    for (q2 = b2, i2 = 0; i2 < 2; i2++, ADV(q2)) {
        if (fxEntityHasModel(AtQ(q2, i2))) n2++;
    }
    if (n2 != 0 && b2->m4e != 0) {
        p = fn_8028C1A0(battleSetupValue(lbl_803653B8));
        if (p != NULL) {
            for (i3 = 0; i3 < 2; i3++, ADV(b2)) fxEntityFlatGreyDraw(AtQ(b2, i3));
            sceneCallbackRegister(2, 0x88, screenFadeOutBehindScene, p);
        }
    }
    b3 = g->m30;
    if (b3->m4d != 0) {
        q4 = b3;
        n3 = 0;
        for (i4 = 0; i4 < 2; i4++, ADV(q4)) {
            if (fxEntityHasModel(AtQ(q4, i4))) n3++;
        }
        if (n3 != 0) {
            sceneCallbackRegister(3, 0x87, screenFadeQuadSceneCallback, b3);
            for (i5 = 0; i5 < 2; i5++, ADV(b3)) fxEntityShadowDraw(AtQ(b3, i5));
            screenFadeQuadDrawRegister(0x87);
        }
    }
}
}
