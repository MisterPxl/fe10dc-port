#include "game/names.h"
#if TARGET_PC
#include "fe10/actor_replay.h"
#endif
/* gActorSkinVerticesCompute: near miss, 4 of 167 words differ. The last block count must land in r26, the old "next" register, not r20. */
#include "game/rA_800068A0/types.h"
extern "C" {
#if TARGET_PC   /* model skin segments: big-endian file data */
typedef struct SSeg { u8 x0[0xC]; FE10_BE32 data; FE10_BE16 size; u8 x12; u8 x13; FE10_BE16 x14; FE10_BE16 x16; } SSeg;
#else
typedef struct SSeg { u8 x0[0xC]; u32 data; u16 size; u8 x12; u8 x13; u16 x14; u16 x16; } SSeg;
#endif
#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#endif
#if TARGET_PC
typedef struct SEnt { FE10_P32(SSeg) segs; FE10_P32(u8) base; s16 count; u8 x0A[2]; u8 xC; } SEnt;
#else
typedef struct SEnt { SSeg* segs; u8* base; s16 count; u8 x0A[2]; u8 xC; } SEnt;
#endif
#if TARGET_PC
typedef struct SRes { u8 x0[0x48]; FE10_P32(SEnt) ent; } SRes;
#else
typedef struct SRes { u8 x0[0x48]; SEnt* ent; } SRes;
#endif
extern SRes* gActorOwnerMeshData(void* a);
extern u8* gActorSkinVertexBuffer(void* a);
extern void* gActorInheritedBoneMatrices(void* a);
extern void fn_80318AE0(u32 dst, void* src, u32 n);
extern void fn_80318B04(void* dst, u32 src, u32 n);
extern void fn_80318BC8(int);
extern void gqrSetSix(u32);
extern void gqrSetSeven(u32);
extern void gModelBlendBoneMatrices(void* m, SSeg* s, void* p, u8 n);
extern void positionsTransformByBlend(u32 a, u32 b, u16 n);
extern void normalsTransformByBlend(u32 a, u32 b, u16 n);
#define LC(d) ((d) - 0x20000000)
#if TARGET_PC
struct SkinModel { u32 flags, strings; s32 count; FE10_P32(u8) nodes; };
extern SkinModel* gActorOwnerSkeleton(void*);
extern void* gActorInheritedPoseMatrices(void*);
extern void objectLocalMatrixBuild(u32*, void*);
extern s32 gActorSkinBufferSize(void* env);   /* bytes per skinned buffer (slot count * 16, 64-aligned) */
extern void fe10_gx_array_extent(const void* p, u32 size);   /* port/rvl-extra/gx_aurora.cpp */
#endif
#pragma use_lmw_stmw on
void gActorSkinVerticesCompute(void* a) {

    void* mt;
    SEnt* e;
    u32 q2;
    SSeg* seg;
    SSeg* next;
    u32 p;
    u32 q;
    u32 rem;
    u32 off;
    int i;
    int n;
    int n2;
    u32 d2;
    u32 rem2;
    u32 b;
    u32 off2;
    u32 b2;
    u32 p2;
    u8* dst;
    u32 r2;
    u8* w2;
    u32 d;
    u32 r;
    u8* w;

    e = gActorOwnerMeshData(a)->ent;
    dst = gActorSkinVertexBuffer(a);
#if TARGET_PC
    /* host: tell the GX layer how big this buffer is (Aurora uploads arrays by size; the
       generic estimate is capped at 64 KiB, the unit models need ~66 KiB) */
    const u32 bytes = (u32)gActorSkinBufferSize(e);
    fe10_gx_array_extent(dst, bytes);
    void* original = gActorInheritedBoneMatrices(a);
    // Reuse the game's weight, normal and quantization paths. Run the normal
    // pass last so the game retains its own palette, buffer and scratch state.
    auto skin = [&](void* mt, u8* dst) {
#endif
    seg = e->segs;
    next = seg + 1;
    fn_80318AE0(0xE0001000, e->base + seg->data, (seg->size + 0x1F) / 32);
#if !TARGET_PC
    mt = gActorInheritedBoneMatrices(a);
#endif
    gqrSetSix((e->xC * 0x100 + 7) << 16);
    gqrSetSeven(0x8040606);
    for (i = 0; i < e->count - 1; i++, seg++, next++) {
         {u32 x = LC(((i + 1) & 1) * 0x2000);
 u32 y = x + 0x1000; fn_80318AE0(y, e->base + next->data, (next->size + 0x1F) / 32);}
        off = (seg->data + seg->x12) / 12 * 16;
        rem = off & 0x1F;
        n = (rem + (seg->x14 + seg->x16) * 16 + 0x1F) >> 5;
        gModelBlendBoneMatrices(mt, seg, seg->x0 + 8, seg->x13);
        fn_80318BC8(1);
        d = (i & 1) * 0x2000;
        b = LC(d);
        p = b + rem;
        q = b + 0x1000;
        positionsTransformByBlend(q + seg->x12, p, seg->x14);
        normalsTransformByBlend(q + seg->x12, p, (u32)seg->x16 >> 1);
        r = LC(d);
        w = dst + (off & ~0x1F);
        if (n <= 0x80) {
            fn_80318B04(w, r, n & 0x7F);
        } else {
            fn_80318B04(w, r, 0);
            fn_80318B04(w + 0x1000, r + 0x1000, n - 0x80);
        }
    }
    off2 = (seg->data + seg->x12) / 12 * 16;
    rem2 = off2 & 0x1F;
    n2 = (rem2 + (seg->x14 + seg->x16) * 16 + 0x1F) >> 5;
    gModelBlendBoneMatrices(mt, seg, seg->x0 + 8, seg->x13);
    d2 = (i & 1) * 0x2000;
    b2 = LC(d2);
    p2 = b2 + rem2;
    q2 = b2 + 0x1000;
    positionsTransformByBlend(q2 + seg->x12, p2, seg->x14);
    normalsTransformByBlend(q2 + seg->x12, p2, (u32)seg->x16 >> 1);
    r2 = LC(d2);
    w2 = dst + (off2 & ~0x1F);
    if (n2 <= 0x80) {
        fn_80318B04(w2, r2, n2 & 0x7F);
    } else {
        fn_80318B04(w2, r2, 0);
        fn_80318B04(w2 + 0x1000, r2 + 0x1000, n2 - 0x80);
    }
#if TARGET_PC
    };
    if (fe10_skin_requested(a)) {
        SkinModel* model = gActorOwnerSkeleton(a);
        u8* output[FE10_MAX_REPLAYS];
        void* matrices[FE10_MAX_REPLAYS];
        if (model) {
            float root[3][4];
            objectLocalMatrixBuild((u32*)a + 3, root);
            int samples = fe10_skin_prepare(a, e, dst, bytes, original, gActorInheritedPoseMatrices(a),
                                            model->nodes, model->count, root, matrices, output);
            for (int k = 0; k < samples; ++k) skin(matrices[k], output[k]);
        }
    }
    mt = original;
    skin(mt, dst);
    {   /* FE10_DUMP_SKIN=MINBYTES: write each skinned buffer of at least MINBYTES once (debugging:
           compare the port's CPU skinning with tools/formats/gmodel.py) */
        static const char* dm = getenv("FE10_DUMP_SKIN");
        if (dm) {
            static u32 done[64];
            static int nd;
            u32 sz = (u32)gActorSkinBufferSize(e);
            bool seen = false;
            for (int k = 0; k < nd; k++) seen |= done[k] == sz;
            if (!seen && nd < 64 && sz >= (u32)atoi(dm)) {
                done[nd++] = sz;
                char nm[256];
                snprintf(nm, sizeof nm, "%s/skin_%u.bin", getenv("FE10_DUMP_SKIN_DIR") ? getenv("FE10_DUMP_SKIN_DIR") : ".", sz);
                if (FILE* f = fopen(nm, "wb")) { fwrite(dst, 1, sz, f); fclose(f); }
                snprintf(nm, sizeof nm, "%s/mtx_%u.bin", getenv("FE10_DUMP_SKIN_DIR") ? getenv("FE10_DUMP_SKIN_DIR") : ".", sz);
                if (FILE* f = fopen(nm, "wb")) { fwrite(mt, 1, 300 * 0x30, f); fclose(f); }   /* bone matrices (node order) */
            }
        }
    }
#endif
}
#pragma use_lmw_stmw off2
}
