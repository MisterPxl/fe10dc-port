#include "game/names.h"
/* Round 18, functionally equal (check_regs.py: renamed/regs): dialoguePaneDraw. Self-contained: fn_8006AA70.cpp with its exported fn_ bodies removed (originals the function inlines kept as static inline *_inl copies) plus the function. From wip/near.cpp. */
/* Choice and text boxes, 8006AA70..8006B9CC. */
#include "game/rO_80065D64/menu.h"
#pragma auto_inline off

struct Obj8 { u32 a; u32 b; };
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

void dialogRowCursorMove(void* x, Widget* w);

int dialogueBoxSlot24ReturnZero(void);

int dialogueBoxSlot20ClearFlagReturn9(void);

static inline void DrawLine(f32 x, f32 y, char* s) {
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(s);
    gfxDrawEnd();
}


void dialogueCaptionsDraw(MenuBase* m);

u8 dialogRowStateIsSelected(void* a, void* b, int c);

void menuAskRowDraw(DrawA* a, Widget* w, Widget* it);

void* scriptDialogOpen(void* a, void* b, u32 c, u32 d);

void dialogueBoxFitRowsToText(MenuBase* m, Widget* w);

void widestCaptionPaneDraw(MenuBase* m);

void* scriptDialogOpenTd(void* a, void* b, u32 c, u32 d);

void dialogueBoxFitRowsAlt(MenuBase* m, Widget* w);

#if TARGET_PC
void dialoguePaneDraw(MenuBase* m, Widget* w);
#else
void dialoguePaneDraw(MenuBase* m);
#endif

void dimmedCaptionPaneSetTransform(void* a, Widget* w);

void* scriptDialogOpenTutorial(void* a, void* b, u32 c, u32 d);

void cursorPlateBoxLayoutRows(MenuBase* m, Widget* w);

void cursorPlateBoxDraw(MenuBase* m);

void dialogueRowCursorDraw(MenuBase* m, Widget* w);

void menuPaneSlotE4Forward(void*, void*);

void highlightPlateBoxDraw(MenuBase* m);

int dialogueBoxSlot20ReturnZero(void);

int dialogueSelectStoreRow(void* a, void* b, Widget* it);

int dialogueOpenMessageLog(void* a, void* x);

void dialogueCursorTableDraw(DrawA* a, Widget* w, Widget* it);

void scriptDialog2ItemsSetup(const char* a, const char* b);

void dialogChoiceBox3Open(const char* a, const char* b, const char* c);

void scriptDialog3ItemsSetup(const char* a, const char* b, const char* c, u8 d, u8 f, u8 g2);

void dialogChoiceBox4Open(const char* a, const char* b, const char* c, const char* d);

int scriptDialogResult(void);

void scriptDialogSetDefault(s8 v);

int dialogCancelToIdleReturn9(void);

int dialogSelectClearFlagReturn5(void);

int dialogSelectSetFlagReturn5(void);
}

extern "C" {
/* from fn_8006AA70.cpp: 16 of 133 words differ */
#if TARGET_PC   /* draw slot: the menu proc arrives in r4 and goes on to v90 */
void dialoguePaneDraw(MenuBase* m, Widget* w) {
#else
void dialoguePaneDraw(MenuBase* m) {
#endif
    int l;
#if TARGET_PC
    m->v90(w);
#else
    m->v90();
#endif
    captionPlateDrawAlt(0, 0);
    int len = strlen(m->v08()) + 1;
    char* buf = heapAllocMain(len * 2 - len);
    char* line = buf;
    strcpy(buf, m->v08());
    l = 0;
    f32 x = m->lines[0];
    f32 y = 32.0f;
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
            l++;
            x = m->lines[(s16)l];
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


}
