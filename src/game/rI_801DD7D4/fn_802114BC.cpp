#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u16);
#else
void gfxStateLoadTexture(int, u16);
#endif
void gfxDepthAdd(f32);
int textWidthEscaped(const char*, int, f32);
int textLineHeightScaled(int, f32);
void textDrawFormattedSized(s16, s16, int, int, int, const char*, f32, f32, ...);
const char* messageTextResolve(const char*);
void iconCellDraw(s16, s16, int, int, int, int);
void windowFrameThreePartDraw(s16, s16, s16, int);
extern char lbl_8038F4B0[];
extern char lbl_804CAA18[4];
extern char lbl_804CAA20[7];
extern char lbl_804CAA28[7];
extern char lbl_804CAA30[4];
extern char lbl_804CAA34[7];
extern char lbl_804CAA3C[7];
extern char lbl_804CAA44[7];
extern char lbl_804CAA4C[7];
extern char lbl_804CAA54[7];
extern char lbl_804CAA5C[7];
typedef struct KB { u8 pad[0x2d]; u8 x2d; u8 x2e; u8 pad2f[5]; RList l; } KB;
#if TARGET_PC
class Wd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(KB* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    u8 p4[6];
    s16 xa, xc, xe, x10, x12, x14, x16, x18;
    u8 p1a[0x38 - 0x1a];
    u32 x38;
    FE10_P32(void) x3c;
    int x40;
};
#else
class Wd {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(KB*);
    u8 p4[6];
    s16 xa, xc, xe, x10, x12, x14, x16, x18;
    u8 p1a[0x38 - 0x1a];
    u32 x38;
    void* x3c;
    int x40;
};
#endif
static inline int kind3(int i) {
    switch (i) {
    case 0: return 0x16;
    case 1: return 0x17;
    case 2: return 0x18;
    default: return 0xb;
    }
}
static inline int kind6(int i) {
    switch (i) {
    case 0: return 0xb;
    case 1: return 0xc;
    case 2: return 0xd;
    case 3: return 0xe;
    case 4: return 0xf;
    case 5: return 0x10;
    default: return 0xb;
    }
}
#define TAB_LOOP(n, kind)     for (i = 0; i < n; i++) {         gfxStateBegin();         gfxDepthAdd(0.01f);         gfxStateEnd();         {             int k = kind(i);             int sel = 0;             BOOL ok = 0;             if (a->x2d == 0 && a->x2e == 0 && o->x3c != NULL) ok = 1;             if (ok) {                 void* c = o->x3c;                 if ((a->l.size != 0 ? (void*)a->l.prev->val : NULL) == c) sel = 1;             }             iconCellDraw(x, y, k, i == o->x40, sel, 0x10);         }         x += st;     }
#define TAB_TITLE     {         int t;         w = (int)((s16)(o->xe - o->xa) - x);         t = (s16)(o->x18 - o->x14);         t = (t - textLineHeightScaled(-1, 1.0f)) >> 1;         gfxStateBegin();         gfxStateLoadTexture(0, o->x38 | 3);         gfxStateEnd();         TITLE_SWITCH         {             int d = ((s16)w - textWidthEscaped(s, -1, 0.8f)) >> 1;             textDrawFormattedSized((int)(x + d), y + t - 1.0f, 1, 1, 0, s, 0.8f, 0.0f);         }         windowFrameThreePartDraw(x, y, w, 0x10);     }
void iconButtons3Draw(Wd* o, KB* a) {
    const char* s;
    int i;
    int w;
    f32 x, y;
    o->v18(a);
    x = 0.0f;
    y = x; f32 st=20.0f;
    TAB_LOOP(3, kind3)
#define TITLE_SWITCH         switch (o->x40) {         case 0: s = messageTextResolve(lbl_804CAA28); break;         case 1: s = messageTextResolve(lbl_804CAA20); break;         case 2: s = messageTextResolve(lbl_8038F4B0); break;         default: s = lbl_804CAA18; break;         }
    TAB_TITLE
#undef TITLE_SWITCH
}
void iconButtons6Draw(Wd* o, KB* a) {
    const char* s;
    int i;
    int w;
    f32 x, y;
    o->v18(a);
    x = 0.0f;
    y = x; f32 st=20.0f;
    TAB_LOOP(6, kind6)
#define TITLE_SWITCH         switch (o->x40) {         case 0: s = messageTextResolve(lbl_804CAA5C); break;         case 1: s = messageTextResolve(lbl_804CAA54); break;         case 2: s = messageTextResolve(lbl_804CAA4C); break;         case 3: s = messageTextResolve(lbl_804CAA44); break;         case 4: s = messageTextResolve(lbl_804CAA3C); break;         case 5: s = messageTextResolve(lbl_804CAA34); break;         default: s = lbl_804CAA30; break;         }
    TAB_TITLE
}
void iconButtons3AltDraw(Wd* o, KB* a) {
    int i;
    f32 x, y;
    o->v18(a);
    x = 0.0f;
    y = x; f32 st=20.0f;
    TAB_LOOP(3, kind3)
}
void iconButtons6AltDraw(Wd* o, KB* a) {
    int i;
    f32 x, y;
    o->v18(a);
    x = 0.0f;
    y = x; f32 st=20.0f;
    TAB_LOOP(6, kind6)
}
}
