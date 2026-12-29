#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

extern u32 lbl_803CA870[];
extern char lbl_803CAB38[];
extern char lbl_8038D254[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
#else
extern u32 lbl_804CA4E8;
#endif
extern char lbl_8038DF78[];
extern char lbl_8038DF54[];
extern char lbl_8038DF38[];
extern char lbl_8038DF1C[];
extern char lbl_8038DEFC[];
extern char lbl_8038DEE8[];
extern char lbl_8038DED4[];
extern char lbl_8038DEA0[];
extern char lbl_8038DE84[];
extern char lbl_8038DE5C[];

typedef struct Ent { u8 pad[0x30]; s16 x, y; u8 pad34[5]; u8 x39; } Ent;
#if TARGET_PC
typedef struct Pr { u8 pad[0x5c]; FE10_P32(void) x5c; } Pr;
#else
typedef struct Pr { u8 pad[0x5c]; void* x5c; } Pr;
#endif
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
void* procFindByScript(void*);
void actionStateSet(void*, int);
void procScriptGotoState(void*, int);
void nodeReleaseParent(void*);
#if TARGET_PC
FE10_PROTO int outfitNothingToDrop(p32arg);
FE10_PROTO int itemUseEffectUsableNow(void*, p32arg);
FE10_PROTO int unitCanUseWeaponOrStaff(void*, p32arg);
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int outfitNothingToDrop(u32);
int itemUseEffectUsableNow(void*, u32);
int unitCanUseWeaponOrStaff(void*, u32);
int skillTableHasName(void*, u32);
#endif
#if TARGET_PC
FE10_PROTO p32ret unitAccessoryItemNone(...);
#else
int unitAccessoryItemNone(void*);
#endif
#if TARGET_PC
FE10_PROTO struct Inv * unitEquippedWeaponSlot(void*);
#else
int unitEquippedWeaponSlot(void*);
#endif
u32* itemSlotAttrsPtr(void*);
int gameDataHasConvoy(void*);
#if TARGET_PC
FE10_PROTO int outfitNothingToStore(p32arg);
#else
int outfitNothingToStore(u32);
#endif
int* convoyListForCurrentArmy(void);
int itemListOccupiedCount(void*);
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(int);
void gfxSetRgbScale(int);
Ent* nodeTableAt(int);

#define DRAW2(fn, msg, id, st) \
int fn(void* o, void* a0, Ent* b) { \
    Ent* a = (Ent*)a0; \
    if (b->x39 == 2) { \
        procBasePopupHelpSpawn(msg, a, (f32)(a->x + b->x), (f32)(a->y + b->y)); \
        return 0; \
    } else { \
        Pr* p = (Pr*)procFindByScript(lbl_8038D254); \
        actionStateSet(lbl_803CA870, id); \
        procScriptGotoState(p, st); \
        nodeReleaseParent(p->x5c); \
        return 4; \
    } \
}
#define DRAW1(fn, msg, id) \
int fn(void* o, void* a0, Ent* b) { \
    Ent* a = (Ent*)a0; \
    if (b->x39 == 2) { \
        procBasePopupHelpSpawn(msg, a, (f32)(a->x + b->x), (f32)(a->y + b->y)); \
        return 0; \
    } else { \
        actionStateSet(lbl_803CA870, id); \
        return 6; \
    } \
}

DRAW2(outfitMenuSelectDrop, lbl_8038DF78, 0x87, 0x2a)

static inline BOOL eq0(int x) { return x == 0; }
int outfitMenuIsActiveDrop(void) {
    BOOL b = outfitNothingToDrop(lbl_803CA870[0]) == 0;
    int r = 2;
    if (b) {
        r = 0;
    }
    return r;
}

DRAW1(outfitMenuSelectUse, lbl_8038DF54, 0x86)

typedef struct It { u32 a; u8 pad[0x24]; } It;
int outfitMenuIsActiveUse(void) {
    It* it;
    u8* u;
    int found = 0;
    int i;
#if TARGET_PC
    u = (u8*)fe10_p32(lbl_803CA870[0]);
#else
    u = (u8*)lbl_803CA870[0];
#endif
    for (i = 0, it = (It*)(u + 0x1bc); i < 7; i++, it++) {
        if (it == NULL || it->a == 0) {
            break;
        }
        if (itemUseEffectUsableNow(u, it->a)) {
            found = 1;
            break;
        }
    }
    {
        int rr = 2;
        if (found) {
            rr = 0;
        }
        return rr;
    }
}

DRAW2(outfitMenuSelectUnequip, lbl_8038DF38, 0x85, 0x16)

int outfitMenuIsActiveUnequip(void) {
    int r;
#if TARGET_PC
    void* st = fe10_p32(lbl_803CA870[0]);
#else
    void* st = (void*)lbl_803CA870[0];
#endif
    if (skillTableHasName((u8*)st + 0x12c, lbl_804CA4E8)) {
        r = unitAccessoryItemNone(st) != 0;
    } else {
        r = 0;
        if (unitEquippedWeaponSlot(st) || unitAccessoryItemNone(st)) {
            r = 1;
        }
    }
    {
        int rr = 2;
        if (r) {
            rr = 0;
        }
        return rr;
    }
}

DRAW2(outfitMenuSelectEquip, lbl_8038DF1C, 0x84, 0x13)

int outfitMenuIsActiveEquip(void) {
    It* it;
    u8* u;
    int found = 0;
    int i;
#if TARGET_PC
    u = (u8*)fe10_p32(lbl_803CA870[0]);
#else
    u = (u8*)lbl_803CA870[0];
#endif
    for (i = 0, it = (It*)(u + 0x1bc); i < 7; i++, it++) {
        if (it != NULL && it->a != 0 && !(itemSlotAttrsPtr(it)[1] & 4)) {
            if (unitCanUseWeaponOrStaff(u, it->a)) {
                found = 1;
                break;
            }
        }
    }
    {
        int rr = 2;
        if (found) {
            rr = 0;
        }
        return rr;
    }
}

typedef struct OS4 { u32 x0; s8 x4; } OS4;
int outfitMenuSelectStoreAll(OS4* o, void* a0, Ent* b) {
    Ent* a = (Ent*)a0;
    if (b->x39 == 2) {
        f32 fx = a->x + b->x;
        f32 fy = a->y + b->y;
        switch (o->x4) {
        case 0:
            procBasePopupHelpSpawn(lbl_8038DEFC, a, fx, fy);
            break;
        case 1:
            procBasePopupHelpSpawn(lbl_8038DEE8, a, fx, fy);
            break;
        case 2:
            procBasePopupHelpSpawn(lbl_8038DED4, a, fx, fy);
            break;
        }
        return 0;
    } else {
        Pr* p = (Pr*)procFindByScript(lbl_8038D254);
        actionStateSet(lbl_803CA870, 0x83);
        procScriptGotoState(p, 0x28);
        nodeReleaseParent(p->x5c);
        return 4;
    }
}

int outfitMenuIsActiveStoreAll(OS4* o) {
    int a;
    if (gameDataHasConvoy(lbl_803CAB38) == 0) {
        o->x4 = 0;
        return 2;
    }
    if (outfitNothingToStore(lbl_803CA870[0]) != 0) {
        o->x4 = 1;
        return 2;
    }
    a = *convoyListForCurrentArmy();
    if (a - itemListOccupiedCount(convoyListForCurrentArmy()) <= 0) {
        o->x4 = 2;
        return 2;
    }
    return 0;
}

DRAW1(outfitMenuSelectTransport, lbl_8038DEA0, 0x82)
DRAW1(outfitMenuSelectListTrade, lbl_8038DE84, 0x81)
DRAW1(outfitMenuSelectItemTrade, lbl_8038DE5C, 0x80)

s16 outfitConvoyMenuColumnWidth(VO4* o) {
    int w = o->v50();
    s16 t = w - (s16)o->v48() * 2;
    return t / 3;
}


#if TARGET_PC
typedef struct W3C { u8 pad[0x30]; f32 x30; u8 pad34[8]; FE10_P32(struct W3C) x3c; } W3C;
#else
typedef struct W3C { u8 pad[0x30]; f32 x30; u8 pad34[8]; struct W3C* x3c; } W3C;
#endif
f32 uiWindowChainAlpha(W3C*);
extern char lbl_8038DFF4[];
extern char lbl_8038DFE0[];
extern char lbl_8038DFB4[];
extern char lbl_8038DFA0[];
extern char lbl_8038E038[];
extern char lbl_8038E028[];
extern char lbl_8038E05C[];
extern char lbl_8038E050[];
extern char lbl_804CA9A4[8];
extern char lbl_804CA99C[8];
extern char lbl_804CA998[4];
extern char lbl_804CA9AC[8];
void procChildCountInc(void*);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
int textLineHeightScaled(int, f32);
int textWidthEscaped(const char*, f32, int);
int textHeightMeasureEscaped(const char*, f32, int);
const char* messageTextResolve(const char*);
void uiTextDrawColour(int, int, int, const char*, ...);
void textDrawFormattedSimple(int, int, int, const char*, ...);
#if TARGET_PC
FE10_PROTO const char* personDisplayName(p32arg);
#else
const char* personDisplayName(u32);
#endif
void* unitGetFaceId(void*);
void* portraitCardCreate(void*, int);
void faceMiniIconDraw(int, int, int, void*, int);
void faceReleaseAlt(void*);
void fn_80079210(void*);

typedef struct CF { u8 pad[0x2d]; u8 x2d; u8 x2e; } CF;
static inline BOOL cfT(CF* c) { return c->x2d != 0 || c->x2e != 0; }
void outfitConvoyMenuDrawRowHighlight(VO4* o, CF* c) {
    gfxStateBegin();
    {
        f32 y;
        f32 w;
        w = o->v70();
        y = (s16)o->v64();
        transformSetTranslateScale((s16)o->v60(), y, w, 1.0f);
    }
    gfxSetAlphaScale(0xff);
    {
        BOOL b = cfT(c);
        int a = 0x40;
        if (!b) {
            a = 0x80;
        }
        gfxSetRgbScale(a);
    }
    gfxStateEnd();
}

class LLV : public VO4 {};
#if TARGET_PC
typedef struct LL {
    u8 pad[0x3c];
    FE10_P32(VO4) x3c;
    u8 ids[0x64];
    s8 xa4;
    u8 pada5;
    s8 xa6;
} LL;
#else
typedef struct LL {
    u8 pad[0x3c];
    VO4* x3c;
    u8 ids[0x64];
    s8 xa4;
    u8 pada5;
    s8 xa6;
} LL;
#endif
#pragma use_lmw_stmw on
void outfitConvoyMenuLayoutRows(void* o, LL* l) {
    s8 c;
    int i;
    for (i = 0; i < l->xa4; i++) {
        Ent* e = nodeTableAt(l->ids[i]);
        c = l->xa4;
        s16 step = (s16)l->x3c->v50() / (c + 1);
        e->x = (i + 1) * step + l->x3c->v48();
        e->y = 4;
    }
}
#pragma use_lmw_stmw off

void outfitConvoyMenuOnOpen(void* o, LL* l) {
    actionStateSet(lbl_803CA870, 0);
    while (l->xa6 < l->xa4) {
        if (nodeTableAt(l->ids[l->xa6])->x39 != 2) {
            break;
        }
        l->xa6++;
    }
    if (l->xa6 >= l->xa4) {
        l->xa6 = 0;
    }
}


#define DRAW3(fn, m0, m1, id) int fn(OS4* o, void* a0, Ent* b) {     Ent* a = (Ent*)a0;     if (b->x39 == 2) {         f32 fx = a->x + b->x;         f32 fy = a->y + b->y;         switch (o->x4) {         case 0:             procBasePopupHelpSpawn(m0, a, fx, fy);             break;         case 1:             procBasePopupHelpSpawn(m1, a, fx, fy);             break;         }         return 0;     } else {         actionStateSet(lbl_803CA870, id);         nodeReleaseParent(a);         procChildCountInc(a);         return 4;     } }
DRAW3(outfitMenuSelectCheck, lbl_8038DFF4, lbl_8038DFE0, 0x80)
DRAW3(outfitMenuSelectStore, lbl_8038DFB4, lbl_8038DFA0, 0x81)

#if TARGET_PC
class FB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); }
    u8 pad4[0x2c];
    f32 x30;
    u32 x34;
    u32 x38;
    FE10_P32(W3C) x3c;
    FE10_P32(void) x40;
    u32 x44;
};
#else
class FB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C();
    u8 pad4[0x2c];
    f32 x30;
    u32 x34;
    u32 x38;
    W3C* x3c;
    void* x40;
    u32 x44;
};
#endif
void outfitCapacityPanelDraw(FB* o, void* a) {
    o->v2C();
    o->v18(a);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->x38 | 3));
    gfxStateEnd();
    {
        s16 y = ((0x20 - textLineHeightScaled(-1, 1.0f)) >> 1) + 4;
        uiTextDrawColour(0x108, y, 0x1f, messageTextResolve(lbl_8038E038));
        uiTextDrawColour(0x148, y, 0x1f, lbl_804CA9A4, itemListOccupiedCount(convoyListForCurrentArmy()));
        {
            s16 w = textWidthEscaped(lbl_804CA99C, 1.0f, -1);
            uiTextDrawColour((s16)(w + 0x148), y, 0xc, lbl_804CA998, *convoyListForCurrentArmy());
        }
        uiTextDrawColour(0x1ba, y, 0x1f, messageTextResolve(lbl_8038E028));
    }
}

void outfitOwnerPanelDraw(FB* o, void* a) {
    const char* s;
    o->v2C();
    o->v18(a);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->x38 | 3));
    gfxStateEnd();
    textDrawFormattedSimple(0x33, 0xf, 0x1e, messageTextResolve(lbl_8038E05C));
    if (o->x44 == 0) {
        s = lbl_804CA9AC;
    } else if (o->x40 != NULL) {
        s = personDisplayName(*(u32*)((u8*)o->x40 + 0xec));
    } else {
        s = messageTextResolve(lbl_8038E050);
    }
    textWidthEscaped(s, 1.0f, -1);
    {
        int w = textWidthEscaped(s, 1.0f, -1);
        uiTextDrawColour((s16)(0x4e - (w >> 1)), 0x2c, 0x1f, s);
    }
    if (o->x44 != 0 && o->x40 != NULL) {
        void* m = portraitCardCreate(unitGetFaceId(o->x40), 0);
        W3C* p0 = o->x3c;
        f32 f0 = o->x30;
        if (p0 != NULL) {
            W3C* p1 = p0->x3c;
            f32 f1 = p0->x30;
            if (p1 != NULL) {
                W3C* p2 = p1->x3c;
                f32 f2 = p1->x30;
                if (p2 != NULL) {
                    W3C* p3 = p2->x3c;
                    f32 f3 = p2->x30;
                    if (p3 != NULL) {
                        f3 = f3 * uiWindowChainAlpha(p3);
                    }
                    f2 = f2 * f3;
                }
                f1 = f1 * f2;
            }
            f0 = f0 * f1;
        }
        faceMiniIconDraw(0xa3, 0xd, (u8)(int)(255.99f * f0), m, 0);
        faceReleaseAlt(m);
    }
}

}
