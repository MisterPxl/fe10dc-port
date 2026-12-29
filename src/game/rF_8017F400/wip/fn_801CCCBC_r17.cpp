#include "game/names.h"
/* round 17: 14 words; 't = easeInCurve(...)' reusing the float parameter fixed the size and f31. Left: level-1 e vs level-2 k registers and the innermost conversion order. */
/* nodeShiftChildChain: 33/116 words. Self-recursive, inlined to depth 2 by inline_depth(2). The body is right, including "return d" and the separate e = d + 1. Registers for the inlined levels are still rotated. nodeShiftSiblingChain is the same shape. */
#include "game/rF_8017F400/types.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct Mat34 { f32 m[12]; } Mat34;
#if TARGET_PC
typedef struct BN { u8 pad[8]; FE10_P32(struct BN) x8; u8 padC[0xE0]; u32 xEC; } BN;
#else
typedef struct BN { u8 pad[8]; struct BN* x8; u8 padC[0xE0]; u32 xEC; } BN;
#endif
extern f32 easeInCurve(int, f32, f32, f32, f32);
extern void fn_803128AC(Mat34*, f32, f32, f32);
extern void fn_80312378(Mat34*, Mat34*, Mat34*);
#pragma push
#pragma inline_depth(2)
int nodeShiftChildChain(BN* n, Mat34* mats, int d, f32 t) {
    /*P*/
    BN* k;
    int e;
    int c;
    Mat34 r;
/*E*/
    k = n->x8;
    if (k == 0) return d;
    e = d + 1;
    c = nodeShiftChildChain(k, mats, e, t);
    t = easeInCurve(2, t, 0.0f, c, d);
    fn_803128AC(&r, 0.0f, t, 0.0f);
    fn_80312378(&r, &mats[n->xEC >> 20], &mats[n->xEC >> 20]);
    return d;
}
#pragma pop
}
