#include "game/names.h"
/* wip: askWindowBuild; everything matches except the register numbers in the two lazy
   static constructors (inline helper form was 25/105 words off; the placement-new form below is worse).
   askWindowBuildMultiLine, askWindowBuildWide and messageWindowBuildYesNo share this shape. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void* fn_80079150(int);

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct KeyStr { FE10_P32(void) vt; u8 x4; u8 pad5[3]; FE10_P32(const char) x8; u8 xc; u8 xd; u8 pade[2]; } KeyStr;
#else
typedef struct KeyStr { void* vt; u8 x4; u8 pad5[3]; const char* x8; u8 xc; u8 xd; u8 pade[2]; } KeyStr;
#endif
extern KeyStr lbl_8041EFB0;
extern KeyStr lbl_8041EFC0;
extern KeyStr lbl_8041EFD0;
extern KeyStr lbl_8041EFE0;
extern KeyStr lbl_8041EFF0;
extern KeyStr lbl_8041F000;
extern KeyStr lbl_8041F010;
extern KeyStr lbl_8041F020;
extern s8 lbl_804CBE18;
extern s8 lbl_804CBE19;
extern s8 lbl_804CBE1A;
extern s8 lbl_804CBE1B;
extern s8 lbl_804CBE1C;
extern s8 lbl_804CBE1D;
extern s8 lbl_804CBE1E;
extern s8 lbl_804CBE1F;
extern char lbl_8038C830[];
extern char lbl_8038C7B8[];
extern char lbl_8038C740[];
extern char lbl_8036ED60[];
extern char lbl_8038C8A8[];
extern char lbl_8038C2C8[];
extern char lbl_8038C668[];

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct Win {
    FE10_P32(void) vt0;
    FE10_P32(void) vt4;
    s16 x8, xa, xc, xe;
    s16 x10, x12, x14, x16;
    f32 x18;
    s16 x1c, x1e;
    FE10_P32(void) x20;
    u8 x24, x25, x26;
} Win;
#else
typedef struct Win {
    void* vt0;
    void* vt4;
    s16 x8, xa, xc, xe;
    s16 x10, x12, x14, x16;
    f32 x18;
    s16 x1c, x1e;
    void* x20;
    u8 x24, x25, x26;
} Win;
#endif

class KB {
public:
    void* vt;
    u8 x4;
    const char* x8;
    u8 xc;
    u8 xd;
    KB(const char* s, u8 a, u8 b) {
        vt = lbl_8038C830;
        x4 = 0;
        x8 = s;
        xc = a;
        xd = b;
    }
};
class KA : public KB {
public:
    KA(const char* s) : KB(s, 0x1f, 4) { vt = lbl_8038C7B8; }
};
#if TARGET_PC
inline void* operator new(__SIZE_TYPE__, void* p) { return p; }
#else
inline void* operator new(unsigned long, void* p) { return p; }
#endif


class KC : public KB {
public:
    KC(const char* s) : KB(s, 0x1f, 4) { vt = lbl_8038C740; }
};

Win* askWindowBuild(void* a) {
    Win* w;
    if (!lbl_804CBE18) {
        new (&lbl_8041EFB0) KA(lbl_8036ED60);
        lbl_804CBE18 = 1;
    }
    if (!lbl_804CBE19) {
        new (&lbl_8041EFC0) KC(lbl_8036ED60 + 8);
        lbl_804CBE19 = 1;
    }
    ((VO0*)&lbl_8041EFB0)->v58(0);
    ((VO0*)&lbl_8041EFC0)->v58(0);
    w = (Win*)fn_80079150(0x28);
    if (w != NULL) {
        w->vt0 = lbl_8038C2C8;
        w->vt4 = lbl_8038C8A8;
        w->x8 = 0x80;
        w->xa = 0x9c;
        w->xc = 0x160;
        w->xe = 0x88;
        w->x10 = 0;
        w->x12 = 0;
        w->x14 = 0;
        w->x16 = 0;
        w->x18 = 10.0f;
        w->x1c = 0x20;
        w->x1e = 4;
        w->vt4 = lbl_8038C668;
        w->x20 = 0;
        w->x24 = 0;
        w->x25 = 0x1f;
        w->x26 = 4;
    }
    w->x20 = a;
    return w;
}

}
