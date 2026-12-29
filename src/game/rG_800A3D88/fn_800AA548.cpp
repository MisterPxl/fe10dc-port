#include "game/names.h"
#include "game/rG_800A3D88/types.h"
extern "C" {
struct Snd { u8 p[8]; u8 m8; u8 m9; u8 mA; u8 mB; u8 pc[2]; s16 mE, m10, m12, m14, m16; };
struct Vf { u32 x, y, z; };
struct Vg { f32 x, y, z; };
struct Str { u8 p[0xCC]; u8 mCC; u8 pcd[3]; f32 mD0; f32 mD4, mD8, mDC; f32 mE0; };
#if TARGET_PC
struct Bg {
    u8 p[0x31];
    u8 m31; s8 m32; u8 m33, m34;
    u8 p35[3];
    f32 m38, m3c, m40, m44, m48;
    u8 m4c, m4d, m4e;
    u8 p4f;
    FE10_P32(Str) m50;
    FE10_P32(Snd*) m54x;
};
#else
struct Bg {
    u8 p[0x31];
    u8 m31; s8 m32; u8 m33, m34;
    u8 p35[3];
    f32 m38, m3c, m40, m44, m48;
    u8 m4c, m4d, m4e;
    u8 p4f;
    Str* m50;
    Snd** m54x;
};
#endif
#if TARGET_PC
struct Bg2 {
    u8 p[0x31];
    u8 m31; s8 m32; u8 m33, m34;
    u8 p35[3];
    f32 m38, m3c, m40, m44, m48;
    u8 m4c, m4d, m4e;
    u8 p4f;
    FE10_P32(Str) m50;
    FE10_P32(struct SnE) m54;
    FE10_P32(void) m58;
};
#else
struct Bg2 {
    u8 p[0x31];
    u8 m31; s8 m32; u8 m33, m34;
    u8 p35[3];
    f32 m38, m3c, m40, m44, m48;
    u8 m4c, m4d, m4e;
    u8 p4f;
    Str* m50;
    struct SnE* m54;
    void* m58;
};
#endif
#if TARGET_PC
/* host: FE10Battle.cms record (lbl_804CB664, 0x18 bytes); the loader relocates the pointer
   natively (fe10_reloc_native), the numbers stay big-endian (CharAnim in fn_800A7528.cpp) */
struct SnE { FE10_P32(void) m0; u8 p4[4]; u8 m8; u8 m9; u8 mA; u8 mB; u8 pc[2]; FE10_BES16 mE, m10, m12, m14, m16; };
#else
struct SnE { void* m0; u8 p4[4]; u8 m8; u8 m9; u8 mA; u8 mB; u8 pc[2]; s16 mE, m10, m12, m14, m16; };
#endif
void gSceneDeferredCallAdd(void (*)(), void*);
void sceneryRootFree();
void fxSoundCancelLoad(SnE*);
void* battleMapDataByName(void*);
SnE* battleMapDataModelForKind(void*, int);
void fxSoundWaitLoaded(SnE*);
Str* sceneryCreate(u8);
int zmapLoadResources(Str*, void*, int);
f32 battleSetupValue(const char*);
#if TARGET_PC
FE10_PROTO void gfxClearColourSet(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021754(a0) gfxClearColourSet(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxClearColourSet(int*);
#endif
void battleFootEffectPreload(SnE*);
void sceneryModelMatrixUpdate(Str*);
void sceneryLightsInit(Str*);
extern char lbl_8036544C[];
extern const f32 lbl_804CD330, lbl_804CD334, lbl_804CD338;
int battleMapActorLoadModel(Bg2* b, void* name, int k) {
    if (b->m50 != NULL) {
        gSceneDeferredCallAdd(sceneryRootFree, NULL);
        b->m50 = NULL;
    }
    SnE* o = b->m54;
    if (o != NULL) {
        if (b->m4d != 0) fxSoundCancelLoad(o);
        b->m54 = NULL;
    }
    b->m58 = NULL;
    b->m58 = battleMapDataByName(name);
    b->m32 = k;
    if (b->m58 == NULL) return 0;
    b->m54 = battleMapDataModelForKind(b->m58, k);
    if (b->m54 == NULL) return 0;
    if (b->m4d != 0) fxSoundWaitLoaded(b->m54);
    Str* st = sceneryCreate(b->m31);
    b->m50 = st;
    if (zmapLoadResources(st, b->m54->m0, b->m4e != 0 ? 0x20 : 0x2240) == 0) return 0;
    b->m33 = b->m54->mA;
    if (b->m33 == 0) b->m33 = battleSetupValue(lbl_8036544C);
    b->m34 = b->m54->mB;
    if (b->m34 == 0) b->m34 = battleSetupValue(lbl_8036544C + 9);
    if (b->m54->m8 & 2) {
        int z = 0;
        gfxClearColourSet(&z);
    }
    battleFootEffectPreload(b->m54);
    SnE* e = b->m54;
    if (e != NULL) {
        if (e->m8 & 8) b->m4c = 1;
        else b->m4c = 0;
        b->m44 = e->m14;
        b->m38 = e->mE;
        b->m3c = e->m10;
        b->m40 = e->m12;
        b->m48 = lbl_804CD338 * (f32)e->m16;
        if (lbl_804CD330 == b->m48) b->m48 = lbl_804CD334;
    }
    if (b->m50 != NULL) {
        if (b->m4c != 0) b->m50->mCC = 1;
        else b->m50->mCC = 0;
        b->m50->mE0 = b->m44;
        Vf v = *(Vf*)&b->m38;
        *(Vg*)&b->m50->mD4 = *(Vg*)&v;
        b->m50->mD0 = b->m48;
        sceneryModelMatrixUpdate(b->m50);
        sceneryLightsInit(b->m50);
    }
    return 1;
}
}
