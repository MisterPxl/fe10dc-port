#include "game/names.h"
/* procSandUpdate: exact (round m2, agent m2-a). From equiv/fn_8014EAC4.cpp: the loop walks a Fog* that steps by sizeof(Layer) and reads l->l[0] (the original's strength-reduced pointer starts as a copy of p, offsets 0x30..), which puts the counter's li before the copy and fixes the r29/r30 swap. */
/* Fog layer process and message-log text ring, 8014EABC..8014FC6C. */
#include "game/rM_8014C9F8/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif

struct Color {
    u8 r, g, b, a;
};

struct Layer {
    s16 x;   /* +0 */
    s16 y;   /* +2 */
    s16 vx;  /* +4 */
    s16 vy;  /* +6 */
    u8 a0;   /* +8 */
    u8 a1;   /* +9 */
};

struct Fog : Proc {
    Layer l[2];     /* 0x30 */
    u8 pad44[0];
    f32 z;          /* 0x44 */
};

#if TARGET_PC
struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     FE10_P32(void) obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};
#else
struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     /* 0x4242 */
    void* obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};
#endif

extern "C" {

#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
};
#else
class Pad5B8 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual u32 v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 v48();
    virtual void v4C(); virtual void v50();
    virtual int v54();
};
#endif
extern Pad5B8* lbl_804CB5B8;
#if TARGET_PC
class Del {
public:
    u8 pad[0x28];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    /* slot 0x14: destructor */
};
#else
class Del {
public:
    u8 pad[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual ~Del();
};
#endif
extern Msg lbl_80413F10;
extern u8 lbl_80386DB8[];
extern char lbl_804CA798[8];
extern void fn_803080DC(int, int, int, int);
extern void* heapAllocActive(int, char*, int);
extern void* scrollbarCtor(void*);
extern void scrollbarSetRect(void*, int, int, int);
extern void scrollbarSetDepth(void*, f32);
extern void scrollbarSetTotalRows(void*, int);
extern void scrollbarSetPageRows(void*, int);
extern void messageLogBuildFromText(Msg*, void*);
extern void gfxSetAlphaScale(u8);
extern void gfxStateLoadTexture(void*, int);
extern void gfxSetQuadCorners(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void (*)(void), void*);
#endif
extern void gfxSetQuadPos(f32, f32);
extern Color* textColourGet(int);
extern void gfxSetColourPacked(Color);
extern char* fn_80291314(const char*, int);
extern int fn_80290DDC(char*, const char*, ...);
extern void gfxAppendText(const char*);
extern void gfxClearStateCallback(void);
extern void scrollbarSetAlpha(void*, int);
extern void scrollbarSetScrollRow(void*, int);
extern void scrollGaugeDraw(void*);
extern char* messageReadToken(u8**);
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern void gameDataCurrentChapterRecord(void*);
#if TARGET_PC
extern FE10_PROTO char * nameStringOrBlank(void*);
#else
extern int nameStringOrBlank(void*);
#endif
extern u8 lbl_803CAB38[];
extern void messageLogWindowDraw(Msg*);
extern u32 lbl_804CB700;
extern u8* lbl_804CB888;
extern char lbl_80369C30[];
extern u8 lbl_80386D20[];
extern Color lbl_804CE218;
extern Color lbl_804CE21C;
extern Color lbl_804CE220;
extern Color lbl_804CE224;
extern char lbl_80369FE8[];

extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(u8*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(u8*, int, int);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetQuadUvRect(f32, f32, f32, f32);
extern void gfxDrawEnd(void);
extern void drawStateQuadFinish(int);
extern void gfxSetVertexColours(Color, Color, Color, Color);
extern void tplLoadAndBind(void*, char*);
extern void tplRelease(void*);
extern int fn_80291188(const char*, const char*);
extern char* fn_802910CC(char*, const char*, u32);
extern char* portraitNameForKey(const char*);

static inline Color WithA(u8 a) {
    Color c = {0xFF, 0xFF, 0xFF, a};
    return c;
}

static inline int Min(int a, int b) { return a < b ? a : b; }
void procSandDtor(void);

void fxSandStrongCreate(f32 z, void* parent);

void procSandSpawn(f32 z, void* parent);


#define LINE(m, n) ((m)->lines[((n) + 0x100) & 0xFF])

static inline void MsgPutc(Msg* m, u8 c) {
    if (!(lbl_804CB700 & 0x800)) {
        m->fresh = 0;
        if (m->col <= 0x3E) {
            LINE(m, m->line)[m->col] = c;
            m->col++;
            LINE(m, m->line)[m->col] = 0;
        }
    }
}

static inline void MsgEol(Msg* m) {
    if (m->fresh == 0) {
        LINE(m, m->line)[m->col] = 0;
        m->col = 0;
        m->line++;
        LINE(m, m->line)[0] = 0;
        m->fresh = 1;
        m->cnt++;
    }
}

static inline void MsgPuts(Msg* m, const char* s) {
    if (!(lbl_804CB700 & 0x800)) {
        while (*s != 0) {
            MsgPutc(m, *s++);
        }
    }
}
void messageLogPushChar(Msg* m, char c);

void messageLogCloseLine(Msg* m);

void messageLogResetAndCloseLine(Msg* m);

void messageLogCloseLineAlt(Msg* m);

void messageLogSetSpeaker(Msg* m, const char* s);



#pragma push
#pragma use_lmw_stmw on

int messageLogParseControlCode(Msg* m, u8** pp);

#pragma pop

void messageLogSetScissor(void);
void messageLogDrawLines(Msg* m);

void messageLogSetScissor(void);

void messageLogScrollInput(Msg* m);

void messageLogWindowSetup(Msg* m);

void procLogVDraw(void);

void procLogVUpdate(Proc* p);

void procLogVStep(void);

void procLogVDtor(void);

void messageLogWindowSpawn(void* parent);

void messageLogOpen(void* a, void* parent);

void messageLogClear(void);


}

#pragma use_lmw_stmw off
#define WHITE(al) ((Color){0xFF, 0xFF, 0xFF, (al)})
/* ---- from build/tmp/r20small/rM/frag_fn_8014EAC4.cpp ---- */
extern "C" {
/* from fn_8014EABC.cpp */
void procSandUpdate(Fog* p) {
    int i;
    Fog* l;
    for (i = 0, l = p; i < 2; i++, l = (Fog*)((u8*)l + sizeof(Layer))) {
#if TARGET_PC
        l->l[0].x += l->l[0].vx * fe10_calm_tick();
        l->l[0].y += l->l[0].vy * fe10_calm_tick();
#else
        l->l[0].x += l->l[0].vx;
        l->l[0].y += l->l[0].vy;
#endif
        f32 z = p->z - (f32)i;
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, z, 1.0f);
        gfxStateLoadSheetTexture(lbl_804CB888, 5, 0x11);
        gfxStateEnd();
        gfxDrawBegin(3);
        gfxSetQuadRect(0.0f, 0.0f, 608.0f, 448.0f);
        gfxSetQuadUvRect(l->l[0].x / 8, l->l[0].y / 8, 304.0f, 224.0f);
        gfxSetVertexColours(WHITE(l->l[0].a0), WHITE(l->l[0].a0), WHITE(l->l[0].a1), WHITE(l->l[0].a1));
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
}
}
