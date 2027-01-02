#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* letterbox process: 0x5C+ bytes */
#if TARGET_PC
typedef struct LBox {
    u8 pad[0x30];
    f32 y;        /* 0x30 */
    f32 x34;      FE10_P32(void) tex;    /* 0x38 */
    u8 x3C;
    u8 alpha;     /* 0x3D */
    u8 t;         /* 0x3E */
    u8 maxAlpha;  /* 0x3F */
    u8 dur;       /* 0x40 */
    u8 pad41;
    s16 x42;      /* 0x42 */
    s16 a[4];     /* 0x44 */
    u32 b[4];     /* 0x4C */
} LBox;
#else
typedef struct LBox {
    u8 pad[0x30];
    f32 y;        /* 0x30 */
    f32 x34;      /* 0x34 */
    void* tex;    /* 0x38 */
    u8 x3C;
    u8 alpha;     /* 0x3D */
    u8 t;         /* 0x3E */
    u8 maxAlpha;  /* 0x3F */
    u8 dur;       /* 0x40 */
    u8 pad41;
    s16 x42;      /* 0x42 */
    s16 a[4];     /* 0x44 */
    u32 b[4];     /* 0x4C */
} LBox;
#endif

/* timed text process */
typedef struct TText {
    u8 pad[0x31];
    u8 state;     /* 0x31 */
    u8 alpha;     /* 0x32 */
    u8 x33;       /* 0x33 */
    s16 t;        /* 0x34 */
    s16 fadeIn;   /* 0x36 */
    s16 wait;     /* 0x38 */
    s16 fadeOut;  /* 0x3A */
    s16 x;        /* 0x3C */
    s16 y;        /* 0x3E */
    u8 pad40[4];
    u32 text;     /* 0x44 */
} TText;

extern char lbl_8036D57C[];
extern u8 lbl_803891A4[];
extern u32 lbl_804CB700;
extern void pathBuildLanguage(const char* a, const char* b, char* out);
extern void* sheetLoad(const char* path);
#if TARGET_PC
extern FE10_PROTO void procPreLoadSpawn(const char* path, ptr32<const void>, void* arg, int z);
extern FE10_PROTO void* procAutoSpawn(ptr32<const void>, void* arg);
#else
extern void procPreLoadSpawn(const char* path, void* cb, void* arg, int z);
extern void* procAutoSpawn(void* cb, void* arg);
#endif
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(const char* s);
#else
extern int residentSymbolFind(const char* s);
#endif
extern s16 scriptCallFunctionByName(const char* s);
extern void statusOverlayDraw(void* p);
extern void sheetHandleRelease(void* p);
extern f32 lerpFloat(f32 a, f32 b, f32 c, f32 d);
extern f32 easeOutCurve(int m, f32 a, f32 b, f32 c, f32 d);
extern void nodeUnblock(void* p);
extern void* procCreate(void* cls, void* parent);
extern void nodeTableDestroyByScript(void* cls);
extern void* procFindByScript(void* cls);
extern void procScriptGotoState(void* p, int r);
extern const char* messageTextResolve(const char* id);
extern int textWidthEscaped(const char* s, int n, f32 scale);
extern void fn_803080DC(int a, int b, int c, int d);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
extern void gfxSetAlphaScale(int a);
extern void plateStackDraw(int x, int y, u32 t);
extern f32 easeValue(int a, f32 x, f32 y, f32 t, f32 d);

void terrainInfoSheetLoad(LBox* p) {
    char path[0x60];
    pathBuildLanguage(lbl_8036D57C + 0xBE, lbl_8036D57C + 0xD5, path);
    p->tex = sheetLoad(path);
}

void terrainWindowLoadSheet(LBox* p) {
    char path[0x60];
    p->y = 0.0f;
    p->x34 = 0.0f;
    p->alpha = 0;
    p->maxAlpha = 0xC0;
    p->dur = 10;
    p->t = 0;
    p->x3C = 0;
    p->a[0] = 0;
    p->b[0] = 0;
    p->a[1] = 0;
    p->b[1] = 0;
    p->a[2] = 0;
    p->b[2] = 0;
    p->a[3] = 0;
    p->b[3] = 0;
    p->tex = NULL;
    pathBuildLanguage(lbl_8036D57C + 0xBE, lbl_8036D57C + 0xD5, path);
    procPreLoadSpawn(path, (void*)terrainInfoSheetLoad, p, 0);
    procAutoSpawn((void*)statusOverlayDraw, p);
    if (residentSymbolFind(lbl_8036D57C + 0xDA) != 0) {
        p->x42 = scriptCallFunctionByName(lbl_8036D57C + 0xDA);
    } else {
        p->x42 = 0;
    }
}

void procTerInfoDtor(LBox* p) {
    if (p->tex != NULL) {
        sheetHandleRelease(p->tex);
    }
}

void terInfoSlideInUpdate(LBox* p) {
    if (p->t < p->dur) {
        p->t++;
    }
    p->alpha = lerpFloat(0.0f, p->maxAlpha, p->dur, p->t);
    p->y = easeOutCurve(2, -200.0f, 0.0f, p->dur, p->t);
    if (p->t == p->dur) {
        nodeUnblock(p);
    }
}

void terInfoSlideOutUpdate(LBox* p) {
    if (p->t != 0) {
        p->t--;
    }
    p->alpha = lerpFloat(0.0f, p->maxAlpha, p->dur, p->t);
    p->y = easeOutCurve(2, -200.0f, 0.0f, p->dur, p->t);
    if (p->t == 0) {
        nodeUnblock(p);
    }
}

void terInfoShowNow(LBox* p) {
    p->t = p->dur;
    p->y = 0.0f;
    p->alpha = p->maxAlpha;
}

void terInfoHideNow(LBox* p) {
    p->t = 0;
    p->y = -255.0f;
    p->alpha = 0;
}

void procTerInfoSpawn(void* parent) {
    procCreate(lbl_803891A4, parent);
}

void procTerInfoKill(void) {
    nodeTableDestroyByScript(lbl_803891A4);
}

void terInfoFadeIn(void) {
    void* p = procFindByScript(lbl_803891A4);
    if (p != NULL) {
        procScriptGotoState(p, 1);
    }
}

void terInfoFadeOut(void) {
    void* p = procFindByScript(lbl_803891A4);
    if (p != NULL) {
        procScriptGotoState(p, 2);
    }
}

void terInfoShow(void) {
    void* p = procFindByScript(lbl_803891A4);
    if (p != NULL) {
        procScriptGotoState(p, 3);
    }
}

void terInfoHide(void) {
    void* p = procFindByScript(lbl_803891A4);
    if (p != NULL) {
        procScriptGotoState(p, 4);
    }
}

void timeiCaptionDraw(TText* p) {
#if TARGET_PC
    f32 w = textWidthEscaped(messageTextResolve((const char*)fe10_p32(p->text)), -1, 1.0f);
#else
    f32 w = textWidthEscaped(messageTextResolve((const char*)p->text), -1, 1.0f);
#endif
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_CAPTION);
#endif
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 930.0f, 1.0f);
    gfxSetAlphaScale(p->alpha);
    gfxStateEnd();
    plateStackDraw(p->x, p->y, p->text);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}

void popupCaptionBoxInit(TText* p) {
    if (p != NULL) {
        p->state = 0;
        p->t = 0;
        if (p->x33 == 2) {
#if TARGET_PC
            p->x -= textWidthEscaped(messageTextResolve((const char*)fe10_p32(p->text)), -1, 1.0f);
#else
            p->x -= textWidthEscaped(messageTextResolve((const char*)p->text), -1, 1.0f);
#endif
        }
        nodeUnblock(p);
    }
}

void popupCaptionBoxStep(TText* p) {
    u32 f;
    s16 w = p->wait;
    if (w != -1) {
        f = lbl_804CB700;
        if (*(volatile u32*)&lbl_804CB700 & 0x8001) {
            nodeUnblock(p);
            return;
        }
        if (f & 2) {
            p->state = 10;
            p->t = 0;
            return;
        }
    }
    switch ((s8)p->state) {
    case 0:
        p->t++;
        p->alpha = easeValue(0, 0.0f, 255.0f, p->t, p->fadeIn);
        if (p->t >= p->fadeIn) {
            p->state = 5;
            p->t = 0;
        }
        break;
    case 5:
        if (w != -1) {
            p->t++;
            if (p->t >= p->wait) {
                p->state = 10;
                p->t = 0;
            }
        }
        break;
    case 10:
        p->t++;
        p->alpha = easeValue(0, 255.0f, 0.0f, p->t, p->fadeOut);
        if (p->t >= p->fadeOut) {
            nodeUnblock(p);
        }
        break;
    }
}


extern u8 lbl_80389234[];
extern u8 lbl_80389210[];
typedef struct FadeArg {
    s8 id;
    int v;
} FadeArg;
extern FadeArg lbl_804CB9B0;
extern void nodeTableFirstResultForScript(void* cls, void* cb, void* arg);
extern void* memcpy(void* d, const void* s, u32 n);

typedef struct TText2 {
    u8 pad[0x30];
    s8 id;        /* 0x30 */
    u8 state;     /* 0x31 */
    u8 alpha;     /* 0x32 */
    u8 x33;       /* 0x33 */
    s16 t;        /* 0x34 */
    s16 fadeIn;   /* 0x36 */
    s16 wait;     /* 0x38 */
    s16 fadeOut;  /* 0x3A */
    s16 x;        /* 0x3C */
    s16 y;        /* 0x3E */
    u8 pad40[4];
    u32 text;     /* 0x44 */
    u8 x48;       /* 0x48 */
} TText2;

void tutorialPopupCreate(s16 x, s16 y, u32 text, int fade, int wait) {
    TText2* p = (TText2*)procCreate(lbl_80389234, (void*)3);
    p->x = x;
    p->y = y;
    p->text = text;
    p->fadeIn = fade / (1000.0f / 60.0f);
    p->wait = wait / (1000.0f / 60.0f);
    p->fadeOut = fade / (1000.0f / 60.0f);
    p->x33 = 1;
}

void timeiTextCreate(s16 x, s16 y, u8 mode, u32 text, int fade, int wait, int out, void* parent) {
    TText2* p = (TText2*)procCreate(lbl_80389210, parent);
    p->x = x;
    p->y = y;
    p->text = text;
    p->id = -1;
    p->fadeIn = fade / (1000.0f / 60.0f);
    p->wait = wait / (1000.0f / 60.0f);
    p->fadeOut = out / (1000.0f / 60.0f);
    p->x48 = 0;
    p->x33 = mode;
}

void procTimeiSpawn(s8 id, s16 x, s16 y, u32 text, int fade, void* parent) {
    TText2* p = (TText2*)procCreate(lbl_80389210, parent);
    p->x = x;
    p->y = y;
    p->text = text;
    p->id = id;
    p->fadeIn = fade / (1000.0f / 60.0f);
    p->wait = -1;
    p->fadeOut = 0;
    p->x48 = 0;
    p->x33 = 1;
}

int timeiHoldMatchNode(TText2* p, FadeArg* a) {
    s8 id = a->id;
    if ((s8)p->id == id || id == -1) {
        p->state = 10;
        p->fadeOut = a->v;
    }
    return 0;
}

void timeiHoldOff(s8 id, int ms) {
    lbl_804CB9B0.id = id;
    lbl_804CB9B0.v = ms / (1000.0f / 60.0f);
    nodeTableFirstResultForScript(lbl_80389210, (void*)timeiHoldMatchNode, &lbl_804CB9B0);
}

void timeiHoldOffAll(int ms) {
    lbl_804CB9B0.id = -1;
    lbl_804CB9B0.v = ms / (1000.0f / 60.0f);
    nodeTableFirstResultForScript(lbl_80389210, (void*)timeiHoldMatchNode, &lbl_804CB9B0);
}

/* confirmation-prompt text screen, 0x210 bytes */
#if TARGET_PC
typedef struct CData {
    FE10_P32(void) res;    /* 0x000 */
    u8 x4, x5;
    s16 x6;       /* 0x006 */
    s16 x8;       /* 0x008 */
    s16 xA;       /* 0x00A */
    s16 xC, xE, x10, x12, x14;
    u8 x16, x17;
    s16 x18;      /* 0x018 */
    s16 x1A, x1C;
    s16 x1E, x20, x22, x24, x26;
    char title[0x60]; /* 0x028 */
    u8 x88;       /* 0x088 */
    u8 x89;       /* 0x089 */
    s8 x8A;       /* 0x08A */
    u8 pad8B;
    s16 x8C;      /* 0x08C */
    u8 pad8E[0x94 - 0x8E];
    u8 x94;       /* 0x094 */
    u8 x95;       /* 0x095 */
    u8 pad96[2];
    FE10_P32(const char) a[6]; FE10_P32(const char) b[6]; /* 0x0B0 */
    u8 c[6];      /* 0x0C8 */
    char line[5][0x40]; /* 0x0CE */
} CData;
#else
typedef struct CData {
    void* res;    /* 0x000 */
    u8 x4, x5;
    s16 x6;       /* 0x006 */
    s16 x8;       /* 0x008 */
    s16 xA;       /* 0x00A */
    s16 xC, xE, x10, x12, x14;
    u8 x16, x17;
    s16 x18;      /* 0x018 */
    s16 x1A, x1C;
    s16 x1E, x20, x22, x24, x26;
    char title[0x60]; /* 0x028 */
    u8 x88;       /* 0x088 */
    u8 x89;       /* 0x089 */
    s8 x8A;       /* 0x08A */
    u8 pad8B;
    s16 x8C;      /* 0x08C */
    u8 pad8E[0x94 - 0x8E];
    u8 x94;       /* 0x094 */
    u8 x95;       /* 0x095 */
    u8 pad96[2];
    const char* a[6]; /* 0x098 */
    const char* b[6]; /* 0x0B0 */
    u8 c[6];      /* 0x0C8 */
    char line[5][0x40]; /* 0x0CE */
} CData;
#endif

#if TARGET_PC
typedef struct CProc {
    u8 pad[0x30];
    FE10_P32(CData) d;
} CProc;
#else
typedef struct CProc {
    u8 pad[0x30];
    CData* d;
} CProc;
#endif

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 rep() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }  void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 rep();  /* +0x3C */
    virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};
#endif

extern Pad* lbl_804CB5B8;
extern char lbl_8036D68C[];
extern u8 lbl_803CAB38[];
extern void memset(void* p, int v, u32 n);
extern void tplLoadAndBind(void* res, const char* path);
#if TARGET_PC
extern FE10_PROTO char * controlGlyphB(void);
extern FE10_PROTO char * controlGlyphA(void);
extern FE10_PROTO char * controlGlyphBar(void);
extern FE10_PROTO char * controlGlyphMinus(void);
#else
extern int controlGlyphB(const char* s);
extern int controlGlyphA(const char* s);
extern int controlGlyphBar(const char* s);
extern int controlGlyphMinus(const char* s);
#endif
extern void fn_80290DDC(char* out, const char* fmt, ...);
extern void soundSfxStart(const char* s, f32 v);
extern void gameControllerSetWord60(int a);
extern void gameControllerSetStartChapter(int a);
extern void tplRelease(void* p);
extern void gameHeapFree(void* p);
extern void soundFinishAllVoices(f32 v);
extern void baseCardLoadSheets(void);

#pragma push
#pragma use_lmw_stmw on
void trialMenuBuildEntryRows(CData* d) {
    int z = 0;
    int i;
    int n;
    const char* q;
    const char* start;
    d->line[0][0] = z;
    d->line[1][0] = z;
    d->line[2][0] = z;
    d->line[3][0] = z;
    d->line[4][0] = z;
    q = messageTextResolve(d->b[d->x6]);
    start = q;
    n = 0;
    i = 0;
    while (1) {
        if (*q == 0 || *q == '\n') {
            if (n > 0) {
                memcpy(d->line[i], start, n);
            }
            d->line[i][n] = z;
            i++;
            if (*q == 0) {
                break;
            }
            q++;
            n = 0;
            start = q;
        } else {
            q++;
            n++;
        }
    }
    d->x95 = i;
}

void trialMenuLoadSheet(CProc* p) {
    CData* d = p->d;
    char* s;
    memset(d, 0, 0x210);
    s = lbl_8036D68C;
    d->x8C = 0xFF;
    d->a[0] = s + 0x2B;
    d->b[0] = s + 0x38;
    d->c[0] = 0;
    d->a[1] = s + 0x48;
    d->b[1] = s + 0x55;
    d->c[1] = 1;
    d->a[2] = s + 0x65;
    d->b[2] = s + 0x72;
    d->c[2] = 2;
    d->a[3] = s + 0x82;
    d->b[3] = s + 0x8F;
    d->c[3] = 3;
    d->a[4] = s + 0x9F;
    d->b[4] = s + 0xAC;
    d->c[4] = 4;
    d->a[5] = s + 0xBC;
    d->b[5] = s + 0xC9;
    d->c[5] = 5;
    d->x94 = 6;
    d->x8A = -1;
    d->x89 = d->c[d->x6];
    tplLoadAndBind(d, s + 0xD9);
}

#pragma pop

static inline void Cur(CData* d, s16 y) {
    d->xC = 4;
    d->xE = d->x8;
    d->x10 = d->xA;
    d->x12 = 0x31;
    d->x14 = y;
}

void trialMenuCursorUpdate(CProc* p) {
    CData* d = p->d;
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    s16 sel = d->x6;
    if (held & 0x400) {
        soundSfxStart(lbl_8036D68C + 0x11E, 0.0f);
        procScriptGotoState(p, 1);
        return;
    }
    if (held & 0x800) {
        soundSfxStart(lbl_8036D68C + 0x12E, 0.0f);
        gameControllerSetWord60(8);
        procScriptGotoState(p, 2);
        return;
    }
    if (rep & 0x800008) {
        d->x6 = sel - 1;
        if (d->x6 < 0) {
            d->x6 = 0;
        }
    }
    if (rep & 0x400004) {
        d->x6++;
        if (d->x6 > d->x94 - 1) {
            d->x6 = d->x94 - 1;
        }
    }
    if (sel != d->x6) {
        Cur(d, d->x6 * 0x18 + 0x78);
        soundSfxStart(lbl_8036D68C + 0x13E, 0.0f);
        d->x8A = d->x89;
        d->x89 = d->c[d->x6];
        d->x8C = 0;
    }
}

void trialMenuConfirmInput(CProc* p) {
    CData* d = p->d;
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    s16 sel = d->x18;
    if (held & 0x400) {
        if (sel == 0) {
            soundSfxStart(lbl_8036D68C + 0x17E, 0.0f);
            gameControllerSetStartChapter(d->c[d->x6] + 0x5B);
            gameControllerSetWord60(0x23);
            procScriptGotoState(p, 2);
        } else {
            soundSfxStart(lbl_8036D68C + 0x11E, 0.0f);
            procScriptGotoState(p, 0);
        }
        return;
    }
    if (held & 0x800) {
        soundSfxStart(lbl_8036D68C + 0x12E, 0.0f);
        procScriptGotoState(p, 0);
        return;
    }
    if (rep & 0x100001) {
        d->x18 = 0;
        d->x1E = 4;
        d->x20 = d->x1A;
        d->x22 = d->x1C;
        d->x24 = 0x1BD;
        d->x26 = 0x3D;
    }
    if (rep & 0x200002) {
        d->x18 = 1;
        d->x1E = 4;
        d->x20 = d->x1A;
        d->x22 = d->x1C;
        d->x24 = 0x1FE;
        d->x26 = 0x3D;
    }
    if (sel != d->x18) {
        soundSfxStart(lbl_8036D68C + 0x18E, 0.0f);
    }
}

void trialMenuTearDown(CProc* p) {
    CData* d = p->d;
    tplRelease(d);
    gameHeapFree(d);
}

#if TARGET_PC
typedef struct PData {
    u32 x0;
    u32 x4;
    s64 t;   FE10_P32(void) x10;
} PData;
#else
typedef struct PData {
    u32 x0;
    u32 x4;
    s64 t;   /* 0x08 */
    void* x10;
} PData;
#endif

#if TARGET_PC
typedef struct PProc {
    u8 pad[0x30];
    FE10_P32(PData) d;
    FE10_P32(void) x34;
} PProc;
#else
typedef struct PProc {
    u8 pad[0x30];
    PData* d;
    void* x34;
} PProc;
#endif

extern void gfxDepthAddInState(f32 v);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void* a, p32arg, int c);
#else
extern void gfxStateLoadSheetTexture(void* a, int b, int c);
#endif
extern void gfxDrawBegin(int a);
extern void gfxSetQuadCorner0(f32 a, f32 b, f32 c, f32 d);
extern void gfxSetQuadCorner1(f32 a, f32 b, f32 c, f32 d);
extern void drawStateQuadFinish(int a);
extern void gfxDrawEnd(void);
extern void gfxSelectScreenMatrix(void);
extern void textDrawFormattedSized(f32 a, f32 b, int x, int y, int c, int d, int e, const char* fmt, ...);



void trialResultDrawAll(PProc* p);

void procTrialResultStep(PProc* p) {
    PData* d = p->d;
    soundFinishAllVoices(1000.0f);
    d->x0 = 0;
    d->x4 = 0;
    d->t = *(s64*)(lbl_803CAB38 + 0xA8);
    tplLoadAndBind(&d->x10, lbl_8036D68C + 0x1AA);
    baseCardLoadSheets();
    p->x34 = procAutoSpawn((void*)trialResultDrawAll, p);
}

extern void trialResultDrawTitle(PData* d);

extern void trialResultDrawStats(PData* d, f32 a, f32 b);

void trialResultDrawAll(PProc* p) {
    PData* d = p->d;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 30.0f, 1.0f);
    gfxStateEnd();
    trialResultDrawTitle(d);
    trialResultDrawStats(d, 64.0f, 128.0f);
}

void procTrialResultUpdate(PProc* p) {
    PData* d = p->d;
    u32 held = lbl_804CB5B8->held();
    switch (d->x0) {
    case 0:
        d->x0 = 1;
        d->x4 = 0;
        break;
    case 1:
        if ((held & 0x400) || (held & 0x800)) {
            nodeUnblock(p);
        }
        break;
    }
}

extern void baseCardSheetsRelease(void);
extern void nodeDestroy(void* p);
extern CProc* spriteCreateActive(void* cls, void* parent);
extern void* heapAllocActive(u32 size, const char* tag, int arg);
extern u8 lbl_80389258[];
extern u8 lbl_803892D4[];

void trialResultTearDown(PProc* p) {
    PData* d = p->d;
    baseCardSheetsRelease();
    if (p->x34 != NULL) {
        nodeDestroy(p->x34);
    }
    if (d->x10 != NULL) {
        tplRelease(&d->x10);
    }
    gameHeapFree(d);
}

void trialMenuSpawn(void* parent) {
    CProc* p = spriteCreateActive(lbl_80389258, parent);
    p->d = (CData*)heapAllocActive(0x210, lbl_8036D68C + 0x2A5, 0);
}

void trialResultSpawn(void* parent) {
    PProc* p = (PProc*)spriteCreateActive(lbl_803892D4, parent);
    p->d = (PData*)heapAllocActive(0x18, lbl_8036D68C + 0x2A5, 0);
}

void tutorialMenuScissorSetRect(void* unused, s16* r) {
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

}
