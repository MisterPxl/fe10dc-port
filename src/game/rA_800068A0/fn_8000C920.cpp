#include "game/names.h"
#include "game/rA_800068A0/types.h"
/* Per-frame node animation: updates the local matrix of every node from one animation or from blended event layers. */
extern "C" {
typedef f32 Mtx[3][4];
typedef struct NQuat { f32 x, y, z, w; } NQuat;
typedef struct NXf {
    f32 s[3];
    f32 rx, ry, rz;
    u8 x18[0x6C - 0x18];
    NQuat quat;
    u8 world[0x30];
} NXf;
typedef struct NTrack { int node; u32 flags; u32 x8; u32 xC; } NTrack;
#if TARGET_PC
typedef struct NAnm { u8 x0[0xC]; u32 flags; u8 x10[0x1C - 0x10]; int count; FE10_P32(NTrack) tracks; } NAnm;
#else
typedef struct NAnm { u8 x0[0xC]; u32 flags; u8 x10[0x1C - 0x10]; int count; NTrack* tracks; } NAnm;
#endif
#if TARGET_PC
typedef struct NNode {
    u8 x0[0xC];
    u32 flags;
    u8 x10[0x40 - 0x10];
    NXf xf;
    u32 axis : 4;
    u32 x : 16;
    u32 idx : 12;
    u8 xF0[4];
} NNode;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct NNode {
    u8 x0[0xC];
    u32 flags;
    u8 x10[0x40 - 0x10];
    NXf xf;
    u32 idx : 12;
    u32 x : 16;
    u32 axis : 4;
    u8 xF0[4];
} NNode;
#endif
#if TARGET_PC
typedef struct NModel { u8 x0[8]; int count; FE10_P32(NNode) nodes; } NModel;
#else
typedef struct NModel { u8 x0[8]; int count; NNode* nodes; } NModel;
#endif
typedef struct NEv { u32 x0; u32 f; } NEv;
#if TARGET_PC
typedef struct NLay { FE10_P32(void) a; FE10_P32(NAnm) anim; u32 x8, xC; } NLay;
#else
typedef struct NLay { void* a; NAnm* anim; u32 x8, xC; } NLay;
#endif
typedef struct NActor { u8 x0[0x78]; f32 weight; } NActor;
extern NModel* gActorOwnerSkeleton(NActor* a);
extern NAnm* gActorOwnerClip(NActor* a);
extern Mtx* gActorInheritedPoseMatrices(NActor* a);
extern f32 gAnimGetTime(void* a);
extern f32 gAnimGetWeight(void* a);
extern void fastCastResetTypes(void);
extern void fastCastSetStoreType(int, int);
extern void fastCastStoreS16(f32* a, s16* b);
extern NNode* gAnimSkeletonNodeAt(NModel* m, int i);
#if TARGET_PC
extern FE10_PROTO void gAnimBoneRestChannelsCopy(NAnm* o, ptr32<const void>, u32 f, ptr32<const void>);
#else
extern void gAnimBoneRestChannelsCopy(NAnm* o, NNode* n, u32 f, NXf* x);
#endif
extern void gAnimTrackSample(f32 t, NAnm* o, NTrack* tr, int k, NXf* x);
extern void gAnimBoneLocalMatrixCompose(NAnm* o, NNode* n, u32 f, NXf* x, NQuat* q, void* out);
extern void matrixFromEulerDegrees(Mtx m, int order, f32 x, f32 y, f32 z);
extern void fn_803135A8(NQuat* q, Mtx m);
extern void fn_80313774(NQuat* a, NQuat* b, NQuat* c, f32 t);
extern int gAnimBlendTrackCursorsInit(NActor* a, NLay* out);
extern int gAnimBlendTrackCursorsNext(int n, NLay* l, NEv** out);
extern void gAssertStub(const char* file, int line, const char* msg);
extern char lbl_80360B08[];
extern void gAnimPoseChannelBlend(f32 t, int i, NXf* a, NXf* b);
extern void gAnimBoneRotationBlend(void* m, NNode* n, NXf* k, NQuat* out, f32 t);
extern void gAnimVisibilityTracksApply(NModel* m, NAnm* o, Mtx* out, f32 t);
extern void fn_80312344(const void* a, void* b);
#if TARGET_PC
void fe10_pose_dump(void* actor, void* model, void* anim, f32 t, void* mtx);   /* port/rvl-extra/game_ps.cpp */
#endif
void gAnimModelUpdate(NActor* a) {
    NXf x;
    NXf xb;
    NXf x1;
    NXf x2;
    NLay lay[4];
    Mtx r;
    NEv* ev[4];
    NQuat q;
    NQuat q1;
    NQuat q2;
    f32 ft;
    f32 lt;
    s16 fi;
    s16 li;
    NLay* lp;
    int i2;
    NEv** ep;
    u32 rf;
    int k2;
    NNode* nd2;
    int i;
    NQuat* qp2;
    NTrack* tr;
    u32 f2;
    u32 f;
    NModel* md;
    NAnm* an;
    int k;
    NNode* nd;
    int j;
    Mtx* out;
    int cnt;
    int frac;
    NAnm* la;
    NEv* e;
    int m;
    f32 a0;
    f32 a1;
    f32 w;
    NQuat* qp;
    NNode* n;
    NNode* n2;
    int fr;
    md = gActorOwnerSkeleton(a);
    an = gActorOwnerClip(a);
    out = gActorInheritedPoseMatrices(a);
    n = md->nodes;
    for (i = 0; i < md->count; i++, n++) {
        n->flags &= ~0x4000000;
    }
    if (an != 0) {
        ft = gAnimGetTime(a);
        f32 t0 = ft;
        f32 z = 0.0f;
        fr = t0;
        frac = 0;
        if (z != t0 - (f32)fr) {
            frac = 1;
        }
        fastCastResetTypes();
        if (1.0f == a->weight) {
            fastCastStoreS16(&ft, &fi);
            tr = an->tracks;
            for (j = 0; j < an->count; j++, tr++) {
                nd = gAnimSkeletonNodeAt(md, tr->node);
                if (!(nd->flags & 0x10000000)) {
                    f = tr->flags | nd->flags;
                    qp = 0;
                    gAnimBoneRestChannelsCopy(an, nd, f, &x);
                    if (frac) {
                        if (f & 0x8000000) {
                            gAnimTrackSample((f32)fi, an, tr, fi, &x);
                        } else {
                            if (f & 0x10) {
                                a0 = (int)ft;
                                a1 = (int)ft + 1;
                                w = ft - a0;
                                gAnimBoneRestChannelsCopy(an, nd, f, &x1);
                                gAnimBoneRestChannelsCopy(an, nd, f, &x2);
                                gAnimTrackSample(a0, an, tr, fi, &x1);
                                gAnimTrackSample(a1, an, tr, fi, &x2);
                                if (an->flags & 1) {
                                    matrixFromEulerDegrees(r, nd->axis, x1.rx, x1.ry, x1.rz);
                                    fn_803135A8(&q1, r);
                                    matrixFromEulerDegrees(r, nd->axis, x2.rx, x2.ry, x2.rz);
                                    fn_803135A8(&q2, r);
                                } else if (an->flags & 2) {
                                    q1 = x1.quat;
                                    q2 = x2.quat;
                                }
                                fn_80313774(&q1, &q2, &q, w);
                                qp = &q;
                            }
                            gAnimTrackSample(ft, an, tr, fi, &x);
                        }
                    } else {
                        gAnimTrackSample(ft, an, tr, fi, &x);
                    }
                    gAnimBoneLocalMatrixCompose(an, nd, f, &x, qp, out[nd->idx]);
                }
            }
        } else {
            cnt = gAnimBlendTrackCursorsInit(a, lay);
            if (cnt > 4) {
                gAssertStub(lbl_80360B08, 0x7D5, lbl_80360B08 + 0x80);
            }
            for (;;) {
                int id = gAnimBlendTrackCursorsNext(cnt, lay, ev);
                if (id < 0) break;
                nd2 = gAnimSkeletonNodeAt(md, id);
                if (!(nd2->flags & 0x10000000)) {
                    f2 = 0;
                                        for (k = 0; k < cnt; k++) {
                        if (ev[k] != 0) {
                            f2 |= ev[k]->f;
                        }
                    }
                    f2 |= nd2->flags;
                    for (k = 0; k < 43; k++) {
                        ((f32*)&x)[k] = ((f32*)nd2 + 0x10)[k];
                    }
                    rf = f2 & 0x10;
                                        if (rf != 0) {
                        if (an->flags & 1) {
                            matrixFromEulerDegrees(r, nd2->axis, nd2->xf.rx, nd2->xf.ry, nd2->xf.rz);
                            fn_803135A8(&q, r);
                        } else if (an->flags & 2) {
                            q = nd2->xf.quat;
                        }
                        qp2 = &q;
                    } else {
                        qp2 = 0;
                    }
                    k2 = cnt - 1;
                    lp = &lay[k2];
                    ep = &ev[k2];
                    for (; k2 >= 0; lp--, ep--, k2--) {
                        f32 w2;
                        fastCastSetStoreType(7, 0);
                        la = lp->anim;
                        e = *ep;
                        lt = gAnimGetTime(lp->a);
                        w2 = gAnimGetWeight(lp->a);
                        fastCastStoreS16(&lt, &li);
                        if (0.0f != w2) {
                            if (nd2->flags & 0x20000000) {
                                w2 = 1.0f;
                            }
                                                        for (m = 0; m < 43; m++) {
                                ((f32*)&xb)[m] = ((f32*)nd2 + 0x10)[m];
                            }
                            if (e != 0) {
                                gAnimTrackSample(lt, la, (NTrack*)e, li, &xb);
                            }
                            m = 0;
                            do {
                                gAnimPoseChannelBlend(w2, m, &x, &xb);
                                m++;
                            } while (m < 43);
                            if (rf != 0) {
                                gAnimBoneRotationBlend(la, nd2, &xb, &q, w2);
                            }
                        }
                    }
                    gAnimBoneLocalMatrixCompose(an, nd2, f2, &x, qp2, out[nd2->idx]);
                }
            }
        }
        gAnimVisibilityTracksApply(md, an, out, ft);
    }
    n2 = md->nodes;
    for (i2 = 0; i2 < md->count; i2++, n2++) {
        if (!(n2->flags & 0x14000000)) {
            fn_80312344(n2->xf.world, *out);
        }
        out++;
    }
#if TARGET_PC
    fe10_pose_dump(a, md, an, an != 0 ? gAnimGetTime(a) : 0.0f, out - md->count);
#endif
}
}
