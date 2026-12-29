#include "game/names.h"
/* menuNodeDrawSelectedRow: functionally equal (regs, 19 of 107 words differ in registers only). Helpers from fn_800D4528.cpp (exported bodies removed), body from wip/fn_800D4528.cpp. */
#include "game/rK_800CF8BC/menu.h"

#pragma use_lmw_stmw on

struct Color {
    u8 r, g, b, a;
};

struct HelpWin {
    u32 flags;
    u8 pad4[0x100];
};
extern HelpWin lbl_8041EB20;
extern u8 lbl_80383ED0[];
extern u8 lbl_80383F10[];
extern u32 lbl_804CB700;
extern u8 lbl_804CB728;
extern int lbl_804CB72C;

static const Color k0a = {0, 0, 0, 0xFF};
static const Color k0b = {0, 0, 0, 0x40};
static const Color k0c = {0, 0, 0, 0xFF};
static const Color k0d = {0, 0, 0, 0x40};
static const Color k1a = {0xC8, 0, 0, 0xFF};
static const Color k1b = {0xC8, 0, 0, 0xFF};

extern "C" {
int helpWindowIsOpen(HelpWin*);
ItemProc* nodeTableAt(u8);
u8 nodeTableIndexOf(ItemProc*);
f32 gfxGetDepth();
void gfxSetDepth(f32);
void gfxResetState();
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void*, int);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(int);
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void drawStateQuadFinish(int);
void gfxSetVertexColours(Color, Color, Color, Color);
void gfxDrawEnd();
void helpWindowShowText(HelpWin*, const char*, f32, f32);
void helpWindowShowItem(HelpWin*, const char*, f32, f32);
void helpWindowOpenFromList(HelpWin*, MenuProc*, const char*, f32, f32);
void helpWindowOpenForItem(HelpWin*, MenuProc*, const char*, f32, f32);
void helpWindowClose(HelpWin*);
void soundSfxStart(const char*, f32);
void nodeUnblock(void*);
void nodeTableForEachWithDescriptor(u8*, void*);
void nodeDestroy(void*);
void* procCreate(u8*, void*);
MenuProc* procChildSpawnByPriority(u8*, void*);
void menuNodeRowsBuild(MenuProc*, MenuDef*);
void unitSetHp(void*, int);
void cursorMoveToUnit(void*, int);
void rectSolidLoadNop();

void rectTextLoadNop();

void rectElementUnloadNop();

void rectKind4DrawNop();

int menuCancelCloseHelpOrFinish();

int menuHelpButtonToggle();


static inline BOOL ItemEq(ItemProc* a, ItemProc* b) {
    return a == b;
}
void menuNodeDrawRows(MenuDef*, MenuProc* p);


static inline BOOL Paused(MenuProc* p) {
    return p->lockCnt || p->pause;
}

#pragma use_lmw_stmw off

void menuNodeDrawCursorQuad(MenuDef*, MenuProc* p);

#pragma use_lmw_stmw on

static inline ItemProc* Cur(MenuProc* p) { return nodeTableAt(p->items[p->cur]); }

void menuNodeDrawSelectedRow(MenuDef*, MenuProc* p);
void menuNodeInputCursorUpDown(MenuDef* m, MenuProc* p);

void menuNodeInputLeftRight(MenuDef*, MenuProc* p);

void menuNodeInputMove(MenuDef* m, MenuProc* p);

u8 menuNodeInputSelect(MenuDef*, MenuProc* p);

void menuNodeUpdate(MenuProc* p);

void menuNodeSlot3CForwardS18(MenuProc* p);

int menuNodeSlot3CForwardS8C(MenuProc* p);

void animStateFlagClear(MenuProc* p);

void animStateSetTwo(MenuProc* p);


static inline int MenuH(MenuDef* m, s8 n) {
    return m->v5C() * n + m->v4C();
}

MenuProc* menuNodeCreate(MenuDef* m, void* parent, int layer);
int menuNodeReturnZero();

int menuNodeCallSlot24(MenuItem* i);

MenuProc* menuNodeChainLastSameKind(MenuProc* p);

void menuNodeRebuildRows(MenuProc* p);


void menuNodeRowsBuild(MenuProc* p, MenuDef* m);
f32 menuNodeOpenCloseProgress(MenuProc* p);

void menuNodeCountIncrement();

s16 menuNodeDefaultPosX();

s16 menuNodeDefaultPosY();

void menuNodeUnblockThunk(void* p);

void menuNodesUnblockAll();

void menuNodeSlot18Nop();

int menuNodeDefaultCloseFrames();

int menuNodeDefaultInsetY();

void menuNodeSlot14Nop();

void menuNodeSlot1CNop();

int menuNodeDefaultOpenFrames();

int menuNodeDefaultInsetX();


#if TARGET_PC
struct Sel {
    FE10_P32(u8) unit;
    u8 pad4[2];
    s16 x6;
};
#else
struct Sel {
    u8* unit;
    u8 pad4[2];
    s16 x6;
};
#endif
void effectActorSetUnitHp(Sel* s);

void effectActorCursorToUnit(Sel* s);

}

/* ---- from rK_800CF8BC/wip/fn_800D4528.cpp ---- */
extern "C" {
/* menuNodeDrawSelectedRow: ['DIFF menuNodeDrawSelectedRow: 19 of 107 words differ'] */
void menuNodeDrawSelectedRow(MenuDef*, MenuProc* p) {
    s16 y = Cur(p)->y;
    if (p->curY < 0) {
        p->curY = y;
    } else {
        p->curY = (p->curY + y) / 2;
    }
    gfxStateBegin();
    transformSetTranslateScale(p->x, p->y, p->def->v70() - 1.0f, 1.0f);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    {
        f32 h = (s16)p->def->v5C();
        gfxSetQuadRect(0.0f, p->curY, p->w, h);
    }
    drawStateQuadFinish(0);
    {
        Color z;
        *(u32*)&z = 0;
        gfxSetVertexColours(z, z, k1a, k1b);
    }
    gfxDrawEnd();
}
}
