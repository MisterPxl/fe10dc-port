#include "game/names.h"
/* Weather particles: scatter new ones over the current view and queue the draw callback. */
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif
#pragma use_lmw_stmw off

struct Pt { s16 x, y, z; };
struct Ang { f32 a, r; };
#if TARGET_PC
struct Wx {
    u8 pad0[0x30];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33;
    u16 x34;
    u8 pad36[0x40 - 0x36];
    FE10_P32(Pt) x40;
    u8 pad44[4];
    FE10_P32(Ang) x48;
};
#else
struct Wx {
    u8 pad0[0x30];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33;
    u16 x34;
    u8 pad36[0x40 - 0x36];
    Pt* x40;
    u8 pad44[4];
    Ang* x48;
};
#endif
struct Proc {
    u8 pad0[0x30];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[0x54 - 0x33];
    f32 x54;
    u8 pad58[4];
    f32 x5c;
    f32 x60;
    u8 pad64[4];
    f32 x68;
};
extern "C" {
extern u8 lbl_80386540[];
extern u8 lbl_803EC898[];
extern Proc* procFindByScript(void*);
extern int mapVisualizeIsUnheld(void);
extern u32 gameTimeCounterGet(void);
extern u32 randStir(void);
extern f32 mapGridCornerHeightScaled(void*, int, int, int);
extern void rainEffectDraw(Wx*);
extern void sceneCallbackRegister(int, int, void (*)(Wx*), Wx*);
#if TARGET_PC
int fe10_rain_slot = 0;   /* block of drops written last, for the draw callback rainEffectDraw */
#endif

void rainEffectStep(Wx* o) {
    /*P*/
    int i;
    int x0;
    int z0;
    int w;
    int d;
    Pt* q;
/*E*/
    Proc* pr = procFindByScript(lbl_80386540);
    if (pr->x30 == 0) return;
    if (pr->x32 == 0 && mapVisualizeIsUnheld() == 0) return;
    x0 = 256.0f * pr->x54;
    z0 = 256.0f * pr->x5c;
    w = 256.0f * (pr->x60 - pr->x54);
    d = 256.0f * (pr->x68 - pr->x5c);
#if TARGET_PC
    if (fe10_calm_tick() == 0 && o->x30 == 0) {   /* the rain stands still in this frame, but is drawn */
        sceneCallbackRegister(3, 0x9A, rainEffectDraw, o);
        return;
    }
    fe10_rain_slot = fe10_calm_frames() & 7;
    { int idx = o->x34 * fe10_rain_slot; q = &o->x40[idx]; }
#else
    { int idx = o->x34 * (gameTimeCounterGet() & 7); q = &o->x40[idx]; }
#endif
    switch (pr->x32) {
    case 0: {
        f32 k = 256.0f;
        for (i = 0; i < o->x34; i++) {
            q->x = randStir() % w;
            q->z = randStir() % d;
            q->y = k * mapGridCornerHeightScaled(lbl_803EC898, (x0 + q->x) >> 8, (z0 + q->z) >> 8, 0);
            q++;
        }
        break;
    }
    case 1:
    case 2:
    case 3: {
        int zero = 0;
        for (i = 0; i < o->x34; i++) {
            q->x = randStir() % w;
            q->z = randStir() % d;
            q->y = zero;
            q++;
        }
        break;
    }
    case 4: {
        int zero = 0;
        for (i = 0; i < o->x34; i++) {
            q->x = randStir() % w;
            q->z = randStir() % d;
            q->y = zero;
            q++;
        }
        break;
    }
    }
    if (o->x30) {
        for (i = 0; i < o->x32; i++) {
            Ang* e = &o->x48[i];
            if (e->r >= 0.0f) continue;
            e->r = (i * 40) / o->x32;
            o->x48[i].a = randStir() % 360;
        }
        o->x30 = 0;
#if TARGET_PC
    } else if ((fe10_calm_frames() & 3) == 0) {
#else
    } else if ((gameTimeCounterGet() & 3) == 0) {
#endif
        for (i = 0; i < o->x32; i++) {
            if (o->x48[i].r >= 0.0f) continue;
            {
                Ang* e = &o->x48[i];
                e->r = 40.0f;
                o->x48[i].a = randStir() % 360;
                break;
            }
        }
    }
    sceneCallbackRegister(3, 0x9A, rainEffectDraw, o);
}
}
