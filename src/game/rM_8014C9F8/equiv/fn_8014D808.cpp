#include "game/names.h"
/* Round 18, functionally equal (check_regs.py: renamed/regs): procS2DUpdate. Self-contained: fn_8014D370.cpp with its exported fn_ bodies removed (originals the function inlines kept as static inline *_inl copies) plus the function. From wip/near.cpp. */
/* Snow particles: three flakes per process, 8014D370..8014DC50. */
#include "game/rM_8014C9F8/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif

#if TARGET_PC
struct Flake {
    s16 life;   /* 0x00 */
    s8 size;    /* 0x02 */
    u8 alpha;   /* 0x03 */
    int x;      /* 0x04 */
    int y;      /* 0x08 */
    int vx;     /* 0x0C */
    int vy;     FE10_P32(u8) tint;   /* 0x14 */
};
#else
struct Flake {
    s16 life;   /* 0x00 */
    s8 size;    /* 0x02 */
    u8 alpha;   /* 0x03 */
    int x;      /* 0x04 */
    int y;      /* 0x08 */
    int vx;     /* 0x0C */
    int vy;     /* 0x10 */
    u8* tint;   /* 0x14 */
};
#endif

struct FlakeProc : Proc {
    Flake f[3]; /* 0x30 */
};

struct Snow : Proc {
    f32 rate;   /* 0x30 */
    f32 acc;    /* 0x34 */
    u8* tint;   /* 0x38 */
};

extern "C" {

extern u8* lbl_804CB888;
extern char lbl_80369C30[];
extern int lbl_804CB88C;
extern int lbl_804CB890;
extern int lbl_804CB894;
extern int lbl_804CB898;
extern int lbl_804CB89C;
extern u8 lbl_804CB8A0;
extern u8 lbl_804CB8A1;
extern u8 lbl_80386CD0[];
extern u8 lbl_80386CE0[];

extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(u8*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(u8*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetAlpha(u8);
extern void gfxDrawEnd(void);
extern void tplLoadAndBind(void*, char*);
extern void tplRelease(void*);
extern void heapFreeMainTwin(void*);
extern u32 randStir(void);

static inline void FlakeDraw(Flake* f) {
    int w = 0x50;
    if (f->size < 8) {
        w = 0x6E;
    }
    f32 fw = w;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, fw, 1.0f);
    gfxStateLoadSheetTexture(lbl_804CB888, 6, 0x10);
    if (f->tint != NULL) {
        gfxSetAlphaScale(*f->tint);
    }
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(f->x >> 16, f->y >> 16, f->size, f->size);
    gfxSetAlpha(f->alpha);
    gfxDrawEnd();
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    f->x += f->vx;
    f->y += f->vy;
    if (f->x < -0x80000) {
        f->x = 0x2600000;
    }
    if (f->x > 0x2610000) {
        f->x = -0x70000;
    }
    if (f->y > 0x1220000) {
        f->life = -1;
    }
}

void procS2DDraw(FlakeProc* p);

void procS2DStep(void);
void procS2DDtor(void);

static inline void FlakeInitRest(FlakeProc* p, int i, Snow* s) {
    u8* t = s->tint;
    p->f[i].life = randStir() % 300 + 300;
    p->f[i].tint = t;
    if (i == 0) {
        int w = lbl_804CB89C;
        lbl_804CB88C = lbl_804CB894 - w + randStir() % (u32)(w * 2);
        if (lbl_804CB88C <= 0) {
            lbl_804CB88C = -lbl_804CB88C;
            if (lbl_804CB88C == 0) {
                lbl_804CB88C = 0x4000;
            }
        }
    }
    {
        int w = lbl_804CB898;
        int vx = lbl_804CB890 - w + randStir() % (u32)(w * 2);
        int vy = lbl_804CB88C;
        p->f[i].vx = vx;
        p->f[i].vy = vy;
        int lo = lbl_804CB894 - lbl_804CB89C;
        int range = lbl_804CB894 + lbl_804CB89C - lo;
        int d = vy - lo;
        p->f[i].size = (u8)(d * 7 / range) + 2;
        p->f[i].alpha = lbl_804CB8A0 + d * (lbl_804CB8A1 - lbl_804CB8A0) / range;
    }
}





void mapCommonTplLoad(void);

void orbitEmitterDtor(Proc* p);

}

extern "C" {
/* from fn_8014D370.cpp */
void procS2DUpdate(Snow* s) {
#if TARGET_PC
    if (fe10_calm_tick() == 0) return;
#endif
    while (1) {
        if (s->acc < 0.0f) {
            s->acc += s->rate;
            return;
        }
        if (0x100 - nodeUsedCount() < 1) {
            return;
        }
        int i;
        FlakeProc* p = (FlakeProc*)procCreate(lbl_80386CD0, s);
        for (i = 0; i < 3; i++) {
            p->f[i].x = randStir() % 0x2600000;
            p->f[i].y = -(randStir() & 0x3FFFFF);
            FlakeInitRest(p, i, s);
        }
        s->acc -= 1.0f;
    }
}


}
