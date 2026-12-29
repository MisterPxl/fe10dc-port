#include "game/names.h"
#include "game/rA_800068A0/types.h"
#if TARGET_PC
/* Host model of the paired-single register file used by the skinning routines below
   (gModelBlendBoneMatrices leaves the blended matrix in f0-f7 for positionsTransformByBlend / normalsTransformByBlend) and of the
   quantized loads/stores (fe10/gekko.h). Each routine is a line-by-line transliteration of
   its asm; LC addresses (0xE00xxxxx, the locked cache) go through fe10_lc_ptr. */
typedef struct { f32 a, b; } fe10_ps_t;
static fe10_ps_t fe10_fpr[19];
void* fe10_lc_ptr(u32 a);   /* port/rvl-extra/os_rvl.cpp */
static inline u8* fe10_ea(u32 a) { return (a >> 28) == 0xE ? (u8*)fe10_lc_ptr(a) : (u8*)fe10_p32(a); }
static inline int fe10_qsz(u32 t) { return t == 4 || t == 6 ? 1 : t == 5 || t == 7 ? 2 : 4; }
/* the skinned vertex streams are model data (big-endian, read by GX as such): byte-swapped
   loads/stores of the 2- and 4-byte quantized types */
static inline f32 fe10_psq_lbe(const u8* p, int i) {
    u8 t[4];
    int n = fe10_qsz((fe10_gqr[i] >> 16) & 7);
    if (n == 2) { t[0] = p[1]; t[1] = p[0]; } else if (n == 4) { t[0] = p[3]; t[1] = p[2]; t[2] = p[1]; t[3] = p[0]; } else t[0] = p[0];
    return fe10_psq_l(t, i);
}
static inline void fe10_psq_stbe(u8* p, f32 v, int i) {
    u8 t[4];
    int n = fe10_qsz(fe10_gqr[i] & 7);
    fe10_psq_st(t, v, i);
    if (n == 2) { p[0] = t[1]; p[1] = t[0]; } else if (n == 4) { p[0] = t[3]; p[1] = t[2]; p[2] = t[1]; p[3] = t[0]; } else p[0] = t[0];
}
static inline void PSQ_LB(int d, const u8* ea, int w, int i) {
    fe10_fpr[d].a = fe10_psq_lbe(ea, i);
    fe10_fpr[d].b = w ? 1.0f : fe10_psq_lbe(ea + fe10_qsz((fe10_gqr[i] >> 16) & 7), i);
}
static inline void PSQ_STB(int s, u8* ea, int w, int i) {
    fe10_psq_stbe(ea, fe10_fpr[s].a, i);
    if (!w) fe10_psq_stbe(ea + fe10_qsz(fe10_gqr[i] & 7), fe10_fpr[s].b, i);
}
static inline void PSQ_L(int d, const u8* ea, int w, int i) {
    fe10_fpr[d].a = fe10_psq_l(ea, i);
    fe10_fpr[d].b = w ? 1.0f : fe10_psq_l(ea + fe10_qsz((fe10_gqr[i] >> 16) & 7), i);
}
static inline void PSQ_ST(int s, u8* ea, int w, int i) {
    fe10_psq_st(ea, fe10_fpr[s].a, i);
    if (!w) fe10_psq_st(ea + fe10_qsz(fe10_gqr[i] & 7), fe10_fpr[s].b, i);
}
#define F fe10_fpr
#define MADDS0(d, A, C, B) do { fe10_ps_t t_; t_.a = F[A].a * F[C].a + F[B].a; t_.b = F[A].b * F[C].a + F[B].b; F[d] = t_; } while (0)
#define MADDS1(d, A, C, B) do { fe10_ps_t t_; t_.a = F[A].a * F[C].b + F[B].a; t_.b = F[A].b * F[C].b + F[B].b; F[d] = t_; } while (0)
#define MULS0(d, A, C) do { fe10_ps_t t_; t_.a = F[A].a * F[C].a; t_.b = F[A].b * F[C].a; F[d] = t_; } while (0)
#define MULS1(d, A, C) do { fe10_ps_t t_; t_.a = F[A].a * F[C].b; t_.b = F[A].b * F[C].b; F[d] = t_; } while (0)
#define MERGE(d, A, x, B, y) do { fe10_ps_t t_; t_.a = x ? F[A].b : F[A].a; t_.b = y ? F[B].b : F[B].a; F[d] = t_; } while (0)
#endif

/* Hand-written Gekko paired-single routines (no compiler frame or register
 * conventions): GQR setup and matrix-palette skinning. */

#if TARGET_PC
/* Host: OSInitFastCast (GQR2-5 = u8/u16/s8/s16), see fe10/gekko.h */
void fastCastResetTypes(void) {
    fe10_fastcast_init();
}
#else
asm void fastCastResetTypes(void) {
    nofralloc
    li r3, 0x4
    oris r3, r3, 0x4
    mtspr 914, r3
    li r3, 0x5
    oris r3, r3, 0x5
    mtspr 915, r3
    li r3, 0x6
    oris r3, r3, 0x6
    mtspr 916, r3
    li r3, 0x7
    oris r3, r3, 0x7
    mtspr 917, r3
    blr
}
#endif

#if TARGET_PC
/* Host: GQR5 = (r4 << 8 | r3) for loads and stores (type r3, scale r4) */
void fastCastSetStoreType(u32 type, u32 scale) {
    u32 v = (scale << 8) | type;
    fe10_gqr[5] = (v << 16) | v;
}
#else
asm void fastCastSetStoreType(void) {
    nofralloc
    slwi r0, r4, 8
    or r3, r0, r3
    slwi r0, r3, 16
    or r0, r3, r0
    mtspr 917, r0
    blr
}
#endif

#if TARGET_PC
/* positionsTransformByBlend(r3 = source LC address, r4 = destination LC address, r5 = vertex count):
   position + normal (GQR6 pairs in) -> f32 position, s8 normal (GQR6 / GQR7 out), stride 0x10 */
void positionsTransformByBlend(u32 r3, u32 r4, u32 r5) {
    u32 r7;
    if (r5 == 0) return;
    r3 -= 4;
    r7 = r5 - 1;
    r4 -= 2;
    r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
    r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
    MADDS0(15, 0, 12, 6);
    MADDS0(16, 1, 12, 7);
    MULS1(17, 0, 13);
    r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    MULS1(18, 1, 13);
    if (r7 == 0) goto L_8001D120;
    MADDS1(15, 2, 12, 15);
    MADDS1(16, 3, 12, 16);
    MADDS0(17, 2, 14, 17);
    r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
    MADDS0(18, 3, 14, 18);
    MADDS0(8, 4, 13, 15);
    MADDS0(9, 5, 13, 16);
    r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
    MADDS1(10, 4, 14, 17);
    MADDS1(11, 5, 14, 18);
    r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    do {
        MADDS0(15, 0, 12, 6);
        r4 += 2; PSQ_STB(8, fe10_ea(r4), 0, 6);
        MADDS0(16, 1, 12, 7);
        r4 += 8; PSQ_STB(9, fe10_ea(r4), 1, 6);
        MULS1(17, 0, 13);
        r4 += 4; PSQ_STB(10, fe10_ea(r4), 0, 7);
        MULS1(18, 1, 13);
        r4 += 2; PSQ_STB(11, fe10_ea(r4), 1, 7);
        MADDS1(15, 2, 12, 15);
        MADDS1(16, 3, 12, 16);
        r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
        MADDS0(17, 2, 14, 17);
        MADDS0(18, 3, 14, 18);
        MADDS0(8, 4, 13, 15);
        MADDS0(9, 5, 13, 16);
        r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
        MADDS1(10, 4, 14, 17);
        MADDS1(11, 5, 14, 18);
        r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    } while (--r7 != 0);
L_8001D0F4:
    r4 += 2; PSQ_STB(8, fe10_ea(r4), 0, 6);
    r4 += 8; PSQ_STB(9, fe10_ea(r4), 1, 6);
    r4 += 4; PSQ_STB(10, fe10_ea(r4), 0, 7);
    r4 += 2; PSQ_STB(11, fe10_ea(r4), 1, 7);
    return;
L_8001D120:
    MADDS1(15, 2, 12, 15);
    MADDS1(16, 3, 12, 16);
    MADDS0(17, 2, 14, 17);
    MADDS0(18, 3, 14, 18);
    MADDS0(8, 4, 13, 15);
    MADDS0(9, 5, 13, 16);
    MADDS1(10, 4, 14, 17);
    MADDS1(11, 5, 14, 18);
    goto L_8001D0F4;
}
#else
asm void positionsTransformByBlend(void) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    and. r5, r5, r5
    stfd f15, 0x10(r1)
    beq L_8001D118
    subi r3, r3, 0x4
    stfd f16, 0x18(r1)
    subi r7, r5, 0x1
    psq_lu f12, 0x4(r3), 0, 6
    subi r4, r4, 0x2
    stfd f17, 0x20(r1)
    mtctr r7
    psq_lu f13, 0x4(r3), 0, 6
    stfd f18, 0x28(r1)
    ps_madds0 f15, f0, f12, f6
    ps_madds0 f16, f1, f12, f7
    ps_muls1 f17, f0, f13
    psq_lu f14, 0x4(r3), 0, 6
    ps_muls1 f18, f1, f13
    and. r7, r7, r7
    beq L_8001D120
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    psq_lu f12, 0x4(r3), 0, 6
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r3), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r3), 0, 6
L_8001D0A4:
    ps_madds0 f15, f0, f12, f6
    psq_stu f8, 0x2(r4), 0, 6
    ps_madds0 f16, f1, f12, f7
    psq_stu f9, 0x8(r4), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x4(r4), 0, 7
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x2(r4), 1, 7
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r3), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r3), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r3), 0, 6
    bdnz L_8001D0A4
L_8001D0F4:
    lfd f14, 0x8(r1)
    psq_stu f8, 0x2(r4), 0, 6
    lfd f15, 0x10(r1)
    psq_stu f9, 0x8(r4), 1, 6
    lfd f16, 0x18(r1)
    psq_stu f10, 0x4(r4), 0, 7
    lfd f17, 0x20(r1)
    psq_stu f11, 0x2(r4), 1, 7
    lfd f18, 0x28(r1)
L_8001D118:
    addi r1, r1, 0x40
    blr
L_8001D120:
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    b L_8001D0F4
}
#endif

#if TARGET_PC
/* normalsTransformByBlend(r3 = source LC address, r4 = destination LC address, r5 = vertex count):
   like positionsTransformByBlend for vertices with a normal, binormal and tangent (the second and third
   vectors are rotated without the translation); outputs f32 position + s8 vectors */
void normalsTransformByBlend(u32 r3, u32 r4, u32 r5) {
    u32 r7;
    if (r5 == 0) return;
    r3 -= 4;
    r7 = r5 - 1;
    r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
    r4 -= 0xC;
    r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
    MADDS0(15, 0, 12, 6);
    MADDS0(16, 1, 12, 7);
    MULS1(17, 0, 13);
    r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    MULS1(18, 1, 13);
    MADDS1(15, 2, 12, 15);
    MADDS1(16, 3, 12, 16);
    MADDS0(17, 2, 14, 17);
    r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
    MADDS0(18, 3, 14, 18);
    MADDS0(8, 4, 13, 15);
    MADDS0(9, 5, 13, 16);
    r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
    MADDS1(10, 4, 14, 17);
    MADDS1(11, 5, 14, 18);
    r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    MULS0(15, 0, 12);
    r4 += 0xC; PSQ_STB(8, fe10_ea(r4), 0, 6);
    MULS0(16, 1, 12);
    r4 += 8; PSQ_STB(9, fe10_ea(r4), 1, 6);
    MULS1(17, 0, 13);
    r4 += 4; PSQ_STB(10, fe10_ea(r4), 0, 7);
    MULS1(18, 1, 13);
    r4 += 2; PSQ_STB(11, fe10_ea(r4), 1, 7);
    if (r7 == 0) goto L_8001D2D8;
    MADDS1(15, 2, 12, 15);
    MADDS1(16, 3, 12, 16);
    r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
    MADDS0(17, 2, 14, 17);
    MADDS0(18, 3, 14, 18);
    MADDS0(8, 4, 13, 15);
    MADDS0(9, 5, 13, 16);
    r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
    MADDS1(10, 4, 14, 17);
    MADDS1(11, 5, 14, 18);
    r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    do {
        MADDS0(15, 0, 12, 6);
        r4 += 1; PSQ_STB(8, fe10_ea(r4), 0, 7);
        MADDS0(16, 1, 12, 7);
        r4 += 2; PSQ_STB(9, fe10_ea(r4), 1, 7);
        MULS1(17, 0, 13);
        r4 += 1; PSQ_STB(10, fe10_ea(r4), 0, 7);
        MULS1(18, 1, 13);
        r4 += 2; PSQ_STB(11, fe10_ea(r4), 1, 7);
        MADDS1(15, 2, 12, 15);
        MADDS1(16, 3, 12, 16);
        r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
        MADDS0(17, 2, 14, 17);
        MADDS0(18, 3, 14, 18);
        MADDS0(8, 4, 13, 15);
        MADDS0(9, 5, 13, 16);
        r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
        MADDS1(10, 4, 14, 17);
        MADDS1(11, 5, 14, 18);
        r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
        MULS0(15, 0, 12);
        r4 += 0xC; PSQ_STB(8, fe10_ea(r4), 0, 6);
        MULS0(16, 1, 12);
        r4 += 8; PSQ_STB(9, fe10_ea(r4), 1, 6);
        MULS1(17, 0, 13);
        r4 += 4; PSQ_STB(10, fe10_ea(r4), 0, 7);
        MULS1(18, 1, 13);
        r4 += 2; PSQ_STB(11, fe10_ea(r4), 1, 7);
        MADDS1(15, 2, 12, 15);
        MADDS1(16, 3, 12, 16);
        r3 += 4; PSQ_LB(12, fe10_ea(r3), 0, 6);
        MADDS0(17, 2, 14, 17);
        MADDS0(18, 3, 14, 18);
        MADDS0(8, 4, 13, 15);
        MADDS0(9, 5, 13, 16);
        r3 += 4; PSQ_LB(13, fe10_ea(r3), 0, 6);
        MADDS1(10, 4, 14, 17);
        MADDS1(11, 5, 14, 18);
        r3 += 4; PSQ_LB(14, fe10_ea(r3), 0, 6);
    } while (--r7 != 0);
L_8001D2AC:
    r4 += 1; PSQ_STB(8, fe10_ea(r4), 0, 7);
    r4 += 2; PSQ_STB(9, fe10_ea(r4), 1, 7);
    r4 += 1; PSQ_STB(10, fe10_ea(r4), 0, 7);
    r4 += 2; PSQ_STB(11, fe10_ea(r4), 1, 7);
    return;
L_8001D2D8:
    MADDS1(15, 2, 12, 15);
    MADDS1(16, 3, 12, 16);
    MADDS0(17, 2, 14, 17);
    MADDS0(18, 3, 14, 18);
    MADDS0(8, 4, 13, 15);
    MADDS0(9, 5, 13, 16);
    MADDS1(10, 4, 14, 17);
    MADDS1(11, 5, 14, 18);
    goto L_8001D2AC;
}
#else
asm void normalsTransformByBlend(void) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    and. r5, r5, r5
    stfd f15, 0x10(r1)
    beq L_8001D2D0
    subi r3, r3, 0x4
    stfd f16, 0x18(r1)
    subi r7, r5, 0x1
    psq_lu f12, 0x4(r3), 0, 6
    subi r4, r4, 0xc
    stfd f17, 0x20(r1)
    mtctr r7
    psq_lu f13, 0x4(r3), 0, 6
    stfd f18, 0x28(r1)
    ps_madds0 f15, f0, f12, f6
    ps_madds0 f16, f1, f12, f7
    ps_muls1 f17, f0, f13
    psq_lu f14, 0x4(r3), 0, 6
    ps_muls1 f18, f1, f13
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    psq_lu f12, 0x4(r3), 0, 6
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r3), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r3), 0, 6
    ps_muls0 f15, f0, f12
    psq_stu f8, 0xc(r4), 0, 6
    ps_muls0 f16, f1, f12
    psq_stu f9, 0x8(r4), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x4(r4), 0, 7
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x2(r4), 1, 7
    and. r7, r7, r7
    beq L_8001D2D8
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r3), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r3), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r3), 0, 6
L_8001D210:
    ps_madds0 f15, f0, f12, f6
    psq_stu f8, 0x1(r4), 0, 7
    ps_madds0 f16, f1, f12, f7
    psq_stu f9, 0x2(r4), 1, 7
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x1(r4), 0, 7
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x2(r4), 1, 7
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r3), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r3), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r3), 0, 6
    ps_muls0 f15, f0, f12
    psq_stu f8, 0xc(r4), 0, 6
    ps_muls0 f16, f1, f12
    psq_stu f9, 0x8(r4), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x4(r4), 0, 7
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x2(r4), 1, 7
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r3), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r3), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r3), 0, 6
    bdnz L_8001D210
L_8001D2AC:
    lfd f14, 0x8(r1)
    psq_stu f8, 0x1(r4), 0, 7
    lfd f15, 0x10(r1)
    psq_stu f9, 0x2(r4), 1, 7
    lfd f16, 0x18(r1)
    psq_stu f10, 0x1(r4), 0, 7
    lfd f17, 0x20(r1)
    psq_stu f11, 0x2(r4), 1, 7
    lfd f18, 0x28(r1)
L_8001D2D0:
    addi r1, r1, 0x40
    blr
L_8001D2D8:
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    b L_8001D2AC
}
#endif

#if TARGET_PC
/* gModelBlendBoneMatrices(r3 = matrix palette (3x4 f32, 0x30 each), r4 = u16 matrix indices,
   r5 = weights (GQR7), r6 = count): blends the matrices and leaves the result transposed
   in f0-f7 (columns as pairs) for positionsTransformByBlend / normalsTransformByBlend */
void gModelBlendBoneMatrices(u8* r3, u8* r4, u8* r5, u32 r6) {
    u8* r12;
    PSQ_L(6, r5, 1, 7);
    r12 = r3 + (u16)(r4[0] << 8 | r4[1]) * 0x30;   /* big-endian index (model data) */
    r6 -= 1;
    PSQ_L(8, r12, 0, 0);
    r12 += 8; PSQ_L(9, r12, 0, 0);
    r12 += 8; PSQ_L(10, r12, 0, 0);
    r12 += 8; PSQ_L(11, r12, 0, 0);
    r12 += 8; PSQ_L(12, r12, 0, 0);
    r12 += 8; PSQ_L(13, r12, 0, 0);
    if (r6 != 0) {
        MULS0(8, 8, 6);
        MULS0(9, 9, 6);
        MULS0(10, 10, 6);
        MULS0(11, 11, 6);
        MULS0(12, 12, 6);
        MULS0(13, 13, 6);
        do {
            r4 += 2;
            r5 += 1; PSQ_L(6, r5, 1, 7);
            r12 = r3 + (u16)(r4[0] << 8 | r4[1]) * 0x30;   /* big-endian index (model data) */
            PSQ_L(0, r12, 0, 0);
            r12 += 8; PSQ_L(1, r12, 0, 0);
            r12 += 8; PSQ_L(2, r12, 0, 0);
            r12 += 8; PSQ_L(3, r12, 0, 0);
            r12 += 8; PSQ_L(4, r12, 0, 0);
            r12 += 8; PSQ_L(5, r12, 0, 0);
            MADDS0(8, 0, 6, 8);
            MADDS0(9, 1, 6, 9);
            MADDS0(10, 2, 6, 10);
            MADDS0(11, 3, 6, 11);
            MADDS0(12, 4, 6, 12);
            MADDS0(13, 5, 6, 13);
        } while (--r6 != 0);
    }
    MERGE(0, 8, 0, 10, 0);
    MERGE(1, 12, 0, 7, 1);
    MERGE(2, 8, 1, 10, 1);
    MERGE(3, 12, 1, 7, 1);
    MERGE(4, 9, 0, 11, 0);
    MERGE(5, 13, 0, 7, 1);
    MERGE(6, 9, 1, 11, 1);
    MERGE(7, 13, 1, 7, 1);
}
#else
asm void gModelBlendBoneMatrices(void) {
    nofralloc
    lhzu r12, 0x0(r4)
    psq_lu f6, 0x0(r5), 1, 7
    mulli r12, r12, 0x30
    subi r6, r6, 0x1
    add r12, r12, r3
    and. r6, r6, r6
    psq_l f8, 0x0(r12), 0, 0
    psq_lu f9, 0x8(r12), 0, 0
    psq_lu f10, 0x8(r12), 0, 0
    psq_lu f11, 0x8(r12), 0, 0
    psq_lu f12, 0x8(r12), 0, 0
    psq_lu f13, 0x8(r12), 0, 0
    beq L_8001D390
    ps_muls0 f8, f8, f6
    mtctr r6
    ps_muls0 f9, f9, f6
    ps_muls0 f10, f10, f6
    ps_muls0 f11, f11, f6
    ps_muls0 f12, f12, f6
    ps_muls0 f13, f13, f6
L_8001D34C:
    lhzu r12, 0x2(r4)
    psq_lu f6, 0x1(r5), 1, 7
    mulli r12, r12, 0x30
    add r12, r12, r3
    psq_l f0, 0x0(r12), 0, 0
    psq_lu f1, 0x8(r12), 0, 0
    psq_lu f2, 0x8(r12), 0, 0
    psq_lu f3, 0x8(r12), 0, 0
    psq_lu f4, 0x8(r12), 0, 0
    psq_lu f5, 0x8(r12), 0, 0
    ps_madds0 f8, f0, f6, f8
    ps_madds0 f9, f1, f6, f9
    ps_madds0 f10, f2, f6, f10
    ps_madds0 f11, f3, f6, f11
    ps_madds0 f12, f4, f6, f12
    ps_madds0 f13, f5, f6, f13
    bdnz L_8001D34C
L_8001D390:
    ps_merge00 f0, f8, f10
    ps_merge01 f1, f12, f7
    ps_merge11 f2, f8, f10
    ps_merge11 f3, f12, f7
    ps_merge00 f4, f9, f11
    ps_merge01 f5, f13, f7
    ps_merge11 f6, f9, f11
    ps_merge11 f7, f13, f7
    blr
}
#endif

#if TARGET_PC
/* Host: psq_st f32 -> GQR5 type, read back as s16 */
void fastCastStoreS16(const f32* src, s16* dst) {
    union { u8 b[4]; s16 h; } t;
    fe10_psq_st(t.b, src[0], 5);
    *dst = t.h;
}
#else
asm void fastCastStoreS16(void) {
    nofralloc
    stwu r1, -0x10(r1)
    lfs f0, 0x0(r3)
    psq_st f0, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x0(r4)
    addi r1, r1, 0x10
    blr
}
#endif

