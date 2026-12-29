#include "game/names.h"
/* Choice and text boxes, 8006AA70..8006B9CC. */
#include "game/rO_80065D64/menu.h"
#pragma auto_inline off

struct Obj8 { u32 a; u32 b; };
#if TARGET_PC
class DrawA {
public:
    uint32_t fe10_vt; /* MWCC vptr at +0 (fe10/vcall.h): Wii-layout objects */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    char* v0C() { return fe10_vcall_vt<char*>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    char* v18(Widget* a0) { return fe10_vcall_vt<char*>(this, this->fe10_vt, 0x18, a0); }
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
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50(Widget* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50, a0); }
};
#else
class DrawA {
public:
    virtual void v08();
    virtual char* v0C();
    virtual void v10();
    virtual void v14();
    virtual char* v18(Widget*);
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
    virtual void v4C();
    virtual void v50(Widget*);
};
#endif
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
};
#endif

struct Color { u8 r, g, b, a; };
#if TARGET_PC
struct MsgEnt { u32 f0; FE10_P32(const char) s; };
#else
struct MsgEnt { u32 f0; const char* s; };
#endif
#if TARGET_PC
struct MsgTab {
    u8 pad0[0x50];
    MsgEnt e[4];   FE10_P32(MsgEnt) t[6];  /* 70 */
    u8 o88[0x10];  /* 88 */
    u8 o98[0x10];  /* 98 */
};
#else
struct MsgTab {
    u8 pad0[0x50];
    MsgEnt e[4];   /* 50 */
    MsgEnt* t[6];  /* 70 */
    u8 o88[0x10];  /* 88 */
    u8 o98[0x10];  /* 98 */
};
#endif
extern "C" {
extern u8* nodeTableAt(int);
extern int textLineHeightScaled(int, f32);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxDepthAdd(f32);
extern void cursorArrowBounceDraw(int, int, int);
extern void captionLabelDraw(int, int, int, int, int, int, int);
extern Input* lbl_804CB5B8;
extern char lbl_80362230[];
extern void soundSfxStart(void*, f32);
extern s8 lbl_804CA388[1];
extern s8 lbl_804CA389[1];
extern void captionPlateDraw(int, int);
extern void captionPlateDrawAlt(int, int);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern int textWidthEscaped(char*, int, f32);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxAppendText(char*);
extern void gfxDrawEnd(void);
extern Obj8 lbl_804CB570;
extern Obj8 lbl_804CB578;
#if TARGET_PC
struct Pos16 { u8 pad[0xC]; FE10_P32(void) fC; u8 pad10[0x10]; };
#else
struct Pos16 { u8 pad[0xC]; void* fC; u8 pad10[0x10]; };
#endif
extern Pos16 lbl_803CB7B8;
extern Pos16 lbl_803CB7C8;
extern Pos16 lbl_803CB7F0;
extern void* menuNodeCreate(Pos16*, void*, int);
extern void dialogRowsLayout(MenuBase*, Widget*);
extern int textNextCharWidthScaled(char**, int, f32);
extern unsigned long strlen(const char*);
extern char* strcpy(char*, const char*);
extern char* heapAllocMain(int);
extern void heapFreeMainTwin(char*);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern f32 menuNodeOpenCloseProgress(Widget*);
extern void gfxSetAlphaScale(u8);
extern void gfxSetRgbScale(int);
extern void menuNodeInputCursorUpDown(void*, void*);
extern void highlightPlateDraw(int, int, int, int);
extern void messageLogWindowSpawn(void*);
extern Color* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
extern void gfxSetColourPacked(Color*);
#endif
extern void* eventParentGet(void);
extern u8 lbl_803CA870[];
extern void actionStateSet(u8*, int);
extern void noticePopupPopNewest(void);
#define lbl_803CB7B8m (*(MsgTab*)&lbl_803CB7B8)
#define fn_800D5448b(a, b, c) ((Widget*)menuNodeCreate((Pos16*)(a), (b), (c)))

void dialogRowCursorDraw(MenuBase* m, Widget* w);

void dialogRowCursorMove(void* x, Widget* w) {
    u32 keys = lbl_804CB5B8->v3C();
    u8 c = w->cur;
    w->prev = c;
    if ((s8)c != 0 && (keys & 0x100001)) {
        w->cur = c - 1;
    }
    if ((s8)w->cur != (s8)*(u8*)&w->n - 1 && (keys & 0x200002)) {
        w->cur++;
    }
    if ((s8)w->cur != (s8)w->prev) {
        Widget* it = (Widget*)nodeTableAt(w->ids[(s8)w->prev]);
        it->obj->v48(w, it);
        it = (Widget*)nodeTableAt(w->ids[(s8)w->cur]);
        it->obj->v44(w, it);
        soundSfxStart(lbl_80362230, 0.0f);
    }
}

int dialogueBoxSlot24ReturnZero(void) {
    return 0;
}

int dialogueBoxSlot20ClearFlagReturn9(void) {
    lbl_804CA388[0] = 0;
    return 9;
}

static inline void DrawLine(f32 x, f32 y, char* s) {
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(s);
    gfxDrawEnd();
}


#if TARGET_PC   /* draw slot: the menu proc arrives in r4 and goes on to v90 */
void dialogueCaptionsDraw(MenuBase* m, Widget* w) {
#else
void dialogueCaptionsDraw(MenuBase* m) {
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
    gfxSetQuadPos(fx, 24.0f);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(m->v08());
    gfxDrawEnd();
    int mw2 = (s16)m->v50();
    fx = (mw2 - textWidthEscaped(m->v94(), -1, 1.0f)) / 2;
    gfxDrawBegin(5);
    gfxSetQuadPos(fx, (s16)m->v98() + 0x18);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(m->v94());
    gfxDrawEnd();
}

u8 dialogRowStateIsSelected(void* a, void* b, int c) {
    return c == lbl_804CA389[0];
}

void menuAskRowDraw(DrawA* a, Widget* w, Widget* it) {
    int tw = textWidthEscaped(a->v0C(), -1, 1.0f);
    f32 fx = it->x - (tw >> 1);
    int s = (s16)w->menu->v5C();
    s16 y = it->y + ((s - textLineHeightScaled(-1, 1.0f)) >> 1);
    a->v50(w);
    gfxDrawBegin(5);
    gfxSetQuadPos(fx, y);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(a->v18(it));
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}

void* scriptDialogOpen(void* a, void* b, u32 c, u32 d) {
    lbl_804CA388[0] = -1;
    if (b != 0) {
        lbl_803CB7B8.fC = b;
    }
    if (c != 0) {
        lbl_804CB570.b = c;
    }
    if (d != 0) {
        lbl_804CB578.b = d;
    }
    return menuNodeCreate(&lbl_803CB7B8, a, 0);
}

void dialogueBoxFitRowsToText(MenuBase* m, Widget* w) {
    dialogRowsLayout(m, w);
    s16 tw = 0;
    s16 mx = -1;
    char* s = m->v08();
    char c;
    while ((c = *s) != 0) {
        switch (c) {
        case 0xA:
            if (tw > mx) {
                mx = tw;
            }
            s++;
            tw = 0;
            break;
        default:
            tw += textNextCharWidthScaled(&s, -1, 1.0f);
            break;
        }
    }
    if (tw > mx) {
        mx = tw;
    }
    m->lines[0] = ((s16)m->v50() - mx) >> 1;
}

#if TARGET_PC   /* draw slot: the menu proc arrives in r4 and goes on to v90 */
void widestCaptionPaneDraw(MenuBase* m, Widget* w) {
#else
void widestCaptionPaneDraw(MenuBase* m) {
#endif
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    captionPlateDraw(0, 0);
    int len = strlen(m->v08()) + 1;
    char* buf = heapAllocMain(len * 2 - len);
    char* line = buf;
    strcpy(buf, m->v08());
    f32 x = (s16)m->v48();
    f32 y = 16.0f;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    char* p = buf;
    char c;
    while ((c = *p) != 0) {
        if (c == 0xA) {
            *p = 0;
            DrawLine(x, y, line);
            y += textLineHeightScaled(-1, 1.0f) + 2;
            line = p + 1;
        }
        p++;
    }
    DrawLine(x, y, line);
    heapFreeMainTwin(buf);
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}

void* scriptDialogOpenTd(void* a, void* b, u32 c, u32 d) {
    lbl_804CA388[0] = -1;
    if (b != 0) {
        lbl_803CB7C8.fC = b;
    }
    if (c != 0) {
        lbl_804CB570.b = c;
    }
    if (d != 0) {
        lbl_804CB578.b = d;
    }
    return menuNodeCreate(&lbl_803CB7C8, a, 0);
}

void dialogueBoxFitRowsAlt(MenuBase* m, Widget* w) {
    dialogRowsLayout(m, w);
    s16 tw = 0;
    int l = 0;
    char* s = m->v08();
    char c;
    while ((c = *s) != 0) {
        switch (c) {
        case 0xA:
            m->lines[(s16)l] = ((s16)m->v50() - tw) >> 1;
            tw = 0;
            l++;
            s++;
            break;
        default:
            tw += textNextCharWidthScaled(&s, -1, 1.0f);
            break;
        }
    }
    m->lines[(s16)l] = ((s16)m->v50() - tw) >> 1;
}

void dialoguePaneDraw(MenuBase* m);

void dimmedCaptionPaneSetTransform(void* a, Widget* w) {
    gfxStateBegin();
    transformSetTranslateScale(w->x, w->y, w->menu->v70(), 1.0f);
    gfxSetAlphaScale(255.99f * menuNodeOpenCloseProgress(w));
    int b = 0;
    if (w->b2D != 0 || w->b2E != 0) {
        b = 1;
    }
    int v = 0x58;
    if (b == 0) {
        v = 0x80;
    }
    gfxSetRgbScale(v);
    gfxStateEnd();
}

void* scriptDialogOpenTutorial(void* a, void* b, u32 c, u32 d) {
    lbl_804CA388[0] = -1;
    if (b != 0) {
        lbl_803CB7F0.fC = b;
    }
    if (c != 0) {
        lbl_804CB570.b = c;
    }
    if (d != 0) {
        lbl_804CB578.b = d;
    }
    return menuNodeCreate(&lbl_803CB7F0, a, 0);
}

void cursorPlateBoxLayoutRows(MenuBase* m, Widget* w);

#if TARGET_PC   /* draw slot: the menu proc arrives in r4 and goes on to v90 */
void cursorPlateBoxDraw(MenuBase* m, Widget* w) {
#else
void cursorPlateBoxDraw(MenuBase* m) {
#endif
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    captionPlateDraw(0, 0);
}

void dialogueRowCursorDraw(MenuBase* m, Widget* w) {
    s16 x = ((Widget*)nodeTableAt(w->ids[(s8)w->cur]))->x - 0x10;
    s16 y = ((Widget*)nodeTableAt(w->ids[(s8)w->cur]))->y;
    int h = (s16)m->v5C();
    y += (h - textLineHeightScaled(-1, 1.0f)) >> 1;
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
    s16 ww = m->rows + 0x40;
    s16 hh = textLineHeightScaled(-1, 1.0f);
    gfxStateBegin();
    gfxDepthAdd(2.9f);
    gfxStateEnd();
    captionLabelDraw(w->s38 + (ww >> 1) - 0x10, w->s3A + (hh >> 1), ww, 0x18, 0x19, 0x4B, 1);
}

void menuPaneSlotE4Forward(void* m, void* p) {
    menuNodeInputCursorUpDown(m, p);
}

#if TARGET_PC   /* draw slot: the menu proc arrives in r4 and goes on to v90 */
void highlightPlateBoxDraw(MenuBase* m, Widget* w) {
#else
void highlightPlateBoxDraw(MenuBase* m) {
#endif
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    int h = (s16)m->v54();
    highlightPlateDraw(0, 0, (s16)m->v50(), h);
}

int dialogueBoxSlot20ReturnZero(void) {
    return 0;
}

int dialogueSelectStoreRow(void* a, void* b, Widget* it) {
    if (it->b39 != 0) {
        return 0x10;
    }
    lbl_804CA388[0] = it->b3A;
    return 5;
}

int dialogueOpenMessageLog(void* a, void* x) {
    messageLogWindowSpawn(x);
    return 0;
}

void dialogueCursorTableDraw(DrawA* a, Widget* w, Widget* it) {
    f32 fx = it->x;
    int s = (s16)w->menu->v5C();
    f32 fy = it->y + ((s - textLineHeightScaled(-1, 1.0f)) >> 1);
    a->v50(w);
    gfxDrawBegin(5);
    gfxSetQuadPos(fx, fy);
    if (it->b39 != 0) {
        Color c = *textColourGet(0x21);
        gfxSetColourPacked(&c);
    } else {
        gfxSetColour(0, 0, 0, 0xFF);
    }
    gfxAppendText(a->v0C());
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}

void scriptDialog2ItemsSetup(const char* a, const char* b);

void dialogChoiceBox3Open(const char* a, const char* b, const char* c);

void scriptDialog3ItemsSetup(const char* a, const char* b, const char* c, u8 d, u8 f, u8 g2);

void dialogChoiceBox4Open(const char* a, const char* b, const char* c, const char* d);

int scriptDialogResult(void) {
    return lbl_804CA388[0];
}

void scriptDialogSetDefault(s8 v) {
    lbl_804CA389[0] = v;
}

int dialogCancelToIdleReturn9(void) {
    actionStateSet(lbl_803CA870, 0);
    noticePopupPopNewest();
    return 9;
}

int dialogSelectClearFlagReturn5(void) {
    lbl_804CA388[0] = 0;
    return 5;
}

int dialogSelectSetFlagReturn5(void) {
    lbl_804CA388[0] = 1;
    return 5;
}
}
