#include "game/names.h"
#include "game/rK_800CF8BC/types.h"

#pragma use_lmw_stmw on

extern u32 lbl_804CB700;
extern char lbl_804CA488[4];
extern char lbl_804CA48C[8];
extern char lbl_804CA0C0[8];
extern const char* lbl_8037AB10[];
extern char lbl_80366474[];
extern u8 lbl_80383CC0[];
extern u8 lbl_80383C70[];
extern u8 lbl_80383D28[];
extern char lbl_80383D18[];

struct Color {
    u8 r, g, b, a;
};
static inline Color MkColor(u8 r, u8 g, u8 b, u8 a) {
    Color c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

#if TARGET_PC
struct MovProc {
    u8 proc[0x30];
    FE10_P32(void) o30;
    int w;   /* 0x34 */
    int h;   /* 0x38 */
    u8 pad3C[4];
    u8 o40[0x10];
    int o50;
    int o54;
    u8 b58;
    u8 b59;
    u8 pad5A[2];
    FE10_P32(char) name; /* 0x5C */
};
#else
struct MovProc {
    u8 proc[0x30];
    void* o30;
    int w;   /* 0x34 */
    int h;   /* 0x38 */
    u8 pad3C[4];
    u8 o40[0x10];
    int o50;
    int o54;
    u8 b58;
    u8 b59;
    u8 pad5A[2];
    char* name; /* 0x5C */
};
#endif

#if TARGET_PC
struct CapMain {
    u8 proc[0x30];
    FE10_P32(char) o30;
    FE10_P32(void) o34;
    FE10_P32(void) o38;
    FE10_P32(void) o3C;
    u32 t;
};
#else
struct CapMain {
    u8 proc[0x30];
    char* o30;
    void* o34;
    void* o38;
    void* o3C;
    u32 t;
};
#endif

#if TARGET_PC
struct CapName {
    FE10_BP32(const char) name;          /* file data (caption list): big-endian, relocated */
    FE10_BP32(FE10_BP32(const char)) e;
};
#else
struct CapName {
    const char* name;
    const char** e;
};
#endif

#if TARGET_PC
struct ChapProc {
    u8 proc[0x30];
    int o30;
    FE10_P32(void) o34;
    int t;     /* 0x38 */
    u8 pad3C[4];
    s16 x;     /* 0x40 */
    s16 y;     /* 0x42 */
    char s44[0x3F];
    u8 b83;
    u8 b84;
    u8 b85;
};
#else
struct ChapProc {
    u8 proc[0x30];
    int o30;
    void* o34;
    int t;     /* 0x38 */
    u8 pad3C[4];
    s16 x;     /* 0x40 */
    s16 y;     /* 0x42 */
    char s44[0x3F];
    u8 b83;
    u8 b84;
    u8 b85;
};
#endif

static const Color k1 = {0, 0, 0, 0xFF};
static const Color k2 = {0, 0, 0, 0xFF};
extern "C" {
int widescreenFlagGet();
void* displayRenderModeGet();
void moviePlayerInit(int);
int soundOutputModeGetLocked();
int moviePlayerOpenFile(void*, int, int);
void moviePlayerGetVideoInfo(void*);
void moviePlayerGetAudioInfo(void*);
int moviePlayerGetBufferSize();
void* heapAllocFileCacheMode(int, char*, int);
void moviePlayerSetBuffer(void* buf);
int moviePlayerStartTransfer(int, int, int);
void moviePlayerSetVolume(int, int);
void moviePlayerPlay();
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void gfxStateBegin();
void gfxStateEnd();
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(int);
void gfxSetRgbScale(int);
void drawStateWidescreenSqueeze(int);
void gfxStateLoadTexture(void*, int);
void gfxClearStateCallback();
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, int, int);
#endif
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetQuadCorner0(f32, f32, f32, f32);
void gfxSetQuadCorner1(f32, f32, f32, f32);
void gfxSetColourPacked(Color);
void gfxSetColour(int, int, int, int);
void gfxDrawEnd();
#if TARGET_PC
void drawStateCallbackSetAlt(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSetAlt(void*, void*);
#endif
int moviePlayerGetState();
void moviePlayerDrawDoneCallback();
void moviePlayerDrawFrame(void*, int, int, int, Color, int, int);
void moviePlayerStop();
void moviePlayerCloseFile();
void moviePlayerShutdown();
void heapFreeMainTwin(void*);
void gameHeapFree(void*);
int fileTableFlagsOfName(const char*);
void* procCreate(u8*, void*);
void* heapAllocMain(int);
void fn_802910CC(char*, const char*, int);
void* residentFileLoadLinkedFlags(u8*, int);
void* residentSymbolFind(const char*);
char* fn_80291314(const char*, int);
int fn_80291C44(const char*, const char*);
u8* saveSystemBlockAddress();
int fn_80290D04(char*, int, const char*, ...);
void filePreloadByName(char*, int);
void* nodeTableFindByName(const char*);
#if TARGET_PC
FE10_PROTO struct ItemRec * chapterRecordByName(p32arg);
#else
int chapterRecordByName(int);
#endif
void nodeDestroy(void*);
void tplLoadAndBind(void*, char*);
f32 easeValue(int, f32, f32, f32, f32);
#if TARGET_PC
void moviePlayerDrawScaled(MovProc* p, const Color* cp, int a, int b, f32 f);
#else
void moviePlayerDrawScaled(MovProc* p, Color c, int a, int b, f32 f);
#endif

void moviePlayerStart(MovProc* p) {
    lbl_804CB700 |= 0x200000;
    displayRenderModeGet();
    moviePlayerInit(1);
    if (moviePlayerOpenFile(p->name, 0, soundOutputModeGetLocked() == 3) == 0) {
        procScriptGotoState(p, 0x63);
        return;
    }
    moviePlayerGetVideoInfo(&p->w);
    moviePlayerGetAudioInfo(p->o40);
    p->o30 = heapAllocFileCacheMode(-moviePlayerGetBufferSize(), lbl_804CA488, 0);
    if (p->o30 == 0) {
        procScriptGotoState(p, 0x63);
        return;
    }
    moviePlayerSetBuffer(p->o30);
    p->o50 = 0;
    if (moviePlayerStartTransfer(0, p->b58 != 0, 0) == 0) {
        procScriptGotoState(p, 0x63);
        return;
    }
    moviePlayerSetVolume(1.27f * p->o54, 0);
    moviePlayerPlay();
}

static inline BOOL IsEnd(MovProc* p) {
    BOOL r = 0;
    if (p->b58 == 0) {
        r = moviePlayerGetState() == 3;
    }
    return r;
}

static inline void BarTop() {
    gfxDrawBegin(1);
    {
        int h = 0x34;
        gfxSetQuadRect(0.0f, 0.0f, 608.0f, h);
    }
    gfxSetColourPacked(k1);
    gfxDrawEnd();
}

static inline void BarBottom() {
    gfxDrawBegin(1);
    {
        int y = 0x18C;
        gfxSetQuadRect(0.0f, y, 608.0f, 448.0f);
    }
    gfxSetColourPacked(k2);
    gfxDrawEnd();
}

static inline void Bars() {
    BarTop();
    BarBottom();
}

void moviePlayerUpdate(MovProc* p);

void moviePlayerDrawScaled(MovProc* p,
#if TARGET_PC   /* draw-queue callback (drawQueuedObject case 12): the colour arrives by address (Wii ABI) */
const Color* cp,
#else
Color c,
#endif
int a, int b, f32 f) {
#if TARGET_PC
    Color c = *cp;
#endif
    void* v = displayRenderModeGet();
    c.r = (c.r * b) >> 7;
    c.g = (c.g * b) >> 7;
    c.b = (c.b * b) >> 7;
    c.a = (c.a * (a + 1)) >> 8;
    if (widescreenFlagGet() == 0 && p->b59) {
        moviePlayerDrawFrame(v, 0, 0x34, f, c, p->w, p->h - 0x68);
    } else {
        moviePlayerDrawFrame(v, 0, 0, f, c, p->w, p->h);
    }
    moviePlayerDrawDoneCallback();
}

void moviePlayerDestroy(MovProc* p) {
    lbl_804CB700 &= ~0x200000;
    moviePlayerStop();
    moviePlayerCloseFile();
    moviePlayerShutdown();
    if (p->name) {
        heapFreeMainTwin(p->name);
        p->name = 0;
    }
    if (p->o30) {
        gameHeapFree(p->o30);
        p->o30 = 0;
    }
}

static inline s8 Lang() {
    return saveSystemBlockAddress()[0x1BC8];
}

static inline const char* LangStr() {
    s8 l = Lang();
    return l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0;
}

static inline void CapCreate(MovProc* p, const char* s) {
    u32 i;
    u32 cnt;
    CapName* n;
    CapMain* c;
    c = (CapMain*)procCreate(lbl_80383C70, p);
    c->o30 = 0;
    c->o34 = residentFileLoadLinkedFlags(lbl_80383D28, 0x80);
    c->o38 = 0;
    c->o3C = 0;
    c->t = 0;
    {
        u32* t = (u32*)residentSymbolFind(lbl_80383D18);
#if TARGET_PC
        cnt = fe10_ld32(t); /* caption list: big-endian */
#else
        cnt = t[0];
#endif
        n = (CapName*)(t + 1);
    }
    for (i = 0; i < cnt; i++, n++) {
        if (fn_80291C44(n->name, fn_80291314(s, '/') + 1) == 0) {
            c->o30 = (char*)heapAllocMain(0x100);
            {
                const char* l = LangStr();
#if TARGET_PC
                fn_80290D04(c->o30, 0xFF, lbl_804CA48C, (const char*)n->e[0], l, (const char*)n->e[1]);
#else
                fn_80290D04(c->o30, 0xFF, lbl_804CA48C, n->e[0], l, n->e[1]);
#endif
            }
            c->o30[0xFF] = 0;
            if (fileTableFlagsOfName(c->o30) != 0x40000) {
                filePreloadByName(c->o30, 0x2080);
                c->o3C = n->e + 2;
                break;
            }
        }
    }
    if (c->o3C == 0) {
        procScriptGotoState(c, 2);
    }
}

void moviePlayWithCaptions(const char* name, u8 a, u8 b);

void moviePlayWithCaptionsVolume(const char* name, int vol, u8 a, u8 b);

void movieVolumeMute() { moviePlayerSetVolume(0, 100); }

void movieStopRequest() {
    void* p = nodeTableFindByName(lbl_80366474 + 0xC);
    if (p) {
        procScriptGotoState(p, 0x63);
    }
}

int movieIsPlaying() {
    MovProc* p = (MovProc*)nodeTableFindByName(lbl_80366474 + 0xC);
    if (p == 0) {
        return 0;
    }
    return !IsEnd(p);
}

int movieProcIsActive() { return nodeTableFindByName(lbl_80366474 + 0xC) != 0; }

void chapterNamePlayLoad(ChapProc* p) {
    p->t = 0;
    p->o34 = 0;
    if (chapterRecordByName(p->o30) == 0) {
        nodeDestroy(p);
        return;
    }
#if TARGET_PC
    if (widescreenFlagGet() == 0) {
        fn_80290D04(p->s44, 0x3F, lbl_80366474 + 0x14, LangStr(), (const char*)fe10_p32((u32)(p->o30 + 1)));
    } else {
        fn_80290D04(p->s44, 0x3F, lbl_80366474 + 0x14, LangStr(), (const char*)fe10_p32((u32)(p->o30 + 1)));
    }
#else
    if (widescreenFlagGet() == 0) {
        fn_80290D04(p->s44, 0x3F, lbl_80366474 + 0x14, LangStr(), p->o30 + 1);
    } else {
        fn_80290D04(p->s44, 0x3F, lbl_80366474 + 0x14, LangStr(), p->o30 + 1);
    }
#endif
    p->b83 = 0;
    tplLoadAndBind(&p->o34, p->s44);
}

void chapterNamePlayUpdate(ChapProc* p) {
    p->t++;
    p->x = 0x40;
    if (p->t < 120.00001f) {
        p->b84 = 0;
    }
    if (p->t >= 120.00001f && p->t <= 210.00002f) {
        p->b85 = 8;
        p->y = easeValue(4, 156.0f, 116.0f, p->t - 120.00001f, 90.0f);
        p->b84 = easeValue(0, 0.0f, 255.0f, p->t - 120.00001f, 90.0f);
    }
    if (p->t >= 360.0f && p->t <= 480.00003f) {
        p->b84 = easeValue(0, 255.0f, 0.0f, p->t - 360.0f, 120.00001f);
    }
    if (p->t > 480.00003f) {
        nodeUnblock(p);
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 0.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateLoadSheetTexture(p->o34, 0, 0x11);
    drawStateWidescreenSqueeze(1);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(p->x, p->y, 0.0f, 0.0f);
    {
        int w = 0x1E0;
        int h = 0xA0;
        gfxSetQuadCorner1(p->x + 0x1E0, p->y + 0xA0, w, h);
    }
    gfxSetColour(0xFF, 0xFF, 0xFF, p->b84);
    gfxDrawEnd();
}
}
