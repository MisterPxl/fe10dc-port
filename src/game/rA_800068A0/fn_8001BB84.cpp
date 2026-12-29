#include "game/names.h"
/* gShapeRibbonSmooth: curve resampling. The parameter copies only set register rank. */
#include "game/rA_800068A0/types.h"
extern "C" {
extern f32 lerpFloat(f32 a, f32 b, f32 c, f32 d);
#if TARGET_PC   /* the caller gShapeRibbonDraw uses the point count that splineSubdividePolyline leaves in r3 */
extern int splineSubdividePolyline(void* a, void* b, int n, int seg, int f);
#define BB84_RET int
#else
extern void splineSubdividePolyline(void* a, void* b, int n, int seg, int f);
#define BB84_RET void
#endif
BB84_RET gShapeRibbonSmooth(void* pa, f32* psrc, u8* pal, void* pb, f32* pds, u8* pda, int pn, int pseg) {
/*P*/
    f32* w;
    void* a;
    u8* al;
    u8* da;
    f32* src;
    int n;
    f32* p;
    int i;
    int u;
    int j;
    void* b;
    f32* ds;
    int k;
    u8 a0;
    u8 a1;
    int seg;
/*E*/
    f32 s0;
    f32 s1;
    a = pa; src = psrc; al = pal; b = pb; ds = pds; da = pda; n = pn; seg = pseg;
    w = src;
    ds[0] = w[0];
    da[0] = al[0];
    i = 0;
    k = 1;
    u = (f32)seg;
    for (; i < n - 1; i++) {
        s0 = w[0];
        s1 = w[1];
        p = ds + k;
        a0 = al[i];
        a1 = al[i + 1];
        for (j = 1; j < seg; j++) {
            *p = lerpFloat(s0, s1, (f32)seg, (f32)j);
            da[k] = (int)lerpFloat((f32)a0, (f32)a1, (f32)seg, (f32)j);
            p++;
            k++;
        }
        ds[k] = s1;
        da[k] = a1;
        k++;
        w++;
    }
#if TARGET_PC
    return splineSubdividePolyline(a, b, n, seg, 0);
#else
    splineSubdividePolyline(a, b, n, seg, 0);
#endif
}
}
