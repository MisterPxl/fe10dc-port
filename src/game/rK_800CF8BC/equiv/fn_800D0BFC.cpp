#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): messageGlyphExpand. Self-contained. fn_800CF8BC.cpp with exported bodies removed plus the draft from wip/fn_800CF8BC.cpp. Moved (harmless): li r28,0x40 and the addi of lbl_803E8D28 swapped in the loop setup. */
#include "game/rK_800CF8BC/types.h"
#include "game/rH_80112B48/map.h"
#include "game/rH_80112B48/unit.h"

#pragma use_lmw_stmw on

extern Map lbl_803EC898;
extern TileList lbl_803E7320;
extern char lbl_80366400[];
extern u32 lbl_804CB700;
extern u8 lbl_804CB728;
extern u8 lbl_80383A78[];
extern u8 lbl_80383A88[];
extern u8 lbl_80383AA0[];
extern u8 lbl_80383AB0[];

#if TARGET_PC
struct Act {
    u8 pad0[4];
    FE10_P32(Unit) unit;
    u8 pad8[0x13 - 8];
    s8 x;
    s8 y;
    u8 pad15[0x130 - 0x15];
};
#else
struct Act {
    u8 pad0[4];
    Unit* unit;
    u8 pad8[0x13 - 8];
    s8 x;
    s8 y;
    u8 pad15[0x130 - 0x15];
};
#endif
extern Act lbl_803CA870;

struct Fl {
    u8 pad[0x92C];
    u8 b92C;
    u8 pad92D[0x934 - 0x92D];
    f32 f934;
    f32 f938;
    u8 pad93C[0x944 - 0x93C];
    f32 x;
    f32 y;
};
extern Fl lbl_803CAB38;

struct MsgVar {
    int len;
    char str[0x40];
};
extern MsgVar lbl_803E8D28[];
extern char lbl_803E8528[0x800];
extern char lbl_803E8E38[];
extern char* lbl_804CA480;
extern char lbl_804CA0C0[8];
extern char lbl_80366438[];
extern const char* lbl_8037AB10[];

struct Tex {
    u32 w[8];
};
struct Img {
    Tex t;
    u16 w;
    u16 h;
};
struct Cap {
    int id;
    int x4;
    int x8;
    int xC;
    int x10;
};
#if TARGET_PC
struct CapProc {
    u8 proc[0x30];
    FE10_P32(void) o30;
    FE10_P32(void) o34;
    FE10_P32(void) o38;
    FE10_P32(Cap) cap;
    u32 t;
};
#else
struct CapProc {
    u8 proc[0x30];
    void* o30;
    void* o34;
    void* o38;
    Cap* cap;
    u32 t;
};
#endif
struct SelProc : MapSelProc {
    s8 b48;
    s8 b49;
};

extern u8 lbl_80383AC8[];

extern "C" {
int widescreenFlagGet();
u8 mapCellTerrainGroup(Map*, int, int);
void mapPlaneFill(Map*, int, int);
void moveLimitViewStart();
void moveLimitViewStop();
void mapCursorUpdate();
void mapCursorSetTilePos(Fl*, f32, f32);
void soundSfxStart(const char*, f32);
void mapCursorAnimateAndPlace();
SelProc* spriteCreateActive(u8*, void*);
#if TARGET_PC
FE10_PROTO SelProc* procCreate(u8*, p32arg);
#else
SelProc* procCreate(u8*, int);
#endif
f32 easeValue(int, f32, f32, f32, f32);
char* residentSymbolFind(const char*);
int fn_80290D04(char*, int, const char*, ...);
int fn_80290DDC(char*, const char*, ...);
int strlen(const char*);
char* strcpy(char*, const char*);
void fn_80291CEC(int, char*, int);
int fileTableFlagsOfName(const char*);
s8 languageSlotFromSystemConfig();
void heapFreeMainTwin(void*);
void residentFileReleaseRef(void*);
void tplRelease(void*);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void tplLoadAndBindFlags(void*, void*, int);
void tplGetTextureObject(void*, Tex*, int);
u16 fn_80305DF8(Tex*);
u16 fn_80305E0C(Tex*);
void gfxStateBegin();
void gfxStateEnd();
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(int);
void gfxSetRgbScale(int);
void drawStateWidescreenSqueeze(int);
void gfxStateLoadTexture(Tex*, int);
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetQuadUvRect(f32, f32, f32, f32);
void gfxSetAlpha(u8);
void gfxDrawEnd();
const char* controlGlyphA();
const char* controlGlyphB();
const char* controlGlyphX();
const char* controlGlyphY();
const char* controlGlyphL();
const char* controlGlyphR();
const char* controlGlyphZ();
const char* controlGlyphStart();
const char* controlGlyphLowerD();
const char* controlGlyphLowerS();
const char* controlGlyphBar();
const char* controlGlyphMinus();
const char* controlGlyphPlus();
const char* controlGlyphC();
const char* controlGlyphLowerL();
const char* controlGlyphUnderscore();
char* messageGlyphExpand(const char*);
int messageGlyphExpandedLength(const char*);
int iconSheet24PictureIndex();

int iconSheet24Columns();

int iconSheet24CellWidth();

int iconSheet24CellHeight();

int tileSpriteSheetSlot88();

int tileSpriteSheetSlot84ByLang();

int iconSheet24Rows();

int iconSheet24TextureHeight();

int iconSheet24TextureWidth();

int iconSheet32CellHeight();

int iconSheet32CellWidth();

int tileSpriteSheetSlotA4();

int tileSpriteSheetSlotA0ByLang();

int iconSheet32Rows();

int iconSheet32Columns();

int iconSheet32TextureHeight();

int iconSheet32TextureWidth();

int iconSheet32PictureIndex();

u8* windowIconFileName();

u8* windowIconFileNameAlt();

Unit* armyUnitRecordFromIndex(TileEntry* e);

void pairListInit(TileList* l);


static inline TileEntry* ListGet(TileList* l, int i) {
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}
int pairListFirstTerrainGroup(TileList* l);

TileEntry* recordListAppendEmpty(TileList* l);

TileEntry* recordListAppendInit(TileList* l, s8 x, s8 y, u8 unit, void* p);

TileEntry* recordListFindByPair(TileList* l, s8 x, s8 y);

TileEntry* recordListAt(TileList* l, int i);

TileEntry* recordListCurrent(TileList* l);

void recordListCursorAdvance(TileList* l);

void recordListTruncateAtCursor(TileList* l);

void targetCursorShowTargets();

void targetCursorEnd();

int targetCursorConfirm(Menu*, MapSelProc* p);

int targetCursorCancel();


static inline void SetPos(MapSelProc* p, f32 x, f32 y) {
    p->px = p->x;
    p->py = p->y;
    p->fx = x;
    p->fy = y;
    p->x = (int)p->fx;
    p->y = (int)p->fy;
    if (p->px != p->x || p->py != p->y) {
        TileEntry* e = recordListFindByPair(&lbl_803E7320, p->x, p->y);
        p->e40 = e;
        if (e) {
            p->e44 = e;
        }
    }
}

static inline BOOL Moved(MapSelProc* p) {
    return p->x != p->px || p->y != p->py;
}
void gridSelectorCursorUpdate(Menu* m, MapSelProc* p);

void targetCursorMapCursorAnimate();

void cursorUpdateTick(MapSelProc* p);

int procCursorInputStepForward(MapSelProc* p);

int procCursorInputDrawForward(MapSelProc* p);


static inline TileEntry* First() {
    if (0 >= lbl_803E7320.n) {
        return 0;
    }
    return &lbl_803E7320.e[0];
}

SelProc* cursorProcSpawn(Menu* m, void* parent);
void cursorSlideInEase(int* a, int* b, int* c, int* d);


static inline const char* MsgGet(const char* s) {
    const char* p = residentSymbolFind(s);
    if (p == 0) {
        p = s;
    } else if (*p == 0x40) {
        p = messageGlyphExpand(p + 1);
    }
    return p;
}
const char* messageTextResolve(const char* s);

const char* messageTextResolveFormatted(const char* s, int fm);


#define IS_SJIS(s) ((((u8)(s)[0] >= 0x81 && (u8)(s)[0] <= 0x9F) || ((u8)(s)[0] >= 0xE0 && (u8)(s)[0] <= 0xFC)) && (((u8)(s)[1] >= 0x40 && (u8)(s)[1] <= 0x7E) || ((u8)(s)[1] >= 0x80 && (u8)(s)[1] <= 0xFC)))

static inline BOOL IsSjis(const u8* s) {
    u8 c = s[0];
    if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        c = s[1];
        if ((c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFC)) {
            return 1;
        }
    }
    return 0;
}

const char* messageControlGlyphLookup(int c);
int messageGlyphExpandedLength(const char* s);

char* messageArgSetInt(int i, int v);

void messageArgSetString(int i, const char* s);

const char* messageControlGlyphLookup(int c);


char* messageGlyphExpand(const char* s);
char* messageFilePathBuild(const char* name);

void movieCaptionProcNop();

void procMovieCaptionDtor(CapProc* p);


static inline void ImgDraw(Img* i, u8 a) {
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 9.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxSetRgbScale(0x80);
    drawStateWidescreenSqueeze(1);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(&i->t, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect((0x260 - i->w) >> 1, 0x1B0 - i->h, i->w, i->h);
    gfxSetQuadUvRect(0.0f, 0.0f, 1.0f, 1.0f);
    gfxSetAlpha(a);
    gfxDrawEnd();
}
void movieCaptionFadeOutUpdate(CapProc* p);

void movieCaptionHoldUpdate(CapProc* p);

void movieCaptionFadeInUpdate(CapProc* p);

void movieCaptionLoadUpdate(CapProc* p);

}

#pragma use_lmw_stmw on
/* ---- from rK_800CF8BC/wip/fn_800CF8BC.cpp ---- */
extern "C" {


/* messageGlyphExpand: ['DIFF messageGlyphExpand: 2 of 112 words differ'] */
char* messageGlyphExpand(const char* s) {
    int len = messageGlyphExpandedLength(s);
    char* p = lbl_804CA480;
    if ((u32)(0x800 - (p - lbl_803E8528)) <= len) {
        p = lbl_803E8528;
        lbl_804CA480 = p;
    }
    char* start = p;
    while (*s) {
        if (*s == '@') {
            s++;
            switch (*s) {
            case '@':
                *p++ = '@';
                s++;
                continue;
            case '{': {
                s8 i = s[1];
                s += 3;
                MsgVar* e = &lbl_803E8D28[i - '0'];
                strcpy(p, e->str);
                p += e->len;
                continue;
            }
            case '[': {
                int i = s[1];
                s += 3;
                strcpy(p, messageControlGlyphLookup(i));
                p += strlen(messageControlGlyphLookup(i));
                continue;
            }
            default:
                *p++ = '@';
                break;
            }
        }
        if (IsSjis((const u8*)s)) {
            u8 a = s[0];
            u8 b = s[1];
            s += 2;
            p[0] = a;
            p[1] = b;
            p += 2;
        } else {
            *p++ = *s++;
        }
    }
    *p++ = 0;
    lbl_804CA480 = p;
    return start;
}
}
