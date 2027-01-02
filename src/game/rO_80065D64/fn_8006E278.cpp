#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* Window and menu sprite drawing built on frameEdgeSegmentDraw: frames, bars, unit panels, range stats. */
#include "game/rO_80065D64/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif
#pragma auto_inline off
struct Tex {
    u32 d[8];
    u16 w;
    u16 h;
};
extern "C" {
extern void* lbl_804CB58C;
extern void tplGetTextureObject(void*, Tex*, u16);
extern u16 fn_80305DF8(Tex*);
extern u16 fn_80305E0C(Tex*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxStateLoadTexture(Tex*, int);
extern void gfxDepthAdd(f32);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetQuadUv(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void gfxAppendText(p32arg);
#else
extern void gfxAppendText(int);
#endif
extern void gfxDrawEnd(void);
extern Tex frameEdgeSegmentDraw(int x, int y, int w, int h, int u0, int v0, int u1, int v1, int color, u8 alpha, u16 id, int flags);

static inline void TexLoad(Tex* t, u16 id) {
    tplGetTextureObject(lbl_804CB58C, t, id);
    t->w = fn_80305DF8(t);
    t->h = fn_80305E0C(t);
}

static inline Tex Spr(int x, int y, int w, int h, int color, u8 alpha, u16 id, int flags) {
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    return frameEdgeSegmentDraw(x, y, w, h, 0, 0, t.w, t.h, color, alpha, id, flags);
}

static inline Tex Spr3(int x, int y, int color, u8 alpha, u16 id, int flags) {
    Tex t0;
    TexLoad(&t0, id);
    int w = t0.w;
    int h = t0.h;
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    return frameEdgeSegmentDraw(x, y, w, h, 0, 0, t.w, t.h, color, alpha, id, flags);
}
void queuedMessageDraw(
#if TARGET_PC
int x, int y, int a, int b, int f, char* s
#else
int x, int y, int a, int b, int f, int s
#endif
) {
    Tex t0;
    TexLoad(&t0, 3);
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 500 - b, 1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxSetAlphaScale(a);
    gfxStateEnd();
    int flip = 0;
    int dx = 0x50;
    if (f) {
        flip = 1;
        dx = 0x50;
    }
    gfxDrawBegin(5);
    gfxSetQuadPos(x + dx, y + 6);
    gfxSetColour(0, 0, 0, 0xFF);
    gfxAppendText(s);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
    Spr(x, y, -1, -1, 1, 0xFF, 3, flip);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
}

void tipBannerLabelDraw(int x, int y, int w) {
    Tex t;
    TexLoad(&t, 0x28);
    int mid = w - t.w;
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x, y, 56.0f, 48.0f);
    gfxSetQuadUv(0.0f, 0.0f, 56.0f, 48.0f);
    gfxDrawEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x + 0x38, y, mid, 48.0f);
    gfxSetQuadUv(56.0f, 0.0f, 56.0f, 48.0f);
    gfxDrawEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x + mid + 0x38, y, t.w - 0x38, 48.0f);
    gfxSetQuadUv(56.0f, 0.0f, t.w, 48.0f);
    gfxDrawEnd();
}

#if TARGET_PC
extern FE10_PROTO u8 unitBiorhythmCategory(p32arg);
#else
extern u8 unitBiorhythmCategory(int);
#endif
#pragma use_lmw_stmw on
#pragma use_lmw_stmw off

extern void scissorLeftPaneSet(int, int);
#if TARGET_PC
extern FE10_PROTO char * unitGetFaceId(void*);
extern FE10_PROTO void* portraitCardCreate(p32arg, int);
#else
extern int unitGetFaceId(void*);
extern void* portraitCardCreate(int, int);
#endif
#if TARGET_PC
extern FE10_PROTO void* drawStateMatrixGet(p32arg);
#else
extern void* drawStateMatrixGet(int);
#endif
extern int fn_8028C1A0(f32);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, int);
#else
extern void gfxSetStateCallback(void (*)(int, int), int);
#endif
extern void faceDrawWithMouthAndEyes(int, int, int, void*);
extern void gfxClearStateCallback(void);
#if TARGET_PC
extern FE10_PROTO char* personDisplayName(p32arg);
extern FE10_PROTO char* recordDisplayName(p32arg);
#else
extern char* personDisplayName(int);
extern char* recordDisplayName(int);
#endif
extern u8 unitGetExperience(u8*);
extern char* strcpy(char*, const char*);
extern void faceReleaseAlt(void*);
void listFrameDraw(u8*, int, int, int);
extern int unitSkillCapacityMax(u8*);
extern int skillTableCapacityUsed(u8*);
extern int fn_80290DDC(char*, const char*, ...);
extern int textWidthEscaped(f32, const char*, int);
extern void textDrawPulsedAt(f32, f32, int, const char*);
extern char lbl_803622BC[];
void listFrameDrawWithSkillCapacity(u8* u, int x, int y) {
    char s[24];
    listFrameDraw(u, x, y, 0x2F);
    int col;
    int cur = unitSkillCapacityMax(u);
    int max = skillTableCapacityUsed(u + 300);
    col = 8;
    if (cur < max) {
        col = 0x23;
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-3.0f);
    gfxStateEnd();
    const char* fmt = lbl_803622BC;
    fn_80290DDC(s, fmt + 0x4D, max);
        f32 w = textWidthEscaped(1.0f, s, -1);
    textDrawPulsedAt((x + 0x46) - (w * 0.5f), y + 0x48, col, s);
    textDrawPulsedAt(x + 0x60, y + 0x48, 8, fmt + 0x55);
    fn_80290DDC(s, fmt + 0x4D, cur);
        f32 w2 = textWidthEscaped(1.0f, s, -1);
    textDrawPulsedAt((x + 0x7E) - (w2 * 0.5f), y + 0x48, 0xC, s);
    gfxStateBegin();
    gfxDepthAdd(3.0f);
    gfxStateEnd();
}

void frameWithEdgesDraw(int x, int y, int h) {
    Tex t;
    TexLoad(&t, 6);
    int tw = t.w;
    Spr(x + 3, y + 0x14, -1, h - 0x28, 1, 0xD2, 6, 0);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    t = Spr(x, y, -1, -1, 1, 0xFF, 4, 0);
    Spr(x, y + h - t.h, -1, -1, 1, 0xFF, 4, 2);
    Spr(x, y + 0x18, -1, h - 0x30, 1, 0xFF, 5, 0);
    Spr(x + tw - 5, y + 0x18, -1, h - 0x30, 1, 0xFF, 5, 1);
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}

#pragma use_lmw_stmw on
void infoCardFrameDraw(int x, int y, int w, u8 a) {
    if (w <= 0x10) {
        w = 0x10;
    }
    int m = w - 5;
    Spr3(x, y, 1, a, 0x29, 0);
    Spr(x + 3, y, m, 8, 1, a, 0x2A, 0);
    Spr3(x + m + 3, y, 1, a, 0x2B, 0);
}
#pragma use_lmw_stmw off

extern void gfxSelectScreenMatrix(int);
#if TARGET_PC
extern FE10_PROTO int* battleUnitUsableWeaponSlotOrDefault(p32arg);
extern FE10_PROTO int unitCanUseWeaponItem(p32arg, p32arg);
#else
extern int* battleUnitUsableWeaponSlotOrDefault(int);
extern int unitCanUseWeaponItem(int, int);
#endif
extern int fn_80291188(const char*, const char*);
extern void textDrawFormattedSized(f32, f32, s16, s16, int, int, int, const char*, ...);
void weaponInfoValueDraw(int u, const char* name, int cur, int max, u32 f, u32 g, f32 x, f32 y) {
    gfxSelectScreenMatrix(u);
    if (g == 1) {
        if (f != 1) {
            int ok = 0;
#if TARGET_PC   /* battle item record: item data pointer is a 32-bit slot */
            if (*(u32*)battleUnitUsableWeaponSlotOrDefault(u) != 0 && unitCanUseWeaponItem(u, fe10_p32(*(u32*)battleUnitUsableWeaponSlotOrDefault(u))) != 0) {
#else
            if (*battleUnitUsableWeaponSlotOrDefault(u) != 0 && unitCanUseWeaponItem(u, *battleUnitUsableWeaponSlotOrDefault(u)) != 0) {
#endif
                ok = 1;
            }
            if (ok) {
                goto L;
            }
        }
        textDrawFormattedSized(1.0f, 0.0f, 36.0f + x, y, 2, 0, 0, lbl_803622BC + 0x50);
        return;
    }
L:
    if (fn_80291188(name, lbl_803622BC + 0x7C) == 0) {
        if (cur == max) {
            textDrawFormattedSized(1.0f, 0.0f, 40.0f + x, y, 2, 0, 0, lbl_803622BC + 0x83, cur);
        } else {
            textDrawFormattedSized(1.0f, 0.0f, 28.0f + x, y, 2, 0, 0, lbl_803622BC + 0x83, cur);
            textDrawFormattedSized(1.0f, 0.0f, 52.0f + x, y, 2, 0, 0, lbl_803622BC + 0x87);
            if (max >= 10) {
                textDrawFormattedSized(1.0f, 0.0f, 59.0f + x, y, 2, 0, 0, lbl_803622BC + 0x83, max);
            } else {
                textDrawFormattedSized(1.0f, 0.0f, 52.0f + x, y, 2, 0, 0, lbl_803622BC + 0x83, max);
            }
        }
    } else {
        textDrawFormattedSized(1.0f, 0.0f, 35.0f + x, y, 2, 0, 0, lbl_803622BC + 0x89, cur);
    }
}

#if TARGET_PC
extern FE10_PROTO char* messageTextResolve(p32arg);
#else
extern char* messageTextResolve(int);
#endif
extern void gfxDepthAddInState(f32);
#pragma use_lmw_stmw off
void plateStackDraw(int x, int y, int mid) {
    char* s = messageTextResolve(mid);
    u16 w = textWidthEscaped(1.0f, s, -1);
    u16 hw = (u16)(w + 0xB0) >> 1;
    if (x + hw > 0x260) {
        x = x - (x + hw - 0x260);
    } else if (x - hw < 0) {
        x = hw;
    }
    int left = x - hw;
    Spr3(left, y, 1, 0xFF, 0x20, 0);
    left += 0x58;
    Spr(left, y, w, 0x30, 1, 0xFF, 0x21, 0);
    left += w;
    Spr3(left, y, 1, 0xFF, 0x22, 0);
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(x - (w >> 1), y + 10);
    gfxSetColour(0xFE, 0xF2, 0xA1, 0xFF);
    gfxAppendText(mid);
    gfxDrawEnd();
    gfxDepthAddInState(1.0f);
}

#pragma use_lmw_stmw on
void dialogTitleFrameDraw(int x, int y, u8 a, int k) {
    switch (k) {
    case 0:
        Spr3(x, y, 1, a, 0x26, 1);
        Spr3(x + 0x130, y, 1, a, 0x26, 0);
        break;
    case 1:
        Spr3(x, y, 1, a, 0x27, 1);
        Spr3(x + 0x130, y, 1, a, 0x27, 0);
        break;
    case 2:
        Spr3(x, y, 1, a, 0x1A, 0);
        break;
    }
}
#pragma use_lmw_stmw off

void unitInfoNamePlateDraw(u8* u, int x, int y, int f) {
    /*P*/
    char* s;
    int w;
    int h;
    int id;
/*E*/
    id = 1;
    Spr3(x, y, 1, 0xFF, 1, 0);
    Tex t;
    TexLoad(&t, 1);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    s = personDisplayName(*(int*)(u + 0xEC));
    w = textWidthEscaped(1.0f, s, -1);
    h = 0;
    textDrawPulsedAt((t.w - w) / 2, y + 4, 8, s);
    if (f) {
        int k = unitBiorhythmCategory((int)u);
        if (k == 2) {
            goto end;
        }
        switch (k) {
        case 0:
            id = 0x30;
            h = 0x18;
            w = 0x18;
            break;
        case 1:
            id = 0x31;
            h = 0x10;
            w = 0x10;
            break;
        case 3:
            id = 0x32;
            h = 0x10;
            w = 0x10;
            break;
        case 4:
            id = 0x33;
            h = 0x18;
            w = 0x18;
            break;
        case 2:
        default:
            break;
        }
        Spr3(x + t.w - w - 0xC, y + ((0x22 - h) >> 1), 1, 0xFF, id, 0);
    }
end:
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}

class DB { u8 pad[0x44]; };
#if TARGET_PC
class Drawer : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(int a0, int a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); }
};
#else
class Drawer : public DB {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(int, int, int);
};
#endif
extern u8 lbl_803E7290[];
static inline int Icon(u16* p, u32 m, f32 x, f32 y, int id) {
    if (*p & m) {
        ((Drawer*)lbl_803E7290)->v18(x, y, id);
        return 1;
    }
    return 0;
}
void weaponStatusIconsDraw(u16* p, f32 x, f32 y) {
    f32 xx = 45.0f + x;
    if (Icon(p, 0x20, xx, y, 0x34)) xx += 28.0f;
    f32 d = xx;
    if (Icon(p, 0x10, xx, y, 0x35)) d += 28.0f;
    if (Icon(p, 4, xx, y, 0x36)) xx += 28.0f;
    if (Icon(p, 8, xx, y, 0x37)) xx += 28.0f;
    if (Icon(p, 0x40, xx, y, 0x39)) xx += 28.0f;
    if (Icon(p, 0x100, xx, y, 0x3A)) xx += 28.0f;
    if (Icon(p, 2, xx, y, 0x38)) xx += 28.0f;
    if (Icon(p, 0x80, xx, y, 0x3B)) xx = xx;
}

void listFrameDraw(u8* u, int x, int y, int id) {
    char s[24];
    int a;
    int b;
    void* o = portraitCardCreate(unitGetFaceId(u), 0);
    a = *(int*)(u + 0xF0);
    b = *(int*)(u + 0xEC);
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x, y - 10, t.w, t.h);
    gfxDrawEnd();
    void* m = drawStateMatrixGet(0);
    int c = fn_8028C1A0(188.0f + (*(f32*)((u8*)m + 0xC) + x));
    gfxStateBegin();
    gfxSetStateCallback(scissorLeftPaneSet, c);
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-2.0f);
    gfxStateEnd();
    if (o) {
        faceDrawWithMouthAndEyes(x + 0xE4, y + 0x60, 0xFF, o);
    }
    gfxStateBegin();
    gfxDepthAdd(2.0f);
    gfxStateEnd();
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    Spr3(x - 5, y - 0xF, 1, 0xFF, 2, 0);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-2.0f);
    gfxStateEnd();
    f32 w0 = textWidthEscaped(1.0f, personDisplayName(b), -1);
    textDrawPulsedAt((90.0f + x) - (w0 * 0.5f), y - 0xB, 8, personDisplayName(b));
    f32 w1 = textWidthEscaped(1.0f, recordDisplayName(a), -1);
    textDrawPulsedAt((92.0f + x) - (w1 * 0.5f), y + 0xF, 8, recordDisplayName(a));
    fn_80290DDC(s, lbl_803622BC + 0x4D, *(s8*)(u + 0xFE));
    f32 w = textWidthEscaped(1.0f, s, -1);
    textDrawPulsedAt((x + 0x46) - (w * 0.5f), y + 0x2C, 8, s);
    if (unitGetExperience(u) == 0xFF) {
        strcpy(s, lbl_803622BC + 0x50);
    } else {
        fn_80290DDC(s, lbl_803622BC + 0x4D, unitGetExperience(u));
    }
    f32 w3 = textWidthEscaped(1.0f, s, -1);
    textDrawPulsedAt(x + 0x88, y + 0x2C, 8, s);
    gfxStateBegin();
    gfxDepthAdd(3.0f);
    gfxStateEnd();
    if (o) {
        faceReleaseAlt(o);
    }
}

#pragma use_lmw_stmw on
void rankPromptFrameDraw(int x, int y, int w, int h) {
    if (w <= 0x10) {
        w = 0x10;
    }
    if (h <= 0x10) {
        h = 0x10;
    }
    int mw = w - 0x10;
    int mh = h - 0x10;
    Spr3(x, y, 1, 0xFF, 0x2C, 0);
    Spr(x + 8, y, mw, 8, 1, 0xFF, 0x2D, 0);
    Spr3(x + mw + 8, y, 1, 0xFF, 0x2C, 1);
    Spr(x, y + 8, 8, mh, 1, 0xFF, 0x2E, 0);
    Spr(x + mw + 8, y + 8, 8, mh, 1, 0xFF, 0x2E, 1);
    Spr3(x, y + mh + 8, 1, 0xFF, 0x2C, 2);
    Spr(x + 8, y + mh + 8, mw, 8, 1, 0xFF, 0x2D, 2);
    Spr3(x + mw + 8, y + mh + 8, 1, 0xFF, 0x2C, 3);
}
#pragma use_lmw_stmw off

void clearRecordFrameDraw(f32 x, f32 y, f32 w, f32 h) {
    /*P*/
    int ix3;
    int ix;
    int iy;
    int ix2;
    int iy2;
    int iy3;
    int mh;
    int mw;
    int mw2;
/*E*/
    ix = x;
    iy = y;
    mw = (w - 16.0f) - 16.0f;
    if (mw < 0) {
        mw = 0;
    }
    Spr3(ix, iy, 1, 0xFF, 0x14, 0);
    ix += 0x10;
    Spr(ix, iy, mw, 8, 1, 0xFF, 0x17, 0);
    ix += mw;
    Spr3(ix, iy, 1, 0xFF, 0x14, 1);
    ix2 = x;
    iy2 = 8.0f + y;
    mh = (h - 8.0f) - 8.0f;
    if (mh < 0) {
        mh = 0;
    }
    Spr(ix2, iy2, 8, mh, 1, 0xFF, 0x16, 4);
    Spr(((f32)ix2 + w) - 8.0f, iy2, 8, mh, 1, 0xFF, 0x16, 8);
    ix3 = x;
    iy3 = (8.0f + y) + mh;
    mw2 = (w - 8.0f) - 8.0f;
    Spr(ix3, iy3, 8, 8, 1, 0xFF, 0x3B, 6);
    ix3 += 8;
    Spr(ix3, iy3, mw2, 8, 1, 0xFF, 0x16, 2);
    ix3 += mw2;
    Spr(ix3, iy3, 8, 8, 1, 0xFF, 0x3B, 4);
}

extern s16 unitEffectiveMaxHp(u8*);
void listFrameDrawWithHp(u8* u, int x, int y) {
    char s[24];
    listFrameDraw(u, x, y, 0);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-3.0f);
    gfxStateEnd();
    const char* fmt = lbl_803622BC;
    fn_80290DDC(s, fmt + 0x4D, *(s8*)(u + 0x114));
    f32 w = textWidthEscaped(1.0f, s, -1);
    textDrawPulsedAt((x + 0x46) - (w * 0.5f), y + 0x48, 8, s);
    textDrawPulsedAt(x + 0x60, y + 0x48, 8, fmt + 0x55);
    fn_80290DDC(s, fmt + 0x4D, unitEffectiveMaxHp(u));
    f32 w2 = textWidthEscaped(1.0f, s, -1);
    textDrawPulsedAt((x + 0x7E) - (w2 * 0.5f), y + 0x48, 0xC, s);
    gfxStateBegin();
    gfxDepthAdd(3.0f);
    gfxStateEnd();
}

extern s64 OSGetTime(void);
extern s64 fn_8028C418(s64, s64);
extern s64 fn_8028C634(s64, s64);
extern f32 fn_8028C764(s64);
extern double fn_80295940(double);
extern double fn_80295534(double);
extern int timeCycleMs(int, int);
void menuLineHighlightIconsDraw(int x, int y, int f) {
    Spr3(x, y, 1, 0xFF, 7, 0);
    if (f) {
#if TARGET_PC
        fe10_menu_begin(nullptr, nullptr, FE10_MENU_MARKER);
#endif
        Tex t;
        TexLoad(&t, 8);
        int tw = t.w;
#if TARGET_PC
        f32 ms = fn_8028C764(fn_8028C634(fn_8028C418(fe10_calm_time(), (*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000), 2000));
#else
        f32 ms = fn_8028C764(fn_8028C634(fn_8028C418(OSGetTime(), (*(u32*)0x800000F8 >> 2) / 1000), 2000));
#endif
        f32 c = fn_80295940(6.2831855f * (ms / 2000.0f));
        int a = 0.5f * (255.9f * (1.0f + c));
        Spr3(x, y, 1, a, 8, 0);
        gfxStateBegin();
        gfxDepthAdd(-0.5f);
        gfxStateEnd();
        f32 s = fn_80295534(6.2831855f * ((f32)timeCycleMs(0, 500) / 500.0f));
        f32 d = 4.0f * (1.0f + s);
        Spr3((x - 0xE) - d, y, 1, 0xFF, 0xB, 0);
        Spr3(d + (x + tw - 0x12), y + 1, 1, 0xFF, 0xC, 0);
        f32 dead = x;
        gfxStateBegin();
        gfxDepthAdd(-0.5f);
        gfxStateEnd();
#if TARGET_PC
        fe10_menu_end();
#endif
    }
}
void menuLineHighlightIconsAltDraw(int x, int y, int f) {
    Spr3(x, y, 1, 0xFF, 9, 0);
    if (f) {
#if TARGET_PC
        fe10_menu_begin(nullptr, nullptr, FE10_MENU_MARKER);
#endif
        Tex t;
        TexLoad(&t, 0xA);
        int tw = t.w;
#if TARGET_PC
        f32 ms = fn_8028C764(fn_8028C634(fn_8028C418(fe10_calm_time(), (*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000), 2000));
#else
        f32 ms = fn_8028C764(fn_8028C634(fn_8028C418(OSGetTime(), (*(u32*)0x800000F8 >> 2) / 1000), 2000));
#endif
        f32 c = fn_80295940(6.2831855f * (ms / 2000.0f));
        int a = 0.5f * (255.9f * (1.0f + c));
        Spr3(x, y, 1, a, 0xA, 0);
        gfxStateBegin();
        gfxDepthAdd(-0.5f);
        gfxStateEnd();
        f32 s = fn_80295534(6.2831855f * ((f32)timeCycleMs(0, 500) / 500.0f));
        f32 d = 4.0f * (1.0f + s);
        Spr3((x - 0xE) - d, y, 1, 0xFF, 0xB, 0);
        Spr3(d + (x + tw - 0x12), y + 1, 1, 0xFF, 0xC, 0);
        f32 dead = x;
        gfxStateBegin();
        gfxDepthAdd(-0.5f);
        gfxStateEnd();
#if TARGET_PC
        fe10_menu_end();
#endif
    }
}

extern int widescreenFlagGet(void);
extern void* lbl_804CB580;
extern u8 lbl_803C8E80[];
extern int* battleUnitSecondSlotPtr(u8*);
extern u32* itemSlotAttrsPtr(int*);
#if TARGET_PC
extern FE10_PROTO u8 itemMaxRangeWithSkill(p32arg, u8*);
#else
extern u8 itemMaxRangeWithSkill(int, u8*);
#endif
#if TARGET_PC
extern FE10_PROTO u8 itemMinRangeBase(p32arg, ...);
#else
extern u8 itemMinRangeBase(int, u8*);
#endif
static inline void Spr3Z(int x, int y, int color, u8 alpha, u16 id, int& w, int& z) {
    Tex t0;
    TexLoad(&t0, id);
    w = t0.w;
    int h = t0.h;
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    frameEdgeSegmentDraw(x, y, w, h, 0, 0, t.w, t.h, color, alpha, id, z = 0);
}
void weaponInfoValueDraw(int u, const char* name, int cur, int max, u32 f, u32 g, f32 x, f32 y);
void weaponStatusIconsDraw(u16* p, f32 x, f32 y);
void weaponInfoFrameDraw(int k, f32 x, f32 y) {
    /*P*/
    int rng;
    int sw_;
    u8* b;
    int* w;
    const char* str;
/*E*/
    b = lbl_803C8E80;
    if (b) {
        w = battleUnitSecondSlotPtr(b);
        if (w && (itemSlotAttrsPtr(w)[1] & 1)) {
            Spr3Z(x, y, 1, 0xFF, 0x1B, sw_, rng);
            gfxDepthAddInState(-1.0f);
            str = lbl_803622BC;
            weaponInfoValueDraw((int)b, str + 0x57, *(s16*)(b + 0x448), 0, k, 1, 19.0f + x, 19.0f + y);
            weaponInfoValueDraw((int)b, str + 0x5E, *(s16*)(b + 0x44E), 0, k, 1, 99.0f + x, 19.0f + y);
            weaponInfoValueDraw((int)b, str + 0x65, *(s16*)(b + 0x450), 0, k, 0, 178.0f + x, 19.0f + y);
            weaponInfoValueDraw((int)b, str + 0x6C, *(s16*)(b + 0x454), 0, k, 1, 19.0f + x, 50.0f + y);
            weaponInfoValueDraw((int)b, str + 0x74, *(s16*)(b + 0x456), 0, k, 0, 99.0f + x, 50.0f + y);
            if (*w) {
                rng = itemMaxRangeWithSkill(*w, b);
            }
            weaponInfoValueDraw((int)b, lbl_803622BC + 0x7C, *w ? itemMinRangeBase(*w, b) : 0, rng, k, 1, 178.0f + x, 50.0f + y);
            weaponStatusIconsDraw((u16*)(b + 0x45E), 28.0f + x, 82.0f + y);
            gfxDepthAddInState(1.0f);
        }
    }
}

void windowFrameEdgesDraw(f32 x, f32 y, f32 w, f32 h) {
    /*P*/
    int ix3;
    int iy;
    int ix;
    int ix2;
    int iy2;
    int iy3;
    int mh;
    int mw;
/*E*/
    ix = x;
    iy = y;
    mw = (w - 16.0f) - 16.0f;
    if (mw < 0) {
        mw = 0;
    }
    Spr3(ix, iy, 1, 0xFF, 0x14, 0);
    ix += 0x10;
    Spr(ix, iy, mw, 8, 1, 0xFF, 0x17, 0);
    ix += mw;
    Spr3(ix, iy, 1, 0xFF, 0x14, 1);
    ix2 = x;
    iy2 = 8.0f + y;
    mh = (h - 8.0f) - 8.0f;
    if (mh < 0) {
        mh = 0;
    }
    Spr(ix2, iy2, 8, mh, 1, 0xFF, 0x16, 4);
    Spr(((f32)ix2 + w) - 8.0f, iy2, 8, mh, 1, 0xFF, 0x16, 8);
    ix3 = x;
    iy3 = (8.0f + y) + mh;
    Spr3(ix3, iy3, 1, 0xFF, 0x14, 2);
    ix3 += 0x10;
    Spr(ix3, iy3, mw, 8, 1, 0xFF, 0x17, 2);
    ix3 += mw;
    Spr3(ix3, iy3, 1, 0xFF, 0x14, 3);
}

void windowFrameDrawFull(f32 x, f32 y, f32 w, f32 h) {
    /*P*/
    int ix3;
    int iy;
    int ix2;
    int iy2;
    int mw;
    int mh;
    int iy3;
    int ix;
/*E*/
    ix = x;
    iy = y;
    mw = (w - 8.0f) - 8.0f;
    if (mw < 0) {
        mw = 0;
    }
    Spr(ix, iy, 8, 0x10, 1, 0xFF, 0x14, 5);
    ix += 8;
    Spr(ix, iy, mw, 8, 1, 0xFF, 0x16, 0);
    ix += mw;
    Spr(ix, iy, 8, 0x10, 1, 0xFF, 0x14, 8);
    ix2 = x;
    iy2 = 16.0f + y;
    mh = (h - 16.0f) - 16.0f;
    if (mh < 0) {
        mh = 0;
    }
    Spr(ix2, iy2, 8, mh, 1, 0xFF, 0x17, 4);
    Spr(((f32)ix2 + w) - 8.0f, iy2, 8, mh, 1, 0xFF, 0x17, 8);
    ix3 = x;
    iy3 = (16.0f + y) + mh;
    Spr(ix3, iy3, 8, 0x10, 1, 0xFF, 0x14, 4);
    ix3 += 8;
    Spr(ix3, iy3 + 8, mw, 8, 1, 0xFF, 0x16, 2);
    ix3 += mw;
    Spr(ix3, iy3, 8, 0x10, 1, 0xFF, 0x14, 6);
}
}
