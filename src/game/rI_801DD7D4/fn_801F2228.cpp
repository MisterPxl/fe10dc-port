#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8036F03C[];
extern u8 lbl_803CA870[];
extern u8 lbl_803C8E80[];
#if TARGET_PC
class VS { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } };
#else
class VS { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(int); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); };
#endif
extern VS* lbl_804CB5B8;
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC
typedef struct IM { u8 pad[0xa]; s16 xa, xc; u8 pe[0x4c - 0xe]; u8 x4c, x4d, x4e; u8 p4f; s16 x50; u8 p52[0x64 - 0x52]; FE10_P32(const char) x64; u8 x68; u8 p69[0x74 - 0x69]; FE10_P32(void) x74; int x78; } IM;
#else
typedef struct IM { u8 pad[0xa]; s16 xa, xc; u8 pe[0x4c - 0xe]; u8 x4c, x4d, x4e; u8 p4f; s16 x50; u8 p52[0x64 - 0x52]; const char* x64; u8 x68; u8 p69[0x74 - 0x69]; void* x74; int x78; } IM;
#endif
#if TARGET_PC
typedef struct SC { u8 pad[0x40]; FE10_P32(IM) x40; FE10_P32(IM) x44; FE10_P32(IM) x48; FE10_P32(IM) x4c; u8 p50[0x6c - 0x50]; u8 x6c; } SC;
#else
typedef struct SC { u8 pad[0x40]; IM* x40; IM* x44; IM* x48; IM* x4c; u8 p50[0x6c - 0x50]; u8 x6c; } SC;
#endif
IM* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
int unitItemListNextSlot(void*, int);
int unitItemListPrevSlot(void*, int);
#if TARGET_PC
FE10_PROTO struct Slot * unitItemListSelectedSlot(void*);
#else
int unitItemListSelectedSlot(void*);
#endif
#if TARGET_PC
FE10_PROTO p32ret unitListWindowEntryAtCursor(void*);
#else
int unitListWindowEntryAtCursor(void*);
#endif
void uiTaskWindowUpdateFirst(void*);
#if TARGET_PC
FE10_PROTO void unitPanelModelAttach(void*, p32arg);
FE10_PROTO void procBaseXinfoSpawn(p32arg, void*, p32arg);
FE10_PROTO void procBaseUlistSpawn(p32arg, void*);
#else
void unitPanelModelAttach(void*, int);
void procBaseXinfoSpawn(int, void*, int);
void procBaseUlistSpawn(int, void*);
#endif
void procScriptGotoState(void*, int);
void actionStateSet(void*, int);
void actionExecuteMain(void*, void*);
void actionResultApplyByKind(void*, void*);
#if TARGET_PC
FE10_PROTO void moveSessionStartForUnitView(void*, p32arg);
FE10_PROTO int unitEffectiveMaxHp(p32arg);
FE10_PROTO void unitSetHp(p32arg, s16);
FE10_PROTO void unitMapPositionRefresh(p32arg);
#else
void moveSessionStartForUnitView(void*, int);
int unitEffectiveMaxHp(int);
void unitSetHp(int, s16);
void unitMapPositionRefresh(int);
#endif
void soundSfxStart(const char*, f32);
void useItemHolderItemUsableCheck(void* p, void* arg);

static inline void setCB(IM* b, void (*f)(void*, void*), int k) { b->x74 = (void*)f; b->x78 = k; }
void useItemListOpen(SC* o) {
    IM* w = o->x4c;
    w->x4c = 0;
    setCB(w, useItemHolderItemUsableCheck, *(int*)lbl_803CA870);
    w->x50 = unitItemListNextSlot(w, 0);
    {
        IM* a = uiTaskWindowFindById(o, 0x107, 0);
        if (a->xa != 0x13d) {
            s16 y = a->xc;
            Pt p;
            p.x = 0x13d;
            p.y = y;
            uiSlideTaskCreateModeB(o, a, &p, 1);
        }
    }
    {
        IM* a = uiTaskWindowFindById(o, 0x108, 0);
        if (a->xa != 0x131) {
            s16 y = a->xc;
            Pt p;
            p.x = 0x131;
            p.y = y;
            uiSlideTaskCreateModeB(o, a, &p, 0);
        }
    }
    uiSlideTaskMoveEntryToEnd(o, w);
    { const char* s = lbl_8036F03C + 0x15b; IM* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) { p->x64 = s; } }
}
void useItemConfirmAnswer(SC* o) {
    switch (lbl_803CA870[0xc]) {
    case 0x81: {
        IM* w = o->x4c;
        if (unitItemListSelectedSlot(w) != 0) {
            *(int*)(lbl_803CA870 + 4) = *(int*)lbl_803CA870;
            actionStateSet(lbl_803CA870, 4);
            lbl_803CA870[0xe] = w->x50;
            *(int*)(lbl_803CA870 + 0x1c) = w->x50;
            actionExecuteMain(lbl_803CA870, o);
        }
        break;
    }
    case 0x80:
        procScriptGotoState(o, 0x1a);
        break;
    }
    { const char* s = lbl_8036F03C + 0x15b; IM* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) { p->x64 = s; } }
}
void useItemApplyAndReseat(SC* o) {
    int u;
    s16 old;
    IM* w;
    int r;
    w = o->x4c;
    old = w->x50;
    actionResultApplyByKind(lbl_803CA870, o);
    u = *(int*)lbl_803CA870;
    ((VS*)w)->v34(u);
    unitSetHp(u, unitEffectiveMaxHp(u));
    {
        IM* k = o->x44;
        if (*(u32*)(lbl_803C8E80 + 0x15ec) & 0x10) {
            unitPanelModelAttach(k, u);
            unitMapPositionRefresh(u);
        }
    }
    r = unitItemListPrevSlot(w, old);
    if ((s16)r < 0) r = unitItemListNextSlot(w, old);
    if ((s16)r >= 0) {
        w->x50 = r;
        procScriptGotoState(o, 0x1a);
    } else {
        procScriptGotoState(o, 0x1c);
    }
}
void useItemListClose(SC* o) {
    IM* w = o->x4c;
    w->x4c = 0;
    w->x74 = 0;
    w->x78 = 0;
    w->x50 = unitItemListNextSlot(w, 0);
    {
        IM* a = uiTaskWindowFindById(o, 0x107, 0);
        if (a->xa != 0x191) {
            s16 y = a->xc;
            Pt p;
            p.x = 0x191;
            p.y = y;
            uiSlideTaskCreateModeC(o, a, &p, 1);
        }
    }
    {
        IM* a = uiTaskWindowFindById(o, 0x108, 0);
        if (a->xa != 0x185) {
            s16 y = a->xc;
            Pt p;
            p.x = 0x185;
            p.y = y;
            uiSlideTaskCreateModeC(o, a, &p, 0);
        }
    }
    uiSlideTaskMoveEntryToEnd(o, w);
}
void outfitUnitPickRun(SC* o) {
    u32 cur = unitListWindowEntryAtCursor(o->x40);
    uiTaskWindowUpdateFirst(o);
    if (cur != unitListWindowEntryAtCursor(o->x40)) {
        cur = unitListWindowEntryAtCursor(o->x40);
        ((VS*)o->x4c)->v34(cur);
        unitPanelModelAttach(o->x44, cur);
    }
    if (!inputBlocked()) {
#if TARGET_PC
        int k = fe10_vcall<int>(lbl_804CB5B8, 0, 0x48);
#else
        int k = lbl_804CB5B8->v48();
#endif
        if ((k & 0x400) && cur != 0) {
            moveSessionStartForUnitView(lbl_803CA870, cur);
            o->x4c->x68 = 1;
            o->x4c->x4e = 0;
            uiBrightnessTaskCreate(o, o->x40, 1, 0.5f);
            { s16 y = o->x44->xc; Pt p; p.x = 0x17e; p.y = y; uiSlideTaskCreateModeC(o, o->x44, &p, 1); }
            { s16 x = o->x48->xa; Pt p; p.x = x; p.y = -0x2d; uiSlideTaskCreateModeC(o, o->x48, &p, 1); }
            procScriptGotoState(o, 6);
            soundSfxStart(lbl_8036F03C + 0x2b, 0.0f);
        } else if ((k & 0x2000) && cur != 0) {
            procBaseXinfoSpawn(cur, o, 1);
            o->x6c = 5;
            procScriptGotoState(o, 0x2d);
        } else if ((k & 0x1000) && cur != 0) {
            procBaseUlistSpawn(cur, o);
            o->x6c = 5;
            procScriptGotoState(o, 0x2e);
        } else if (k & 0x800) {
            procScriptGotoState(o, 0x31);
            soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
        }
    }
}

extern char lbl_8036FBC0[];
void nodeUnblock(void*);
void sellShopThanksAck(void* o) {
#if TARGET_PC
    if (!inputBlocked() && (fe10_vcall<int>(lbl_804CB5B8, 0, 0x48) & 0xc00))
#else
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xc00))
#endif
    {
        soundSfxStart(lbl_8036FBC0 + 0x58, 0.0f);
        nodeUnblock(o);
    }
}
}
