#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
#include "game/names.h"
/* gShapeRibbonBuild: exact (round m4, m4-c). From wip/fn_8001B284.cpp: the else loop indexes vpos/size/alpha per iteration, reuses c as the child walker, declaration order found by hill climb. */
#include "game/rA_800068A0/types.h"
extern "C" {
typedef f32 Mtx[3][4];
typedef struct Vec { f32 x, y, z; } Vec;
#if TARGET_PC   /* model node: Wii layout (32-bit links; MWCC bit-field from the MSB: idx = top 12 bits) */
typedef struct GNd { u8 x0[4]; FE10_P32(struct GNd) next; FE10_P32(struct GNd) child; u32 flags; Mtx m; u8 x40[0x7C - 0x40]; Vec pivot; u8 x88[0xEC - 0x88]; u32 idx_lo : 20; u32 idx : 12; } GNd;
static_assert(__builtin_offsetof(GNd, pivot) == 0x7C, "GNd");
#else
typedef struct GNd { u8 x0[4]; struct GNd* next; struct GNd* child; u32 flags; Mtx m; u8 x40[0x7C - 0x40]; Vec pivot; u8 x88[0xEC - 0x88]; u32 idx : 12; } GNd;
#endif
#if TARGET_PC
typedef struct GPrim { u8 x0[0x10]; u32 x10; u8 x14[0x1C - 0x14]; FE10_P32(u8) pal; } GPrim;
#else
typedef struct GPrim { u8 x0[0x10]; u32 x10; u8 x14[0x1C - 0x14]; u8* pal; } GPrim;
#endif
typedef struct GMd { u8 x0[8]; int count; } GMd;
extern char lbl_80360EEC[];
static const u32 sPad[17] = {0x3BA3D70A, 0x3BA3D70A, 0x3BA3D70A, 0, 0, 0x3F800000, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x13, 0x14, 0, 0xBF800000, 0};
extern void gAssertStub(const char* file, int line, const char* msg);
extern void* sharedCameraViewMtx(void);
extern GNd* gAnimSkeletonNodeAt(GMd* m, s32 idx);
extern void fn_80312344(const void* a, void* b);
extern void fn_80312378(const void* a, const void* b, void* c);
extern void fn_80312444(const void* a, void* b);
extern int fn_80312494(const void* a, void* b);
extern void fn_8031258C(const void* a, void* b);
extern void fn_803128AC(void* m, f32 x, f32 y, f32 z);
extern void fn_8031292C(void* m, f32 x, f32 y, f32 z);
extern void fn_80312954(const void* a, void* b, f32 x, f32 y, f32 z);
extern void fn_80312DB4(const void* a, const Vec* b, Vec* c);
extern void matrixRotationRemover(const void* a, void* b);
extern void matrixTranslationOnly(const void* a, void* b);
extern void matrixStripRotation(const void* a, void* b);
extern void matrixCopyWithoutTranslation(const void* a, void* b);
extern void matrixYawToFaceCamera(const void* a, void* b);
extern void gModelBillboardRotationBuild(const void* a, void* b, f32 t);
extern void gCameraNearPlaneMatrix(void* c, void* m);
extern void gCameraFarPlaneMatrix(void* c, void* m);
extern u16* gCameraGetActive(void);
extern void fn_80307E48(const void* m, int id);
extern void fn_80307E98(const void* m, int id);
extern void gxCurrentMtxCacheReset(void);

extern f32 gAnimGetTime(u32* a);
extern void gAnimNodeMatrixBuild(f32 t, u32* a, GNd* n, int k, void* m, void* m2);
extern f32 fn_80313508(const Vec* v);
extern void gShapeRibbonDraw(f32 w, GNd* n, void* m, Vec* pos, f32* sz, u8* al, int cnt, int mode);
extern void objectLocalMatrixBuild(const void* a, void* b);
extern void fn_80312318(void* m);
extern Mtx* gActorInheritedPoseMatrices(u32* a);
extern void gfxSetCurrentMatrixCached(int);
extern void fn_80312344(const void* a, void* b);
typedef struct W3 { u32 x, y, z; } W3;
#define SETK(t, k) *(W3*)&t = *(W3*)&k; v = t
#define SETZ(t) ((u32*)&t)[0] = 0; ((u32*)&t)[1] = 0; ((u32*)&t)[2] = 0; v = t
void rodata_dummy(void) { gfxSetCurrentMatrixCached(sPad[0]); }
static inline void h40000(GNd* nd, Mtx view, Mtx mb0, Mtx mid, Mtx world, Mtx m670, Mtx m6a0, Mtx m6d0, Mtx m700) {
    Vec v838;
        v838 = nd->pivot;
        matrixRotationRemover(view, m700);
        fn_80312444(sharedCameraViewMtx(), m670);
        fn_80312378(m670, m700, m700);
        fn_80312378(view, mb0, m670);
        fn_80312DB4(m670, &v838, &v838);
        fn_803128AC(m6a0, -v838.x, -v838.y, -v838.z);
        fn_803128AC(m6d0, v838.x, v838.y, v838.z);
        if (nd->flags & 0x200000) {
            gModelBillboardRotationBuild(m700, m700, 0.5f);
        }
        fn_80312378(m6a0, m670, m670);
        fn_80312378(m700, m670, m670);
        fn_80312378(m6d0, m670, m670);
        fn_80312378(mid, m670, world);
}
static inline void h4(GNd* nd, Mtx view, Mtx mb0, Mtx mid, Mtx world, Mtx m670, Mtx m6a0, Mtx m6d0, Mtx m700) {
    h40000(nd, view, mb0, mid, world, m670, m6a0, m6d0, m700);
}
static inline void h80000(GNd* nd, Mtx view, Mtx mb0, Mtx mid, Mtx world, Mtx m550, Mtx m580, Mtx m5b0, Mtx m5e0, Mtx m610, Mtx m640) {
    Vec v82c;
        v82c = nd->pivot;
        fn_80312DB4(mb0, &v82c, &v82c);
        fn_803128AC(m610, -v82c.x, -v82c.y, -v82c.z);
        fn_803128AC(m640, v82c.x, v82c.y, v82c.z);
        matrixTranslationOnly(mb0, m5e0);
        matrixStripRotation(mb0, m5b0);
        matrixYawToFaceCamera(view, m580);
        fn_80312378(m5e0, m5b0, m550);
        fn_80312378(m610, m550, m550);
        fn_80312378(m580, m550, m550);
        fn_80312378(m640, m550, m550);
        fn_80312378(view, m550, m550);
        fn_80312378(mid, m550, world);
}
void gShapeRibbonBuild(u32* aa, GNd* nd) {
    u32* a = aa;
    GNd* c;
    int i2;
    int i;
    Mtx* bones;
    int n2;
    Vec* pp;
    f32* ps;
    u8* pa;
    int mode;
    int cnt;
    f32 tm;
    Vec vpos[32];
    f32 size[32];
    Mtx view;
    Mtx world;
    Mtx rot;
    Mtx mb0;
    Mtx mid;
    Mtx mt2;
    Mtx m3d0;
    Mtx m400;
    Mtx m430;
    Mtx m460;
    Mtx m490;
    Mtx m4c0;
    Mtx m4f0;
    Mtx m520;
    Mtx m550;
    Mtx m580;
    Mtx m5b0;
    Mtx m5e0;
    Mtx m610;
    Mtx m640;
    Mtx m670;
    Mtx m6a0;
    Mtx m6d0;
    Mtx m700;
    Mtx m730;
    Mtx m760;
    Mtx m790;
    u8 alpha[32];
    Vec v;
    mode = 4;
    bones = gActorInheritedPoseMatrices(a);
    objectLocalMatrixBuild(a + 3, view);
    fn_80312318(mb0);
    fn_80312318(mid);
    switch (nd->flags & 0x1F0000) {
    case 0x40000:
        h4(nd, view, mb0, mid, world, m670, m6a0, m6d0, m700);
        break;
    case 0x80000:
        h80000(nd, view, mb0, mid, world, m550, m580, m5b0, m5e0, m610, m640);
        break;
    case 0xC0000:
        matrixTranslationOnly(view, m520);
        matrixStripRotation(view, m4f0);
        fn_80312444(sharedCameraViewMtx(), m4c0);
        fn_80312378(m4f0, mb0, m490);
        fn_80312378(m4c0, m490, m490);
        fn_80312378(m520, m490, m490);
        fn_80312378(mid, m490, world);
        break;
    case 0x100000:
        matrixYawToFaceCamera(view, m460);
        fn_80312378(m460, mb0, m430);
        fn_80312378(view, m430, m430);
        fn_80312378(mid, m430, world);
        break;
    case 0x10000:
        gCameraNearPlaneMatrix(0, m400);
        fn_80312378(m400, mb0, m400);
        fn_80312378(mid, m400, world);
        break;
    case 0x20000:
        gCameraFarPlaneMatrix(0, m3d0);
        fn_80312378(m3d0, mb0, m3d0);
        fn_80312378(mid, m3d0, world);
        break;
    default:
        fn_80312378(view, mb0, m790);
        fn_80312378(mid, m790, world);
        break;
    }
    if ((*a & 0x200000) && (*gCameraGetActive() & 4)) {
        matrixTranslationOnly(world, m730);
        matrixCopyWithoutTranslation(world, world);
        fn_8031292C(m760, 0.75000006f, 1.0f, 1.0f);
        fn_80312378(m760, world, world);
        fn_80312378(m730, world, world);
    }
    fn_80312344(sharedCameraViewMtx(), mid);
    fn_80307E48(mid, 0);
    gfxSetCurrentMatrixCached(0);
    fn_8031258C(mid, mid);
    fn_80307E98(mid, 0);
    cnt = 0;
    for (c = nd->child; c != 0; c = c->next) {
        cnt++;
    }
    if (cnt == 0) {
        return;
    }
    matrixStripRotation(world, rot);
    if (cnt == 1) {
        c = nd->child;
        tm = gAnimGetTime(a);
        gAnimNodeMatrixBuild(tm, a, c, 0, mb0, 0);
        matrixCopyWithoutTranslation(mb0, view);
        Vec t0 = {0.0f, 1.0f, 0.0f};
        v = t0;
        fn_80312DB4(view, &v, &v);
        cnt = fn_80313508(&v) + 0.1f;
        if (cnt == 0) {
            return;
        }
        Vec t1 = {0.0f, 0.0f, 1.0f};
        v = t1;
        fn_80312DB4(view, &v, &v);
        n2 = fn_80313508(&v) + 0.1f;
        if (n2 == 0) {
            return;
        }
        pp = vpos;
        ps = size;
        pa = alpha;
        for (i = 0; i < cnt; pp++, ps++, pa++, i++) {
            gAnimNodeMatrixBuild(tm, a, c, 0, mb0, mt2);
        Vec t2 = {0.0f, 0.0f, 0.0f};
        v = t2;
            fn_80312378(world, mt2, view);
            fn_80312DB4(view, &v, pp);
        Vec t3 = {1.0f, 0.0f, 0.0f};
        v = t3;
            matrixCopyWithoutTranslation(mb0, view);
            fn_80312378(rot, view, view);
            fn_80312DB4(view, &v, &v);
            *ps = fn_80313508(&v);
            *pa = 0xFF;
            tm -= (f32)n2;
            if (tm < 0.0f) {
                tm = 0.0f;
            }
        }
    } else {
        c = nd->child;
        for (i2 = 0; i2 < cnt; c = c->next, i2++) {
            fn_80312344(bones[c->idx], mb0);
            fn_80312378(world, mb0, view);
        Vec t4 = {0.0f, 0.0f, 0.0f};
        v = t4;
            fn_80312DB4(view, &v, &vpos[i2]);
            matrixCopyWithoutTranslation(mb0, view);
        Vec t5 = {0.0f, 1.0f, 0.0f};
        v = t5;
            fn_80312DB4(view, &v, &v);
            alpha[i2] = (int)(255.0f * fn_80313508(&v));
            fn_80312378(rot, view, view);
        Vec t6 = {1.0f, 0.0f, 0.0f};
        v = t6;
            fn_80312DB4(view, &v, &v);
            size[i2] = fn_80313508(&v);
        Vec t7 = {0.0f, 0.0f, 1.0f};
        v = t7;
            matrixCopyWithoutTranslation(mb0, view);
            fn_80312DB4(view, &v, &v);
            if (0.0f == fn_80313508(&v)) {
                mode = 0;
            }
        }
    }
#if TARGET_PC
    fe10_ribbon_begin(a, nd, aa, gAnimGetTime(a));
#endif
    gShapeRibbonDraw(0.0f, nd, world, vpos, size, alpha, cnt, mode);
#if TARGET_PC
    fe10_effect_end();
#endif
}
}
