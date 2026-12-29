#include "game/names.h"
/* Fog layer process and message-log text ring, 8014EABC..8014FC6C. */
#include "game/rM_8014C9F8/types.h"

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

void procSandDtor(void) { tplRelease(&lbl_804CB888); }



void fxSandStrongCreate(f32 z, void* parent) {
    if (parent == NULL) {
        parent = (void*)3;
    }
    Fog* p = (Fog*)procCreate(lbl_80386D20, parent);
    if (z <= 0.0f) {
        z = 898.0f;
    }
    p->z = z;
    p->l[0].vx = -0x10;
    p->l[0].vy = 0;
    p->l[0].a0 = 0x10;
    p->l[0].a1 = 0x20;
    p->l[1].vx = -0x2C;
    p->l[1].vy = 0;
    p->l[1].a0 = 0x20;
    p->l[1].a1 = 0x60;
    tplLoadAndBind(&lbl_804CB888, lbl_80369C30);
}

void procSandSpawn(f32 z, void* parent) {
    if (parent == NULL) {
        parent = (void*)3;
    }
    Fog* p = (Fog*)procCreate(lbl_80386D20, parent);
    if (z <= 0.0f) {
        z = 898.0f;
    }
    p->z = z;
    p->l[0].vx = -2;
    p->l[0].vy = 0;
    p->l[0].a0 = 0;
    p->l[0].a1 = 0x45;
    p->l[1].vx = -6;
    p->l[1].vy = 0;
    p->l[1].a0 = 0;
    p->l[1].a1 = 0x80;
    tplLoadAndBind(&lbl_804CB888, lbl_80369C30);
}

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

void messageLogPushChar(Msg* m, char c) {
    if (lbl_804CB700 & 0x800) {
        return;
    }
    m->fresh = 0;
    if (m->col <= 0x3E) {
        LINE(m, m->line)[m->col] = c;
        m->col++;
        LINE(m, m->line)[m->col] = 0;
    }
}

void messageLogCloseLine(Msg* m) {
    MsgEol(m);
}

void messageLogResetAndCloseLine(Msg* m) {
    m->cur[0] = 0;
    m->b4248 = 0;
    MsgEol(m);
}

void messageLogCloseLineAlt(Msg* m) {
    MsgEol(m);
}

void messageLogSetSpeaker(Msg* m, const char* s) {
    if (s != NULL && fn_80291188(s, m->cur) != 0) {
        fn_802910CC(m->cur, s, 0x18);
        if (*s == 'G') {
            MsgPuts(m, lbl_80369FE8);
            MsgEol(m);
        } else {
            MsgPuts(m, lbl_80369FE8 + 6);
            MsgPuts(m, portraitNameForKey(s));
            MsgEol(m);
        }
    }
}


#pragma push
#pragma use_lmw_stmw on
int messageLogParseControlCode(Msg* m, u8** pp) {
    u8* s = *pp;
    switch ((s8)*s) {
    case 0:
        MsgEol(m);
        return 0;
    case 1:
        *pp = s + 2;
        return 1;
    case 2:
        *pp = s + 3;
        return 1;
    case 3:
        *pp = s + 4;
        return 1;
    case 4:
        *pp = s + 1;
        messageReadToken(pp);
        return 1;
    case 5: {
        char buf[0x40];
        *pp = s + 1;
        char* t = messageReadToken(pp);
        if (t[0] == 'F' || t[1] == 'L') {
            char* n;
            int i;
            for (i = 0; i < 0x10; i++) {
                n = messageReadToken(pp);
                if (n == NULL) {
                    break;
                }
                strcpy(buf, lbl_80369FE8 + 0xC);
                fn_80291110(buf, n);
                fn_802910CC(m->names[i], buf, 0x20);
            }
        }
        return 1;
    }
    case 7:
    case 0xC:
        m->who = (s8)s[1] - 0x30;
        *pp += 3;
        return 1;
    case 8:
    case 9:
    case 0xA:
    case 0xE:
    case 0xF:
        *pp = s + 1;
        MsgEol(m);
        return 1;
    case 0xD:
    case 0x10:
    case 0x11:
        *pp = s + 1;
        return 1;
    case 0x12:
        return 1;
    default:
        return 2;
    }
}
#pragma pop

void messageLogSetScissor(void);

void messageLogDrawLines(Msg* m) {
    int i;
    m->alpha += m->dalpha;
    if (m->alpha > 0xFF) {
        m->alpha = 0xFF;
    }
    if (m->alpha < 0) {
        m->alpha = 0;
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 17.0f, 1.0f);
    gfxStateLoadTexture(NULL, 0x10);
    gfxSetAlphaScale(m->alpha);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorners(16.0f, 43.0f, 592.0f, 434.0f);
    gfxSetColour(0, 0, 0, 0xE0);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 16.0f, 1.0f);
    gfxStateLoadTexture(NULL, 0x13);
    gfxSetStateCallback(messageLogSetScissor, NULL);
    gfxStateEnd();
    for (i = 0; i < 0x10; i++) {
        int n = m->line - i - m->scroll / 25;
        char* s;
        int y;
        if (n < 0) {
            break;
        }
        s = LINE(m, n);
        y = m->scroll % 25 + (0x191 - i * 25);
        if (s[0] == '-') {
            if (s[1] == 'F') {
#if TARGET_PC   /* sprintf of the name after '*': the Wii frame has 0x38 bytes of room there
                   (r1+0x10..0x48), longer names overran 0x20 -> stack check abort on the host */
                char buf[0x40];
#else
                char buf[0x20];
#endif
                gfxDrawBegin(5);
                gfxSetQuadPos(48.0f, y + 6);
                gfxSetColourPacked(*textColourGet(0xD));
                fn_80290DDC(buf, lbl_80369FE8 + 0x11, fn_80291314(s, '*') + 1);
                gfxAppendText(buf);
                gfxDrawEnd();
            }
        } else {
            int d = 0;
#if TARGET_PC   /* the text starts with "#F01" (font 1): characters, not a host number */
            if (fe10_ld32(s) == 0x23463031)
#else
            if (*(u32*)s == 0x23463031)
#endif
            {
                d = -4;
            }
            gfxDrawBegin(6);
            gfxSetQuadPos(72.0f, y + d);
            gfxAppendText(s);
            gfxDrawEnd();
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    if (m->obj != NULL) {
        scrollbarSetAlpha(m->obj, (u8)m->alpha);
        scrollbarSetScrollRow(m->obj, m->h423A - m->scroll);
        scrollGaugeDraw(m->obj);
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

void messageLogSetScissor(void) { fn_803080DC(0, 0x33, 0x260, 0x177); }

void messageLogScrollInput(Msg* m) {
    int moved = 0;
    int v;
    if (lbl_804CB5B8->v34() & 8) {
        if (m->dir > 0 || m->speed == 0) {
            m->dir = 1;
            moved = 1;
            m->speed++;
        }
    }
    if (lbl_804CB5B8->v34() & 4) {
        if (m->dir < 0 || m->speed == 0) {
            m->dir = -1;
            moved = 1;
            m->speed++;
        }
    }
    v = lbl_804CB5B8->v54() / 6;
    if (v != 0) {
        moved = 1;
        m->speed = v < 0 ? -v : v;
        m->dir = v < 0 ? -1 : 1;
    }
    if (!moved) {
        m->speed--;
    }
    if (m->speed > 0xC) {
        m->speed = 0xC;
    }
    if (m->speed < 0) {
        m->speed = 0;
    }
    m->scroll += m->speed * m->dir;
    if (m->scroll > m->h423A) {
        m->scroll = m->h423A;
        m->speed = 0;
    }
    if (m->scroll < 0) {
        m->scroll = 0;
        m->speed = 0;
    }
}

void messageLogWindowSetup(Msg* m) {
    m->alpha = 0;
    m->dalpha = 0x20;
    m->speed = 0;
    m->dir = 0;
    m->scroll = 0;
    m->h423A = (Min(m->line, 0x100) - 0xF) * 0x19;
    if (m->h423A < 0) {
        m->h423A = 0;
    }
    if (m->b4248 != 0) {
        tplLoadAndBind(m->pad4220 + 8, lbl_80369FE8 + 0x14);
        m->scroll = m->h423A;
    }
    if (m->h423A != 0) {
        void* o = heapAllocActive(0x2C, lbl_804CA798, 0);
        if (o != NULL) {
            o = scrollbarCtor(o);
        }
        m->obj = o;
        scrollbarSetRect(o, 0x240, 0x36, 0x174);
        scrollbarSetDepth(m->obj, 10.0f);
        scrollbarSetTotalRows(m->obj, m->h423A + 0x177);
        scrollbarSetPageRows(m->obj, 0x177);
    } else {
        m->obj = NULL;
    }
}

void procLogVDraw(void) {
    if (lbl_80413F10.b4248 != 0) {
        messageLogWindowDraw(&lbl_80413F10);
    } else {
        messageLogDrawLines(&lbl_80413F10);
    }
}

void procLogVUpdate(Proc* p) {
    messageLogScrollInput(&lbl_80413F10);
    if (lbl_804CB5B8->v48() & 0x810) {
        lbl_80413F10.dalpha = -0x20;
        p->sleep = 8;
        nodeUnblock(p);
    } else if (lbl_804CB700 & 3) {
        nodeDestroy(p);
    }
}

void procLogVStep(void) { messageLogWindowSetup(&lbl_80413F10); }

void procLogVDtor(void) {
    if (lbl_80413F10.b4248 != 0) {
        tplRelease(lbl_80413F10.pad4220 + 8);
    }
    if (lbl_80413F10.obj != NULL) {
#if TARGET_PC   /* virtual deleting destructor, MWCC slot 0x14 (this, 1); a host delete would free() game heap memory */
        fe10_vdelete((Del*)lbl_80413F10.obj, 0x28, 0x14);
#else
        delete (Del*)lbl_80413F10.obj;
#endif
    }
    lbl_80413F10.obj = NULL;
}

void messageLogWindowSpawn(void* parent) { spriteCreateActive(lbl_80386DB8, parent); }

void messageLogOpen(void* a, void* parent) {
    messageLogBuildFromText(&lbl_80413F10, a);
    spriteCreateActive(lbl_80386DB8, parent);
}



void messageLogClear(void) {
    int i;
    lbl_80413F10.line = 0;
    lbl_80413F10.col = 0;
    lbl_80413F10.fresh = 0;
    for (i = 0; i < 0x100; i++) {
        LINE(&lbl_80413F10, i)[0] = 0;
    }
}

}
