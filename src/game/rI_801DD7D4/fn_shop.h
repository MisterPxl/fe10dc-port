#include "game/names.h"
// Shared declarations for the shop scene functions in 0x80205000..0x80211000 (round 8).
// Struct layouts and inline shapes were chosen for code generation.
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
extern char lbl_803711E8[];
extern char lbl_803CAB38[];
extern u8 lbl_803CA870[];
extern VO0N* lbl_804CB5B8;
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct W {
    u8 pad[8];
    u8 x8[2];
    s16 xa, xc, xe, x10;
    u8 paxe[0x30 - 0x12];
    f32 x30, x34;
    u8 pad38[4];
    FE10_P32(struct W) x3c;
    u8 pad40[0x44 - 0x40];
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
    u8 pad40[0x44 - 0x40];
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
    u8 pad[0xc];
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
    u8 pad50[0x68-0x50];
    FE10_P32(const char) x68;
    FE10_P32(const char) x6c;
    u8 pad70[0x74-0x70];
    FE10_P32(const char) x74;
    u8 pad78[0x7c-0x78];
    FE10_P32(const char) x7c;
} Msgs;
#else
typedef struct Msgs {
    u8 pad[0xc];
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
    u8 pad50[0x68-0x50];
    const char* x68;
    const char* x6c;
    u8 pad70[0x74-0x70];
    const char* x74;
    u8 pad78[0x7c-0x78];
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
    u8 pad60[4];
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
    u8 pad60[4];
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
int unitListWindowEntryAtCursor(void*);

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
#if TARGET_PC
FE10_PROTO void shopRecipientCanReceiveItem(void* p, ptr32<const void>);
#else
void shopRecipientCanReceiveItem(void* p, void* arg);
#endif
#define ensure(w, id, f) \
    w = uiTaskWindowFindById(o, id, 0); \
    if (w == NULL) { \
        w = f; \
        uiSlideTaskInsertEntry(o, w); \
    }
static inline void setCB(W* b, void (*f)(void), int k) { b->x7c = (void*)f; b->x80 = k; }
static inline void setH(Sc* o, Msgs* m) { const char* s = m->x68; W* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) p->x64 = s; }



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
int itemListOccupiedCount(void*);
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
void shopQuantityPanelShow(void*);
void shopListPanesSlideInRefresh(void*);
void shopQuantityPanelShowSecond(void*);
void shopListPanesSlideInRefreshSecond(void*);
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
typedef struct LS { FE10_P32(struct LS) prev; FE10_P32(struct LS) next; FE10_P32(void) val; } LS;
#else
typedef struct LS { struct LS* prev; struct LS* next; void* val; } LS;
#endif
#if TARGET_PC
struct Slot { int size; FE10_P32(LS) prev; FE10_P32(LS) next; };
#else
struct Slot { int size; LS* prev; LS* next; };
#endif
#if TARGET_PC
typedef struct Item { FE10_P32(int) x0; u8 pad[0x22]; u8 x26; } Item;
#else
typedef struct Item { int* x0; u8 pad[0x22]; u8 x26; } Item;
#endif
struct E0 { };
struct B2 { E0 op; Item* v; B2(Item* x) : v(x) {} };
static inline LS* findIf(LS* f, LS* l, B2 p) { while (f != l && f->val != p.v) f = f->next; return f; }
static inline LS* adv(LS* it, s16 n) {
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
        LS* it = adv(((LS*)fe10_p32(*(uint32_t*)(s + SZ + 8))), n); \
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
        LS* it = adv(*(LS**)(s + SZ + 8), n); \
        return &it->val; \
    } \
}
#endif
ATS(atA, 0x74, 0x5e)
ATS(atB, 0x80, 0x64)
static inline int avail2() { int* m = convoyListForCurrentArmy(); return *m - itemListOccupiedCount(m); }
void* fn_80079150(u32);
extern u8 lbl_8038CB1C[], lbl_8038CAF0[], lbl_8038CD00[];
#if TARGET_PC   /* team array (rH Team: head/tail/n, 12 bytes): 32-bit slots */
extern ptr32<void>* lbl_804CB814;
#else
extern void** lbl_804CB814;
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF {
    FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; FE10_P32(void) a3c;
};
#else
struct WF {
    void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; void* a3c;
};
#endif
static inline void wfInit(WF* w, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    w->rc = 0;
    w->vt = lbl_8038CB1C;
    w->id = -1;
    w->x0 = x0; w->y0 = y0; w->x1 = x1; w->y1 = y1;
    w->ix0 = 0; w->iy0 = 0; w->ix1 = ix1; w->iy1 = iy1;
    w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
    w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
    w->a26 = a26; w->a28 = 0;
    w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
    w->flags = fl; w->a3c = 0;
}
#if TARGET_PC
struct LN { FE10_P32(void) prev; FE10_P32(void) next; };
#else
struct LN { void* prev; void* next; };
#endif
struct G40 { WF w; int a40; LN l44; };
static inline void lnInit(LN* l) { l->next = l; l->prev = l; }
static inline void gInit(G40* g, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    wfInit(&g->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
    g->w.vt = lbl_8038CAF0;
    g->a40 = 0;
    lnInit(&g->l44);
}
#if TARGET_PC
class Lst { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } };
#else
class Lst { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(void*); virtual int v34(); virtual int v38(void*); };
#endif
#if TARGET_PC
struct L84 { WF w; int a40; LN l44; int a4c; u8 a50, a51; s16 a52; u8 p54[2]; s16 a56, a58, a5a, a5c, a5e; f32 a60; s16 a64; u8 p66[0xa]; int a70; LN l74; FE10_P32(void) a7c; int a80; FE10_P32(void) a84; };
#else
struct L84 { WF w; int a40; LN l44; int a4c; u8 a50, a51; s16 a52; u8 p54[2]; s16 a56, a58, a5a, a5c, a5e; f32 a60; s16 a64; u8 p66[0xa]; int a70; LN l74; void* a7c; int a80; void* a84; };
#endif
static inline void l84Init(L84* o, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    gInit((G40*)o, x0, y0, x1, y1, ix1, iy1, a26, fl);
    o->w.vt = lbl_8038CD00;
    o->a4c = 0;
    o->a50 = 1;
    o->a51 = 0;
    o->a52 = 0;
    o->a56 = -0x8000;
    o->a58 = -0x8000;
    o->a5a = 0;
    o->a5c = 3;
    o->a5e = 0x1e;
    o->a60 = 0.0f;
    o->a64 = 0;
    o->a70 = 0;
    {LN* l = &o->l74; l->next = l; l->prev = l;}
    o->a7c = 0;
    ((Lst*)o)->v2C();
}
static inline void mvx(Sc* o, W* w, s16 xv) { s16 y = w->xc; Pt p; p.x = xv; p.y = y; uiSlideTaskCreateModeC(o, w, &p, 0); }
#if TARGET_PC
FE10_PROTO void helpWindowShowItem(void*, p32arg, f32, f32);
#else
void helpWindowShowItem(void*, int, f32, f32);
#endif
