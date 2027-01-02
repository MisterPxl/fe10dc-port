#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"

extern "C" {

typedef struct Seq {
    u8 pad[0x30];
    s8 x30;
    u8 pad31[3];
    RList list;
    f32 x44;
} Seq;

#pragma auto_inline off
extern s8 lbl_804CBE30;
extern char lbl_804CA958[8];
extern char lbl_804CA960[8];
extern char lbl_804CA950[8];
extern char lbl_804CA948[8];
extern char lbl_8038CBC8[];
extern char lbl_8038CBE8[];
extern char lbl_8038CC18[];
extern char lbl_8038CC80[];
extern char lbl_803CAB38[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
typedef struct HelpWin { u32 flags; u8 pad[0xd8 - 4]; s16 xd8; } HelpWin;
extern HelpWin lbl_8041EB20;
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxClearStateCallback(void);
void gfxSetAlphaScale(u8);
void gfxSetRgbScale(int);
void* spriteCreateActive(void*, void*);
void helpWindowOpenFromList(HelpWin*, void* parent, void* text, f32, f32);
void helpWindowClose(HelpWin*);
void nodeUnblock(void*);
#if TARGET_PC
FE10_PROTO void procXinfoSpawn(ptr32<const void>, void*, ptr32<const void>, ptr32<const void>, int);
#else
void procXinfoSpawn(void*, void*, void*, void*, int);
#endif
void* nodeTableFindByName(const char*);
void procHoldCountInc(void*);
void procHoldCountDec(void*);
u8* gameDataSettingsPtr(void*);
void unitListWithoutFadeSpawn(void*);
void soundSfxStart(void*, f32);
#if TARGET_PC
FE10_PROTO void screenRectDrawCornerAlpha(int, int, int, int, p32arg);
#else
void screenRectDrawCornerAlpha(int, int, int, int, int);
#endif
void xinfoOnStart(void);

#pragma use_lmw_stmw on
void uiTaskWindowRemove(Seq* o, RObj* c, int rec) {
    LNode* n;
    LNode* e;
    if (c == NULL) {
        return;
    }
    n = o->list.next;
    e = (LNode*)&o->list.prev;
    for (; n != e; n = n->next) {
        RObj* v = n->val;
        if (v == c) {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            fn_80079210(n);
            o->list.size--;
            rRelease(c);
            return;
        }
        if (rec != 0 && v->contains(c, rec)) {
            return;
        }
    }
}

#pragma use_lmw_stmw off

void uiWindowsDrawLockInc(void) { lbl_804CBE30++; }
void uiWindowsDrawLockDec(void) { lbl_804CBE30--; }
void procLockInc(Seq* o) { o->x30++; }
void
#if TARGET_PC
*
#endif
procLockDec(Seq* o) {
#if TARGET_PC
o->x30--; return o;
#else
o->x30--;
#endif
}

#if TARGET_PC
class SeqItem : public RObj {
public:
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C(Seq* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0); }
    void v20(Seq* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20, a0); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28(Seq* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); }
};
#else
class SeqItem : public RObj {
public:
    virtual void v14();
    virtual void v18();
    virtual void v1C(Seq*);
    virtual void v20(Seq*);
    virtual void v24();
    virtual void v28(Seq*);
};
#endif

void listDrawRows(Seq* o) {
    if (lbl_804CBE30 <= 0 && o->x30 <= 0) {
        LNode* n = o->list.next;
        LNode* e = (LNode*)&o->list.prev;
        for (; n != e; n = n->next) {
#if TARGET_PC
            fe10_menu_begin(o, n->val, FE10_MENU_WINDOW);
#endif
            ((SeqItem*)n->val)->v1C(o);
#if TARGET_PC
            fe10_menu_end();
#endif
#if TARGET_PC
            fe10_menu_begin(o, n->val, FE10_MENU_OVERLAY);
#endif
            ((SeqItem*)n->val)->v20(o);
#if TARGET_PC
            fe10_menu_end();
#endif
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetAlphaScale(0xff);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

static inline RObj* seqBack(Seq* o) {
    return o->list.size != 0 ? o->list.prev->val : NULL;
}

void uiTaskWindowUpdateFirst(Seq* o) {
    if (seqBack(o) != NULL) {
        ((SeqItem*)seqBack(o))->v28(o);
    }
}

#if TARGET_PC
typedef struct ProcH { u8 pad[0x30]; f32 x30, x34; u8 pad38[0x54 - 0x38]; FE10_P32(void) x54; } ProcH;
#else
typedef struct ProcH { u8 pad[0x30]; f32 x30, x34; u8 pad38[0x54 - 0x38]; void* x54; } ProcH;
#endif

static inline void helpSet(HelpWin* h) {
    u32 f = lbl_8041EB20.flags;
    h->xd8 = 1;
    lbl_8041EB20.flags = f | 2;
}

static inline void helpOpen(HelpWin* h, void* parent, void* c, f32 a, f32 b) {
    helpWindowOpenFromList(h, parent, c, a, b);
    helpSet(h);
}


void procBasePopupHelpUpdate(void* p) {
    if (!inputBlocked()) {
        if (lbl_804CB5B8->v48() & 0xF0FFFF) {
            helpWindowClose(&lbl_8041EB20);
            nodeUnblock(p);
        }
    }
}

void procBasePopupHelpSpawn(void* a, void* parent, f32 x, f32 y) {
    ProcH* p = (ProcH*)spriteCreateActive(lbl_8038CBC8, parent);
    p->x30 = x;
    p->x34 = y;
    p->x54 = a;
}

#if TARGET_PC
typedef struct ProcA { u8 pad[0x30]; FE10_P32(void) x30; FE10_P32(void) x34; } ProcA;
#else
typedef struct ProcA { u8 pad[0x30]; void* x30; void* x34; } ProcA;
#endif

void xinfoSpawnWithCallback(ProcA* p) {
    procXinfoSpawn(p->x30, p, p->x34, xinfoOnStart, 0);
}

void xinfoOnStart(void) {
    void* p;
    uiWindowsDrawLockInc();
    p = nodeTableFindByName(lbl_804CA958);
    if (p != NULL) {
        procHoldCountInc(p);
    }
}

void xinfoNop(void) {}

void procBaseXinfoDtor(void) {
    void* p;
    uiWindowsDrawLockDec();
    p = nodeTableFindByName(lbl_804CA960);
    if (p != NULL) {
        procHoldCountDec(p);
    }
}

void procBaseXinfoSpawn(void* a, void* parent, void* c) {
    ProcA* p = (ProcA*)spriteCreateActive(lbl_8038CBE8, parent);
    p->x30 = a;
    p->x34 = c;
}

void xinfoOnEnd(void) {
    void* p;
    uiWindowsDrawLockDec();
    p = nodeTableFindByName(lbl_804CA950);
    if (p != NULL) {
        procHoldCountDec(p);
    }
}

void xinfoUnitListSpawn(ProcA* o) {
    void* v = o->x30;
#if TARGET_PC
    *(u32*)(gameDataSettingsPtr(lbl_803CAB38) + 0x28) = fe10_c32((const void*)(v));
#else
    *(void**)(gameDataSettingsPtr(lbl_803CAB38) + 0x28) = v;
#endif
    unitListWithoutFadeSpawn(o);
}

void xinfoOnStartAlt(void) {
    void* p;
    uiWindowsDrawLockInc();
    p = nodeTableFindByName(lbl_804CA948);
    if (p != NULL) {
        procHoldCountInc(p);
    }
}

void xinfoPlaySelectCue(void) { soundSfxStart(lbl_8038CC80, 0.0f); }

void procBaseUlistSpawn(void* a, void* parent) {
    ProcA* p = (ProcA*)spriteCreateActive(lbl_8038CC18, parent);
    p->x30 = a;
}

void screenAlphaClear(void) { screenRectDrawCornerAlpha(0, 0, 0x260, 0x1c0, 0); }

#if TARGET_PC
typedef struct va_list_ {
    char gpr;
    char fpr;
    char reserved[2];
    FE10_P32(char) input_arg_area;
    FE10_P32(char) reg_save_area;
} va_list_;
#else
typedef struct va_list_ {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} va_list_;
#endif
typedef struct GXColor { u8 r, g, b, a; } GXColor;
void fn_80290C84(char*, const char*, va_list_*);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
GXColor* textColourGet(int);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(GXColor*);
#endif
void gfxTextSetOffsetXColour(int, GXColor*, f32);
void gfxAppendText(char*);
void gfxDrawEnd(void);

void uiTextDrawColour(int x, int y, int col, const char* fmt, ...) {
#if TARGET_PC
    /* Host: a host va_list; fn_80290C84 (vsprintf) gets the host va_list itself (vsprintf) */
    __builtin_va_list ap;
    char buf[0x100];
    __builtin_va_start(ap, fmt);
    fn_80290C84(buf, fmt, (va_list_*)ap);   /* host va_list is a pointer: pass it by value */
    __builtin_va_end(ap);
#else
    va_list_ ap;
    char buf[0x100];
    __builtin_va_info(&ap);
    fn_80290C84(buf, fmt, &ap);
#endif
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    {
        GXColor c = *textColourGet(col);
        gfxSetColourPacked(&c);
    }
    gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
    gfxAppendText(buf);
    gfxDrawEnd();
}

void uiTextDrawColourMode(int mode, int x, int y, int col, const char* fmt, ...) {
#if TARGET_PC
    /* Host: a host va_list; fn_80290C84 (vsprintf) gets the host va_list itself (vsprintf) */
    __builtin_va_list ap;
    char buf[0x100];
    __builtin_va_start(ap, fmt);
    fn_80290C84(buf, fmt, (va_list_*)ap);   /* host va_list is a pointer: pass it by value */
    __builtin_va_end(ap);
#else
    va_list_ ap;
    char buf[0x100];
    __builtin_va_info(&ap);
    fn_80290C84(buf, fmt, &ap);
#endif
    gfxDrawBegin(mode);
    gfxSetQuadPos(x, y);
    {
        GXColor c = *textColourGet(col);
        gfxSetColourPacked(&c);
    }
    gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
    gfxAppendText(buf);
    gfxDrawEnd();
}

}
