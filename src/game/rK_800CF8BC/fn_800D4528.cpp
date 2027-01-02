#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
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

void rectSolidLoadNop() {}
void rectTextLoadNop() {}
void rectElementUnloadNop() {}
void rectKind4DrawNop() {}

int menuCancelCloseHelpOrFinish() { return helpWindowIsOpen(&lbl_8041EB20) ? 0x40 : 9; }
int menuHelpButtonToggle() { return helpWindowIsOpen(&lbl_8041EB20) ? 0x40 : 0x20; }

static inline BOOL ItemEq(ItemProc* a, ItemProc* b) {
    return a == b;
}

void menuNodeDrawRows(MenuDef*, MenuProc* p) {
    if (p->vis) {
#if TARGET_PC   /* the draw slot gets the proc too (r4 on the Wii) */
        fe10_menu_begin(p, p->def, FE10_MENU_FRAME);
        p->def->v10(p);
        fe10_menu_end();
#else
        p->def->v10();
#endif
        {
            f32 z = gfxGetDepth();
            ItemProc* it;
            int i;
            for (i = 0; i < p->n; i++) {
                it = nodeTableAt(p->items[i]);
                it->sel = ItemEq(it, nodeTableAt(p->items[p->cur]));
#if TARGET_PC
                fe10_menu_begin(p, it, FE10_MENU_ROW);
#endif
                it->item->v2C(p, it);
#if TARGET_PC
                fe10_menu_end();
#endif
                gfxSetDepth(z);
            }
            if (p->state == 0 && p->cur >= 0) {
#if TARGET_PC
                fe10_menu_begin(p, p->def, FE10_MENU_CURSOR);
#endif
                p->def->v30(p);
#if TARGET_PC
                fe10_menu_end();
#endif
            }
            gfxResetState();
        }
    }
}

static inline BOOL Paused(MenuProc* p) {
    return p->lockCnt || p->pause;
}

#pragma use_lmw_stmw off
void menuNodeDrawCursorQuad(MenuDef*, MenuProc* p) {
    gfxStateBegin();
    transformSetTranslateScale(p->x, p->y, p->def->v70(), 1.0f);
    gfxStateLoadTexture(0, 0x12);
    if (Paused(p)) {
        gfxSetAlphaScale(0x28);
    }
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadRect(0.0f, 0.0f, p->w, p->h);
    drawStateQuadFinish(0);
    gfxSetVertexColours(k0a, k0b, k0c, k0d);
    gfxDrawEnd();
}
#pragma use_lmw_stmw on

static inline ItemProc* Cur(MenuProc* p) { return nodeTableAt(p->items[p->cur]); }

void menuNodeDrawSelectedRow(MenuDef*, MenuProc* p);

void menuNodeInputCursorUpDown(MenuDef* m, MenuProc* p) {
    u32 rep = lbl_804CB5B8->v3C();
    u32 held = lbl_804CB5B8->v48();
    p->prev = p->cur;
    if (rep & 0x800008) {
        if (p->prev == 0) {
            if (held != rep) {
                return;
            }
            p->cur = p->n;
        }
        p->cur--;
    }
    if (rep & 0x400004) {
        if (p->cur == p->n - 1) {
            if (held != rep) {
                return;
            }
            p->cur = -1;
        }
        p->cur++;
    }
    if (p->cur != p->prev) {
        {
            ItemProc* it = nodeTableAt(p->items[p->prev]);
            it->item->v48(p, it);
        }
        {
            ItemProc* it = Cur(p);
            it->item->v44(p, it);
        }
        if (helpWindowIsOpen(&lbl_8041EB20)) {
            f32 x = p->x + Cur(p)->x;
            f32 y = p->y + Cur(p)->y;
            const char* s = Cur(p)->item->v1C(Cur(p));
            if (s) {
                helpWindowShowText(&lbl_8041EB20, s, x, y);
            } else {
                ItemProc* it = Cur(p);
                helpWindowShowItem(&lbl_8041EB20, it->item->v4C(it), x, y);
            }
        }
        if (m->v88()) {
            soundSfxStart(m->v88(), 0.0f);
        }
    }
}

void menuNodeInputLeftRight(MenuDef*, MenuProc* p) {
    if (lbl_804CB5B8->v34() & 0x300003) {
        ItemProc* it = Cur(p);
        it->item->v3C(p, it);
    }
}

void menuNodeInputMove(MenuDef* m, MenuProc* p) {
    if (lbl_804CB5B8->v48() & 0xC0000C) {
        p->cur = 0;
        if (m->v88()) {
            soundSfxStart(m->v88(), 0.0f);
        }
    }
}

u8 menuNodeInputSelect(MenuDef*, MenuProc* p) {
    u32 b = lbl_804CB5B8->v48();
    ItemProc* it = Cur(p);
    if ((b & 0x400) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        return it->item->v30(p, it);
    }
    if (b & 0x800) {
        return p->def->v20(p, it);
    }
    if (b & 0x1000) {
        return it->item->v34(p, it);
    }
    if (b & 0x2000) {
        return p->def->v24(p, it);
    }
    if (b & 0x10) {
        u8 r = it->item->v38(p, it);
        u8 r2 = p->def->v28(p, it);
        return r2 | r;
    }
    if (b & 0x4000) {
        return p->def->v2C(p, it);
    }
    return it->item->v40(p, it);
}

void menuNodeUpdate(MenuProc* p) {
    MenuDef* m = p->def;
    u8 r = 0;
    if (!(lbl_804CB700 & 0x80)) {
        if (p->cur < 0) {
            m->v3C(p);
            return;
        }
        m->v34(p);
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): entry under the mouse */
        {
            extern int fe10_mouse_menu_local(int x, int y, float* lx, float* ly);
            extern void fe10_mouse_menu_miss(void);
            f32 lx, ly;
            int mr = p->vis ? fe10_mouse_menu_local(p->x, p->y, &lx, &ly) : 0;
            if (mr) {
                int hit = -1;
                int rowH = m->v5C();
                /* entries on the mouse's row. One: the row highlight from a bit left of the entry
                   (icons) to the menu width. Several side by side: labels centred on the entry x
                   (Yes / No, cursor drawn by rI askWindowDrawCursor): the nearest; labels left-aligned
                   (two-column command menus): the last entry starting left of the mouse */
                extern int fe10_mouse_menu_is_centered(void);
                int centred = fe10_mouse_menu_is_centered();
                int onRow = 0, minX = 0x7fff, maxX = -0x7fff;
                for (int i = 0; i < p->n && rowH > 0; i++) {
                    ItemProc* it = nodeTableAt(p->items[i]);
                    if (!it) continue;
                    if (it->x < minX) minX = it->x;
                    if (it->x > maxX) maxX = it->x;
                    if (ly >= it->y && ly < it->y + rowH) onRow++;
                }
                f32 best = 1e9f;
                for (int i = 0; i < p->n && rowH > 0; i++) {
                    ItemProc* it = nodeTableAt(p->items[i]);
                    if (!it || ly < it->y || ly >= it->y + rowH) continue;
                    if (onRow > 1 && centred) {
                        f32 d = lx - it->x;
                        if (d < 0) d = -d;
                        if (lx >= minX - 64 && lx < maxX + 64 && d < best) best = d, hit = i;
                    } else if (onRow > 1) {
                        f32 d = lx - (it->x - 10);
                        if (d >= 0 && d < best && (it->x != maxX || lx < it->x + p->w + 8)) best = d, hit = i;
                        else if (it->x == minX && lx >= it->x - 32 && lx < it->x - 10 && hit < 0) hit = i;
                    } else if (lx >= it->x - 32 && lx < it->x + p->w + 8) {
                        hit = i;
                    }
                }
                {
                    extern void fe10_mouse_menu_entry(int i, int x, int y, int rowH, int w, int hit);
                    for (int i = 0; i < p->n; i++) {
                        ItemProc* it = nodeTableAt(p->items[i]);
                        fe10_mouse_menu_entry(i, it->x, it->y, rowH, p->w, i == hit);
                    }
                }
                if (hit < 0 && mr == 2) {
                    fe10_mouse_menu_miss();
                } else if (hit >= 0 && hit != p->cur) {
                    p->prev = p->cur;
                    p->cur = hit;
                    {
                        ItemProc* it = nodeTableAt(p->items[p->prev]);
                        it->item->v48(p, it);
                    }
                    {
                        ItemProc* it = Cur(p);
                        it->item->v44(p, it);
                    }
                    if (m->v88()) {
                        soundSfxStart(m->v88(), 0.0f);
                    }
                }
            }
        }
#endif
        p->def->v38(p);
        r = p->def->v40(p);
        if (p->layer != 0x7B) {
            lbl_804CB728 = r;
        }
    }
    if (r & 4) {
        if (m->v7C()) {
            soundSfxStart(m->v7C(), 0.0f);
        }
    }
    if (r & 8) {
        if (m->v80()) {
            soundSfxStart(m->v80(), 0.0f);
        }
    }
    if (r & 0x10) {
        if (m->v84()) {
            soundSfxStart(m->v84(), 0.0f);
        }
    }
    if (r & 1) {
        nodeUnblock(p);
        {
            ItemProc* it = Cur(p);
            it->item->v48(p, it);
        }
        if (m->v78()) {
            soundSfxStart(m->v78(), 0.0f);
        }
        return;
    }
    if (r & 2) {
        if (m->v78()) {
            soundSfxStart(m->v78(), 0.0f);
        }
#if TARGET_PC
        while (p && ((u8*)fe10_p32(*(uint32_t*)(p))) == lbl_80383ED0)
#else
        while (p && *(u8**)p == lbl_80383ED0)
#endif
        {
            nodeUnblock(p);
            if (p->flags & 4) {
                p->flags &= ~4;
                p->parent->lockCnt--;
            }
            p = p->parent;
        }
        return;
    }
    if (r & 0x20) {
        f32 x = p->x + Cur(p)->x;
        f32 y = p->y + Cur(p)->y;
        const char* s = Cur(p)->item->v1C(Cur(p));
        if (s) {
            helpWindowOpenFromList(&lbl_8041EB20, p, s, x, y);
        } else {
            ItemProc* it = Cur(p);
            helpWindowOpenForItem(&lbl_8041EB20, p, it->item->v4C(it), x, y);
        }
        lbl_8041EB20.flags |= 2;
    } else if (r & 0x40) {
        helpWindowClose(&lbl_8041EB20);
    }
}

void menuNodeSlot3CForwardS18(MenuProc* p) { p->def->v18(p); }
int menuNodeSlot3CForwardS8C(MenuProc* p) { return p->def->v8C(p); }
void animStateFlagClear(MenuProc* p) { p->state = 0; }

void animStateSetTwo(MenuProc* p) {
    p->state = 2;
    p->sleep = p->def->v6C();
}

static inline int MenuH(MenuDef* m, s8 n) {
    return m->v5C() * n + m->v4C();
}

MenuProc* menuNodeCreate(MenuDef* m, void* parent, int layer);

int menuNodeReturnZero() { return 0; }
int menuNodeCallSlot24(MenuItem* i) { return i->v24(); }

MenuProc* menuNodeChainLastSameKind(MenuProc* p) {
    MenuProc* cur = p;
    MenuProc* q = p->parent;
    while (q) {
        if (*(u32*)q != *(u32*)p) {
            return cur;
        }
        if (q == 0) {
            return cur;
        }
        cur = q;
        q = q->parent;
    }
    return 0;
}

void menuNodeRebuildRows(MenuProc* p) {
    int i;
    for (i = 0; i < p->n; i++) {
        nodeDestroy(nodeTableAt(p->items[i]));
    }
    menuNodeRowsBuild(p, p->def);
    {
        ItemProc* it = Cur(p);
        it->item->v44(p, it);
    }
    p->def->v1C(p);
}

void menuNodeRowsBuild(MenuProc* p, MenuDef* m);

f32 menuNodeOpenCloseProgress(MenuProc* p) {
    int t = p->sleep + 1;
    switch (p->state) {
    case 0:
        return 1.0f;
    case 1: {
        int d = p->def->v68() + 1;
        return 1.0f / d * (d - t);
    }
    case 2: {
        int d = p->def->v6C() + 1;
        return 1.0f / d * t;
    }
    }
    return 0.0f;
}

void menuNodeCountIncrement() { lbl_804CB72C++; }

s16 menuNodeDefaultPosX() {
    lbl_804CB72C = 0;
    nodeTableForEachWithDescriptor(lbl_80383ED0, menuNodeCountIncrement);
    return (lbl_804CB72C - 1) * 8 + 0x80;
}

s16 menuNodeDefaultPosY() {
    lbl_804CB72C = 0;
    nodeTableForEachWithDescriptor(lbl_80383ED0, menuNodeCountIncrement);
    return (lbl_804CB72C - 1) * 0x10 + 0x20;
}

void menuNodeUnblockThunk(void* p) { nodeUnblock(p); }
void menuNodesUnblockAll() { nodeTableForEachWithDescriptor(lbl_80383ED0, menuNodeUnblockThunk); }

void menuNodeSlot18Nop() {}
int menuNodeDefaultCloseFrames() { return 0; }
int menuNodeDefaultInsetY() { return 0; }
void menuNodeSlot14Nop() {}
void menuNodeSlot1CNop() {}
int menuNodeDefaultOpenFrames() { return 1; }
int menuNodeDefaultInsetX() { return 0x10; }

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

void effectActorSetUnitHp(Sel* s) {
#if TARGET_PC
    void* a = s->unit ? ((void*)fe10_p32(*(u32*)(s->unit + 0x3F0))) : 0;
#else
    void* a = s->unit ? *(void**)(s->unit + 0x3F0) : 0;
#endif
    if (a) {
        unitSetHp(a, s->x6);
    }
}

void effectActorCursorToUnit(Sel* s) {
#if TARGET_PC
    void* a = s->unit ? ((void*)fe10_p32(*(u32*)(s->unit + 0x3F0))) : 0;
#else
    void* a = s->unit ? *(void**)(s->unit + 0x3F0) : 0;
#endif
    if (a) {
        cursorMoveToUnit(a, 0);
    }
}
}
