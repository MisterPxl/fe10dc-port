#include "game/names.h"
/* Round 18, functionally equal (check_regs.py: renamed/regs): actionMenuSlot1CLayout. Self-contained: fn_80068EC4.cpp with its exported fn_ bodies removed (originals the function inlines kept as static inline *_inl copies) plus the function. From wip/near.cpp. */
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

void menuNodeSlot90DrawSetup(void* a, Widget* w);

void menuFrameDrawWithCursorBar(MenuBase* m, Widget* w);

void menuPaneDrawCursor(void* a, Widget* w);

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

void actionMenuSlot38Nop(void);

void actionMenuSlot10CaptionDraw(MenuBase* m, Widget* w);

struct WItem { u8 pad[0x39]; u8 st; };

void menuRowTintPulseCommon(void* a, WItem* w);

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
extern int textWidthEscaped(char*, int, f32);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxAppendText(char*);
extern void gfxDrawEnd(void);

void menuRowDrawCommon(DrawA* a, Widget* w, Widget* it);

void menuRowDrawSetupDefault(void);

void menuLeftPaneOnOpen(void);

void ctrlInfoStripHoldOffThunk(void);

extern void frameWithEdgesDraw(int, int, int);

void menuLeftPaneDraw(MenuBase* m, Widget* w);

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

void dialogStoreActiveUnit(MenuUnit* m);

void dialogueBoxSlot18Nop(void);

void dialogCE8Slot10DrawMode1(MenuBase* m, Widget* w);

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

int menuRowItemBattlePrepare(DrawB* a, Widget* w, Widget* x);

void menuItemRowDraw(DrawB* a, void* x, Widget* it);

Inv* menuRowItemSlotByIndex(void* x, Widget* it);

void menuPaneStoreActiveUnit(MenuUnit* m);

void dialogCaptionFrameDraw(MenuBase* m, Widget* w);

void dialogCaptionFrameDrawDetail(MenuBase* m, Widget* w, int c, f32 x, f32 y);

void dropSkillLineSlot2CRowDraw(DrawB* a, void* x, Widget* it);

void dropSkillLineSlot1CSkillDescription(DrawB* a, Widget* x);

#if TARGET_PC
struct Skill { FE10_P32(u8) data; u32 b; };
#else
struct Skill { u8* data; u32 b; };
#endif

static inline Skill* SkillAt(Unit* u, int i) {
    return (Skill*)(u->skills + i * 8);
}

Skill* dropSkillLineNthUsableSkillSlot(void* x, Unit* u, u8 k);

void* dropSkillLineSlot5CForwardRow(DrawB* a, Widget* it);

void dialogueBoxOnClose(void* x, Widget* m);

void dialogRowsLayout(MenuBase* m, Widget* w);

void intrConfirmSlot10CaptionDraw(MenuBase* m);

void dialogD7CSlot10CaptionDraw(MenuBase* m, Widget* w);

}

#pragma use_lmw_stmw on
extern "C" {
/* from fn_80068EC4.cpp: 6 of 130 words differ */
void actionMenuSlot1CLayout(MenuBase* m, Widget* w) {
    int n = w->n;
    if (n <= 10) {
        w->x = 400;
        w->w = 0x78;
        m->cols = n;
        m->rows = 1;
        ClampY(w);
    } else {
        int dx, dy, x0, y0;
        int ox, oy, px, r, k, c;
        m->cols = (n + 1) >> 1;
        m->rows = 2;
        int t = 400 - m->v58();
        w->x = t + 0x20;
        w->w = m->v58() + 0x78;
        y0 = m->cols * m->v5C();
        int hh = m->v4C();
        w->h = hh + y0;
        dx = m->v58();
        dy = m->v5C();
        x0 = m->v48();
        y0 = m->v4C();
        ClampY(w);
        dy = (s16)dy;
        x0 = (s16)x0;
        dx = (s16)dx;
        r = 0;
        k = 0;
        ox = 0;
        for (; r < m->rows && k < n; r++) {
            px = x0 + ox;
            c = 0;
            oy = 0;
            for (; c < m->cols && k < n; c++) {
                Widget* it = (Widget*)nodeTableAt(w->ids[k]);
                it->x = px;
                int yy = y0 + oy;
                oy += dy;
                k++;
                it->y = yy;
            }
            ox += dx;
        }
    }
}


}
