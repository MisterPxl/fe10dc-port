#include "game/names.h"
#include "game/rM_8014C9F8/types.h"
struct Part {
    f32 x, y;
    u8 ang, spd, pad, b;
    s16 life, age;
};
struct Emit : Proc {
    Part* parts;  /* 0x30 */
    f32 x, y;     /* 0x34 */
    f32 px, py;   /* 0x3C */
    s16 a1, a2;   /* 0x44 */
    s8 d1, d2;    /* 0x48 */
    u8 dbg, n;    /* 0x4A */
    s8 s0, s1;    /* 0x4C */
    s8 s2, s3;    /* 0x4E */
};
extern "C" {
extern u8 lbl_80386D04[];
void* heapAllocMain(int);
double fn_80295534(double);
double fn_80295940(double);
double fn_802952C8(double);
u32 randStir(void);
void gfxStateBegin(void);
void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxStateEnd(void);
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetColour(int, int, int, int);
void gfxDrawEnd(void);

static inline void Find2(Emit* p, Part*& out) {
    int j;
    for (j = 0; j < 0x400; j++) {
        if (p->parts[j].life == 0) {
            out = &p->parts[j];
            return;
        }
    }
    out = 0;
}
static inline Part* Find(Emit* p) {
    int j;
    for (j = 0; j < 0x400; j++) {
        if (p->parts[j].life == 0) {
            return &p->parts[j];
        }
    }
    return 0;
}

static inline void Spawn(Part* q, u8 ang, f32 x, f32 y, u8 spd) {
    q->x = x;
    q->y = y;
    q->ang = ang;
    q->spd = spd;
}

extern const f32 lbl_804CE1D8;
void orbitEmitterCreate(void* parent) {
    
    int i;
    Part* q;
    Part* q2;
    int j2;
    Emit* p;
    int ofs;
    int j;
    int k;
    s16 life;

    f32 ang;
    f32 dx;
    p = (Emit*)procCreate(lbl_80386D04, parent);
    if (p) {
        p->parts = (Part*)heapAllocMain(0x4000);
        for (j = 0; j < 0x400; j++) {
            p->parts[j].life = 0;
        }
        p->d1 = 0x35;
        p->d2 = 0x40;
        p->a1 = 0;
        p->a2 = 0;
        p->dbg = 0;
        p->n = 1;
        p->s0 = 10;
        p->s1 = 0x35;
        p->s2 = -4;
        p->s3 = 9;
        for (k = 0; k < 500; k++) {
            p->px = p->x;
            p->py = p->y;
            p->x = 296.0f * (f32)fn_80295534(0.0003834952f * p->a1) + 304.0f;
            p->y = 216.0f * (f32)fn_80295940(0.0003834952f * p->a2) + 224.0f;
            p->a1 += p->d1;
            p->a2 += p->d2;
            if (p->a1 >= 0x4000) {
                p->a1 -= 0x4000;
            }
            if (p->a2 >= 0x4000) {
                p->a2 -= 0x4000;
            }
            dx = p->x - p->px;
            f32 tt = fn_802952C8((p->y - p->py) / dx);
            ang = tt * lbl_804CE1D8;
            if (dx < 0.0f) {
                ang += 128.0f;
            }
            for (i = 0; i < p->n; i++) {
                Find2(p, q);
                if (q == 0) {
                    break;
                }
                life = randStir() % 200 + 400;
                Spawn(q, ang, p->x, p->y, p->s0 + randStir() % p->s1);
                q->b = randStir();
                q->life = life;
                q->age = 0;
            }
            if (p->dbg) {
                f32 c;
                f32 s;
                c = 32.0f * (f32)fn_80295534(0.024543693f * ang);
                s = 32.0f * (f32)fn_80295940(0.024543693f * ang);
                gfxStateBegin();
                transformSetTranslateScale(0.0f, 0.0f, 300.0f, 1.0f);
                gfxStateLoadTexture(0, 0);
                gfxStateEnd();
                gfxDrawBegin(1);
                gfxSetQuadRect(p->x - 4.0f, p->y - 4.0f, 8.0f, 8.0f);
                gfxSetColour(0xFF, 0, 0, 0xFF);
                gfxDrawEnd();
                gfxDrawBegin(4);
                gfxSetQuadRect(p->x, p->y, c, s);
                gfxSetColour(0xFF, 0xFF, 0, 0xFF);
                gfxDrawEnd();
            }
            for (j2 = 0, ofs = 0; j2 < 0x400; j2++, ofs += 0x10) {
                q2 = (Part*)((u8*)p->parts + ofs);
                if (q2->life != 0) {
                if (q2->life != 0) {
                    q2->age++;
                    q2->life--;
                    {
                        f32 cc=fn_80295534(0.024543693f * (f32)q2->ang); f32 pr=(f32)q2->spd*cc; f32 arg=0.024543693f * (f32)q2->ang; f32 vx=pr/64.0f; f32 vy = (f32)q2->spd * (f32)fn_80295940(arg) / 64.0f;
                        q2->x += vx;
                        q2->y += vy;
                    }
                    q2->ang += (s8)(randStir() % 9 - 4);
                    if (q2->x < -64.0f || q2->x > 608.0f) {
                        q2->life = 0;
                    }
                    if (q2->y < -64.0f || q2->y > 448.0f) {
                        q2->life = 0;
                    }
                }
                }
            }
        }
    }
}
}
