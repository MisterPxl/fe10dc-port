#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Pt { f32 x, y, z; } Pt;
extern char lbl_8036EA00[];
extern void* modelChildSlotGet(void*, int);
extern void* fxWeaponExtraEffectName(void*);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct NA { u8 pad[0xC4]; struct NA_xC4_t { u8 pad[8]; u16 x8; }; FE10_P32(NA_xC4_t) xC4; } NA;
#else
typedef struct NA { u8 pad[0xC4]; struct { u8 pad[8]; u16 x8; }* xC4; } NA;
#endif
#if TARGET_PC
typedef struct MA { u8 pad[0x30]; FE10_P32(NA) n; } MA;
#else
typedef struct MA { u8 pad[0x30]; NA* n; } MA;
#endif
extern MA* effectNodeCreateByName(void*, void*);
extern f32 battleParamValue(void*, const char*);
extern f32 battleSetupValue(const char*);
extern Pt fxEntityJointPosFromName(void*, int);
extern void effectSetPosition(void*, f32, f32, f32);
extern f32 fixedS16ToFloat(int);
extern void effectSetAngleYOrRandom(void*, f32);
#if TARGET_PC
typedef struct UA { u8 pad[0x58]; s16 x58; u8 pad5A[0x1E]; FE10_P32(void) x78; } UA;
#else
typedef struct UA { u8 pad[0x58]; s16 x58; u8 pad5A[0x1E]; void* x78; } UA;
#endif
void effectSpawnAtModelChild(UA* u) {
    if (u) {
        void* a = modelChildSlotGet(u, -1);
        if (a) {
            void* b = fxWeaponExtraEffectName(a);
            if (b) {
                MA* m = effectNodeCreateByName(b, u);
                if (m) {
                    f32 h = battleParamValue(u->x78, lbl_8036EA00 + 0x16);
                    f32 o = battleSetupValue(lbl_8036EA00 + 0x1B);
                    Pt p = fxEntityJointPosFromName(u, -1);
                    if (m->n->xC4->x8 & 0x80) {
                        o = 0.0f;
                        h = o;
                    }
                    effectSetPosition(m, p.x, h + o, p.z);
                    effectSetAngleYOrRandom(m, fixedS16ToFloat(u->x58));
                }
            }
        }
    }
}
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTexMapLastTaken(void);
#else
extern void* gMaterialTexMapLastTaken(void);
#endif
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxLoadTextureObjectCached(void*, ptr32<const void>);
#else
extern void gfxLoadTextureObjectCached(void*, void*);
#endif
extern u32 gMaterialTevStageLastTaken(void);
extern u32 gMaterialTexCoordLastTaken(void);
#if TARGET_PC
extern FE10_PROTO void gfxSetCombinerOrderCached(u32, u32, ptr32<const void>, int);
#else
extern void gfxSetCombinerOrderCached(u32, u32, void*, int);
#endif
extern void gfxSetCombinerOpCached(u32, int);
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTexMatrixAlloc(void);
#else
extern void* gMaterialTexMatrixAlloc(void);
#endif
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_803128AC(void*, f32, f32, f32);
extern void fn_80312378(void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80307F10(void*, ptr32<const void>, int);
#else
extern void fn_80307F10(void*, void*, int);
#endif
#if TARGET_PC
extern FE10_PROTO void gfxSetTextureCoordGenCached(u32, int, int, ptr32<const void>);
#else
extern void gfxSetTextureCoordGenCached(u32, int, int, void*);
#endif
#if TARGET_PC
typedef struct PU { u8 pad[0x34]; u8 x34; u8 pad35; s16 x36; u8 pad38[2]; s16 x3A; s16 x3C; u8 x3E, x3F; s8 x40; u8 pad41[0x1F]; FE10_P32(void) x60; } PU;
#else
typedef struct PU { u8 pad[0x34]; u8 x34; u8 pad35; s16 x36; u8 pad38[2]; s16 x3A; s16 x3C; u8 x3E, x3F; s8 x40; u8 pad41[0x1F]; void* x60; } PU;
#endif
#if TARGET_PC
typedef struct NH { u8 pad[0x88]; FE10_P32(PU) x88; } NH;
#else
typedef struct NH { u8 pad[0x88]; PU* x88; } NH;
#endif
void effectNameBannerMaterialHook(NH* n) {
    PU* p = n->x88;
    void* tx = gMaterialTexMapLastTaken();
    if (p->x60) {
        u8 obj[0x20];
        u8 m2[0x30];
        u8 m1[0x30];
        u8 m0[0x30];
        u32 a, b;
        fn_80305A40(obj, p->x60, 0x80, 0x20, 6, 0, 0, 0);
        fn_80305C94(obj, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        gfxLoadTextureObjectCached(obj, tx);
        a = gMaterialTevStageLastTaken();
        b = gMaterialTexCoordLastTaken();
        gfxSetCombinerOrderCached(a, b, tx, 4);
        gfxSetCombinerOpCached(a, 0);
        if (p->x3A > 0x130) {
            void* q = gMaterialTexMatrixAlloc();
            fn_8031292C(m1, -1.0f, 1.0f, 1.0f);
            fn_803128AC(m2, 1.0f, 0.0f, 0.0f);
            fn_80312378(m2, m1, m0);
            fn_80307F10(m0, q, 1);
            gfxSetTextureCoordGenCached(b, 1, 4, q);
        }
    }
}
extern void* effectNodeCreateByNameKeptOnScreen(const char*, void*);
extern char* strcpy(char*, const char*);
extern void effectSetPositionFromVec(void*, Pt*);
extern void muEffectProcFirstResult(void*, void*);
extern void effectNameBannerPushOthers(void* p, void* arg);
extern void effectNameBannerBuffersCreate(void* p);
extern void effectNameBannerUpdate(void* p);
extern void effectNameBannerBufferFree(void* p);
#if TARGET_PC
typedef struct MX { u8 pad[4]; s16 x4; u8 pad6[0x92]; FE10_P32(void) x98; FE10_P32(void) x9C; FE10_P32(void) xA0; } MX;
#else
typedef struct MX { u8 pad[4]; s16 x4; u8 pad6[0x92]; void* x98; void* x9C; void* xA0; } MX;
#endif
#if TARGET_PC
typedef struct PS { u8 pad[0x30]; FE10_P32(MX) x30; u8 x34; u8 pad35; s16 x36; u8 pad38[2]; s16 x3A; s16 x3C; u8 x3E, x3F; char x40[0x20]; int x60; } PS;
#else
typedef struct PS { u8 pad[0x30]; MX* x30; u8 x34; u8 pad35; s16 x36; u8 pad38[2]; s16 x3A; s16 x3C; u8 x3E, x3F; char x40[0x20]; int x60; } PS;
#endif
extern void gfxStateBegin(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxStateEnd(void);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(u8, u8, u8, u8);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
}
