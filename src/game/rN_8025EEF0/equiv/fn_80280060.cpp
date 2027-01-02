#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/names.h"
/* r19: copied from wip/fn_80280060_r17.cpp; `sched` level (same instructions per basic block, order differs). */
/* NEAR MISS (round 17): 16 positional lines. s16 c,d on the deadCountDigitsDrawAlt prototype gave the in-place extsh; left: float literal load order at the two first calls, OBJ[1] load placement in the D1 calls. */
/* Countdown numbers with pulsing rings */
#include "game/rN_8025EEF0/calls.h"

#if TARGET_PC
struct Cd { s16 m0, m2; u8 pad4[0xC]; FE10_P32(void) m10; s16 m14, m16, m18; };
#else
struct Cd { s16 m0, m2; u8 pad4[0xC]; void* m10; s16 m14, m16, m18; };
#endif

extern "C" {

extern s16* lbl_804CC0A8;
extern char lbl_803738BC[];
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxSetAlphaScale(int a);
void tplLoadAndBind(void* a, const char* b);
f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
void soundSfxStart(const char* s, f32 v);
void deadCountDigitsDraw(f32 a, f32 b, int n, int c, int d, int e, int f);
void deadCountDigitsDrawAlt(f32 a, f32 b, int n, s16 c, s16 d, int e, int f);

#define OBJ lbl_804CC0A8
static inline void D2(int n, s16 x, s16 y, int a, f32 z, f32 s) { deadCountDigitsDrawAlt(z, s, n, x, y, a, 0x20); }
#define D1(n, x, y, a) D2(n, x, y, a, -1.0f, 1.0f)

void deadCountDraw(void) {
/*P*/
    f32 s;
    s16 d;
    s16 a;
    s16 k;
/*E*/
    if (fileTableIsReady(lbl_803738BC) == 0) return;
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(OBJ + 0x10))) == 0) tplLoadAndBind(OBJ + 0x10, lbl_803738BC);
#else
    if (*(void**)(OBJ + 0x10) == 0) tplLoadAndBind(OBJ + 0x10, lbl_803738BC);
#endif
    if (OBJ[0xC] == 0) return;
#if TARGET_PC
    fe10_panel_begin(FE10_COUNTDOWN, OBJ, 0, 0, OBJ[0xC]);
#endif
    gfxStateBegin();
    gfxSetAlphaScale((u8)OBJ[0xC]);
    gfxStateEnd();
    s = easeValue(1.0f, 0.5f, OBJ[1], 80.0f, 0);
    if (OBJ[1] > 0x50) s = 0.5f;
    if (OBJ[0xB] > 0) OBJ[0xB]--;
    OBJ[0xD] = easeValue(0.0f, 255.0f, OBJ[0xB], 32.0f, 0);
    OBJ[0xE] = easeValue(255.0f, 0.0f, OBJ[0xB], 32.0f, 0);
    OBJ[10]++;
    if ((f32)OBJ[10] > 160.0f * s) OBJ[10] = 0;
    if (OBJ[10] == (s16)(int)(50.0f * s)) {
        s16 c = OBJ[1];
        if (c >= 0 && c <= 9) {
            soundSfxStart(lbl_803738BC + 0x15, 0.0f);
        } else if (c >= 10 && c <= 0x13) {
            soundSfxStart(lbl_803738BC + 0x2D, 0.0f);
        } else if (c >= 0x14 && c <= 0x1D) {
            soundSfxStart(lbl_803738BC + 0x45, 0.0f);
        } else if (c >= 0x1E) {
            soundSfxStart(lbl_803738BC + 0x5D, 0.0f);
        }
    }
    deadCountDigitsDraw(0.0f, 1.0f, OBJ[0], 0, 0, 0xFF, 0x10);
    d = 50.0 * s;
    deadCountDigitsDrawAlt(0.0f, 1.0f, OBJ[1], 0, 0, 0xFF, 0x10);
    k = -(50.0 * s - (f32)OBJ[10]);
    if (k >= 0 && k <= d) {
        f32 u = easeValue(1.3f / s, 1.0f, k, d, 4);
        s16 al = easeValue(0.0f, 255.0f, k, d / 2 + 1, 4);
        deadCountDigitsDrawAlt(-1.0f, u, OBJ[1], 0, 0, al, 0x20);
    }
    k = -(70.0f * s - (f32)OBJ[10]);
    if (k >= 0 && k <= d) {
        f32 u = easeValue(1.3f / s, 1.0f, k, d, 4);
        s16 al = easeValue(0.0f, 255.0f, k, d / 2 + 1, 4);
        deadCountDigitsDrawAlt(-1.0f, u, OBJ[1], 0, 0, al, 0x20);
    }
    k = -(90.0f * s - (f32)OBJ[10]);
    if (k >= 0 && k <= d) {
        f32 u = easeValue(1.3f / s, 1.0f, k, d, 4);
        s16 al = easeValue(0.0f, 255.0f, k, d / 2 + 1, 4);
        deadCountDigitsDrawAlt(-1.0f, u, OBJ[1], 0, 0, al, 0x20);
    }
    a = 0;
    {
        s16 d2 = 30.0f * s;
        int j = (s16)(int)-(60.0f * s - (f32)OBJ[10]);
        if (j >= 0 && j <= d2) a = easeValue(0.0f, 255.0f, j, d2, 0);
        j = (s16)(int)-(90.0f * s - (f32)OBJ[10]);
        if (j >= 0 && j <= d2) a = easeValue(255.0f, 0.0f, j, d2, 0);
    }
    D1(OBJ[1], 1.5f / s, 0.0f / s, a);
    D1(OBJ[1], -1.5f / s, 0.0f / s, a);
    D1(OBJ[1], 0.0f / s, 1.5f / s, a);
    D1(OBJ[1], 0.0f / s, -1.5f / s, a);
    D1(OBJ[1], 1.0f / s, 1.0f / s, a);
    D1(OBJ[1], -1.0f / s, -1.0f / s, a);
    D1(OBJ[1], -1.0f / s, 1.0f / s, a);
    D1(OBJ[1], 1.0f / s, -1.0f / s, a);
#if TARGET_PC
    fe10_panel_end();
#endif
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

}
