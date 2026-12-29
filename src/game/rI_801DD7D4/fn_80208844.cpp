#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

extern char lbl_803711E8[];
extern char lbl_803CAB38[];
extern u8 lbl_803CA870[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct W {
    u8 pad[8];
    u8 x8[2];
    s16 xa, xc, xe, x10;
    u8 paxe[0x30 - 0x12];
    f32 x30, x34;
    u8 pad38[4];
    FE10_P32(struct W) x3c;
    int x40b;
    struct W_x44p_t { u8 pad[0x26]; u8 x26; }; FE10_P32(W_x44p_t) x44p;
    s16 x48;
    u8 pad4a[2];
    u8 x4c;
    u8 x4d;
    u8 x4e;
    u8 pad4f;
    u8 x50, x51;
    u8 pad52[0x64-0x52];
    FE10_P32(const char) x64;
    u8 x68;
    u8 pad69[0x7c-0x69];
    FE10_P32(void) x7c;
    int x80;
} W;
#else
typedef struct W {
    u8 pad[8];
    u8 x8[2];
    s16 xa, xc, xe, x10;
    u8 paxe[0x30 - 0x12];
    f32 x30, x34;
    u8 pad38[4];
    struct W* x3c;
    int x40b;
    struct { u8 pad[0x26]; u8 x26; }* x44p;
    s16 x48;
    u8 pad4a[2];
    u8 x4c;
    u8 x4d;
    u8 x4e;
    u8 pad4f;
    u8 x50, x51;
    u8 pad52[0x64-0x52];
    const char* x64;
    u8 x68;
    u8 pad69[0x7c-0x69];
    void* x7c;
    int x80;
} W;
#endif
#if TARGET_PC
typedef struct Msgs {
    u8 p0[4]; int x4; int x8;
    int xc;
    int x10, x14, x18, x1c;
    u8 pad20[0x24-0x20];
    int x24;
    int x28, x2c;
    int x30;
    int x34;
    int x38;
    u8 pad3c[4];
    int x40;
    int x44, x48;
    int x4c;
    int x50; int x54; int x58; int x5c; u8 pad60[0x64-0x60]; FE10_P32(const char) x64s;
    FE10_P32(const char) x68;
    FE10_P32(const char) x6c;
    FE10_P32(const char) x70;
    FE10_P32(const char) x74;
    FE10_P32(const char) x78;
    FE10_P32(const char) x7c;
} Msgs;
#else
typedef struct Msgs {
    u8 p0[4]; int x4; int x8;
    int xc;
    int x10, x14, x18, x1c;
    u8 pad20[0x24-0x20];
    int x24;
    int x28, x2c;
    int x30;
    int x34;
    int x38;
    u8 pad3c[4];
    int x40;
    int x44, x48;
    int x4c;
    int x50; int x54; int x58; int x5c; u8 pad60[0x64-0x60]; const char* x64s;
    const char* x68;
    const char* x6c;
    const char* x70;
    const char* x74;
    const char* x78;
    const char* x7c;
} Msgs;
#endif
#if TARGET_PC
class RO {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    int rc;
};
#else
class RO {
public:
    virtual void destroy(int);
    int rc;
};
#endif
#if TARGET_PC
typedef struct Sc {
    u8 pad[0x4c];
    FE10_P32(W) x4c;
    FE10_P32(W) x50;
    FE10_P32(W) x54;
    FE10_P32(RO) x58;
    u8 pad5c[2];
    u8 x5e;
    u8 pad5f;
    f32 x60;
    FE10_P32(Msgs) x64;
    FE10_P32(void) x68;
} Sc;
#else
typedef struct Sc {
    u8 pad[0x4c];
    W* x4c;
    W* x50;
    W* x54;
    RO* x58;
    u8 pad5c[2];
    u8 x5e;
    u8 pad5f;
    f32 x60;
    Msgs* x64;
    void* x68;
} Sc;
#endif

typedef struct K { u8 pad[8]; s16 x8, xa; u8 pad_c[0x24-0xc]; u8 x24; } K;
K* messageWindowBuildYesNo(const char*, const char*);
void menuNodeCreate(void*, void*, int);
W* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiFadeTaskCreate(void*, void*, int);
void uiFadeTaskCreateOut(void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
f32 uiWindowChainAlpha(W*);
f32 uiWindowChainBrightness(W*);
#if TARGET_PC
FE10_PROTO void talkWindowResetForMessage(p32arg);
#else
void talkWindowResetForMessage(int);
#endif
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void rectFadeProcSpawnOut(void*, int);
void soundSfxStart(const char*, f32);
void* gameDataSettingsPtr(void*);
#if TARGET_PC
FE10_PROTO void unitListWindowCursorToEntry(void*, p32arg);
#else
void unitListWindowCursorToEntry(void*, int);
#endif
#if TARGET_PC
FE10_PROTO p32ret unitListWindowEntryAtCursor(void*);
#else
int unitListWindowEntryAtCursor(void*);
#endif

static inline f32 scx303(W* w) { f32 f = w->x30; W* p = w->x3c; if (p != NULL) { f = f * uiWindowChainAlpha(p); } return f; }
static inline f32 scx302(W* w) { f32 f = w->x30; W* p = w->x3c; if (p != NULL) { f = f * scx303(p); } return f; }
static inline f32 scx301(W* w) { f32 f = w->x30; W* p = w->x3c; if (p != NULL) { f = f * scx302(p); } return f; }
static inline f32 scx300(W* w) { f32 f = w->x30; W* p = w->x3c; if (p != NULL) { f = f * scx301(p); } return f; }
static inline void lv3(W* w, f32& a) { W* p; a = w->x30; p = w->x3c; if (p != NULL) { a = a * uiWindowChainAlpha(p); } }
static inline void lv2(W* w, f32& a, f32& b) { W* p; a = w->x30; p = w->x3c; if (p != NULL) { lv3(p, b); a = a * b; } }
static inline void lv1(W* w, f32& a, f32& b, f32& c) { W* p; a = w->x30; p = w->x3c; if (p != NULL) { lv2(p, b, c); a = a * b; } }
static inline void lv0(W* w, f32& a, f32& b, f32& c, f32& d) { W* p; a = w->x30; p = w->x3c; if (p != NULL) { lv1(p, b, c, d); a = a * b; } }
static inline f32 scx343(W* w) { f32 f = w->x34; W* p = w->x3c; if (p != NULL) { f = f * uiWindowChainBrightness(p); } return f; }
static inline f32 scx342(W* w) { f32 f = w->x34; W* p = w->x3c; if (p != NULL) { f = f * scx343(p); } return f; }
static inline f32 scx341(W* w) { f32 f = w->x34; W* p = w->x3c; if (p != NULL) { f = f * scx342(p); } return f; }
static inline f32 scx340(W* w) { f32 f = w->x34; W* p = w->x3c; if (p != NULL) { f = f * scx341(p); } return f; }
#if TARGET_PC
class VW { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } };
#else
class VW { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(int); };
#endif
void shopRecipientCanReceiveItem(void* p, void* arg);
#define ensure(w, id, f) \
    w = uiTaskWindowFindById(o, id, 0); \
    if (w == NULL) { \
        w = f; \
        uiSlideTaskInsertEntry(o, w); \
    }
static inline void setCB(W* b, void (*f)(void*, void*), int k) { b->x7c = (void*)f; b->x80 = k; }
static inline void setH(Sc* o, Msgs* m) { const char* s = m->x68; W* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) p->x64 = s; }
#define S6(fn) \
void fn(Sc* o) { \
    W* a; \
    W* b; \
    ensure(a, 7, (W*)o->x58); \
    { f32 f0, f1, f2, f3; lv0(a, f0, f1, f2, f3); if (1.0f != f0) { \
        uiFadeTaskCreate(o, a, 0); \
    } } \
    b = uiTaskWindowFindById(o, 3, 0); \
    b->x50 = 1; \
    if (b->xc != 0x1c) { \
        s16 x = b->xa; \
        Pt p; \
        p.x = x; \
        p.y = 0x1c; \
        uiSlideTaskCreateModeB(o, b, &p, 1); \
    } \
    b->x51 = 0; \
    setCB(b, shopRecipientCanReceiveItem, a->x48); \
    if (1.0f != scx340(b)) { \
        uiBrightnessTaskCreate(o, b, 0, 1.0f); \
    } \
    a = uiTaskWindowFindById(o, 4, 0); \
    if (a->xa != 0x20) { \
        s16 y = a->xc; \
        Pt p; \
        p.x = 0x20; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, a, &p, 0); \
    } \
    ((VW*)a)->v34(unitListWindowEntryAtCursor(b)); \
    a->x4c = 0; \
    a->x68 = 0; \
    a->x4e = 1; \
    { \
        W* c = uiTaskWindowFindById(o, 6, 0); \
        if (c != NULL && c->xa != 0x150) { \
            s16 y = c->xc; \
            Pt p; \
            p.x = 0x150; \
            p.y = y; \
            uiSlideTaskCreateModeB(o, c, &p, 0); \
        } \
    } \
    { \
        W* c = uiTaskWindowFindById(o, 5, 0); \
        if (c->xa != 0x12a) { \
            s16 y = c->xc; \
            Pt p; \
            p.x = 0x12a; \
            p.y = y; \
            uiSlideTaskCreateModeB(o, c, &p, 0); \
        } \
    } \
    uiSlideTaskMoveEntryToEnd(o, b); \
    setH(o, o->x64); \
}
#define SHOW(fn) \
void fn(Sc* o) { \
    W* w; \
    ensure(w, 0, o->x4c); \
    if (w->xa != 0xe0) { \
        s16 y = w->xc; \
        Pt p; \
        p.x = 0xe0; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, w, &p, 0); \
    } \
    ensure(w, 1, o->x54); \
    if (w->xa != 0x14e) { \
        s16 y = w->xc; \
        Pt p; \
        p.x = 0x14e; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, w, &p, 0); \
    } \
    ensure(w, 2, o->x50); \
    { f32 f3, f2, f1, f0; lv0(w, f0, f1, f2, f3); if (1.0f != f0) { \
        uiFadeTaskCreate(o, w, 0); \
    } } \
}
SHOW(shopListPanesSlideIn)
SHOW(shopListPanesSlideInSecond)
S6(shopRecipientListShow)
S6(shopRecipientListShowSecond)

extern char lbl_8041EB20[];
int helpWindowIsOpen(void*);
void helpWindowClose(void*);
#if TARGET_PC
FE10_PROTO void helpWindowOpenForItem(void*, void*, p32arg, f32, f32);
FE10_PROTO int itemSlotTotalPrice(p32arg);
#else
void helpWindowOpenForItem(void*, void*, int, f32, f32);
int itemSlotTotalPrice(int);
#endif
int gameDataMoneyGet(void*);
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
int itemListOccupiedCount(void* m);
void messageArgSetInt(int, int);
void rectFadeProcSpawnIn(void*, int);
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
#define HELP(o, fld) {     const char* s = o->x64->fld;     W* p = uiTaskWindowFindById(o, -0x1000, 0);     if (p != NULL) {         p->x64 = s;     } }
#define SND(k) soundSfxStart(lbl_803711E8 + k, 0.0f)
#define RELEASE(o) {     RO* r = o->x58;     if (r != NULL) {         if (--r->rc == 0) {             if (r != NULL) {                 r->destroy(1);             }         }         o->x58 = NULL;     } }
#if TARGET_PC
class VS { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); } int v34(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } };
#else
class VS { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); virtual int v34(int); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(int); };
#endif
struct Ps { s16 x, y; };
#define MV(w, xv, yv) {     s16 y = yv;     Pt p;     p.x = xv;     p.y = y;     uiSlideTaskCreateModeC(o, w, &p, 0); }

extern char lbl_8041EB20[];
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt mk(u32 r) { Pt p; p.x = (s16)r; p.y = (s16)(r >> 16); return p; }
#else
static inline Pt mk(u32 r) { Pt p; p.x = r >> 16; p.y = r; return p; }
#endif
void fn_80207EEC_(void);
#define PRICE(o, it) ((int)(*(f32*)((u8*)o + 0x60) * (f32)itemSlotTotalPrice(it)))
#define BUYK(fn) \
void fn(Sc* o) { \
    ((W*)o->x58)->x4c = 1; \
    uiTaskWindowUpdateFirst(o); \
    if (!inputBlocked()) { \
        int k = ((VS*)lbl_804CB5B8)->v48(); \
        if ((k & 0x400) && helpWindowIsOpen(lbl_8041EB20) == 0) { \
            W* a = (W*)o->x58; \
            int it = (int)a->x44p; \
            s16 n = a->x48; \
            int pr = PRICE(o, it); \
            if (pr * n > gameDataMoneyGet(lbl_803CAB38)) { \
                SND(0x74); \
                talkWindowResetForMessage(o->x64->x34); \
                HELP(o, x74); \
                o->x5e = 8; \
                procScriptGotoState(o, 0x13); \
            } else { \
                SND(0x82); \
                uiFadeTaskCreateOut(o, o->x58, 0); \
                { \
                    s16 n2 = ((W*)o->x58)->x48; \
                    int pr2 = PRICE(o, it); \
                    messageArgSetInt(0, pr2 * n2); \
                } \
                talkWindowResetForMessage(o->x64->x1c); \
                nodeUnblock(o); \
            } \
        } else if ((k & 0x2000) && helpWindowIsOpen(lbl_8041EB20) == 0) { \
            Pt p = mk(((VS*)o->x58)->v30()); \
            helpWindowOpenForItem(lbl_8041EB20, o, (int)((W*)o->x58)->x44p, p.x, p.y); \
            *(u32*)lbl_8041EB20 |= 2; \
        } else if ((k & 0x2800) && helpWindowIsOpen(lbl_8041EB20) != 0) { \
            helpWindowClose(lbl_8041EB20); \
        } else if ((k & 0x800) && helpWindowIsOpen(lbl_8041EB20) == 0) { \
            uiFadeTaskCreateOut(o, o->x58, 0); \
            RELEASE(o); \
            uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 0, 0)); \
            talkWindowResetForMessage(o->x64->xc); \
            HELP(o, x7c); \
            procScriptGotoState(o, 5); \
            SND(0x92); \
        } \
    } \
}
BUYK(shopQuantityInput)
BUYK(shopQuantityInputSecond)

extern char lbl_803CA870_[];
#if TARGET_PC
FE10_PROTO int unitCountItems(p32arg);
#else
int unitCountItems(int);
#endif
void fn_80079210(void*);
#if TARGET_PC
FE10_PROTO void unitAddItemByName(p32arg, p32arg);
#else
void unitAddItemByName(int, int);
#endif
void gameDataMoneySet(void*, int);
#if TARGET_PC
FE10_PROTO void itemListAddItemByName(void*, p32arg);
#else
void itemListAddItemByName(void*, int);
#endif
void shopListCursorSet(void*, int);
#if TARGET_PC
class VL { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class VL { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); };
#endif
#if TARGET_PC
typedef struct LN { FE10_P32(struct LN) prev; FE10_P32(struct LN) next; FE10_P32(void) val; } LN;
#else
typedef struct LN { struct LN* prev; struct LN* next; void* val; } LN;
#endif
#if TARGET_PC
struct Slot { int size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct Slot { int size; LN* prev; LN* next; };
#endif
#if TARGET_PC
typedef struct Item { FE10_P32(int) x0; u8 pad[0x22]; u8 x26; } Item;
#else
typedef struct Item { int* x0; u8 pad[0x22]; u8 x26; } Item;
#endif
struct E0 { };
struct B2 { E0 op; Item* v; B2(Item* x) : v(x) {} };
static inline LN* findIf(LN* f, LN* l, B2 p) { while (f != l && f->val != p.v) f = f->next; return f; }
static inline LN* adv(LN* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
#if TARGET_PC
#define ATS(name, SZ, CU) \
static inline ptr32<void>* name(VL* w, int i) { \
    u8* c; u8* s; \
    c = (u8*)w + i * 2; \
    s = (u8*)w + i * 12; \
    if (*(int*)(s + SZ) == 0) return NULL; \
    { \
        s16 n = *(s16*)(c + CU); \
        LN* it = adv(((LN*)fe10_p32(*(uint32_t*)(s + SZ + 8))), n); \
        return &it->val; \
    } \
}
#else
#define ATS(name, SZ, CU) \
static inline void** name(VL* w, int i) { \
    u8* c; u8* s; \
    c = (u8*)w + i * 2; \
    s = (u8*)w + i * 12; \
    if (*(int*)(s + SZ) == 0) return NULL; \
    { \
        s16 n = *(s16*)(c + CU); \
        LN* it = adv(*(LN**)(s + SZ + 8), n); \
        return &it->val; \
    } \
}
#endif
ATS(atA, 0x74, 0x5e)
static inline int avail2() { int* m = convoyListForCurrentArmy(); return *m - itemListOccupiedCount(m); }

static inline void setHf(Sc* o, const char* s) { W* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) p->x64 = s; }
#define BACK2(fn) \
void fn(Sc* o) { \
    W* a; \
    W* b; \
    W* c; \
    ensure(a, 0, o->x4c); \
    if (a->xa != 0xe0) { \
        s16 y = a->xc; \
        Pt p; \
        p.x = 0xe0; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, a, &p, 0); \
    } \
    ensure(b, 1, o->x54); \
    if (b->xa != 0x14e) { \
        s16 y = b->xc; \
        Pt p; \
        p.x = 0x14e; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, b, &p, 0); \
    } \
    ensure(c, 2, o->x50); \
    { f32 f3, f2, f1, f0; lv0(c, f0, f1, f2, f3); if (1.0f != f0) { \
        uiFadeTaskCreate(o, c, 0); \
    } } \
    uiSlideTaskMoveEntryToEnd(o, a); \
    setHf(o, o->x64->x7c); \
}
BACK2(shopListPanesSlideInRefresh)
BACK2(shopListPanesSlideInRefreshSecond)

#if TARGET_PC
typedef struct LN2 { FE10_P32(struct LN2) prev; FE10_P32(struct LN2) next; u8 v[4]; } LN2;
#else
typedef struct LN2 { struct LN2* prev; struct LN2* next; u8 v[4]; } LN2;
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct SD { FE10_P32(void) vt; int rc; u8 pad[0x40 - 8]; int size; FE10_P32(LN2) prev; FE10_P32(LN2) next; FE10_P32(RO) x4c; FE10_P32(RO) x50; FE10_P32(RO) x54; FE10_P32(RO) x58; } SD;
#else
typedef struct SD { void* vt; int rc; u8 pad[0x40 - 8]; int size; LN2* prev; LN2* next; RO* x4c; RO* x50; RO* x54; RO* x58; } SD;
#endif
extern u32 lbl_804CB878;
void itemSlotDtor(void*, int);
void uiWindowTaskDestroy(void*, int);
void fn_80079210(void*);
#define RELF(o, f) { \
    RO* r = o->f; \
    if (r != NULL) { \
        if (--r->rc == 0) { \
            if (r != NULL) { \
                r->destroy(1); \
            } \
        } \
        o->f = NULL; \
    } \
}
#define SDTOR(fn) \
void fn(SD* o) { \
    lbl_804CB878 &= ~0x10; \
    if (o != NULL) { \
        RELF(o, x4c); \
        RELF(o, x50); \
        RELF(o, x54); \
        RELF(o, x58); \
        { \
            int* l = &o->size; \
            if (l != NULL) { \
                if (l != NULL) { \
                    if (l != NULL) { \
                        LN2* e; \
                        LN2* n; \
                        n = o->next; \
                        e = (LN2*)&o->prev; \
                        if (n != e) { \
                            LN2* b = e->prev; \
                            n->prev->next = b->next; \
                            b->next->prev = n->prev; \
                            while (n != e) { \
                                LN2* d; \
                                itemSlotDtor(n->v, -1); \
                                d = n; \
                                n = n->next; \
                                fn_80079210(d); \
                                o->size--; \
                            } \
                        } \
                    } \
                } \
            } \
        } \
        uiWindowTaskDestroy(o, 0); \
    } \
}
SDTOR(procBaseItemShopDtor)
SDTOR(procBaseWeaponShopDtor)

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Un { u8 pad[0xec]; int xec; u8 p0[4]; struct Un_xf4_t { u8 pad[8]; u8 x8; }; FE10_P32(Un_xf4_t) xf4; u8 pad2[0x3f0 - 0xf8]; } Un;
#else
typedef struct Un { u8 pad[0xec]; int xec; u8 p0[4]; struct { u8 pad[8]; u8 x8; }* xf4; u8 pad2[0x3f0 - 0xf8]; } Un;
#endif
extern Un* lbl_804CB810;
extern int lbl_804CAA08[1];
extern u8 lbl_804CAA10[3]; /* {0, 5, 0xff} for the second screen */
extern u8 lbl_804CAA14[3]; /* {0, 5, 0xff} for the first */
struct K3 { u8 v[3]; };
void* memset(void*, int, unsigned int);
int unitFirstFreeItemSlot(Un*);
int itemListFirstEmptySlot(void*);
static inline Un* unitAt(int id) { return (u8)id != 0 ? &lbl_804CB810[(u8)id - 1] : NULL; }
typedef struct Un3F0 { u8 x[0x3f0]; } Un3F0;
/* The kind list is a copy of a .sdata object (one per screen in the original),
 * not an initializer template (that would sit in .sdata2). */
static inline int canAny(u8* init) {
    int found = 0;
    K3 kinds = *(K3*)init;
    u8 mask[0xb];
    memset(mask, (u8)lbl_804CAA08[0], 0xb);
    {
        u8* k = kinds.v;
        while (*k != 0xff) {
            mask[*k] = 1;
            k++;
        }
    }
    {
        int u;
        for (u = 1; u <= 0xfe; u++) {
            Un* n = unitAt(u);
            if (n->xec != 0 && mask[n->xf4->x8] != 0 && unitFirstFreeItemSlot(n) >= 0) {
                found = 1;
                break;
            }
        }
    }
    if (found == 0 && gameDataHasConvoy(lbl_803CAB38) != 0) {
        if (itemListFirstEmptySlot(convoyListForCurrentArmy()) >= 0) found = 1;
    }
    return found;
}
#define CHK(fn, init) \
void fn(Sc* o) { \
    if (canAny(init) != 0) { \
        talkWindowResetForMessage(o->x64->x4); \
        setHf(o, o->x64->x70); \
    } else { \
        talkWindowResetForMessage(o->x64->x54); \
        setHf(o, o->x64->x74); \
        procScriptGotoState(o, 0x17); \
    } \
}
CHK(shopCapacityCheck, lbl_804CAA14)
CHK(shopCapacityCheckSecond, lbl_804CAA10)

#define MV(w, xv, yv) { \
    s16 y = yv; \
    Pt p; \
    p.x = xv; \
    p.y = y; \
    uiSlideTaskCreateModeC(o, w, &p, 0); \
}
#define CANCEL(fn, back, init) \
void fn(Sc* o) { \
    W* a; W* b; W* c; W* d; \
    a = uiTaskWindowFindById(o, 3, 0); \
    uiTaskWindowFindById(o, 7, 0); \
    b = uiTaskWindowFindById(o, 4, 0); \
    c = uiTaskWindowFindById(o, 6, 0); \
    d = uiTaskWindowFindById(o, 5, 0); \
    { \
        s16 x = a->xa; \
        Pt p; \
        p.x = x; \
        p.y = -0x24; \
        uiSlideTaskCreateModeC(o, a, &p, 0); \
    } \
    MV(b, -0x34, b->xc); \
    if (c != NULL) { \
        MV(c, 0x1a4, c->xc); \
    } \
    MV(d, 0x17e, d->xc); \
    RELEASE(o); \
    back(o); \
    if (canAny(init) != 0) { \
        talkWindowResetForMessage(o->x64->x8); \
        setHf(o, o->x64->x64s); \
        procScriptGotoState(o, 5); \
    } else { \
        talkWindowResetForMessage(o->x64->x58); \
        setHf(o, o->x64->x74); \
        procScriptGotoState(o, 0x17); \
    } \
}
#pragma use_lmw_stmw on
CANCEL(shopRecipientScreensClose, shopListPanesSlideInRefresh, lbl_804CAA14)
CANCEL(shopRecipientScreensCloseSecond, shopListPanesSlideInRefreshSecond, lbl_804CAA10)
#pragma use_lmw_stmw off
#define NOMONEY(fn) \
void fn(Sc* o) { \
    W* a; W* b; W* c; \
    ensure(a, 0, o->x4c); \
    if (a->xa != 0xe0) { \
        s16 y = a->xc; \
        Pt p; \
        p.x = 0xe0; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, a, &p, 0); \
    } \
    ensure(a, 7, (W*)o->x58); \
    { f32 f0, f1, f2, f3; lv0(a, f0, f1, f2, f3); if (1.0f != f0) { \
        uiFadeTaskCreate(o, a, 0); \
    } } \
    a->x40b = 1; \
    ensure(b, 1, o->x54); \
    if (b->xa != 0x14e) { \
        s16 y = b->xc; \
        Pt p; \
        p.x = 0x14e; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, b, &p, 0); \
    } \
    ensure(c, 2, o->x50); \
    if (1.0f != scx300(c)) { \
        uiFadeTaskCreate(o, c, 0); \
    } \
    uiSlideTaskMoveEntryToEnd(o, a); \
    setHf(o, o->x64->x64s); \
}
NOMONEY(shopQuantityPanelShow)
NOMONEY(shopQuantityPanelShowSecond)

#define BLK(fn, mid) \
void fn(Sc* o) { \
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0)); \
    if (!inputBlocked() && (((VS*)lbl_804CB5B8)->v48() & 0xc00)) { \
        mid \
        nodeUnblock(o); \
    } \
}
BLK(shopWarehouseFullAck, uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 3, 0)); talkWindowResetForMessage(o->x64->x50); SND(0xb5);)
BLK(shopCapacityFullAck, talkWindowResetForMessage(o->x64->x5c); SND(0xb5); setHf(o, o->x64->x78);)
void shopReturnFromUnitList(Sc* o) {
    W* a = uiTaskWindowFindById(o, 3, 0);
    W* b = uiTaskWindowFindById(o, 4, 0);
    unitListWindowCursorToEntry(a, *(int*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28));
    ((VS*)b)->v34(unitListWindowEntryAtCursor(a));
    procScriptGotoState(o, o->x5e);
}
}
