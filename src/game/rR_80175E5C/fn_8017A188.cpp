#include "game/names.h"
/* Letterbox subtitle panel: gradient bars and centred text. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
#include "game/rR_80175E5C/strpool.h"
#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif

struct C4 { u8 r, g, b, a; };

/* Small-string layout: top bit of the first byte means heap. */
#if TARGET_PC   /* MSL string header in the Wii layout (fe10/msl_str.h): word 0 big-endian, 32-bit data pointer */
struct Str {
    union {
        be32 w;
        struct { u8 l; char d[11]; } s;
        struct { be32 cap; u32 len; FE10_P32(char) ptr; } h;
    };
};
#else
struct Str {
    union {
        u32 w;
        struct {
            u8 l;
            char d[11];
        } s;
        struct {
            u32 cap;
            u32 len;
            char* ptr;
        } h;
    };
};
#endif

struct Panel {
    u8 kind;
    u8 x1;
    u8 x2;
    u8 x3;
    s16 h;
    u8 pad6[2];
    f32 r, g, b;
    C4 col;
    Str s0;
    Str s1;
};

struct Tag { Tag() {} char c; };
extern "C" {
extern u8 lbl_804CA7C4;
int strlen(const char*);
void stringReplaceRange(Str*, int, u32, const char*, const char*, Tag);
extern u8 lbl_80387C38[];
void* procFindByScript(void*);
void* procCreate(void*, void*);
#if TARGET_PC
void* gFogGetRecord();
C4 gFogRecordColour(void*);
#else
void gFogGetRecord();
C4 gFogRecordColour();
#endif
void procScriptGotoState(void*, int);
void gfxSetAlphaScale(int);
void gfxResetState();
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void* tex, u16 flags);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxDrawBegin(int mode);
void gfxDrawEnd();
void gfxSetQuadCorner0(f32, f32, f32, f32);
void gfxSetQuadCorner1(f32, f32, f32, f32);
void drawStateQuadFinish(int);
void gfxSetVertexColours(C4 a, C4 b, C4 c, C4 d);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
int textHeightMeasureEscaped(f32, const char*, int);
void textDrawFormattedSized(f32, f32, int, int, int, int, int, const char*, ...);

void captionPanelDraw(Panel* p) {
    gfxStateBegin();
    gfxSetAlphaScale(p->x3);
    transformSetTranslateScale(0.0f, p->g, 1.0f + p->b, 1.0f);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    s16 h3 = p->h / 3;
    C4 clr;
    clr.r = p->col.r;
    clr.g = p->col.g;
    clr.b = p->col.b;
    clr.a = 0;
    switch (p->kind) {
    case 0:
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, h3, 0.0f, 0.0f);
        gfxSetVertexColours(clr, clr, p->col, p->col);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, h3, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, p->h - h3 * 2, 0.0f, 0.0f);
        gfxSetVertexColours(p->col, p->col, p->col, p->col);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, p->h - h3, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, p->h, 0.0f, 0.0f);
        gfxSetVertexColours(p->col, p->col, clr, clr);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        break;
    case 1:
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, h3, 0.0f, 0.0f);
        gfxSetVertexColours(clr, clr, p->col, p->col);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, h3, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, p->h, 0.0f, 0.0f);
        gfxSetVertexColours(p->col, p->col, p->col, p->col);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        break;
    case 2:
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, p->h - h3, 0.0f, 0.0f);
        gfxSetVertexColours(p->col, p->col, p->col, p->col);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxDrawBegin(3);
        gfxSetQuadCorner0(0.0f, p->h - h3, 0.0f, 0.0f);
        gfxSetQuadCorner1(608.0f, p->h, 0.0f, 0.0f);
        gfxSetVertexColours(p->col, p->col, clr, clr);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        break;
    }
    const char* txt = 0;
    int sm = !(p->s0.w >> 31);
    u32 n = sm ? p->s0.s.l & 0x7F : p->s0.h.len;
    if (n != 0) {
        txt = sm ? p->s0.s.d : p->s0.h.ptr;
    }
    sm = !(p->s1.w >> 31);
    n = sm ? p->s1.s.l & 0x7F : p->s1.h.len;
    if (n != 0) {
        txt = messageTextResolve(sm ? p->s1.s.d : p->s1.h.ptr);
    }
    if (txt != 0) {
        gfxStateBegin();
        transformSetTranslateScale(p->r, p->g, p->b, 1.0f);
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        f32 sc = 0.75f;
        int tw = textWidthEscaped(sc, txt, -1);
        int th = textHeightMeasureEscaped(sc, txt, -1);
#if TARGET_PC   /* the text is the format: a '%s' in it read a stray register on the Wii; print it as is */
        textDrawFormattedSized(sc, 0.0f, (0x260 - tw) / 2, (p->h - th) / 2, 1, 1, 0, "%s", txt);
#else
        textDrawFormattedSized(sc, 0.0f, (0x260 - tw) / 2, (p->h - th) / 2, 1, 1, 0, txt);
#endif
    }
    gfxResetState();
}

static inline bool Small(const Str* s) { return !(s->w >> 31); }
static inline u32 Size(const Str* s) { if (Small(s)) return s->s.l & 0x7F; return s->h.len; }
static inline void Assign(Str* s, const char* p) {
    u32 n = Size(s);
    stringReplaceRange(s, 0, n, p, p + strlen(p), Tag());
}

void captionPanelSetLabel(Panel* p, const char* name) {
    if (name != 0) {
        Assign(&p->s1, name);
    }
}

Panel* textEffectCtor(Panel* p) {
    p->s0.h.cap = 0;
    p->s0.h.len = 0;
    p->s0.h.ptr = 0;
    p->s1.h.cap = 0;
    p->s1.h.len = 0;
    p->s1.h.ptr = 0;
    p->r = 0.0f;
    p->g = 400.0f;
    p->b = 100.0f;
    p->x3 = 0xFF;
    C4 c = *(C4*)&lbl_804CA7C4;
    p->col.r = c.r;
    p->col.g = c.g;
    p->col.b = c.b;
    p->col.a = c.a;
    p->kind = 1;
    p->h = 0x30;
    Assign(&p->s0, "");
    Assign(&p->s1, "");
    return p;
}

struct Fade {
    u8 pad0[0x30];
    s16 dur;
    s16 mode;
    s16 t;
    C4 base;
    C4 to;
    C4 from;
    C4 max;
};

static inline void Start(Fade* o, C4 to, int dur, s16 mode) {
    if (dur <= 0) dur = 1;
    o->from.r = o->base.r;
    o->from.g = o->base.g;
    o->from.b = o->base.b;
    o->from.a = o->base.a;
    o->to.r = to.r;
    o->to.g = to.g;
    o->to.b = to.b;
    o->to.a = to.a;
    o->t = 0;
    o->dur = dur;
    o->mode = mode;
}

static inline void Scale(Fade* o, int pct, int dur, s16 mode) {
    C4 c = o->max;
    int r = o->max.r * pct / 100;
    int g = o->max.g * pct / 100;
    int b = o->max.b * pct / 100;
    c.r = r > 0xFF ? 0xFF : r;
    c.g = g > 0xFF ? 0xFF : g;
    c.b = b > 0xFF ? 0xFF : b;
    Start(o, c, dur, mode);
}

#pragma use_lmw_stmw on
Fade* fogChangeStart(int pct, int dur, s16 mode, void* parent) {
    /*P*/
    Fade* o = (Fade*)procFindByScript(lbl_80387C38);
    /*E*/
    if (o == 0) {
        if (pct == 100) return 0;
        o = (Fade*)procCreate(lbl_80387C38, parent);
#if TARGET_PC
        C4 v = gFogRecordColour(gFogGetRecord());   /* the Wii leaves the first result in r3 for the second call */
#else
        gFogGetRecord();
        C4 v = gFogRecordColour();
#endif
        o->base = v;
        o->from = v;
        o->to = v;
        o->max = v;
    }
    Scale(o, pct, dur, mode);
    procScriptGotoState(o, 0);
    return o;
}
#pragma use_lmw_stmw off
}
