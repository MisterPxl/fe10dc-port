#include "game/names.h"
/* objectFrameDraw: draws a layout window and, on wide screens, the side fences.
   Level: slots. Same instructions and registers; the two colour locals sit at
   r1+0x2c/0x28 here and at r1+0xc/0x8 in the original, and the two groups of
   four by-value colour temporaries are 8 bytes lower than in the original
   (one consistent mapping). symcheck --anon flags 3 of 55 blocks, all of
   them this: block 35 (the eight stb that fill the colours), blocks 36 and 43
   (the lwz/stw copies into the temporaries and the four addresses passed to
   gfxSetVertexColours). No value differs.
   Built with tools/equiv/mkself.py from fn_800D2560.cpp plus the old fragment
   in wip/fn_800D2560.cpp, FenceDraw written out in place. */
#include "game/rK_800CF8BC/types.h"
#if TARGET_PC
extern "C" int fe10_black_side_borders(void);   /* port/rvl-extra/mods.cpp */
#endif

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
    FE10_P32(void) tex;   /* 0x0C */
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
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void renderTextureLoadFromTable(void*, int, int, int);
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
void chapterNamePlayEnd(S2* p);

void chapterNamePlayStart(void* a);

char* movieFileNameForAspect(char* out, const char* in);

void moviePrimitiveCallback(Mov2* p, Color c, int a, int b, f32 f);

void rectMovieStart(Mov2* p);

void rectMovieDraw(Mov2* p, int a);

void rectMovieStop(Mov2* p);

void rectTextureLoad(PicPart* p);

void sheetSlotUnload(PicPart* p);

void rectPictureDraw(PicPart* p, int a);


#pragma use_lmw_stmw off

void rectPictureDrawGradient(PicPart* p, int a);


void rectDrawSolid(RectPart* p);
#pragma use_lmw_stmw on

void rectTextDraw(TextPart* p, int a);


static inline void OutSet(Out6* o, s16 a, s16 b, u8 d) {
    o->a = a;
    o->b = b;
    o->c = d;
}
void recordTableCollectKind0(ListPart* p);


void objectFrameChildrenDraw(Layout* l, f32 f);
void menuObjectSetup(WinProc* p, const char* name);



void objectFrameDraw(WinProc* p);
void scriptRectSetDepthFromEntry(WinProc* p, f32 f);

f32 scriptRectGetDepthFromEntry(WinProc* p);

void menuObjectFenceRelease(WinProc* p);

void rectAnchorFromAlign(WinProc* p, int a);

void rectInstFaderUpdate(FadeProc* p);

void rectFadeProcSpawnIn(WinProc* w, int d);

void rectFadeProcSpawnOut(WinProc* w, int d);

void rectFadeOut(WinProc* w, int d);

u8 rectPortraitBrightness(WinProc* p);

void rectFloatSet(WinProc* p, u8 k, f32 f);

f32 rectFloatGet(WinProc* p, u8 k);

void rectFloatEaseUpdate(TweenProc* p);

void rectFloatEaseEnd(TweenProc* p);

void rectFloatEaseStart(WinProc* w, int k, int type, f32 from, f32 to, f32 dur);

void objectPhaseStepAndDraw(WinProc* p);

void menuObjectEnd(WinProc* p);

WinProc* menuObjectSpawn(const char* name, void* parent);


#if TARGET_PC
struct LayoutH {
    FE10_P32(char) name;
};
#else
struct LayoutH {
    char* name;
};
#endif
void rectNodeNameMatch(WinProc* p);


static inline WinProc* WinFind(char* s) {
    if (s[0] == 'T' && s[1] == 'B' && s[2] == 'G' && s[3] == 0) {
        return talkBackgroundGet();
    }
    lbl_804CB71C = 0;
    lbl_804CB718 = s;
    nodeTableForEachWithDescriptor(lbl_80383E1C, rectNodeNameMatch);
    return lbl_804CB71C;
}
WinProc* rectNodeFindByName(char* s);

void rectNodeUnlinkNamed(char* s);

void scriptRectPreLoad(const char* name);

void menuObjectKindInit(PartH* p, int t);

void menuObjectCheckBusy(WinProc* p);

u8 menuObjectsAnyBusy();

}

/* ---- from build/tmp/r21small/rK/frag363C.cpp ---- */
extern "C" {
void objectFrameDraw(WinProc* p) {
    f32 z = p->z + p->l->z;
    gfxStateBegin();
    transformApply2D(p->x, p->y, z, p->w, p->h, p->sx, p->sy, p->rot);
    switch (p->l->bF & 7) {
    case 1:
        drawStateWidescreenSqueeze(1);
        break;
    case 2:
        drawStateWidescreenSqueeze(2);
        break;
    case 4:
        drawStateWidescreenSqueeze(3);
        break;
    case 3:
        break;
    }
    gfxSetAlphaScale(p->alpha);
    gfxSetRgbScale(p->b65);
    gfxStateEnd();
    objectFrameChildrenDraw(p->l, p->cur);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
    if (p->fence) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 20.0f, 1.0f);
        gfxSetAlphaScale(p->alpha);
        gfxStateLoadSheetTexture(p->fence, 0, 0x11);
        gfxStateEnd();
#if TARGET_PC
        if (fe10_black_side_borders()) {
            /* the option "Black side borders" (docs/port/WIDESCREEN.md): the panel's texture times black,
               without the part that fades into the picture: the whole 4:3 picture stays visible */
            Color k = {0x00, 0x00, 0x00, 0xFF};
            gfxDrawBegin(3);
            gfxSetQuadRect(0.0f, 0.0f, 72.0f, 448.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 72.0f, 448.0f);
            drawStateQuadFinish(0);
            gfxSetVertexColours(k, k, k, k);
            gfxDrawEnd();
            gfxDrawBegin(3);
            gfxSetQuadRect(536.0f, 0.0f, 72.0f, 448.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 72.0f, 448.0f);
            drawStateQuadFinish(0);
            gfxSetVertexColours(k, k, k, k);
            gfxDrawEnd();
        } else
#endif
        {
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
        gfxStateBegin();
        gfxSetAlphaScale(0xFF);
        gfxSetRgbScale(0x80);
        gfxStateEnd();
    }
}
}
