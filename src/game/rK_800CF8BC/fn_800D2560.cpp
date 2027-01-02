#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rK_800CF8BC/types.h"

#pragma use_lmw_stmw on

extern char lbl_80366474[];
extern char lbl_803E8E78[];
extern u8 lbl_80383CF0[];
extern u32 lbl_804CB700;
extern u8 lbl_803664C4[];
extern u8 lbl_80383D68[];
extern u8 lbl_80383DD4[];
extern u8 lbl_80383E1C[];
extern u8 lbl_80383EBC[];
extern u8 lbl_80386B50[];
extern u8 lbl_80383E94[];
extern u8 lbl_80383E80[];
extern u8 lbl_80383E6C[];
extern u8 lbl_80383EA8[];
extern u8 lbl_80383E58[];


struct Color {
    u8 r, g, b, a;
};

#if TARGET_PC
struct S2 {
    u8 proc[0x30];
    FE10_P32(void) o30;
    FE10_P32(void) o34;
};
#else
struct S2 {
    u8 proc[0x30];
    void* o30;
    void* o34;
};
#endif

#if TARGET_PC
struct Mov2 {
    u8 pad0[2];
    s16 z;
    u8 pad4[4];
    FE10_P32(char) name;
    s16 xC;
    s16 xE;
    u32 fl;
    FE10_P32(void) buf;
    int o18;
    int o1C;
};
#else
struct Mov2 {
    u8 pad0[2];
    s16 z;
    u8 pad4[4];
    char* name;
    s16 xC;
    s16 xE;
    u32 fl;
    void* buf;
    int o18;
    int o1C;
};
#endif

/* Window part, base of the layout parts. vptr at +4. */
#if TARGET_PC
struct PartB {   /* window layout parts are file data: big-endian fields */
    u8 type;
    u8 pad1;
    FE10_BES16 z;
};
#else
struct PartB {
    u8 type;
    u8 pad1;
    s16 z;
};
#endif
#if TARGET_PC
class Part : public PartB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    void v0C(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C, a0); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
};
#else
class Part : public PartB {
public:
    virtual void v08(int);
    virtual void v0C(int);
    virtual void v10();
};
#endif

#if TARGET_PC
class PicPart : public Part {
public:
    FE10_BP32(char) path;  /* 0x08 */
    FE10_P32(void) tex;   /* 0x0C: runtime handle slot (tplLoadAndBindFlags stores native) */
    u8 fl;       /* 0x10 */
    u8 b11;      /* 0x11 */
    u8 b12;      /* 0x12 */
    u8 b13;      /* 0x13 */
    FE10_BES16 x0;      /* 0x14 */
    FE10_BES16 y0;      /* 0x16 */
    FE10_BES16 x1;      /* 0x18 */
    FE10_BES16 y1;      /* 0x1A */
    FE10_BE16 u0;      /* 0x1C */
    FE10_BE16 v0;      /* 0x1E */
    FE10_BE16 u1;      /* 0x20 */
    FE10_BE16 v1;      /* 0x22 */
    Color c[4];  /* 0x24 */
};
#else
class PicPart : public Part {
public:
    char* path;  /* 0x08 */
    void* tex;   /* 0x0C */
    u8 fl;       /* 0x10 */
    u8 b11;      /* 0x11 */
    u8 b12;      /* 0x12 */
    u8 b13;      /* 0x13 */
    s16 x0;      /* 0x14 */
    s16 y0;      /* 0x16 */
    s16 x1;      /* 0x18 */
    s16 y1;      /* 0x1A */
    u16 u0;      /* 0x1C */
    u16 v0;      /* 0x1E */
    u16 u1;      /* 0x20 */
    u16 v1;      /* 0x22 */
    Color c[4];  /* 0x24 */
};
#endif

#if TARGET_PC
struct RectPart {
    u8 type;
    u8 pad1;
    FE10_BES16 z;
    FE10_P32(void) vt;
    FE10_BES16 x0, y0, x1, y1; /* 0x08 */
    Color c[4];         /* 0x10 */
};
#else
struct RectPart {
    u8 type;
    u8 pad1;
    s16 z;
    void* vt;
    s16 x0, y0, x1, y1; /* 0x08 */
    Color c[4];         /* 0x10 */
};
#endif

#if TARGET_PC
struct TextPart {
    u8 type;
    u8 pad1;
    FE10_BES16 z;
    FE10_P32(void) vt;
    FE10_BP32(char) msg;  /* 0x08 */
    FE10_BES16 x;      /* 0x0C */
    FE10_BES16 y;      /* 0x0E */
    u8 b10;
    u8 b11;
    u8 color;   /* 0x12 */
    u8 pad13;
    s8 align;   /* 0x14 */
};
#else
struct TextPart {
    u8 type;
    u8 pad1;
    s16 z;
    void* vt;
    char* msg;  /* 0x08 */
    s16 x;      /* 0x0C */
    s16 y;      /* 0x0E */
    u8 b10;
    u8 b11;
    u8 color;   /* 0x12 */
    u8 pad13;
    s8 align;   /* 0x14 */
};
#endif

#if TARGET_PC
struct ListEntry {
    FE10_BES16 a;
    FE10_BES16 b;
    u8 c;
    u8 pad5;
    u8 d;
    u8 pad7;
};
struct ListPart {
    u8 pad[8];
    FE10_BES16 n;   /* 0x08 */
    ListEntry e[1];
};
#else
struct ListEntry {
    s16 a;
    s16 b;
    u8 c;
    u8 pad5;
    u8 d;
    u8 pad7;
};
struct ListPart {
    u8 pad[8];
    s16 n;   /* 0x08 */
    ListEntry e[1];
};
#endif
struct Out6 {
    s16 a, b, c;
};
extern Out6 lbl_803E50F0[];

#if TARGET_PC
struct Layout {
    u8 pad0[4];
    u8 n;      /* 0x04 */
    u8 mode;   /* 0x05 */
    FE10_BE16 z;     /* 0x06 */
    FE10_BEF32 rate;  /* 0x08 */
    u8 bC;
    u8 bD;
    u8 bE;
    u8 bF;
    u8 pad10[4];
    FE10_BP32(Part) parts[1]; /* 0x14: window file data (big-endian, relocated) */
};
#else
struct Layout {
    u8 pad0[4];
    u8 n;      /* 0x04 */
    u8 mode;   /* 0x05 */
    u16 z;     /* 0x06 */
    f32 rate;  /* 0x08 */
    u8 bC;
    u8 bD;
    u8 bE;
    u8 bF;
    u8 pad10[4];
    Part* parts[1]; /* 0x14 */
};
#endif

#if TARGET_PC
struct WinProc {
    u8 proc[0x28];
    s16 sleep;
    u8 pad2A[6];
    FE10_P32(Layout) l;   /* 0x30 */
    f32 frames;  /* 0x34 */
    f32 rate;    /* 0x38 */
    f32 cur;     /* 0x3C */
    f32 x;       /* 0x40 */
    f32 y;       /* 0x44 */
    f32 z;       /* 0x48 */
    f32 w;       /* 0x4C */
    f32 h;       /* 0x50 */
    f32 sx;      /* 0x54 */
    f32 sy;      /* 0x58 */
    f32 rot;     FE10_P32(void) fence; /* 0x60 */
    u8 alpha;    /* 0x64 */
    u8 b65;      /* 0x65 */
};
#else
struct WinProc {
    u8 proc[0x28];
    s16 sleep;
    u8 pad2A[6];
    Layout* l;   /* 0x30 */
    f32 frames;  /* 0x34 */
    f32 rate;    /* 0x38 */
    f32 cur;     /* 0x3C */
    f32 x;       /* 0x40 */
    f32 y;       /* 0x44 */
    f32 z;       /* 0x48 */
    f32 w;       /* 0x4C */
    f32 h;       /* 0x50 */
    f32 sx;      /* 0x54 */
    f32 sy;      /* 0x58 */
    f32 rot;     /* 0x5C */
    void* fence; /* 0x60 */
    u8 alpha;    /* 0x64 */
    u8 b65;      /* 0x65 */
};
#endif

#if TARGET_PC
struct FadeProc {
    u8 proc[0x30];
    FE10_P32(WinProc) win;
    int t;
    int d;
    int from;
    int to;
};
#else
struct FadeProc {
    u8 proc[0x30];
    WinProc* win;
    int t;
    int d;
    int from;
    int to;
};
#endif

#if TARGET_PC
struct TweenProc {
    u8 proc[0x18];
    FE10_P32(WinProc) parent;
    u8 pad1C[0x14];
    FE10_P32(WinProc) win; /* 0x30 */
    u8 k;         /* 0x34 */
    u8 type;      /* 0x35 */
    u8 pad36[2];
    f32 t;        /* 0x38 */
    f32 dur;      /* 0x3C */
    f32 from;     /* 0x40 */
    f32 to;       /* 0x44 */
};
#else
struct TweenProc {
    u8 proc[0x18];
    WinProc* parent;
    u8 pad1C[0x14];
    WinProc* win; /* 0x30 */
    u8 k;         /* 0x34 */
    u8 type;      /* 0x35 */
    u8 pad36[2];
    f32 t;        /* 0x38 */
    f32 dur;      /* 0x3C */
    f32 from;     /* 0x40 */
    f32 to;       /* 0x44 */
};
#endif

#if TARGET_PC
struct PartH {
    u8 type;
    u8 size;
    u8 pad[2];
    FE10_P32(void) vt;
};
#else
struct PartH {
    u8 type;
    u8 size;
    u8 pad[2];
    void* vt;
};
#endif
extern char* lbl_804CB718;
extern WinProc* lbl_804CB71C;
extern u8 lbl_804CB720;
extern "C" {
int widescreenFlagGet();
int fn_80291188(const char*, const char*);
#if TARGET_PC
FE10_PROTO ptr32<WinProc> talkBackgroundGet(void);
#else
WinProc* talkBackgroundGet();
#endif
void nodeTableForEachWithDescriptor(u8*, void*);
void nodeTableDestroyByScript(u8*);
void nodeDestroy(void*);
void filePreloadByName(char*, int);
void tplRelease(void*);
void* nodeTableFindByName(const char*);
void* procCreate(u8*, void*);
char* strcpy(char*, const char*);
char* fn_80291314(const char*, int);
int fn_80290DDC(char*, const char*, ...);
void* displayRenderModeGet();
void moviePlayerDrawFrame(void*, int, int, int, Color, int, int);
void moviePlayerDrawDoneCallback();
int soundOutputModeGetLocked();
int moviePlayerOpenFile(char*, int, int);
void moviePlayerGetVideoInfo(void*);
int moviePlayerGetBufferSize();
void* heapAllocAlignedTail(int, int);
void moviePlayerSetBuffer(void* buf);
int moviePlayerStartTransfer(int, int, int);
int moviePlayerGetState();
void moviePlayerPlay();
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void*, int);
void gfxDrawBegin(int);
void gfxSetQuadDepth(f32);
void gfxSetAlpha(u8);
#if TARGET_PC
void drawStateCallbackSetAlt(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSetAlt(void*, void*);
#endif
void gfxDrawEnd();
void moviePlayerStop();
void moviePlayerCloseFile();
void heapFreeAligned(void*);
void tplLoadAndBindFlags(void*, void*, int);
int tplEntryHasPalette(void*, int);
#if TARGET_PC
FE10_PROTO void renderTextureLoadFromTable(void*, p32arg, int, int);
#else
void renderTextureLoadFromTable(void*, int, int, int);
#endif
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, int, int);
#endif
void gfxSetQuadCorners(f32, f32, f32, f32);
void gfxSetQuadUv(f32, f32, f32, f32);
void drawStateQuadFinish(int);
void gfxSetVertexColours(Color, Color, Color, Color);
const char* messageTextResolve(const char*);
int textWidthEscaped(const char*, int, f32);
void gfxSetQuadPos(f32, f32);
Color* textColourGet(int);
void gfxSetColourPacked(Color);
void gfxTextSetOffsetX(int, f32);
void gfxTextSetOffsetY(int, f32);
void gfxAppendText(const char*);
void* residentDataFindByName(const char*);
void procS2DSpawn(WinProc*, u8*);
void orbitEmitterCreate(WinProc*);
void fxSandStrongCreate(WinProc*, f32);
void procSandSpawn(WinProc*, f32);
void transformApply2D(f32, f32, f32, f32, f32, f32, f32, f32);
void drawStateWidescreenSqueeze(int);
void gfxSetAlphaScale(int);
void gfxSetRgbScale(int);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetQuadUvRect(f32, f32, f32, f32);
void gfxQuadFlipU();
f32 easeValue(int, f32, f32, f32, f32);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
void moviePrimitiveCallback(Mov2*, Color, int, int, f32);
void menuObjectKindInit(PartH*, int);
void objectFrameChildrenDraw(Layout*, f32);

void chapterNamePlayEnd(S2* p) {
    if (p->o34) {
        tplRelease(&p->o34);
    }
}

void chapterNamePlayStart(void* a) {
    void* p = nodeTableFindByName(lbl_80366474 + 0xC);
    if (p) {
        S2* q = (S2*)procCreate(lbl_80383CF0, p);
        q->o30 = a;
        q->o34 = 0;
    }
}

char* movieFileNameForAspect(char* out, const char* in) {
    if (widescreenFlagGet() == 0) {
        char* d;
        strcpy(lbl_803E8E78, in);
        d = fn_80291314(lbl_803E8E78, '.');
        if (d == 0) {
            strcpy(out, in);
        } else {
            *d = 0;
            fn_80290DDC(out, lbl_80366474 + 0x2C, lbl_803E8E78, d + 1);
        }
    } else {
        strcpy(out, in);
    }
    return out;
}

void moviePrimitiveCallback(Mov2* p, Color c, int a, int b, f32 f) {
    void* v = displayRenderModeGet();
    c.r = (c.r * b) >> 7;
    c.g = (c.g * b) >> 7;
    c.b = (c.b * b) >> 7;
    c.a = (c.a * (a + 1)) >> 8;
    moviePlayerDrawFrame(v, p->xC, p->xE, f, c, p->o18, p->o1C);
    moviePlayerDrawDoneCallback();
}

void rectMovieStart(Mov2* p) {
    moviePlayerOpenFile(p->name, p->fl & 1, soundOutputModeGetLocked() == 3);
    moviePlayerGetVideoInfo(&p->o18);
    p->buf = heapAllocAlignedTail(moviePlayerGetBufferSize(), 0x40);
    moviePlayerSetBuffer(p->buf);
    moviePlayerStartTransfer(0, (p->fl >> 1) & 1, 0);
}

void rectMovieDraw(Mov2* p, int a) {
    switch (moviePlayerGetState()) {
    case 1:
        moviePlayerPlay();
        break;
    case 5:
        break;
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x410);
    gfxStateEnd();
    gfxDrawBegin(0xC);
    gfxSetQuadDepth(p->z);
    gfxSetAlpha(a);
    drawStateCallbackSetAlt(moviePrimitiveCallback, p);
    gfxDrawEnd();
}

void rectMovieStop(Mov2* p) {
    moviePlayerStop();
    moviePlayerCloseFile();
    if (p->buf) {
        heapFreeAligned(p->buf);
        p->buf = 0;
    }
}

void rectTextureLoad(PicPart* p) {
    if (!(p->fl & 0x80)) {
        int f = 0;
        if (p->fl & 1) {
            f |= 0x20;
        }
        if (p->fl & 4) {
            f |= 0x80;
        }
        if (p->fl & 8) {
            f |= 0x1000;
        }
        if (p->fl & 0x10) {
            f |= 0x2000;
        }
        tplLoadAndBindFlags(&p->tex, p->path, f);
        if (tplEntryHasPalette(p->tex, p->b12)) {
            p->fl |= 2;
            p->b11 = 0;
        }
        p->fl |= 0x80;
    }
}

void sheetSlotUnload(PicPart* p) {
    if (p->fl & 0x80) {
        tplRelease(&p->tex);
        p->fl &= 0x7F;
    }
}

void rectPictureDraw(PicPart* p, int a) {
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_PICTURE);
#endif
    int f;
    if (!(p->fl & 0x80)) {
        p->v08(0);
    }
    f = 0x10;
    if (a >= 0x100) {
        f = 0x20;
        a -= 0x100;
    }
    if (a != 0) {
        s16 dx, dy;
        gfxStateBegin();
        if (p->fl & 2) {
            renderTextureLoadFromTable(p->tex, p->b12, p->b11, f | 1);
        } else {
            gfxStateLoadSheetTexture(p->tex, p->b12, f | 1);
        }
        gfxStateEnd();
        dx = p->u1 - p->u0;
        if (dx < 0) {
            dx = -dx;
        }
        dy = p->v1 - p->v0;
        if (dy < 0) {
            dy = -dy;
        }
        if (p->x1 == p->x0) {
            p->x1 = p->x0 + dx;
        }
        if (p->y1 == p->y0) {
            p->y1 = p->y0 + dy;
        }
        {
            u8 al = a;
            if (al == 0xFF) {
                al = p->b13;
            }
            gfxDrawBegin(1);
            gfxSetQuadDepth(p->z);
            gfxSetQuadCorners(p->x0, p->y0, p->x1, p->y1);
            gfxSetQuadUv(p->u0, p->v0, p->u1, p->v1);
            gfxSetAlpha(al);
            gfxDrawEnd();
        }
    }
#if TARGET_PC
    fe10_menu_end();
#endif
}

#pragma use_lmw_stmw off
void rectPictureDrawGradient(PicPart* p, int a) {
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_PICTURE);
#endif
    gfxStateBegin();
    if (p->fl & 2) {
        renderTextureLoadFromTable(p->tex, p->b12, p->b11, 0x11);
    } else {
        gfxStateLoadSheetTexture(p->tex, p->b12, 0x11);
    }
    gfxStateEnd();
    if (p->x1 == p->x0) {
        p->x1 = p->x0 + p->u1 - p->u0;
    }
    if (p->y1 == p->y0) {
        p->y1 = p->y0 + p->v1 - p->v0;
    }
    {
        u8 al = a;
        Color c0, c1, c2, c3;
        if (al == 0xFF) {
            al = p->b13;
        }
        c0.r = p->c[0].r;
        c0.g = p->c[0].g;
        c0.b = p->c[0].b;
        c0.a = (al * p->c[0].a) >> 8;
        c1.r = p->c[1].r;
        c1.g = p->c[1].g;
        c1.b = p->c[1].b;
        c1.a = (al * p->c[1].a) >> 8;
        c2.r = p->c[2].r;
        c2.g = p->c[2].g;
        c2.b = p->c[2].b;
        c2.a = (al * p->c[2].a) >> 8;
        c3.r = p->c[3].r;
        c3.g = p->c[3].g;
        c3.b = p->c[3].b;
        c3.a = (al * p->c[3].a) >> 8;
        gfxDrawBegin(3);
        gfxSetQuadDepth(p->z);
        gfxSetQuadCorners(p->x0, p->y0, p->x1, p->y1);
        gfxSetQuadUv(p->u0, p->v0, p->u1, p->v1);
        drawStateQuadFinish(0);
        gfxSetVertexColours(c0, c1, c2, c3);
        gfxDrawEnd();
    }
#if TARGET_PC
    fe10_menu_end();
#endif
}

void rectDrawSolid(RectPart* p);
#pragma use_lmw_stmw on

void rectTextDraw(TextPart* p, int a) {
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_TEXT);
#endif
    f32 x = 0.0f;
    const char* s = messageTextResolve(p->msg);
    switch (p->align) {
    case -1:
        x = p->x;
        break;
    case 0:
        x = p->x - textWidthEscaped(s, -1, 1.0f) / 2;
        break;
    case 1:
        x = p->x - textWidthEscaped(s, -1, 1.0f);
        break;
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(x, p->y);
    gfxSetQuadDepth(p->z);
    gfxSetColourPacked(*textColourGet(p->color));
    gfxSetAlpha(a);
    gfxTextSetOffsetX(p->b10, 2.0f);
    gfxTextSetOffsetY(p->b11, 1.0f);
    gfxAppendText(s);
    gfxDrawEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}

static inline void OutSet(Out6* o, s16 a, s16 b, u8 d) {
    o->a = a;
    o->b = b;
    o->c = d;
}

void recordTableCollectKind0(ListPart* p) {
    int n = 0;
    int i;
    for (i = 0; i < p->n; i++) {
        switch (p->e[i].c) {
        case 0:
            OutSet(&lbl_803E50F0[(s8)n++], p->e[i].a, p->e[i].b, p->e[i].d);
            break;
        }
    }
}

void objectFrameChildrenDraw(Layout* l, f32 f);

void menuObjectSetup(WinProc* p, const char* name) {
    Layout* l;
    int i;
    Layout* q;
    p->z = 0.0f;
    p->y = 0.0f;
    p->x = 0.0f;
    p->h = 0.0f;
    p->w = 0.0f;
    p->sy = 1.0f;
    p->sx = 1.0f;
    p->rot = 0.0f;
    p->alpha = 0xFF;
    p->b65 = 0x80;
    p->fence = 0;
    l = (Layout*)residentDataFindByName(name);
    p->l = l;
    q = l;
    for (i = 0; i < l->n; i++) {
        menuObjectKindInit((PartH*)q->parts[0], q->parts[0]->type);
        if (q->parts[0]->type == 2) {
#if TARGET_PC
            fe10_st16((u8*)q->parts[0] + 0x24, l->z); /* file data: big-endian */
#else
            *(s16*)((u8*)q->parts[0] + 0x24) = l->z;
#endif
        }
        q->parts[0]->v08(l->bF);
        q = (Layout*)((u8*)q + 4);
    }
    switch (p->l->bE) {
    case 1:
        procS2DSpawn(p, &p->alpha);
        break;
    case 2:
        orbitEmitterCreate(p);
        break;
    case 3:
        fxSandStrongCreate(p, -1.0f);
        break;
    case 4:
        procSandSpawn(p, -1.0f);
        break;
    }
    p->h = 0.0f;
    p->w = 0.0f;
    {
        PicPart* pic = (PicPart*)p->l->parts[0];
        switch (pic->type) {
        case 1:
            p->w = pic->u1 - pic->u0;
            p->h = pic->v1 - pic->v0;
            break;
        }
    }
    p->w *= 0.5f;
    p->h *= 0.5f;
    if (p->l->bC != 0 && p->l->bC != 0xFF) {
        p->b65 = (p->l->bC >> 1) + 1;
    }
    p->cur = 0.0f;
    if (p->l->n == 1 || p->l->rate == 0.0f) {
        p->frames = 1.0f;
        p->rate = 0.0f;
    } else {
        p->frames = p->l->n;
        p->rate = p->frames / (60.0f * p->l->rate);
    }
    if (widescreenFlagGet() && (p->l->bF & 0x80)) {
        tplLoadAndBindFlags(&p->fence, lbl_803664C4, 0x80);
    }
}

static inline void FenceDraw() {
    Color c0 = {0xFF, 0xFF, 0xFF, 0xFF};
    Color c1 = {0xFF, 0xFF, 0xFF, 0x00};
            gfxDrawBegin(1);
            gfxSetQuadRect(0.0f, 0.0f, 72.0f, 448.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 72.0f, 448.0f);
            gfxDrawEnd();
            gfxDrawBegin(3);
            gfxSetQuadRect(72.0f, 0.0f, 20.0f, 448.0f);
            gfxSetQuadUvRect(72.0f, 0.0f, 20.0f, 448.0f);
            drawStateQuadFinish(0);
            gfxSetVertexColours(c0, c1, c0, c1);
            gfxDrawEnd();
            gfxDrawBegin(3);
            gfxSetQuadRect(516.0f, 0.0f, 20.0f, 448.0f);
            gfxSetQuadUvRect(72.0f, 0.0f, 20.0f, 448.0f);
            gfxQuadFlipU();
            drawStateQuadFinish(0);
            gfxSetVertexColours(c1, c0, c1, c0);
            gfxDrawEnd();
            gfxDrawBegin(1);
            gfxSetQuadRect(536.0f, 0.0f, 72.0f, 448.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 72.0f, 448.0f);
            gfxQuadFlipU();
            gfxDrawEnd();
}

void objectFrameDraw(WinProc* p);
void scriptRectSetDepthFromEntry(WinProc* p, f32 f) { p->z = f - (f32)p->l->z; }
f32 scriptRectGetDepthFromEntry(WinProc* p) { return p->z + (f32)p->l->z; }

void menuObjectFenceRelease(WinProc* p) {
    if (p->fence) {
        tplRelease(&p->fence);
        p->fence = 0;
    }
}

void rectAnchorFromAlign(WinProc* p, int a) {
    f32 h = 0.0f;
    f32 w = h;
    PicPart* pic = (PicPart*)p->l->parts[0];
    switch (pic->type) {
    case 1:
        w = pic->u1 - pic->u0;
        h = pic->v1 - pic->v0;
        break;
    }
    w = 608.0f - w;
    h = 448.0f - h;
    {
        f32 cx = w / 2.0f;
        f32 cy = h / 2.0f;
        switch (a) {
        case 1:
            p->y = h;
            p->x = 0.0f;
            break;
        case 2:
            p->x = cx;
            p->y = h;
            break;
        case 3:
            p->x = w;
            p->y = h;
            break;
        case 4:
            p->y = cy;
            p->x = 0.0f;
            break;
        case 5:
            p->x = cx;
            p->y = cy;
            break;
        case 6:
            p->x = w;
            p->y = cy;
            break;
        case 7:
            p->x = 0.0f;
            p->y = 0.0f;
            break;
        case 8:
            p->x = cx;
            p->y = 0.0f;
            break;
        case 9:
            p->x = w;
            p->y = 0.0f;
            break;
        }
    }
}

void rectInstFaderUpdate(FadeProc* p) {
    WinProc* w = p->win;
    p->t++;
    w->alpha = easeValue(0, p->from, p->to, p->t, p->d);
    if (p->t >= p->d) {
        nodeUnblock(p);
    }
}

void rectFadeProcSpawnIn(WinProc* w, int d) {
    FadeProc* p = (FadeProc*)procCreate(lbl_80383D68, w);
    p->win = w;
    p->t = 0;
    p->d = d;
    p->from = 0;
    p->to = 0xFF;
    w->alpha = 0;
}

void rectFadeProcSpawnOut(WinProc* w, int d) {
    FadeProc* p = (FadeProc*)procCreate(lbl_80383D68, w);
    p->win = w;
    p->t = 0;
    p->d = d;
    p->from = w->alpha;
    p->to = 0;
}

void rectFadeOut(WinProc* w, int d) {
    FadeProc* p = (FadeProc*)procCreate(lbl_80383D68, w);
    p->win = w;
    p->t = 0;
    p->d = d;
    p->from = w->alpha;
    p->to = 0;
    w->sleep = d;
}

u8 rectPortraitBrightness(WinProc* p) { return p->l->bD; }

void rectFloatSet(WinProc* p, u8 k, f32 f) {
    if (123456792.0f != f) {
        switch (k) {
        case 0: p->x = f; break;
        case 1: p->y = f; break;
        case 2: p->z = f; break;
        case 3: p->w = f; break;
        case 4: p->h = f; break;
        case 5: p->sx = f; break;
        case 6: p->sy = f; break;
        case 7: p->sx = f; p->sy = f; break;
        case 8: p->rot = f; break;
        case 9: p->alpha = (int)f; break;
        case 10: p->b65 = (int)f; break;
        }
    }
}

f32 rectFloatGet(WinProc* p, u8 k) {
    switch (k) {
    case 0: return p->x;
    case 1: return p->y;
    case 2: return p->z;
    case 3: return p->w;
    case 4: return p->h;
    case 5: case 7: return p->sx;
    case 6: return p->sy;
    case 8: return p->rot;
    case 9: return p->alpha;
    case 10: return p->b65;
    }
    return 0.0f;
}

void rectFloatEaseUpdate(TweenProc* p) {
    p->t += 16.666666f;
    if (p->t >= p->dur) {
        p->t = p->dur;
        nodeUnblock(p);
    }
    rectFloatSet(p->win, p->k, easeValue(p->type, p->from, p->to, p->t, p->dur));
}

void rectFloatEaseEnd(TweenProc* p) { rectFloatSet(p->win, p->k, p->to); }

void rectFloatEaseStart(WinProc* w, int k, int type, f32 from, f32 to, f32 dur) {
    if ((lbl_804CB700 & 3) != 0 || dur == 0.0f) {
        rectFloatSet(w, k, to);
    } else if (from == to) {
        rectFloatSet(w, k, from);
    } else {
        TweenProc* q = (TweenProc*)procCreate(lbl_80383DD4, w);
        q->win = q->parent;
        q->k = k;
        q->type = type;
        if (123456792.0f == from) {
            q->from = rectFloatGet(q->win, k);
        } else {
            q->from = from;
        }
        q->to = to;
        q->dur = (int)dur;
        q->t = 0.0f;
        rectFloatSet(w, k, from);
    }
}

void objectPhaseStepAndDraw(WinProc* p) {
    p->cur += p->rate;
    if (p->cur >= p->frames) {
        p->cur -= p->frames;
    }
    objectFrameDraw(p);
}

void menuObjectEnd(WinProc* p) {
    int i;
    Layout* q;
    Layout* l = p->l;
    if (l) {
        q = l;
        i = 0;
        for (; i < l->n; i++) {
            q->parts[0]->v10();
            q = (Layout*)((u8*)q + 4);
        }
        if (p->fence) {
            tplRelease(&p->fence);
        }
    }
}

WinProc* menuObjectSpawn(const char* name, void* parent) {
    WinProc* p = (WinProc*)procCreate(lbl_80383E1C, parent ? parent : (void*)3);
    menuObjectSetup(p, name);
    return p;
}

#if TARGET_PC
struct LayoutH {
    FE10_P32(char) name;
};
#else
struct LayoutH {
    char* name;
};
#endif

void rectNodeNameMatch(WinProc* p) {
#if TARGET_PC   /* layout name: big-endian relocated pointer at +0 of the file data */
    if (fn_80291188((char*)*(bptr32<char>*)(void*)p->l, lbl_804CB718) == 0) {
#else
    if (fn_80291188(*(char**)p->l, lbl_804CB718) == 0) {
#endif
        lbl_804CB71C = p;
    }
}

static inline WinProc* WinFind(char* s) {
    if (s[0] == 'T' && s[1] == 'B' && s[2] == 'G' && s[3] == 0) {
        return talkBackgroundGet();
    }
    lbl_804CB71C = 0;
    lbl_804CB718 = s;
    nodeTableForEachWithDescriptor(lbl_80383E1C, rectNodeNameMatch);
    return lbl_804CB71C;
}

WinProc* rectNodeFindByName(char* s) { return WinFind(s); }

void rectNodeUnlinkNamed(char* s) {
    if (s == 0) {
        nodeTableDestroyByScript(lbl_80383E1C);
    } else {
        WinProc* p = WinFind(s);
        if (p) {
            nodeDestroy(p);
        }
    }
}

void scriptRectPreLoad(const char* name) {
    int i;
    Layout* q;
    Layout* l = (Layout*)residentDataFindByName(name);
    i = 0;
    q = l;
    for (; i < l->n; i++) {
        PicPart* p = (PicPart*)q->parts[0];
        switch (p->type) {
        case 1:
            filePreloadByName(p->path, 0);
            break;
        }
        q = (Layout*)((u8*)q + 4);
    }
}


void menuObjectKindInit(PartH* p, int t) {
    switch (t) {
    case 1:
        if (p) {
            p->vt = lbl_80383EBC;
        }
        p->type = t;
        p->size = 0x24;
        return;
    case 2:
        if (p) {
            p->vt = lbl_80386B50;
        }
        p->type = t;
        p->size = 0x30;
        return;
    case 3:
        if (p) {
            p->vt = lbl_80383E94;
        }
        p->type = t;
        p->size = 0x18;
        return;
    case 4:
        if (p) {
            p->vt = lbl_80383E80;
        }
        p->type = t;
        p->size = 0x14;
        return;
    case 5:
        if (p) {
            p->vt = lbl_80383E6C;
        }
        p->type = t;
        p->size = 0x20;
        return;
    case 6:
        if (p) {
            p->vt = lbl_80383EA8;
        }
        p->type = t;
        p->size = 0x34;
        return;
    case 7:
        if (p) {
            p->vt = lbl_80383E58;
        }
        p->type = t;
        p->size = 0x24;
        return;
    }
}

void menuObjectCheckBusy(WinProc* p) {
    if (p->fence) {
        lbl_804CB720 = 1;
    }
}

u8 menuObjectsAnyBusy() {
    lbl_804CB720 = 0;
    nodeTableForEachWithDescriptor(lbl_80383E1C, menuObjectCheckBusy);
    return lbl_804CB720;
}
}
