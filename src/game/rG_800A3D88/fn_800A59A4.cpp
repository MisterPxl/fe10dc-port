#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
struct K20 { u8 p[0x20]; u8 m20; };
u8 fxKindForMode(K20* k, int a) {
    u8 v = k->m20;
    switch (v) {
    case 8:
        if (a == 0) v = 1;
        else if (a == 2) v = 1;
        break;
    case 2: case 5:
        if (a == 0) v = 2;
        else if (a == 2) v = 2;
        else if (a == 1) v = 5;
        else if (a == 3) v = 5;
        else if (a == 4) v = 5;
        break;
    case 3: case 6:
        if (a == 0) v = 3;
        else if (a == 2) v = 3;
        else if (a == 1) v = 6;
        else if (a == 3) v = 6;
        else if (a == 4) v = 6;
        break;
    case 4: case 7:
        if (a == 0) v = 4;
        else if (a == 2) v = 4;
        else if (a == 1) v = 7;
        else if (a == 3) v = 4;
        else if (a == 4) v = 7;
        break;
    }
    return v;
}
struct Cam { u8 p[0xD4]; Vec eye; Vec at; u8 pec[0x14C-0xEC]; f32 m14c; };
struct Bo { u8 p[0x64]; f32 m64; u8 p68[0xA]; u16 m72; u8 p74[0x70-0x74+0x10]; };
#if TARGET_PC
struct BO { u8 p[0x64]; f32 m64; u8 p68[8]; u8 m70; u8 p71; u16 m72; u8 p74[4]; FE10_P32(u8) m78; };
#else
struct BO { u8 p[0x64]; f32 m64; u8 p68[8]; u8 m70; u8 p71; u16 m72; u8 p74[4]; u8* m78; };
#endif
Cam* gCameraGetActive();
void matrixTranslationOnlyNegated(u8*, void*);
void fn_80312DB4(void*, Vec*, Vec*);
void fn_80313484(Vec*, Vec*, Vec*);
f32 fn_80313508(Vec*);
void fn_803134C4(Vec*, Vec*);
void fn_80312654(void*, int, f32);
void lineSegmentsIntersect(Vec*, Vec*, Vec*, Vec*, Vec*);
void fn_803128AC(void*, f32, f32, f32);
#if TARGET_PC
Vec fxSeqComputeOffset(BO*);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800A4D88(o, ...) ((void)(*(o) = fxSeqComputeOffset(__VA_ARGS__)))
#else
void fxSeqComputeOffset(Vec*, BO*);
#endif
f32 battleSetupValue(const char*);
#if TARGET_PC
FE10_PROTO void gCameraSetPerspectiveFlag(Cam*, p32arg, int);
#else
void gCameraSetPerspectiveFlag(Cam*, int, int);
#endif
void gCameraViewMatrixRebuild(Cam*);
extern const f32 lbl_804CD298, lbl_804CD29C, lbl_804CD2BC, lbl_804CD2C0, lbl_804CD2C4;
extern char lbl_80365064[];
void fxSeqCameraApply(BO* b) {
    Cam* c = gCameraGetActive();
    if (b->m70) {
        u8 m0[0x30];
        u8 m1[0x30];
        Vec e;
        Vec a;
        Vec f;
        Vec q;
        Vec w;
        Vec l;
        matrixTranslationOnlyNegated(b->m78 + 0x10, m0);
        fn_80312DB4(m0, &c->eye, &e);
        fn_80312DB4(m0, &c->at, &a);
        e.y = lbl_804CD298;
        a.y = lbl_804CD298;
        fn_80313484(&a, &e, &f);
        if (lbl_804CD298 == fn_80313508(&f)) return;
        fn_803134C4(&f, &f);
        fn_80312654(m1, 0x79, lbl_804CD2BC);
        fn_80312DB4(m1, &f, &q);
        *(u32*)&w.x = 0; *(u32*)&w.y = 0; *(u32*)&w.z = 0;
        lineSegmentsIntersect(&w, &q, &e, &a, &l);
        fn_803128AC(m0, lbl_804CD2C0 * -l.x, lbl_804CD2C0 * -l.y, lbl_804CD2C0 * -l.z);
        fn_80312DB4(m0, &c->at, &c->at);
        fn_80312DB4(m0, &c->eye, &c->eye);
    }
    f32 g = b->m64;
    c->m14c = c->m14c * g;
    if (c->m14c < lbl_804CD29C) c->m14c = lbl_804CD29C;
    if (c->m14c > lbl_804CD2C4) c->m14c = lbl_804CD2C4;
    if (b->m72 & 0x20) {
        Vec v;
        fxSeqComputeOffset(&v, b);
        c->at = v;
        c->at.y += battleSetupValue(lbl_80365064 + 0xCF);
    }
    gCameraSetPerspectiveFlag(c, 0, 1);
    gCameraViewMatrixRebuild(c);
}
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
extern char lbl_803653B8[];
static inline Chr* At(BC* b, int i) { if (i < 0) return NULL; return b->e[i]; }
#pragma use_lmw_stmw on
static inline int Cnt(BC* b) {
    int n = 0;
    int i;
    for (i = 0; i < 2; i++) {
        if (fxEntityHasModel(At(b, i))) n++;
    }
    return n;
}

#pragma use_lmw_stmw off
void fxDataLoadTables();
#if TARGET_PC
FE10_PROTO void* procBCamActorSpawn(p32arg);
FE10_PROTO void* procBMapActorSpawn(p32arg);
FE10_PROTO void* procBSkyActorSpawn(p32arg);
FE10_PROTO void* procCreate(void*, p32arg);
#else
void* procBCamActorSpawn(int);
void* procBMapActorSpawn(int);
void* procBSkyActorSpawn(int);
void* procCreate(void*, int);
#endif
struct EA { u8 p[0x54]; s8 m54, m55; };
#if TARGET_PC
FE10_PROTO Chr* procBUnitActorSpawn(p32arg);
#else
Chr* procBUnitActorSpawn(int);
#endif
void fxSeqSetSlot(void*, int, Chr*);
void battleSceneStageSetup(void*);
int fn_8030585C(int, int, int, int, int);
void gSceneCaptureBufferReserve(int);
extern u8 lbl_803821B0[], lbl_803821C8[];
#if TARGET_PC
struct B9 { u8 p[0x30]; FE10_P32(void) m30; FE10_P32(void) m34; FE10_P32(void) m38; FE10_P32(EA) e[2]; FE10_P32(void) m44; int m48; u8 m4c, m4d, m4e, m4f; int m50; };
#else
struct B9 { u8 p[0x30]; void* m30; void* m34; void* m38; EA* e[2]; void* m44; int m48; u8 m4c, m4d, m4e, m4f; int m50; };
#endif
#if TARGET_PC
struct PE { u8 p[0x30]; FE10_P32(B9) m30; };
#else
struct PE { u8 p[0x30]; B9* m30; };
#endif
static inline EA* EAt(B9* b, int i) { if (i < 0) return NULL; return b->e[i]; }
void battleSceneSpawnActors(B9* b) {
    fxDataLoadTables();
    b->m44 = procBCamActorSpawn(4);
    b->m30 = procBMapActorSpawn(4);
    b->m34 = procBSkyActorSpawn(4);
    b->m38 = procBSkyActorSpawn(4);
    ((PE*)procCreate(lbl_803821B0, 3))->m30 = b;
    for (int i = 0; i < 2; i++) {
        b->e[i] = (EA*)procBUnitActorSpawn(3);
        EAt(b, i)->m54 = i;
        EAt(b, i)->m55 = i;
        fxSeqSetSlot(b->m44, i, (Chr*)EAt(b, i));
    }
    ((PE*)procCreate(lbl_803821C8, 3))->m30 = b;
    battleSceneStageSetup(b);
    b->m4c = 1;
    b->m4d = 1;
    b->m48 = 0;
    b->m4e = 1;
    b->m4f = 100;
    b->m50 = 0;
    int s0 = fn_8030585C(0x260, 0x1C0, 6, 0, 0);
    int s1 = fn_8030585C(0x260, 0x1C0, 0x28, 0, 0);
    gSceneCaptureBufferReserve(s0 + s1);
}
}
