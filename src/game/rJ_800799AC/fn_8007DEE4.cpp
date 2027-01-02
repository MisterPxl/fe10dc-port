#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/names.h"
/* Interrupt guard object and the graphics state block at lbl_804CB5C0. */
#include "game/rJ_800799AC/proc.h"

struct IntGuard {
    void* vt;
    int level;
};

struct Mat8 {
    u32 w[8];
};

struct Col3 {
    u32 w[3];
};

#if TARGET_PC
struct GState {
    FE10_P32(GState) self;   /* 0x00 */
    u32 size;       /* 0x04 */
    u8 pad08[4];
    FE10_P32(u8) list;       /* 0x0C */
    int v10;        /* 0x10 */
    int v14;        /* 0x14 */
    u32 v18;        /* 0x18 */
    u8 pad1C[4];
    u16 flags;      /* 0x20 */
    u8 alpha;       /* 0x22 */
    u8 v23;         /* 0x23 */
    u8 v24;         /* 0x24 */
    u8 pad25[3];
    f32 time;       /* 0x28 */
    int v2C;        /* 0x2C */
    int v30;        /* 0x30 */
    Mat8 mat;       /* 0x34 */
    Col3 color;     /* 0x54 */
    f32 m60[13];    /* 0x60 */
    f32 v94;        /* 0x94 */
    f32 v98;        /* 0x98 */
    f32 v9C;        /* 0x9C */
    f32 vA0;        /* 0xA0 */
    u8 padA4[4];
    u8 mode;        /* 0xA8 */
    u8 vA9;         /* 0xA9 */
};
#else
struct GState {
    GState* self;   /* 0x00 */
    u32 size;       /* 0x04 */
    u8 pad08[4];
    u8* list;       /* 0x0C */
    int v10;        /* 0x10 */
    int v14;        /* 0x14 */
    u32 v18;        /* 0x18 */
    u8 pad1C[4];
    u16 flags;      /* 0x20 */
    u8 alpha;       /* 0x22 */
    u8 v23;         /* 0x23 */
    u8 v24;         /* 0x24 */
    u8 pad25[3];
    f32 time;       /* 0x28 */
    int v2C;        /* 0x2C */
    int v30;        /* 0x30 */
    Mat8 mat;       /* 0x34 */
    Col3 color;     /* 0x54 */
    f32 m60[13];    /* 0x60 */
    f32 v94;        /* 0x94 */
    f32 v98;        /* 0x98 */
    f32 v9C;        /* 0x9C */
    f32 vA0;        /* 0xA0 */
    u8 padA4[4];
    u8 mode;        /* 0xA8 */
    u8 vA9;         /* 0xA9 */
};
#endif

extern "C" {

extern void* lbl_80380F00[];
extern const char lbl_80362570[];
extern GState* lbl_804CB5C0;
extern void* (*lbl_804CA3C0)(u32);
void fn_80079210(void* p);
void* heapAllocActive(int size, const char* name, int x);
int wordsDiffer(const void* a, const void* b, int n);
void wordFill(void* p, int v, int n);
#if TARGET_PC
FE10_PROTO void tplGetTextureObject(void* a, void* out, ptr32<const void>);
#else
void tplGetTextureObject(void* a, void* out, void* b);
#endif
#if TARGET_PC
FE10_PROTO void tplGetCiTextureAndPalette(void* a, void* out, void* b, ptr32<const void>, ptr32<const void>);
#else
void tplGetCiTextureAndPalette(void* a, void* out, void* b, void* c, void* d);
#endif
void gfxStateLoadTextureAndPalette(Mat8* m, Col3* c, u8 a, u16 f);
void fn_80312344(void* a, void* b);

IntGuard* irqScopeDtor(IntGuard* g, int del) {
    if (g != 0) {
        g->vt = lbl_80380F00;
        OSRestoreInterrupts(g->level);
        if (del > 0) {
            fn_80079210(g);
        }
    }
    return g;
}

void* inputHeapAllocActive(int size) {
    return heapAllocActive(size, lbl_80362570, 0);
}

GState* renderSystemAlloc(u32 size) {
    if (size == 0) {
#if TARGET_PC
        /* The list has no limit check. Each command joins the state node with the same 0x70-byte key
           (renderStateCacheFind), but the key holds the GXTexObj, and a host texture object carries a running number
           (gx_aurora.cpp, texm): no two inits compare equal, so every sprite gets a 0x80-byte node of its own.
           The four 0x50-byte sprites per unit of the Conditions minimap need 0x340 bytes instead of 0x140, and
           a map with over 100 units drew past the end, into the unit table behind it. Four times the room
           holds what fits on the Wii. */
        size = 0x16570 * 4;
#else
        size = 0x16570;
#endif
    }
    size &= ~7;
    lbl_804CB5C0 = (GState*)lbl_804CA3C0(size);
    lbl_804CB5C0->self = lbl_804CB5C0;
    lbl_804CB5C0->size = size;
    lbl_804CB5C0->v98 = 1.0f;
    lbl_804CB5C0->v94 = 0.5f;
    lbl_804CB5C0->vA0 = 0.5f;
    lbl_804CB5C0->v9C = 0.0f;
    lbl_804CB5C0->v10 = 0;
    lbl_804CB5C0->v14 = 0;
    lbl_804CB5C0->flags = 0;
    lbl_804CB5C0->vA9 = 0xFF;
    return lbl_804CB5C0;
}

void gfxSetDepthRanges(f32 a, f32 b, f32 c, f32 d) {
    lbl_804CB5C0->v98 = a;
    lbl_804CB5C0->v94 = b;
    lbl_804CB5C0->vA0 = c;
    lbl_804CB5C0->v9C = d;
}

void gfxSetGlobalAlpha(u8 v) {
    lbl_804CB5C0->vA9 = v;
}

u8 gfxGetGlobalAlpha(void) {
    return lbl_804CB5C0->vA9;
}

f32 gfxGetQuadCorner1Y(void) {
#if TARGET_PC
    u8* n = ((u8*)fe10_p32(*(u32*)(lbl_804CB5C0->list + 4)));
#else
    u8* n = *(u8**)(lbl_804CB5C0->list + 4);
#endif
    if (n == 0) {
        return 1.0f;
    }
    return *(f32*)(n + 0x24);
}

/* Sum of 0x1C words */
#if TARGET_PC
int wordsChecksum28(int* w) {
    int s = 0;
    int i;
    for (i = 0; i < 0x1C; i++) s += w[i];
    return s;
}
#else
asm int wordsChecksum28(int* w) {
    nofralloc
    subi r3, r3, 4
    li r4, 0x1C
    li r11, 0
    mtctr r4
loop:
    lwzu r12, 4(r3)
    add r11, r11, r12
    bdnz loop
    addi r3, r11, 0
    blr
}
#endif

static inline int keyCmp(u8* n, GState* s) {
    return wordsDiffer(n + 0x10, &s->flags, 0x70);
}

u8* renderStateCacheFind(void) {
    GState* s = lbl_804CB5C0;
    u8* n = s->list;
    u8* prev = 0;
#if TARGET_PC
    for (; n != 0; prev = n, n = ((u8*)fe10_p32(*(u32*)(n))))
#else
    for (; n != 0; prev = n, n = *(u8**)n)
#endif
    {
        if (*(u32*)(n + 8) == s->v18 && keyCmp(n, s) == 0) {
            if (lbl_804CB5C0->list == n) {
                return n;
            }
            if (prev != 0) {
#if TARGET_PC
                *(u32*)(prev) = fe10_c32((const void*)(((u8*)fe10_p32(*(u32*)(n)))));
#else
                *(u8**)prev = *(u8**)n;
#endif
            }
#if TARGET_PC
            *(u32*)(n) = fe10_c32((const void*)(lbl_804CB5C0->list));
#else
            *(u8**)n = lbl_804CB5C0->list;
#endif
            lbl_804CB5C0->list = n;
            return n;
        }
    }
    return 0;
}

void gfxStateBegin(void) {
    lbl_804CB5C0->mode = 1;
}

void gfxStateEnd(void) {
    lbl_804CB5C0->mode = 2;
}

void gfxStateLoadTexture(Mat8* m, u16 f) {
    if (m != 0) {
        lbl_804CB5C0->mat = *m;
    } else {
        wordFill(&lbl_804CB5C0->mat, 0, 0x2C);
        if ((f & 3) == 0) {
            f &= ~3;
            f |= 2;
        }
    }
    lbl_804CB5C0->alpha = 0xFF;
    lbl_804CB5C0->flags &= ~0x84F3;
    lbl_804CB5C0->flags |= f;
}

void gfxStateLoadTextureAndPalette(Mat8* m, Col3* c, u8 a, u16 f) {
    if (m != 0) {
        lbl_804CB5C0->mat = *m;
    } else {
        wordFill(&lbl_804CB5C0->mat, 0, 0x20);
        if ((f & 3) == 0) {
            f &= ~3;
            f |= 2;
        }
    }
    if (c != 0) {
        f |= 0x8000;
        lbl_804CB5C0->color = *c;
        lbl_804CB5C0->alpha = a;
    } else {
        wordFill(&lbl_804CB5C0->color, 0, 0xC);
        lbl_804CB5C0->alpha = 0xFF;
    }
    lbl_804CB5C0->flags &= ~0x84F3;
    lbl_804CB5C0->flags |= f;
}

void gfxStateLoadSheetTexture(void* a, void* b, u16 f) {
    Mat8 m;
    tplGetTextureObject(a, &m, b);
    lbl_804CB5C0->mat = m;
    lbl_804CB5C0->alpha = 0xFF;
    lbl_804CB5C0->flags &= ~0x84F3;
    lbl_804CB5C0->flags |= f;
}

void renderTextureLoadFromTable(void* a, void* b, u8 c, u16 f) {
    Col3 color;
    u8 pad[4];
    Mat8 mat;
    tplGetCiTextureAndPalette(a, &mat, &color, (void*)(u32)c, b);
    gfxStateLoadTextureAndPalette(&mat, &color, c, f);
}

void drawStateMatrixSetDepth(f32 t, void* a) {
    fn_80312344(a, lbl_804CB5C0->m60);
    lbl_804CB5C0->time = t;
    lbl_804CB5C0->flags &= ~0x800;
}

f32* drawStateMatrixGet(f32* out) {
    if (out != 0) {
        *out = lbl_804CB5C0->time;
    }
    return lbl_804CB5C0->m60;
}

void gfxDepthAdd(f32 d) {
    lbl_804CB5C0->time += d;
}

f32 gfxGetDepth(void) {
    return lbl_804CB5C0->time;
}

void gfxSetDepth(f32 t) {
    lbl_804CB5C0->time = t;
}

void gfxSetStateCallback(int a, int b) {
    lbl_804CB5C0->v2C = a;
    lbl_804CB5C0->v30 = b;
    lbl_804CB5C0->flags &= ~0x7000;
    lbl_804CB5C0->flags |= 0x2000;
}

void gfxSetStateCallbackAround(int a, int b) {
    lbl_804CB5C0->v2C = a;
    lbl_804CB5C0->v30 = b;
    lbl_804CB5C0->flags &= ~0x7000;
    lbl_804CB5C0->flags |= 0x5000;
}

void gfxClearStateCallback(void) {
    lbl_804CB5C0->v2C = 0;
    lbl_804CB5C0->v30 = 0;
    lbl_804CB5C0->flags &= ~0x7000;
}

void gfxSetAlphaScale(u8 v) {
    lbl_804CB5C0->v23 = v;
}

void gfxSetRgbScale(u8 v) {
    lbl_804CB5C0->v24 = v;
}

void gfxResetState(void) {
    lbl_804CB5C0->mode = 1;
    lbl_804CB5C0->v23 = 0xFF;
    lbl_804CB5C0->v24 = 0x80;
    lbl_804CB5C0->v2C = 0;
    lbl_804CB5C0->v30 = 0;
    lbl_804CB5C0->flags &= ~0x7000;
    lbl_804CB5C0->mode = 2;
}


/* Current 2D command in the state's list */
#if TARGET_PC
#define CUR() (((u8*)fe10_p32(*(uint32_t*)(lbl_804CB5C0->list + 4))))
#else
#define CUR() (*(u8**)(lbl_804CB5C0->list + 4))
#endif
#define F(c, o) (*(f32*)((c) + (o)))

int widescreenFlagGet(void);
void fn_803128AC(f32 a, f32 b, f32 c, void* m);
void fn_8031292C(f32 a, f32 b, f32 c, void* m);
void fn_80312378(void* a, void* b, void* c);
void fn_80312318(void* m);

/* Adjust the 2D projection for widescreen */
void drawStateWidescreenSqueeze(int mode) {
    u8 c[0x30];
    u8 b[0x30];
    u8 a[0x30];
    if (widescreenFlagGet() == 0) {
        return;
    }
    lbl_804CB5C0->pad25[0] = mode;
    switch (mode) {
    case 1:
        fn_803128AC(-304.0f, 0.0f, 0.0f, a);
        fn_8031292C(0.76381909847f, 1.0f, 1.0f, b);
        fn_80312378(b, a, c);
        fn_803128AC(304.0f, 0.0f, 0.0f, a);
        fn_80312378(a, c, c);
        fn_80312378(c, lbl_804CB5C0->m60, lbl_804CB5C0->m60);
        break;
    case 2:
        fn_8031292C(0.76381909847f, 1.0f, 1.0f, b);
        fn_80312378(b, lbl_804CB5C0->m60, lbl_804CB5C0->m60);
        break;
    case 3:
        fn_803128AC(-608.0f, 0.0f, 0.0f, a);
        fn_8031292C(0.76381909847f, 1.0f, 1.0f, b);
        fn_80312378(b, a, c);
        fn_803128AC(608.0f, 0.0f, 0.0f, a);
        fn_80312378(a, c, c);
        fn_80312378(c, lbl_804CB5C0->m60, lbl_804CB5C0->m60);
        break;
    }
}

/* Screen x under widescreen scaling */
int screenXWidescreenAdjust(int x) {
    f32 v;
    if (widescreenFlagGet() != 0) {
        v = 0.76381909847f * ((f32)x - 304.0f) + 304.0f;
    } else {
        v = (f32)x;
    }
    return v;
}

void fn_80312F48(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, void* m);
void fn_80307D98(void* m, int x);
void fn_803031CC(void);
void fn_80302B80(int a, int b);
void fn_80303200(int a, int b, int c, int d, int e);
void gfxSetNumChansCached(int a);
void gfxSetChannelControlCached(int a, int b, int c, int d, int e, int f, int g);
void gfxSetCombinerStageCountCached(int a);

void render2dProjectionSetup(void) {
    u8 m[0x48];
    fn_80312F48(0.0f, 448.0f, 0.0f, 608.0f, 0.0f, -1000.0f, m);
    fn_80307D98(m, 1);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 0, 1, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
}

/* Reset the 2D command list */
void renderSystemReset(void) {
    u32* g = (u32*)lbl_804CB5C0;
    g[2] = g[0] + 0xAC;
    lbl_804CB5C0->list = 0;
    *(s16*)((u8*)lbl_804CB5C0 + 0x92) = 0;
    *(s16*)((u8*)lbl_804CB5C0 + 0x90) = 0;
    fn_80312318(lbl_804CB5C0->m60);
    lbl_804CB5C0->v2C = 0;
    lbl_804CB5C0->v30 = 0;
    lbl_804CB5C0->v23 = 0xFF;
    lbl_804CB5C0->v24 = 0x80;
    lbl_804CB5C0->flags = 0;
    lbl_804CB5C0->mode = 0;
}

void gfxDrawEnd(void) {
#if TARGET_PC
    if (fe10_menu_active)
        fe10_menu_command(CUR(), lbl_804CB5C0->m60, lbl_804CB5C0->v23, lbl_804CB5C0->v24);
#endif
    (*(s16*)((u8*)lbl_804CB5C0 + 0x92))++;
}

void gfxSetQuadDepth(f32 z) {
    F(CUR(), 8) = z;
}

void gfxSetQuadPos(f32 a, f32 b) {
    u8* c = CUR();
    F(c, 0x10) = a;
    F(c, 0x14) = b;
}

void gfxSetQuadCorner0(f32 a, f32 b, f32 d, f32 e) {
    u8* c = CUR();
    F(c, 0x10) = a;
    F(c, 0x14) = b;
    F(c, 0x18) = d;
    F(c, 0x1C) = e;
}

void gfxSetQuadCorner1(f32 a, f32 b, f32 d, f32 e) {
    u8* c = CUR();
    F(c, 0x20) = a;
    F(c, 0x24) = b;
    F(c, 0x28) = d;
    F(c, 0x2C) = e;
}

void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h) {
    u8* c = CUR();
    F(c, 0x10) = x;
    F(c, 0x20) = x + w;
    F(c, 0x14) = y;
    F(c, 0x24) = y + h;
    F(c, 0x1C) = 0.0f;
    F(c, 0x18) = 0.0f;
    F(c, 0x2C) = 1.0f;
    F(c, 0x28) = 1.0f;
}

void gfxSetQuadUvRect(f32 x, f32 y, f32 w, f32 h) {
    u8* c = CUR();
    F(c, 0x18) = x;
    F(c, 0x1C) = y;
    F(c, 0x28) = x + w;
    F(c, 0x2C) = y + h;
}

void gfxSetQuadCorners(f32 a, f32 b, f32 d, f32 e) {
    u8* c = CUR();
    F(c, 0x10) = a;
    F(c, 0x14) = b;
    F(c, 0x20) = d;
    F(c, 0x24) = e;
}

void gfxSetQuadUv(f32 a, f32 b, f32 d, f32 e) {
    u8* c = CUR();
    F(c, 0x18) = a;
    F(c, 0x1C) = b;
    F(c, 0x28) = d;
    F(c, 0x2C) = e;
}

void gfxSetQuadRectOffset(f32 x, f32 y, f32 u, f32 v, f32 w, f32 h) {
    u8* c = CUR();
    F(c, 0x10) = x;
    F(c, 0x20) = x + w;
    F(c, 0x14) = y;
    F(c, 0x24) = y + h;
    F(c, 0x1C) = 0.0f;
    F(c, 0x18) = 0.0f;
    F(c, 0x2C) = 1.0f;
    F(c, 0x28) = 1.0f;
    c = CUR();
    F(c, 0x18) = u;
    F(c, 0x1C) = v;
    F(c, 0x28) = u + w;
    F(c, 0x2C) = v + h;
}

void gfxQuadFlipU(void) {
    u8* c = CUR();
    f32 t = F(c, 0x18);
    F(c, 0x18) = F(c, 0x28);
    F(c, 0x28) = t;
}

void gfxQuadFlipV(void) {
    u8* c = CUR();
    f32 t = F(c, 0x1C);
    F(c, 0x1C) = F(c, 0x2C);
    F(c, 0x2C) = t;
}

void gfxSetColour(u8 r, u8 g, u8 b, u8 a) {
    u8* c = CUR();
    c[0xC] = r;
    c[0xD] = g;
    c[0xE] = b;
    c[0xF] = a;
}

void gfxSetAlpha(u8 a) {
    CUR()[0xF] = a;
}

void gfxSetColourPacked(
#if TARGET_PC
fe10_rgba colv
#else
const u8* col
#endif
) {
#if TARGET_PC
    const u8* col = (const u8*)&colv;
#endif
    u8* c = CUR();
    c[0xC] = col[0];
    c[0xD] = col[1];
    c[0xE] = col[2];
    c[0xF] = col[3];
}

void gfxSetQuadCorner2(f32 a, f32 b, f32 d, f32 e) {
    u8* c = CUR();
    F(c, 0x30) = a;
    F(c, 0x34) = b;
    F(c, 0x38) = d;
    F(c, 0x3C) = e;
}

void gfxSetQuadCorner3(f32 a, f32 b, f32 d, f32 e) {
    u8* c = CUR();
    F(c, 0x40) = a;
    F(c, 0x44) = b;
    F(c, 0x48) = d;
    F(c, 0x4C) = e;
}

void gfxQuadRotateUvBackward(void) {
    u8* c = CUR();
    f32 x = F(c, 0x18);
    f32 y = F(c, 0x1C);
    F(c, 0x18) = F(c, 0x38);
    F(c, 0x1C) = F(c, 0x3C);
    F(c, 0x38) = F(c, 0x28);
    F(c, 0x3C) = F(c, 0x2C);
    F(c, 0x28) = F(c, 0x48);
    F(c, 0x2C) = F(c, 0x4C);
    F(c, 0x48) = x;
    F(c, 0x4C) = y;
}

void gfxQuadRotateUvForward(void) {
    u8* c = CUR();
    f32 x = F(c, 0x18);
    f32 y = F(c, 0x1C);
    F(c, 0x18) = F(c, 0x48);
    F(c, 0x1C) = F(c, 0x4C);
    F(c, 0x48) = F(c, 0x28);
    F(c, 0x4C) = F(c, 0x2C);
    F(c, 0x28) = F(c, 0x38);
    F(c, 0x2C) = F(c, 0x3C);
    F(c, 0x38) = x;
    F(c, 0x3C) = y;
}

void gfxSetQuadCorner2Pos(f32 a, f32 b) {
    u8* c = CUR();
    F(c, 0x30) = a;
    F(c, 0x34) = b;
}

#if TARGET_PC
/* host: callers pass a host function and an object pointer; the command keeps 32-bit slots */
void drawStateCallbackSet(const void* a, const void* b) {
    u8* c = CUR();
    *(u32*)(c + 0x10) = fe10_c32(a);
    *(u32*)(c + 0x14) = fe10_c32(b);
}
#else
void drawStateCallbackSet(int a, int b) {
    u8* c = CUR();
    *(int*)(c + 0x10) = a;
    *(int*)(c + 0x14) = b;
}
#endif

#if TARGET_PC
/* host: callers pass a host function and an object pointer; the command keeps 32-bit slots */
void drawStateCallbackSetAlt(const void* a, const void* b) {
    u8* c = CUR();
    *(u32*)(c + 0x10) = fe10_c32(a);
    *(u32*)(c + 0x14) = fe10_c32(b);
}
#else
void drawStateCallbackSetAlt(int a, int b) {
    u8* c = CUR();
    *(int*)(c + 0x10) = a;
    *(int*)(c + 0x14) = b;
}
#endif

void gfxSetVertexColours(
#if TARGET_PC
fe10_rgba av, fe10_rgba bv, fe10_rgba dv, fe10_rgba ev
#else
const u8* a, const u8* b, const u8* d, const u8* e
#endif
) {
#if TARGET_PC
    const u8* a = (const u8*)&av;
    const u8* b = (const u8*)&bv;
    const u8* d = (const u8*)&dv;
    const u8* e = (const u8*)&ev;
#endif
    u8* c = CUR();
    c[0xC] = a[0];
    c[0xD] = a[1];
    c[0xE] = a[2];
    c[0xF] = a[3];
    c[0x50] = b[0];
    c[0x51] = b[1];
    c[0x52] = b[2];
    c[0x53] = b[3];
    c[0x54] = d[0];
    c[0x55] = d[1];
    c[0x56] = d[2];
    c[0x57] = d[3];
    c[0x58] = e[0];
    c[0x59] = e[1];
    c[0x5A] = e[2];
    c[0x5B] = e[3];
}

u8* textColourGet(int i);

/* Text command defaults */
static inline void textDefaults(void) {
    u8* c = CUR();
    u8* t;
    F(c, 0x24) = 1.0f;
    F(c, 0x28) = 0.0f;
    *(s16*)(c + 0x2C) = 0;
    *(s16*)(c + 0x2E) = 0;
    t = textColourGet(1);
    c[0x18] = t[0];
    c[0x19] = t[1];
    c[0x1A] = t[2];
    c[0x1B] = t[3];
    t = textColourGet(2);
    c[0x1C] = t[0];
    c[0x1D] = t[1];
    c[0x1E] = t[2];
    c[0x1F] = 0x80;
    t = textColourGet(2);
    c[0x20] = t[0];
    c[0x21] = t[1];
    c[0x22] = t[2];
    c[0x23] = t[3];
}

void drawStateTextRecordInit(void) {
    textDefaults();
}

void gfxSetQuadCorner1Y(f32 v) {
    F(CUR(), 0x24) = v;
}

void gfxSetQuadCorner1U(f32 v) {
    F(CUR(), 0x28) = v;
}

static inline void setCol1C(const u8* col) {
    u8 r = col[0];
    u8 b = col[2];
    u8 g = col[1];
    u8 a = col[3];
    u8* c = CUR();
    c[0x1C] = r;
    c[0x1D] = g;
    c[0x1E] = b;
    c[0x1F] = a;
}

static inline void setCol20(const u8* col) {
    u8 r = col[0];
    u8 b = col[2];
    u8 g = col[1];
    u8 a = col[3];
    u8* c = CUR();
    c[0x20] = r;
    c[0x21] = g;
    c[0x22] = b;
    c[0x23] = a;
}

void gfxTextSetOffsetX(int on, f32 v) {
    u8* c = CUR();
    *(s16*)(c + 0x2C) = on == 0 ? 0 : (s16)(256.0f * v);
}

void gfxTextSetOffsetXColour(int on, const u8* col, f32 v) {
    u8* c = CUR();
    *(s16*)(c + 0x2C) = on == 0 ? 0 : (s16)(256.0f * v);
    setCol1C(col);
}

void gfxTextSetOffsetY(int on, f32 v) {
    u8* c = CUR();
    *(s16*)(c + 0x2E) = on == 0 ? 0 : (s16)(256.0f * v);
}

void gfxTextSetOffsetYColour(int on, const u8* col, f32 v) {
    u8* c = CUR();
    *(s16*)(c + 0x2E) = on == 0 ? 0 : (s16)(256.0f * v);
    setCol20(col);
}


/* Sort the commands of the current state by depth, back to front */
#if TARGET_PC
ptr32<u8>* renderDrawListSort(void)
#else
u8** renderDrawListSort(void)
#endif
{
#if TARGET_PC
    ptr32<u8>* list = (ptr32<u8>*)fe10_p32(*(u32*)((u8*)lbl_804CB5C0 + 8));  /* 32-bit slots */
#else
    u8** list = *(u8***)((u8*)lbl_804CB5C0 + 8);
#endif
    int i;
#if TARGET_PC
    ptr32<u8>* p;
#else
#if TARGET_PC
    ptr32<u8>* p;
#else
#if TARGET_PC
    ptr32<u8>* p;
#else
#if TARGET_PC
    ptr32<u8>* p;
#else
    u8** p;
#endif
#endif
#endif
#endif
#if TARGET_PC
    ptr32<u8>* out = list;
#else
    u8** out = list;
#endif
    u8* a;
    u8* b;
    int swapped = 1;
    u16 f;
    int n;
    u8* c;
#if TARGET_PC
    *(u32*)((u8*)lbl_804CB5C0 + 8) = fe10_c32((const void*)(list + (*(s16*)((u8*)lbl_804CB5C0 + 0x90) + 1)));
#else
    *(u8***)((u8*)lbl_804CB5C0 + 8) = list + (*(s16*)((u8*)lbl_804CB5C0 + 0x90) + 1);
#endif
#if TARGET_PC
    for (c = lbl_804CB5C0->list; c != 0; c = ((u8*)fe10_p32(*(u32*)(c))))
#else
    for (c = lbl_804CB5C0->list; c != 0; c = *(u8**)c)
#endif
    {
        *out++ = c;
        f = *(u16*)(c + 0x10);
        if ((f & 0xF0) == 0) {
            if (f & 0x800) {
                F(c, 0x18) = 2000.0f;
            } else {
                F(c, 0x18) = 2001.0f;
            }
        } else if (f & 0x800) {
            F(c, 0x18) += 1000.0f;
        }
    }
    n = *(s16*)((u8*)lbl_804CB5C0 + 0x90);
    while (swapped) {
        p = list;
        swapped = 0;
        for (i = 0; i < n - 1; i++) {
            b = p[1];
            a = p[0];
            if (F(a, 0x18) < F(b, 0x18)) {
                p[0] = b;
                swapped = 1;
                p[1] = a;
            }
            p++;
        }
        n--;
    }
    list[*(s16*)((u8*)lbl_804CB5C0 + 0x90)] = 0;
    return list;
}

extern const char lbl_804CB5C4[4];

/* Attach a string to the current text command */
void gfxAppendText(const char* s) {
    GState* g = lbl_804CB5C0;
    int n = 1;
    u32 sz;
#if TARGET_PC
    u8* c = ((u8*)fe10_p32(*(u32*)(g->list + 4)));
#else
    u8* c = *(u8**)(g->list + 4);
#endif
    u8* d;
    if (s == 0) {
        s = lbl_804CB5C4;
    }
    while (*s++ != 0) {
        n++;
    }
    s -= n;
    sz = (n + 3) & 0xFC;
    if (sz > 0xCC) {
        sz = 0xCC;
    }
#if TARGET_PC
    d = ((u8*)fe10_p32(*(u32*)((u8*)g + 8)));
#else
    d = *(u8**)((u8*)g + 8);
#endif
#if TARGET_PC
    *(u32*)((u8*)g + 8) = fe10_c32((const void*)(d + sz));
#else
    *(u8**)((u8*)g + 8) = d + sz;
#endif
    while (*s != 0) {
        *d++ = *s++;
    }
    *d = 0;
    c[5] += sz;
    c[0x18] = c[0xC];
    c[0x19] = c[0xD];
    c[0x1A] = c[0xE];
    c[0x1B] = c[0xF];
}

void drawStateQuadFinish(int mode) {
    u8* c = CUR();
    if (mode != 0 && widescreenFlagGet() != 0) {
        switch (mode) {
        case 1: {
            f32 r = F(c, 0x20);
            f32 x = F(c, 0x10);
            f32 d = 0.5f * (r - x);
            x += d;
            F(c, 0x10) = x - 0.76381909847f * d;
            F(c, 0x20) = 0.76381909847f * d + x;
            break;
        }
        case 2: {
            f32 r = F(c, 0x20);
            f32 x = F(c, 0x10);
            F(c, 0x20) = 0.76381909847f * (r - x) + x;
            break;
        }
        case 3: {
            f32 r = F(c, 0x20);
            F(c, 0x10) = r - 0.76381909847f * (r - F(c, 0x10));
            break;
        }
        }
    }
    F(c, 0x30) = F(c, 0x20);
    F(c, 0x34) = F(c, 0x14);
    F(c, 0x40) = F(c, 0x10);
    F(c, 0x44) = F(c, 0x24);
    F(c, 0x38) = F(c, 0x28);
    F(c, 0x3C) = F(c, 0x1C);
    F(c, 0x48) = F(c, 0x18);
    F(c, 0x4C) = F(c, 0x2C);
}


void fn_80312654(f32 a, void* m, int axis);

static inline void xform(const f32* m, u8* c, int o) {
    f32 y = F(c, o + 4);
    f32 x = F(c, o);
    F(c, o) = m[3] + (m[0] * x + m[1] * y);
    F(c, o + 4) = m[7] + (m[4] * x + m[5] * y);
}

/* Rotate the current quad about a point */
void gfxRotateQuadAbout(f32 x, f32 y, f32 deg) {
    u8* c = CUR();
    f32 t[12];
    f32 m[12];
    fn_803128AC(-x, -y, 0.0f, t);
    fn_80312654(0.017453292f * deg, m, 0x5A);
    fn_80312378(m, t, m);
    fn_803128AC(x, y, 0.0f, t);
    fn_80312378(t, m, m);
    xform(m, c, 0x10);
    xform(m, c, 0x30);
    xform(m, c, 0x40);
    xform(m, c, 0x20);
}


void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 s) {
    f32 b[12];
    f32 a[12];
    if (1.0f == s) {
        fn_803128AC(x, y, z, a);
    } else {
        fn_8031292C(s, s, 1.0f, b);
        fn_803128AC(x, y, z, a);
        fn_80312378(a, b, a);
    }
    fn_80312344(a, lbl_804CB5C0->m60);
    lbl_804CB5C0->time = z;
    lbl_804CB5C0->flags &= ~0x800;
    lbl_804CB5C0->pad25[0] = 0;
}

void transformApply2D(f32 x, f32 y, f32 z, f32 cx, f32 cy, f32 sx, f32 sy, f32 deg) {
    f32 sm[12];
    f32 tm[12];
    f32 rm[12];
    f32 c2[12];
    f32 c1[12];
    f32 m[12];
    fn_803128AC(x, y, z, tm);
    fn_8031292C(sx, sy, 1.0f, sm);
    fn_80312654(0.017453292f * deg, rm, 0x5A);
    fn_803128AC(-cx, -cy, 0.0f, c1);
    fn_803128AC(cx, cy, 0.0f, c2);
    fn_80312378(sm, c1, m);
    fn_80312378(rm, m, m);
    fn_80312378(c2, m, m);
    fn_80312378(tm, m, m);
    fn_80312344(m, lbl_804CB5C0->m60);
    lbl_804CB5C0->time = z;
    lbl_804CB5C0->flags &= ~0x800;
    lbl_804CB5C0->pad25[0] = 0;
}

int wordsChecksum28(int* w);
u8* renderStateCacheFind(void);
void copyWords(void* a, void* b, int n);
void OSPanic(const char* file, int line, const char* msg, ...);

/* Append a command of the given type to the list */
void gfxDrawBegin(u32 type) {
    int size;
    u8* c;
    if (lbl_804CB5C0->mode == 2) {
        lbl_804CB5C0->v18 = wordsChecksum28((int*)&lbl_804CB5C0->flags);
        if (renderStateCacheFind() == 0) {
#if TARGET_PC
            u8* n = ((u8*)fe10_p32(*(u32*)((u8*)lbl_804CB5C0 + 8)));
#else
            u8* n = *(u8**)((u8*)lbl_804CB5C0 + 8);
#endif
#if TARGET_PC
            *(u32*)((u8*)lbl_804CB5C0 + 8) = fe10_c32((const void*)(n + 0x80));
#else
            *(u8**)((u8*)lbl_804CB5C0 + 8) = n + 0x80;
#endif
#if TARGET_PC
            *(u32*)(n) = fe10_c32((const void*)(lbl_804CB5C0->list));
#else
            *(u8**)n = lbl_804CB5C0->list;
#endif
            lbl_804CB5C0->list = n;
            *(int*)(n + 4) = 0;
            *(s16*)(n + 0xC) = -1;
            *(u32*)(n + 8) = lbl_804CB5C0->v18;
            copyWords(n + 0x10, &lbl_804CB5C0->flags, 0x70);
            (*(s16*)((u8*)lbl_804CB5C0 + 0x90))++;
        }
        lbl_804CB5C0->mode = 3;
    }
    switch (type) {
    case 1:
    case 4:
        size = 0x30;
        break;
    case 2:
        size = 0x50;
        break;
    case 3:
        size = 0x5C;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        size = 0x30;
        break;
    case 10:
        size = 0x38;
        break;
    case 11:
        size = 0x18;
        break;
    case 12:
        size = 0x18;
        break;
    default:
        OSPanic(lbl_80362570 + 1, 0x5D2, lbl_80362570 + 10);
        break;
    }
#if TARGET_PC
    c = ((u8*)fe10_p32(*(u32*)((u8*)lbl_804CB5C0 + 8)));
#else
    c = *(u8**)((u8*)lbl_804CB5C0 + 8);
#endif
#if TARGET_PC
    *(u32*)((u8*)lbl_804CB5C0 + 8) = fe10_c32((const void*)(c + size));
#else
    *(u8**)((u8*)lbl_804CB5C0 + 8) = c + size;
#endif
    c[4] = type;
    c[5] = size;
#if TARGET_PC
    c[6] = 0;   /* free byte: fe10_prim_over_hole */
    c[7] = fe10_panel_tag();
#endif
    F(c, 8) = 0.0f;
    *(int*)(c + 0xC) = -1;
#if TARGET_PC
    *(u32*)(c) = fe10_c32((const void*)(((u8*)fe10_p32(*(u32*)(lbl_804CB5C0->list + 4)))));
#else
    *(u8**)c = *(u8**)(lbl_804CB5C0->list + 4);
#endif
#if TARGET_PC
    *(u32*)(lbl_804CB5C0->list + 4) = fe10_c32((const void*)(c));
#else
    *(u8**)(lbl_804CB5C0->list + 4) = c;
#endif
    switch ((int)type) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        textDefaults();
        break;
    }
}

}
