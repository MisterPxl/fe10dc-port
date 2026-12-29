#include "game/names.h"
/* Menu window drawing, 80068EC4..80069B7C. */
#include "game/rO_80065D64/menu.h"
#pragma auto_inline off

struct Color { u8 r, g, b, a; };

#if TARGET_PC
struct MoveState { FE10_P32(Unit) unit; u8 pad[0x20]; };
#else
struct MoveState { Unit* unit; u8 pad[0x20]; };
#endif
extern "C" {
extern MoveState lbl_803CA870;
extern f32 menuNodeOpenCloseProgress(Widget*);
extern f32 easeValue(int, f32, f32, f32, f32);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformApply2D(f32, f32, f32, f32, f32, f32, f32, f32);
extern void gfxSetAlphaScale(u8);
extern void windowFrameDrawMain(int, int, int, int, int, int);
extern void gfxDepthAdd(f32);
extern int textLineHeightScaled(int, f32);
extern void captionLabelDraw(int, int, int, int, int, int, int);
extern u8* nodeTableAt(int);
extern void cursorArrowBounceDraw(int, int, int);
extern Color* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
extern void gfxSetColourPacked(Color*);
#endif
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void ctrlInfoStripStartHideNow(void);
extern void ctrlInfoStripHoldOn(void);
extern void ctrlInfoStripHoldOff(void);
extern u8 lbl_803CAB38[];

void menuNodeSlot90DrawSetup(void* a, Widget* w) {
    f32 t = easeValue(5, 0.0f, 1.0f, menuNodeOpenCloseProgress(w), 1.0f);
    gfxStateBegin();
    transformApply2D(w->x, w->y, w->menu->v70(), w->w / 2, w->h / 2, t, t, 0.0f);
    gfxSetAlphaScale(255.99f * menuNodeOpenCloseProgress(w));
    gfxStateEnd();
}

void menuFrameDrawWithCursorBar(MenuBase* m, Widget* w) {
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    windowFrameDrawMain(0, 0, w->w, w->h + 0xC, 0, 0);
    if (w->s3A >= 5) {
        gfxStateBegin();
        gfxDepthAdd(-0.1f);
        gfxStateEnd();
        int a = 0;
        if (w->b2D == 0 && w->b2E == 0) {
            a = 1;
        }
        captionLabelDraw((s16)m->v50() / 2, w->s3A + textLineHeightScaled(-1, 1.0f) / 2, (int)(0.9f * (s16)m->v50()), 0x18, 0x19, 0x4B, a);
        gfxStateBegin();
        gfxDepthAdd(0.1f);
        gfxStateEnd();
    }
}

void menuPaneDrawCursor(void* a, Widget* w) {
    s16 x = ((Widget*)nodeTableAt(w->ids[(s8)w->cur]))->x;
    s16 y = ((Widget*)nodeTableAt(w->ids[(s8)w->cur]))->y;
    if (w->s3A < 0) {
        w->s38 = x;
        w->s3A = y;
    } else {
        w->s38 = (w->s38 + x) / 2;
        w->s3A = (w->s3A + y) / 2;
    }
    gfxStateBegin();
    gfxDepthAdd(-2.0f);
    gfxStateEnd();
    int b = 0;
    if (w->b2D == 0 && w->b2E == 0) {
        b = 1;
    }
    cursorArrowBounceDraw(w->s38, w->s3A, b);
}

#pragma push
#pragma use_lmw_stmw on
static inline void ClampY(Widget* w) {
    s16 h = w->h;
    if (w->y + (h >> 1) > 0xE0) {
        w->y = (0x1C0 - h) >> 1;
    }
}

void actionMenuSlot1CLayout(MenuBase* m, Widget* w);
#pragma pop

#if TARGET_PC
class Input {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Input {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual u32 v3C();
    virtual void v40();
    virtual void v44();
    virtual u32 v48();
};
#endif
extern volatile u32 lbl_804CB700;
extern Input* lbl_804CB5B8;
extern u8 lbl_8041EB20[];
extern int helpWindowIsOpen(u8*);
extern void helpWindowShowText(u8*, void*, f32, f32);
extern void helpWindowShowItem(u8*, void*, f32, f32);
extern void soundSfxStart(void*, f32);

static inline BOOL Blocked(void) {
    u32 f1 = lbl_804CB700;
    u32 f2 = lbl_804CB700;
    BOOL r = 0;
    if ((f1 & 0x10) && !(f2 & 0x20)) {
        r = 1;
    }
    return r;
}

void actionMenuSlot34MoveCursor(MenuBase* m, Widget* w);

void actionMenuSlot38Nop(void) {}

void actionMenuSlot10CaptionDraw(MenuBase* m, Widget* w) {
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    windowFrameDrawMain(0, 0, w->w, w->h + 0xC, 0, 0);
    if (w->s3A >= 5) {
        gfxStateBegin();
        gfxDepthAdd(-0.1f);
        gfxStateEnd();
        int a = 0;
        if (w->b2D == 0 && w->b2E == 0) {
            a = 1;
        }
        captionLabelDraw(w->s38 + ((s16)m->v58() >> 1), w->s3A + (textLineHeightScaled(-1, 1.0f) >> 1), (int)(0.9f * (s16)m->v58()), 0x18, 0x19, 0x4B, a);
        gfxStateBegin();
        gfxDepthAdd(0.1f);
        gfxStateEnd();
    }
}

struct WItem { u8 pad[0x39]; u8 st; };

void menuRowTintPulseCommon(void* a, WItem* w) {
    if (w->st == 2) {
        Color c = *textColourGet(0);
        gfxSetColourPacked(&c);
    }
}

#if TARGET_PC
class DrawA {
public:
    uint32_t fe10_vt; /* MWCC vptr at +0 (fe10/vcall.h): Wii-layout objects */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void* v4C(Widget* a0) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x4C, a0); }
    void v50(Widget* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50, a0); }
    void v54(Widget* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54, a0); }
};
#else
class DrawA {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void* v4C(Widget*);
    virtual void v50(Widget*);
    virtual void v54(Widget*);
};
#endif
extern int textWidthEscaped(char*, int, f32);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxAppendText(char*);
extern void gfxDrawEnd(void);

void menuRowDrawCommon(DrawA* a, Widget* w, Widget* it) {
    int tw = textWidthEscaped(it->obj->v18(it), -1, 1.0f);
    int d = ((s16)w->menu->v58() - tw) / 2;
    a->v50(w);
    gfxDrawBegin(5);
    gfxSetQuadPos(it->x + d, it->y);
    a->v54(it);
    gfxAppendText(it->obj->v18(it));
    gfxDrawEnd();
}

void menuRowDrawSetupDefault(void) {
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
}

void menuLeftPaneOnOpen(void) {
    lbl_803CAB38[0x92C] = 0xF;
    ctrlInfoStripStartHideNow();
    ctrlInfoStripHoldOn();
}

void ctrlInfoStripHoldOffThunk(void) {
    ctrlInfoStripHoldOff();
}

extern void frameWithEdgesDraw(int, int, int);

void menuLeftPaneDraw(MenuBase* m, Widget* w) {
    int n = w->n;
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    frameWithEdgesDraw(0, 0, n * (s16)m->v5C() + 0x34);
    if (w->s3A >= 5) {
        gfxStateBegin();
        gfxDepthAdd(-0.1f);
        gfxStateEnd();
        int a = 0;
        if (w->b2D == 0 && w->b2E == 0) {
            a = 1;
        }
        captionLabelDraw((s16)m->v50() / 2, w->s3A + textLineHeightScaled(-1, 1.0f) / 2, (int)(0.9f * (s16)m->v50()), 0x17, 0x19, 0x4B, a);
        gfxStateBegin();
        gfxDepthAdd(0.1f);
        gfxStateEnd();
    }
}

extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void listFrameDrawWithHp(void*, int, int);
extern void dialogFrameDrawDetail(MenuBase*, Widget*, int, f32, f32);
extern void dialogCaptionFrameDrawDetail(MenuBase*, Widget*, int, f32, f32);
extern void weaponInfoFrameDraw(int, f32, f32);
extern u8 lbl_803C8E80[];
extern void** battleUnitSecondSlotPtr(void*);
extern void weaponTriangleDraw(int, f32, f32);
extern void windowFrameDrawThunk(int, int, int, int, int, int);

#if TARGET_PC
struct MenuUnit { u8 pad[8]; FE10_P32(Unit) unit; };
#else
struct MenuUnit { u8 pad[8]; Unit* unit; };
#endif

static inline int IdOf(u8* q) {
    if (q != 0) {
        return q[0x13];
    }
    return 0x13;
}

void dialogFrameDraw(MenuBase* m, Widget* w, int f);

void dialogFrameDrawDetail(MenuBase* m, Widget* w, int c, f32 x, f32 y);

void dialogStoreActiveUnit(MenuUnit* m) {
    m->unit = lbl_803CA870.unit;
}

void dialogueBoxSlot18Nop(void) {}

void dialogCE8Slot10DrawMode1(MenuBase* m, Widget* w) {
    dialogFrameDraw(m, w, 1);
}

extern void battleInitFromTable(u8*, Unit*, void*);
extern void itemRowDrawInfoPanel(void*, int, int, int);
#if TARGET_PC
extern FE10_PROTO void skillRowDrawEntry(void*, int, int, int, p32arg);
#else
extern void skillRowDrawEntry(void*, int, int, int, int);
#endif
extern void skillGetDescription(void*);
extern void listFrameDrawWithSkillCapacity(void*, int, int);
extern void captionPlateDraw(int, int);
extern void gfxSetColour(int, int, int, int);
extern s8 lbl_804CA389[1];
extern u8 lbl_8037A1E8[];
extern u8* procFindByScript(void*);
extern void ctrlInfoStripStartShow(u8*);

#if TARGET_PC
class DrawB {
public:
    uint32_t fe10_vt; /* MWCC vptr at +0 (fe10/vcall.h): Wii-layout objects */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void* v4C(Widget* a0) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x4C, a0); }
    void v50(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50, a0); }
    void v54(Widget* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54, a0); }
    void* v58(Unit* a0, int a1, Widget* a2) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x58, a0, a1, a2); }
    void** v5C(Widget* a0) { return fe10_vcall_vt<void**>(this, this->fe10_vt, 0x5C, a0); }
};
#else
class DrawB {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void* v4C(Widget*);
    virtual void v50(void*);
    virtual void v54(Widget*);
    virtual void* v58(Unit*, int, Widget*);
    virtual void** v5C(Widget*);
};
#endif

int menuRowItemBattlePrepare(DrawB* a, Widget* w, Widget* x) {
    Unit* u = ((MenuUnit*)w->menu)->unit;
    battleInitFromTable(lbl_803C8E80, u, a->v4C(x));
    return 0;
}

void menuItemRowDraw(DrawB* a, void* x, Widget* it) {
    a->v50(x);
    itemRowDrawInfoPanel(a->v4C(it), ((WItem*)it)->st == 0, it->x, it->y);
}

Inv* menuRowItemSlotByIndex(void* x, Widget* it) {
    return &((MenuUnit*)it->parent->menu)->unit->inv[it->b3A];
}

void menuPaneStoreActiveUnit(MenuUnit* m) {
    m->unit = lbl_803CA870.unit;
}

void dialogCaptionFrameDraw(MenuBase* m, Widget* w) {
    f32 t = menuNodeOpenCloseProgress(w);
    int a = 0;
    w->y = a;
    w->x = a;
    int al = 255.0f * t;
    gfxStateBegin();
    gfxSetAlphaScale(al);
    transformSetTranslateScale(0.0f, 0.0f, m->v70(), 1.0f);
    gfxStateEnd();
    listFrameDrawWithSkillCapacity(((MenuUnit*)m)->unit, 16.0f * t + 16.0f, 0x23);
    dialogCaptionFrameDrawDetail(m, w, ((MenuUnit*)m)->unit->team[8], 16.0f * t + 28.0f, 140.0f);
    if (w->s3A >= 5) {
        gfxStateBegin();
        gfxDepthAdd(-0.1f);
        gfxStateEnd();
        if (w->b2D == 0 && w->b2E == 0) {
            a = 1;
        }
        captionLabelDraw((s16)m->v50() / 2 + 0x2E, w->s3A + (s16)m->v5C() / 2, (int)(f32)(s16)m->v50(), 0x18, 0x19, 0x4B, a);
        gfxStateBegin();
        gfxDepthAdd(0.1f);
        gfxStateEnd();
    }
}

void dialogCaptionFrameDrawDetail(MenuBase* m, Widget* w, int c, f32 x, f32 y);

void dropSkillLineSlot2CRowDraw(DrawB* a, void* x, Widget* it) {
    a->v50(x);
    BOOL s = ((WItem*)it)->st == 0;
    void** p = a->v5C(it);
    if (p != 0 && *p != 0) {
        skillRowDrawEntry(p, s, it->x, it->y, 0);
    }
}

void dropSkillLineSlot1CSkillDescription(DrawB* a, Widget* x) {
    skillGetDescription(*a->v5C(x));
}

#if TARGET_PC
struct Skill { FE10_P32(u8) data; u32 b; };
#else
struct Skill { u8* data; u32 b; };
#endif

static inline Skill* SkillAt(Unit* u, int i) {
    return (Skill*)(u->skills + i * 8);
}

Skill* dropSkillLineNthUsableSkillSlot(void* x, Unit* u, u8 k) {
    int i;
    for (i = 0; i < 0x12; i++) {
        Skill* s = SkillAt(u, i);
        if (s != 0 && s->data != 0 && s->data[0x1F] != 0) {
            if (k-- == 0) {
                return s;
            }
        }
    }
    return 0;
}

void* dropSkillLineSlot5CForwardRow(DrawB* a, Widget* it) {
    return a->v58(((MenuUnit*)it->parent->menu)->unit, it->b3A, it);
}

void dialogueBoxOnClose(void* x, Widget* m) {
    u8* par = (u8*)m->parent;
    u8* f = procFindByScript(lbl_8037A1E8);
    if (par == f) {
        ctrlInfoStripStartShow(f);
    }
    lbl_804CA389[0] = -1;
}

void dialogRowsLayout(MenuBase* m, Widget* w);

#if TARGET_PC   /* draw slot: the menu proc arrives in r4 and goes on to v90 */
void intrConfirmSlot10CaptionDraw(MenuBase* m, Widget* w) {
#else
void intrConfirmSlot10CaptionDraw(MenuBase* m) {
#endif
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    captionPlateDraw(0, 0);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    int mw = (s16)m->v50();
    f32 fx = (mw - textWidthEscaped(m->v08(), -1, 1.0f)) / 2;
    gfxDrawBegin(5);
    gfxSetQuadPos(fx, 32.0f);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(m->v08());
    gfxDrawEnd();
}

void dialogD7CSlot10CaptionDraw(MenuBase* m, Widget* w) {
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    windowFrameDrawMain(0, 0, w->w, w->h + 0xC, 0, 0);
    if (w->s3A >= 5) {
        gfxStateBegin();
        gfxDepthAdd(-0.1f);
        gfxStateEnd();
        int a = 0;
        if (w->b2D == 0 && w->b2E == 0) {
            a = 1;
        }
        captionLabelDraw((s16)m->v50() / 2, w->s3A + textLineHeightScaled(-1, 1.0f) / 2, (int)(0.9f * (s16)m->v50()), 0x18, 0x19, 0x4B, a);
        gfxStateBegin();
        gfxDepthAdd(0.1f);
        gfxStateEnd();
    }
}

}
