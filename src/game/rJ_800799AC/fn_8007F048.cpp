#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/names.h"
/* Prim2D command dispatcher: walks a node's command chain and draws each one. */
#include "game/rJ_800799AC/types.h"

typedef union {
    volatile u8 u8;
    volatile f32 f32;
} WGPipe;

#if TARGET_PC
/* host: straight to the GX layer instead of a store fault per pipe write (fe10/wgpipe.h) */
#include "fe10/wgpipe.h"
#define GX (&fe10_wgpipe)
#else
#define GX ((WGPipe*)0xCC008000)
#endif

struct RGBA {
    u8 r, g, b, a;
};

struct UV {
    f32 x, y, u, v;
};

#if TARGET_PC
/* host: Wii layout (commands live in the 2D state buffer, 32-bit links) */
struct PrimCmd {
    FE10_P32(PrimCmd) next; /* 0x00 */
    u8 type;       /* 0x04 */
    u8 size;       /* 0x05 */
    u8 overHole;   /* 0x06: free on the Wii, fe10_prim_over_hole */
    u8 panel;      /* 0x07: panel tag survives the render queue sort */
    f32 z;         /* 0x08 */
    RGBA col;      /* 0x0C */
    union {
        struct {
            UV v[4];    /* 0x10: corners 0, 1 are also a rect's two corners */
            RGBA c[3];  /* 0x50 */
        } quad;
        struct {
            f32 x, y;   /* 0x10 */
            RGBA c;     /* 0x18 */
            f32 p1c;
            f32 p20[1];
            f32 w, h;   /* 0x24 */
            s16 a, b;   /* 0x2C */
            u8 p30[4];
        } text;
        struct {
            FE10_P32(void(void*)) fn; /* 0x10 */
            FE10_P32(void) arg;  /* 0x14 */
        } cb;
        struct {
            FE10_P32(void(void*, RGBA*, u32, u32, f32)) fn; /* 0x10 */
            FE10_P32(void) arg;  /* 0x14 */
        } cb2;
    };
};
#else
struct PrimCmd {
    PrimCmd* next; /* 0x00 */
    u8 type;       /* 0x04 */
    f32 z;         /* 0x08 */
    RGBA col;      /* 0x0C */
    union {
        struct {
            UV v[4];    /* 0x10: corners 0, 1 are also a rect's two corners */
            RGBA c[3];  /* 0x50 */
        } quad;
        struct {
            f32 x, y;   /* 0x10 */
            RGBA c;     /* 0x18 */
            f32 p1c;
            f32 p20[1];
            f32 w, h;   /* 0x24 */
            s16 a, b;   /* 0x2C */
            u8 p30[4];
        } text;
        struct {
            void (*fn)(void*); /* 0x10 */
            void* arg;  /* 0x14 */
        } cb;
        struct {
            void (*fn)(void*, RGBA*, u32, u8, f32); /* 0x10 */
            void* arg;  /* 0x14 */
        } cb2;
    };
};
#endif

extern "C" {

#if TARGET_PC
void fe10_prim_snap(f32* q);   /* gx_aurora.cpp */
#endif
void fn_80304314(int prim, int fmt, int n);
void fn_80304538(int a, int b);
void renderTiledQuadDraw(PrimCmd* c, u8 r, u8 g, u8 b, u8 a);
#if TARGET_PC
FE10_PROTO void textDrawInFont0(f32, f32, f32, f32, f32, s16, s16, u8, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>);
#else
void textDrawInFont0(f32, f32, f32, f32, f32, s16, s16, u8, RGBA*, u32*, void*, void*, void*);
#endif
#if TARGET_PC
FE10_PROTO void textDrawInFont2(f32, f32, f32, f32, f32, s16, s16, u8, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>);
#else
void textDrawInFont2(f32, f32, f32, f32, f32, s16, s16, u8, RGBA*, u32*, void*, void*, void*);
#endif
#if TARGET_PC
FE10_PROTO void textDrawInFont3(f32, f32, f32, f32, f32, s16, s16, u8, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>);
FE10_PROTO void textDrawInFont4(f32, f32, f32, f32, f32, s16, s16, u8, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>);
FE10_PROTO void textDrawInFont5(f32, f32, f32, f32, f32, s16, s16, u8, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>);
#else
void textDrawInFont3(f32, f32, f32, f32, f32, s16, s16, u8, RGBA*, u32*, void*, void*, void*);
void textDrawInFont4(f32, f32, f32, f32, f32, s16, s16, u8, RGBA*, u32*, void*, void*, void*);
void textDrawInFont5(f32, f32, f32, f32, f32, s16, s16, u8, RGBA*, u32*, void*, void*, void*);
#endif

static inline void pos3(f32 x, f32 y, f32 z) {
    GX->f32 = x;
    GX->f32 = y;
    GX->f32 = z;
}
static inline void col4(u8 r, u8 g, u8 b, u8 a) {
    GX->u8 = r;
    GX->u8 = g;
    GX->u8 = b;
    GX->u8 = a;
}
static inline void tex2(f32 u, f32 v) {
    GX->f32 = u;
    GX->f32 = v;
}

#define VTX(i) \
    pos3(c->quad.v[i].x, c->quad.v[i].y, c->z); \
    col4(r, g, b, a); \
    tex2(c->quad.v[i].u, c->quad.v[i].v);

#define RV(i, j) \
    pos3(c->quad.v[i].x, c->quad.v[j].y, c->z); \
    col4(r, g, b, a); \
    tex2(c->quad.v[i].u, c->quad.v[j].v);

#define VTXC(i, n) \
    { \
        u8 r2 = (c->quad.c[n].r * s) >> 7; \
        u8 g2 = (c->quad.c[n].g * s) >> 7; \
        u8 b2 = (c->quad.c[n].b * s) >> 7; \
        pos3(c->quad.v[i].x, c->quad.v[i].y, c->z); \
        col4(r2, g2, b2, (c->quad.c[n].a * ia) >> 8); \
        tex2(c->quad.v[i].u, c->quad.v[i].v); \
    }

#if TARGET_PC   /* w is passed as a pointer to 4 colour bytes r,g,b,a: keep the Wii byte order */
#define FE10_WBOT(...) __builtin_bswap32(__VA_ARGS__)
#else
#define FE10_WBOT(...) __VA_ARGS__
#endif
#define TEXT(fn) \
    { \
        w = FE10_WBOT((c->col.r << 24) + (c->col.g << 16) + (c->col.b << 8) + a); \
        t.r = c->text.c.r; \
        t.g = c->text.c.g; \
        t.b = c->text.c.b; \
        t.a = (c->text.c.a * ia) >> 8; \
        fn(c->text.x, c->text.y, c->z, c->text.w, c->text.h, c->text.a, c->text.b, s, &t, &w, &c->text.p1c, &c->text.p20, c->text.p30); \
    } \
    break;

void drawQueuedObject(PrimCmd* c, u32 alpha, u8 s) {
    RGBA t;
    u32 w;
    RGBA t2;
    int ia = alpha + 1;
#if TARGET_PC
    u8 panel = 0;
#endif
    for (; c != 0; c = c->next) {
#if TARGET_PC
        if (panel != c->panel) fe10_panel_draw(panel = c->panel);
#endif
        u8 r = (c->col.r * s) >> 7;
        u8 g = (c->col.g * s) >> 7;
        u8 b = (c->col.b * s) >> 7;
        u8 a = (c->col.a * ia) >> 8;
        switch (c->type) {
        case 0:
            break;
        case 1:
#if TARGET_PC
            if (c->overHole) {
                UV q[2] = {c->quad.v[0], c->quad.v[1]};
                fe10_prim_snap(&q[0].x);
                fn_80304314(0x98, 0, 4);
                for (int i = 0; i < 4; i++) {
                    pos3(q[i & 1].x, q[i >> 1].y, c->z);
                    col4(r, g, b, a);
                    tex2(q[i & 1].u, q[i >> 1].v);
                }
                break;
            }
#endif
            fn_80304314(0x98, 0, 4);
            RV(0, 0)
            RV(1, 0)
            RV(0, 1)
            RV(1, 1)
            break;
        case 2:
            fn_80304314(0x98, 0, 4);
            VTX(0)
            VTX(2)
            VTX(3)
            VTX(1)
            break;
        case 3:
            fn_80304314(0x98, 0, 4);
            pos3(c->quad.v[0].x, c->quad.v[0].y, c->z);
            col4(r, g, b, (c->col.a * ia) >> 8);
            tex2(c->quad.v[0].u, c->quad.v[0].v);
            VTXC(2, 0)
            VTXC(3, 1)
            VTXC(1, 2)
            break;
        case 4:
            fn_80304538(6, 0);
            fn_80304314(0xA8, 0, 2);
            VTX(0)
            VTX(1)
            break;
        case 5:
            TEXT(textDrawInFont0)
        case 6:
            TEXT(textDrawInFont2)
        case 7:
            TEXT(textDrawInFont3)
        case 8:
            TEXT(textDrawInFont4)
        case 9:
            TEXT(textDrawInFont5)
        case 10:
            renderTiledQuadDraw(c, r, g, b, a);
            break;
        case 11:
            c->cb.fn(c->cb.arg);
            break;
        case 12:
            t2.r = c->col.r;
            t2.g = c->col.g;
            t2.b = c->col.b;
            t2.a = c->col.a;
            c->cb2.fn(c->cb2.arg, &t2, alpha, s, c->z);
            break;
        }
    }
#if TARGET_PC
    if (panel) fe10_panel_draw(0);
#endif
}

}
