#include "game/names.h"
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
#if TARGET_PC
struct Cap {   /* file data (caption_data.bin): big-endian */
    FE10_BES32 id;
    FE10_BES32 x4;
    FE10_BES32 x8;
    FE10_BES32 xC;
    FE10_BES32 x10;
};
#else
struct Cap {
    int id;
    int x4;
    int x8;
    int xC;
    int x10;
};
#endif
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
#if TARGET_PC
void* fn_80305DEC(Tex*);   /* GXGetTexObjData */
u32 fn_80305E20(Tex*);     /* GXGetTexObjFmt */
int fe10_movie_subtitle(void* obj, const void* texels, int w, int h, int fmt);   /* fe10/hdmovie.h */
u32 fe10_movie_subtitle_tick(int first);                      /* moviesubs.cpp: frame of the phase, from 1 */
void fe10_movie_subtitle_next(f32 frames, int line_end);
/* host: the lines follow the pictures of the movie, not the count of game frames */
#define CAP_TICK(p, first) fe10_movie_subtitle_tick(first)
#define CAP_NEXT(d, end) fe10_movie_subtitle_next(d, end);
#else
#define CAP_TICK(p, first) p->t + 1   /* no extra tokens for MWCC (tools/port/ppcheck.py) */
#define CAP_NEXT(d, end)
#endif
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


int iconSheet24PictureIndex() { return 0; }
int iconSheet24Columns() { return 0x20; }
int iconSheet24CellWidth() { return widescreenFlagGet() ? 18.331657f : 24.0f; }
int iconSheet24CellHeight() { return 0x18; }
int tileSpriteSheetSlot88() { return 0x18; }
int tileSpriteSheetSlot84ByLang() { return widescreenFlagGet() ? 18.331657f : 24.0f; }
int iconSheet24Rows() { return 0xA; }
int iconSheet24TextureHeight() { return 0xF0; }
int iconSheet24TextureWidth() { return widescreenFlagGet() ? 586.61304f : 768.0f; }
int iconSheet32CellHeight() { return 0x20; }
int iconSheet32CellWidth() { return widescreenFlagGet() ? 24.442211f : 32.0f; }
int tileSpriteSheetSlotA4() { return 0x20; }
int tileSpriteSheetSlotA0ByLang() { return widescreenFlagGet() ? 24.442211f : 32.0f; }
int iconSheet32Rows() { return 3; }
int iconSheet32Columns() { return 0x20; }
int iconSheet32TextureHeight() { return 0x60; }
int iconSheet32TextureWidth() { return widescreenFlagGet() ? 782.15076f : 1024.0f; }
int iconSheet32PictureIndex() { return 1; }
u8* windowIconFileName() { return widescreenFlagGet() ? lbl_80383A88 : lbl_80383A78; }
u8* windowIconFileNameAlt() { return widescreenFlagGet() ? lbl_80383AB0 : lbl_80383AA0; }

Unit* armyUnitRecordFromIndex(TileEntry* e) {
    int u = e->unit;
    if (u) {
        return &lbl_804CB810[u - 1];
    }
    return 0;
}

void pairListInit(TileList* l) {
    l->n = 0;
    l->cur = 0;
    l->e[0].x = -1;
}

static inline TileEntry* ListGet(TileList* l, int i) {
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}

int pairListFirstTerrainGroup(TileList* l) {
    int r = 0;
    int i;
    for (i = 0; i < l->n; i++) {
        int t = mapCellTerrainGroup(&lbl_803EC898, ListGet(l, i)->x, (s8)*(u8*)&ListGet(l, i)->y);
        if (r == 0) {
            r = t;
        } else if (r != t) {
            break;
        }
    }
    return r;
}

TileEntry* recordListAppendEmpty(TileList* l) {
    TileEntry* e = &l->e[l->n++];
    e->x = 0;
    e->y = 0;
    e->unit = 0;
    e->p4 = 0;
    e->p8 = 0;
    e->pC = 0;
    e->p10 = 0;
    l->e[l->n].x = -1;
    return e;
}

TileEntry* recordListAppendInit(TileList* l, s8 x, s8 y, u8 unit, void* p) {
    TileEntry* e = &l->e[l->n++];
    e->x = 0;
    e->y = 0;
    e->unit = 0;
    e->p4 = 0;
    e->p8 = 0;
    e->pC = 0;
    e->p10 = 0;
    l->e[l->n].x = -1;
    e->x = x;
    e->y = y;
    e->unit = unit;
    e->p4 = p;
    return e;
}

TileEntry* recordListFindByPair(TileList* l, s8 x, s8 y) {
    int i;
    for (i = 0; i < l->n; i++) {
        if (x == l->e[i].x && y == l->e[i].y) {
            return &l->e[i];
        }
    }
    return 0;
}

TileEntry* recordListAt(TileList* l, int i) {
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}

TileEntry* recordListCurrent(TileList* l) {
    int i = l->cur;
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}

void recordListCursorAdvance(TileList* l) { l->cur++; }
void recordListTruncateAtCursor(TileList* l) { l->n = l->cur; }

void targetCursorShowTargets() {
    int i;
    mapPlaneFill(&lbl_803EC898, 6, -1);
    mapPlaneFill(&lbl_803EC898, 9, 0);
    for (i = 0; i < lbl_803E7320.n; i++) {
        TileEntry* e = ListGet(&lbl_803E7320, i);
        lbl_803EC898.g4[e->x + (e->y << 6)] = 1;
    }
    moveLimitViewStart();
}

void targetCursorEnd() { moveLimitViewStop(); }

int targetCursorConfirm(Menu*, MapSelProc* p) {
    TileEntry* e = p->e40;
    if (e == 0) {
        return 0x10;
    }
    s8 x = e->x;
    s8 y = e->y;
    lbl_803CA870.x = x;
    lbl_803CA870.y = y;
    if (e->unit) {
        lbl_803CA870.unit = armyUnitRecordFromIndex(e);
    }
    return 5;
}

int targetCursorCancel() {
    lbl_803CAB38.b92C = 0xF;
    return 9;
}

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

void gridSelectorCursorUpdate(Menu* m, MapSelProc* p) {
    if ((lbl_804CB5B8->v34() & 0xF) == 0) {
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): only the tiles of this selection */
        {
            extern void fe10_mouse_select(int on);
            fe10_mouse_select(1);
            mapCursorUpdate();
            fe10_mouse_select(0);
        }
#else
        mapCursorUpdate();
#endif
        f32 y = lbl_803CAB38.y;
        f32 x = lbl_803CAB38.x;
        SetPos(p, x, y);
    } else {
        TileEntry* n = 0;
        TileEntry* cur = p->e44;
        if (lbl_804CB5B8->v3C() & 9) {
            n = cur->left;
        }
        if (lbl_804CB5B8->v3C() & 6) {
            n = cur->right;
        }
        if (n == 0 || n == cur) {
            return;
        }
        s8 ix = n->x;
        s8 iy = n->y;
        SetPos(p, 0.5f + ix, 0.5f + iy);
        mapCursorSetTilePos(&lbl_803CAB38, n->x, n->y);
        soundSfxStart(lbl_80366400, 0.0f);
        p->e40 = n;
        if (n) {
            p->e44 = n;
        }
    }
    if (Moved(p)) {
        m->v1C(p);
    }
}

void targetCursorMapCursorAnimate() { mapCursorAnimateAndPlace(); }

void cursorUpdateTick(MapSelProc* p) {
    u8 r = 0;
    if (p->e40 == 0) {
        p->menu->count = 0;
    } else {
        p->menu->count++;
    }
    if (lbl_804CB700 & 0x80) {
        p->menu->v28(p);
    } else {
        p->menu->v24(p);
        p->menu->v28(p);
        if (lbl_804CB5B8->v48() & 0x400) {
            r = p->menu->v14(p);
        } else if (lbl_804CB5B8->v48() & 0x800) {
            r = p->menu->v18(p);
        }
    }
    lbl_804CB728 = r;
    if (r & 4) {
        soundSfxStart(p->menu->v30(), 0.0f);
    }
    if (r & 8) {
        soundSfxStart(lbl_80366400 + 0x19, 0.0f);
    }
    if (r & 0x10) {
        soundSfxStart(lbl_80366400 + 0x29, 0.0f);
    }
    if (r & 1) {
        procScriptGotoState(p, 0x63);
    }
}

int procCursorInputStepForward(MapSelProc* p) { return p->menu->v10(p); }
int procCursorInputDrawForward(MapSelProc* p) { return p->menu->v2C(p); }

static inline TileEntry* First() {
    if (0 >= lbl_803E7320.n) {
        return 0;
    }
    return &lbl_803E7320.e[0];
}

SelProc* cursorProcSpawn(Menu* m, void* parent);

void cursorSlideInEase(int* a, int* b, int* c, int* d) {
    int t;
    *c = 0;
    t = *a;
    t += 1;
    if (t > 8) {
        t = 8;
    }
    *b = easeValue(6, -64.0f, 0.0f, t, 8.0f);
    *d = easeValue(0, 0.0f, 255.0f, t, 8.0f);
}

static inline const char* MsgGet(const char* s) {
    const char* p = residentSymbolFind(s);
    if (p == 0) {
        p = s;
    } else if (*p == 0x40) {
        p = messageGlyphExpand(p + 1);
    }
    return p;
}

const char* messageTextResolve(const char* s) { return MsgGet(s); }

const char* messageTextResolveFormatted(const char* s, int fm) {
    char buf[0x80];
    if (fm == 0) {
        return MsgGet(s);
    }
    fn_80290D04(buf, 0x80, lbl_80366438, s);
    if (residentSymbolFind(buf) == 0) {
        return MsgGet(s);
    }
    return MsgGet(buf);
}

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

int messageGlyphExpandedLength(const char* s) {
    MsgVar* tbl = lbl_803E8D28;
    int n = 0;
    while (*s) {
        if (*s == '@') {
            s++;
            switch (*s) {
            case '@':
                s++;
                n++;
                continue;
            case '{': {
                int i = (s8)s[1] - '0';
                s += 3;
                n += tbl[i].len;
                continue;
            }
            case '[': {
                int i = s[1];
                s += 3;
                n += strlen(messageControlGlyphLookup(i));
                continue;
            }
            default:
                n++;
                break;
            }
        }
        if (IsSjis((const u8*)s)) {
            n += 2;
            s += 2;
        } else {
            n++;
            s++;
        }
    }
    return n;
}

char* messageArgSetInt(int i, int v) {
    MsgVar* e = &lbl_803E8D28[i];
    fn_80291CEC(v, e->str, 10);
    e->len = strlen(e->str);
    return e->str;
}

void messageArgSetString(int i, const char* s) {
    MsgVar* e = &lbl_803E8D28[i];
    e->len = strlen(s);
    strcpy(e->str, s);
}

const char* messageControlGlyphLookup(int c) {
    const char* r = 0;
    switch (c) {
    case 0x41: r = controlGlyphA(); break;
    case 0x42: return controlGlyphB();
    case 0x58: return controlGlyphX();
    case 0x59: return controlGlyphY();
    case 0x4C: return controlGlyphL();
    case 0x52: return controlGlyphR();
    case 0x5A: return controlGlyphZ();
    case 0x50:
    case 0x53: return controlGlyphStart();
    case 0x64: return controlGlyphLowerD();
    case 0x73: return controlGlyphLowerS();
    case 0x7C: return controlGlyphBar();
    case 0x2D: return controlGlyphMinus();
    case 0x2B: return controlGlyphPlus();
    case 0x43: return controlGlyphC();
    case 0x6C: return controlGlyphLowerL();
    case 0x5F: r = controlGlyphUnderscore(); break;
    }
    return r;
}

char* messageGlyphExpand(const char* s);

char* messageFilePathBuild(const char* name) {
    s8 lang = languageSlotFromSystemConfig();
    fn_80290DDC(lbl_803E8E38, lbl_80366438 + 6, lang >= 0 ? lbl_8037AB10[lang] : lbl_804CA0C0, name);
    if (fileTableFlagsOfName(lbl_803E8E38) == 0x40000) {
        fn_80290DDC(lbl_803E8E38, lbl_80366438 + 0x10, name);
    }
    return lbl_803E8E38;
}

void movieCaptionProcNop() {}

void procMovieCaptionDtor(CapProc* p) {
    if (p->o30) {
        heapFreeMainTwin(p->o30);
        p->o30 = 0;
    }
    if (p->o34) {
        residentFileReleaseRef(p->o34);
        p->o34 = 0;
    }
    if (p->o38) {
        tplRelease(&p->o38);
    }
}

static inline void ImgDraw(Img* i, u8 a) {
#if TARGET_PC   /* host: subtitles can be switched off, and are sharpened over a replacement movie */
    if (!fe10_movie_subtitle(&i->t, fn_80305DEC(&i->t), i->w, i->h, (int)fn_80305E20(&i->t))) return;
#endif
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

void movieCaptionFadeOutUpdate(CapProc* p) {
    Cap* c = p->cap;
    f32 d = c->x10 / 16.666666f;
    if (d <= (f32)(p->t = CAP_TICK(p, 0))) {
        CAP_NEXT(d, 1)
        p->t = 0;
        p->cap++;
        if (p->cap->id >= 0) {
            procScriptGotoState(p, 1);
        } else {
            procScriptGotoState(p, 2);
        }
    } else {
        f32 v = easeValue(0, 1.0f, 0.0f, p->t, p->cap->x10 / 16.666666f);
        Tex t;
        tplGetTextureObject(p->o38, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 255.9f * v);
    }
}

void movieCaptionHoldUpdate(CapProc* p) {
    Cap* c = p->cap;
    f32 d = c->xC / 16.666666f;
    if (d <= (f32)(p->t = CAP_TICK(p, 0))) {
        CAP_NEXT(d, 0)
        p->t = 0;
        Tex t;
        tplGetTextureObject(p->o38, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 0xFF);
        nodeUnblock(p);
    } else {
        Tex t;
        tplGetTextureObject(p->o38, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 0xFF);
    }
}

void movieCaptionFadeInUpdate(CapProc* p) {
    Cap* c = p->cap;
    f32 d = c->x8 / 16.666666f;
    if (d <= (f32)(p->t = CAP_TICK(p, 0))) {
        CAP_NEXT(d, 0)
        p->t = 0;
        Tex t;
        tplGetTextureObject(p->o38, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 0xFF);
        nodeUnblock(p);
    } else {
        f32 v = easeValue(0, 0.0f, 1.0f, p->t, p->cap->x8 / 16.666666f);
        Tex t;
        tplGetTextureObject(p->o38, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 255.9f * v);
    }
}

void movieCaptionLoadUpdate(CapProc* p) {
    Cap* c = p->cap;
    if (c->x4 / 16.666666f <= (f32)(p->t = CAP_TICK(p, p->o38 == 0 && p->t == 0))) {
        if (p->o38 == 0) {
            tplLoadAndBindFlags(&p->o38, p->o30, 0x2080);
        }
        CAP_NEXT(c->x4 / 16.666666f, 0)
        p->t = 0;
        nodeUnblock(p);
    }
}
}
