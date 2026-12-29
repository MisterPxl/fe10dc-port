#include "game/names.h"
/* functionally equal (regs). Textured quad with flip flags (tplEntryQuadDraw) and unitInfoMenuCursorMove; helpers from ../fn_801BCB08.cpp, bodies from wip/fn_801BCB08.cpp */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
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
#if TARGET_PC
typedef struct BLink {
    f32 x, y;         /* 0x00 */
    u8 next[4];       /* 0x08 */
    s8 x0C;           /* 0x0C */
    u8 type;          /* 0x0D */
    u8 pad0E[2];
    FE10_P32(const char) help; /* 0x10 */
} BLink;
#else
typedef struct BLink {
    f32 x, y;         /* 0x00 */
    u8 next[4];       /* 0x08 */
    s8 x0C;           /* 0x0C */
    u8 type;          /* 0x0D */
    u8 pad0E[2];
    const char* help; /* 0x10 */
} BLink;
#endif
typedef struct BPage { BLink e[27]; } BPage;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Slot { struct Slot_p_t { u8 pad[0x1F]; u8 x1F; }; FE10_P32(Slot_p_t) p; u8 pad[4]; } Slot;
#else
typedef struct Slot { struct { u8 pad[0x1F]; u8 x1F; }* p; u8 pad[4]; } Slot;
#endif
typedef struct UMdlNode { u8 pad[8]; u16 x8; u8 padA[0xE]; u32 x18; } UMdlNode;
#if TARGET_PC
typedef struct UMdl { u8 pad[0x30]; FE10_P32(UMdlNode) n; } UMdl;
#else
typedef struct UMdl { u8 pad[0x30]; UMdlNode* n; } UMdl;
#endif
#if TARGET_PC
typedef struct BData {
    u8 pad[4];
    int x4;
    s16 t;      /* 0x08 */
    s8 page;    /* 0x0A */
    u8 pad0B;
    int sel;    /* 0x0C */
    int dir;    /* 0x10 */
    u8 x14; u8 pad15[3];
    f32 x18, x1C;
    u8 alpha;   /* 0x20 */
    u8 pad21[3];
    f32 x;      /* 0x24 */
    f32 y;      FE10_P32(Slot) items[6]; FE10_P32(u8) unit;   FE10_P32(void) x48;
    FE10_P32(UMdl) x4C;
    FE10_P32(UMdl) x50;
    FE10_P32(UMdl) x54;
    u8 pad58[8];
    f32 x60, x64;
    FE10_P32(UMdl) x68;
    f32 x6C, x70;
} BData;
#else
typedef struct BData {
    u8 pad[4];
    int x4;
    s16 t;      /* 0x08 */
    s8 page;    /* 0x0A */
    u8 pad0B;
    int sel;    /* 0x0C */
    int dir;    /* 0x10 */
    u8 x14; u8 pad15[3];
    f32 x18, x1C;
    u8 alpha;   /* 0x20 */
    u8 pad21[3];
    f32 x;      /* 0x24 */
    f32 y;      /* 0x28 */
    Slot* items[6]; /* 0x2C */
    u8* unit;   /* 0x44 */
    void* x48;
    UMdl* x4C;
    UMdl* x50;
    UMdl* x54;
    u8 pad58[8];
    f32 x60, x64;
    UMdl* x68;
    f32 x6C, x70;
} BData;
#endif
#if TARGET_PC
typedef struct BProc {
    u8 pad[0x30];
    FE10_P32(BData) d;
    int x34; FE10_P32(u8) x38; FE10_P32(void(void*)) x3C; FE10_P32(void) x40;
} BProc;
#else
typedef struct BProc {
    u8 pad[0x30];
    BData* d;
    int x34; u8* x38; void (*x3C)(void*); void* x40;
} BProc;
#endif
typedef struct GXColor2 { u8 r,g,b,a; } GXColor2;
extern BPage lbl_8038A038[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803C8E80[];
extern u8 lbl_8041EB20[];
extern char lbl_8036E118[];
extern const int lbl_8036E0C0[4];
extern void* tplGetEntry(void*, int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void renderTextureLoadFromTable(void*, void*, int, u16);
extern void gfxStateLoadSheetTexture(void*, void*, u16);
extern void gfxDrawBegin(int);
extern void gfxSetQuadDepth(f32);
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void gfxSetColourPacked(GXColor2);
extern void drawStateQuadFinish(int);
extern void gfxQuadRotateUvBackward(void);
extern void gfxQuadRotateUvForward(void);
extern void gfxDrawEnd(void);
extern void soundSfxStart(const char* s, f32 v);
extern void* heapAllocActive(u32 size, const char* tag, int arg);
extern void* memset(void* p, int c, u32 n);
extern void* unitGetFaceId(void*);
extern void* portraitCardCreate(void*, int);
extern void battleInitFromTableSingle(void*, void*, int);
extern u8* gameDataSettingsPtr(void* p);
extern UMdl* effectNodeCreateByNameOnScreen(const char*, void*);
extern void effectSetUniformSize(UMdl*, f32);
extern void effectSetPosition(UMdl*, f32, f32, f32);
extern void effectSetAngleZOrRandom(UMdl*, f32);
extern void effectSetPositionOnGround(UMdl*, int, int);
extern BOOL helpWindowIsOpen(void*);
extern BOOL fadeOverlayIsRunning(void);
extern void procScriptGotoState(void*, int);
extern BOOL unitInfoMenuEntryEnabled(BData*, int);
extern void helpWindowOpenFromList(void*, void*, const char*, f32, f32);
extern void unitInfoMenuShowEntryHelp(BData*, BLink*);
extern void helpWindowClose(void*);
extern void unitInfoMenuCursorMove(BData*, int);
extern void helpWindowShowItem(void*, void*, f32, f32);
extern void helpWindowShowText(void*, const char*, f32, f32);
extern const char* skillGetDescription(void*);
extern const char* personDescriptionText(void*);
extern const char* jobDescriptionText(void*);

extern void tplEntryQuadDraw(void* a, int b, GXColor2 c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);

extern void unitInfoSkillListCollect(BData*);
extern void tplEntryDrawScaledPulse(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc);
extern void tplEntryDrawRectPulse(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h);









extern u8* textColourGet(int);
extern void* lbl_804CB588;
typedef struct TexH { u16 x0, x2; } TexH;
static inline void Sprite(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    u8* p = textColourGet(col);
    GXColor2 c;
    void* arch;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    arch = lbl_804CB588;
    {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
    }
}




void tplEntryQuadDraw(void* a, int b, GXColor2 c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8) {
    void** t = (void**)tplGetEntry(a, b);
    if (fl & 1) { f32 s = f5; f5 = f7; f7 = s; }
    if (fl & 2) { f32 s = f6; f6 = f8; f8 = s; }
    gfxStateBegin();
    if (t[1] != 0) {
        renderTextureLoadFromTable(a, (void*)b, 0, (u16)d);
    } else {
        gfxStateLoadSheetTexture(a, (void*)b, (u16)d);
    }
    gfxStateEnd();
    gfxDrawBegin(2);
    gfxSetQuadDepth(0.0f);
    gfxSetQuadCorner0(f1, f2, f5, f6);
    gfxSetQuadCorner1(f3, f4, f7, f8);
    gfxSetColourPacked(c);
    drawStateQuadFinish(0);
    if (fl & 4) gfxQuadRotateUvBackward();
    if (fl & 8) gfxQuadRotateUvForward();
    gfxDrawEnd();
}



void unitInfoMenuCursorMove(BData* d, int dir) {
    int old = d->sel;
    BPage* tbl = lbl_8038A038;
    int i;
    int cur = (s8)tbl[d->page].e[old].next[dir];
    if (cur != -1) {
        for (i = 0;; i++) {
            if (i >= 10) cur = old;
            if (unitInfoMenuEntryEnabled(d, cur)) break;
            {
                int nx = (s8)tbl[d->page].e[cur].next[dir];
                if (nx == -1) nx = *(s8*)((u8*)tbl + (cur * 0x14 + d->page * 0x21C) + 0xC);
                cur = nx;
            }
        }
        d->sel = cur;
        unitInfoMenuShowEntryHelp(d, &lbl_8038A038[d->page].e[cur]);
        if (old != cur) soundSfxStart(lbl_8036E118 + 0x2A2, 0.0f);
    }
}





}
