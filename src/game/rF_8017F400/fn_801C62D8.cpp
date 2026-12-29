#include "game/names.h"
/* unitInfoMenuCursorMove (0x118): exact (round m12). Moves the base-menu cursor one step in direction dir, skipping
   entries that unitInfoMenuEntryEnabled rejects (falls back to the entry's default link, gives up after 10 steps).
   From equiv/fn_801BC88C.cpp (which also holds tplEntryQuadDraw). Levers:
   - no `tbl` local: the page is read through the accessor inline Page(d) = &lbl_8038A038[d->page] at all four
     sites, which gives `lis r5 / addi r29,r5` and ranks the hoisted table base below old (r31) and d (r30);
   - the fallback link is the plain member read `Page(d)->e[cur].x0C` (not hand-made pointer arithmetic);
   - all locals at the top in the order old, nx, cur, i (hill climb). */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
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
extern Pad* lbl_804CB5B8;
typedef struct BLink {
    f32 x, y;         /* 0x00 */
    u8 next[4];       /* 0x08 */
    s8 x0C;           /* 0x0C */
    u8 type;          /* 0x0D */
    u8 pad0E[2];
    const char* help; /* 0x10 */
} BLink;
typedef struct BPage { BLink e[27]; } BPage;
typedef struct Slot { struct { u8 pad[0x1F]; u8 x1F; }* p; u8 pad[4]; } Slot;
typedef struct UMdlNode { u8 pad[8]; u16 x8; u8 padA[0xE]; u32 x18; } UMdlNode;
typedef struct UMdl { u8 pad[0x30]; UMdlNode* n; } UMdl;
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
typedef struct BProc {
    u8 pad[0x30];
    BData* d;
    int x34; u8* x38; void (*x3C)(void*); void* x40;
} BProc;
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









static inline BPage* Page(BData* d) { return &lbl_8038A038[d->page]; }
void unitInfoMenuCursorMove(BData* d, int dir) {
    int old;
    int nx;
    int cur;
    int i;
    old = d->sel;
    cur = (s8)Page(d)->e[old].next[dir];
    if (cur != -1) {
        for (i = 0;; i++) {
            if (i >= 10) cur = old;
            if (unitInfoMenuEntryEnabled(d, cur)) break;
            nx = (s8)Page(d)->e[cur].next[dir];
            if (nx == -1) nx = Page(d)->e[cur].x0C;
            cur = nx;
        }
        d->sel = cur;
        unitInfoMenuShowEntryHelp(d, &Page(d)->e[cur]);
        if (old != cur) soundSfxStart(lbl_8036E118 + 0x2A2, 0.0f);
    }
}
}
