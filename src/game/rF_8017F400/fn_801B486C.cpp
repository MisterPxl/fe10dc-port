#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* cursor unit info window draw */
struct C4 { u8 r, g, b, a; };
struct Vec3 { f32 x, y, z; };
#if TARGET_PC
struct UStat { u16 f : 1; u16 e : 3; u16 c : 3; u16 b : 3; u16 d : 3; u16 a : 3; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct UStat { u16 a : 3; u16 d : 3; u16 b : 3; u16 c : 3; u16 e : 3; u16 f : 1; };
#endif
#if TARGET_PC
typedef struct UWin {
    u8 pad[0x30];
    FE10_P32(u8) unit;
    s16 x34;
    s16 x36;
    u8 alpha;
    u8 t;
    u8 maxA;
    u8 dur;
    u8 pad3C[4];
    FE10_P32(void) tex;
    s16 x44;
    s16 x46;
} UWin;
#else
typedef struct UWin {
    u8 pad[0x30];
    u8* unit;
    s16 x34;
    s16 x36;
    u8 alpha;
    u8 t;
    u8 maxA;
    u8 dur;
    u8 pad3C[4];
    void* tex;
    s16 x44;
    s16 x46;
} UWin;
#endif
#if TARGET_PC
class IconFont {
public:
    u8 pad[0x44];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void draw(int x, int y, int id) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, id); }
};
#else
class IconFont {
public:
    u8 pad[0x44];
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void draw(int x, int y, int id);
};
#endif
extern u8 lbl_803E7290[];
extern u8 lbl_803CAB38[];
extern char lbl_8036DE44[];
extern void* lbl_804CB58C;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern const C4 lbl_8036DE28[4];
extern int procConfigActiveCheck(void);
extern u8* gameDataSettingsPtr(void*);
extern void procConfigCursorPairGet(s16*, s16*, int*);
extern void* unitGetFaceId(u8*);
extern u8* faceIdDummy(void*);
extern void faceFilePreloadForKey(u8*, int);
extern int faceImageNameBuild(u8*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxDepthAdd(f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void gfxSetColourPacked(C4);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
extern const C4* textColourGet(int);
extern void* portraitCardCreate(void*, int);
extern void faceMiniIconDraw(int, int, int, void*, int);
extern void faceReleaseAlt(void*);
#if TARGET_PC
extern FE10_PROTO void unitAffinityIconDraw(u8*, p32arg, p32arg);
#else
extern void unitAffinityIconDraw(u8*, int, int);
#endif
extern void biorhythmIconDraw(int, int, u8*);
extern u8 unitGetExperience(u8*);
extern const char* personDisplayName(void*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32, f32, s16, s16, int, int, int, const char*, ...);
extern int fn_80290DDC(char*, const char*, ...);
extern s16 unitEffectiveMaxHp(u8*);
extern char* strcpy(char*, const char*);
extern int skillTableHasName(u8*, void*);
extern void* unitEquippedWeaponSlot(u8*);
extern void itemRowDrawIfPresent(void*, int, int, int);
extern s8 unitGetTransformGauge(u8*);

static inline void DrawText(int cx, int y, int c, const char* s) {
    textDrawFormattedSized(1.0f, 0.0f, cx - textWidthEscaped(s, -1, 1.0f) / 2, y, c, 0, 0, s);
}

void speechBubbleDrawUnitInfo(UWin* p) {
    u32 army;
    int big = 0;
    int kind;
    char buf[0x40];
    if (procConfigActiveCheck() == 0) {
        if (*(s8*)(gameDataSettingsPtr(lbl_803CAB38) + 8) == 0) return;
        if (p->unit == 0) return;
#if TARGET_PC
        army = (((u8*)fe10_p32(*(u32*)(p->unit + 0xF4))))[8];
#else
        army = (*(u8**)(p->unit + 0xF4))[8];
#endif
        kind = *(s8*)(gameDataSettingsPtr(lbl_803CAB38) + 8);
    } else {
        procConfigCursorPairGet(&p->x44, &p->x46, &kind);
        if (p->x44 == -1) return;
        army = 0;
        p->alpha = p->maxA;
    }
    if (p->tex == 0) return;
    if (p->alpha == 0) return;
    if (kind >= 4 && kind <= 6) big = 1;
    if (procConfigActiveCheck() == 0) {
        u8* u = p->unit;
        Vec3 pos = *(Vec3*)(u + 0x1C);
        f32 k = 0.5f;
        f32 fx = (int)(k + pos.x);
        f32 fy = (int)(k + pos.y);
        p->x44 = fx - 130.0f;
        p->x46 = fy - 120.0f;
        if (*(u32*)(u + 0x10C) & 0x18) return;
        if (p->x36 < 0) {
            u8* e = faceIdDummy(unitGetFaceId(u));
            if (e == 0) return;
            faceFilePreloadForKey(e, 0);
            if (faceImageNameBuild(e) == 0) return;
            p->x36 = *(s16*)(e + 0x22);
        }
#if TARGET_PC
        fe10_panel_begin(FE10_UNIT_INFO, u, p->x44, p->x46 - (big ? 0x18 : 0), p->alpha);
#endif
    }
    if (big) p->x46 -= 0x18;
    gfxStateBegin();
    transformSetTranslateScale(p->x44, p->x46, 101.0f, 1.0f);
    gfxSetAlphaScale(p->alpha);
    gfxStateEnd();
    {
    struct T { C4 c[4]; } tbl = *(const T*)lbl_8036DE28;
    gfxStateBegin();
    gfxStateLoadSheetTexture(p->tex, kind - 1, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 272.0f, big ? 0x80 : 0x68);
    gfxSetColourPacked(tbl.c[army]);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    }
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    if (!big) {
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->tex, 6, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(83.0f, 32.0f, 0.0f, 0.0f, 32.0f, 24.0f);
        gfxSetColourPacked(*textColourGet(1));
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->tex, 7, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(151.0f, 32.0f, 0.0f, 0.0f, 32.0f, 24.0f);
        gfxSetColourPacked(*textColourGet(1));
        drawStateQuadFinish(0);
        gfxDrawEnd();
    } else {
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->tex, 6, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(83.0f, 32.0f, 0.0f, 0.0f, 32.0f, 24.0f);
        gfxSetColourPacked(*textColourGet(1));
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->tex, 7, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(151.0f, 32.0f, 0.0f, 0.0f, 32.0f, 24.0f);
        gfxSetColourPacked(*textColourGet(1));
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->tex, 8, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(79.0f, 58.0f, 0.0f, 0.0f, 40.0f, 24.0f);
        gfxSetColourPacked(*textColourGet(1));
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxStateBegin();
    gfxDepthAdd(0.1f);
    gfxStateEnd();
    if (procConfigActiveCheck() != 0) return;
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    {
        void* w = portraitCardCreate(unitGetFaceId(p->unit), 0);
        faceMiniIconDraw(10, big ? 0x18 : 10, p->alpha, w, 0);
        faceReleaseAlt(w);
    }
    {
        UStat* st = (UStat*)(p->unit + 0x110);
        if ((int)st->a > 0) ((IconFont*)lbl_803E7290)->draw(0xC, -9, 0x1A);
        else if ((int)st->b > 0) ((IconFont*)lbl_803E7290)->draw(0xC, -9, 0x1B);
        else if ((int)st->c > 0) ((IconFont*)lbl_803E7290)->draw(0xC, -9, 0x1C);
        else if ((int)st->d > 0) ((IconFont*)lbl_803E7290)->draw(0xC, -9, 0x1D);
        else if ((int)st->e > 0) ((IconFont*)lbl_803E7290)->draw(0xC, -9, 0x1E);
        else if ((int)st->f > 0) ((IconFont*)lbl_803E7290)->draw(0xC, -9, 0x1F);
    }
    unitAffinityIconDraw(p->unit, 0x4E, 5);
    biorhythmIconDraw(0xE8, 5, p->unit);
    if (big && unitGetExperience(p->unit) != 0xFF) {
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->tex, 9, 0x11);
        gfxStateEnd();
        {
            int w = 88.0f * (1.0f + unitGetExperience(p->unit)) / 100.0f;
            int x0 = 0x9C, y0 = 0x40, h = 8;
            gfxDrawBegin(1);
            gfxSetQuadCorner0(x0, y0, 0.0f, 0.0f);
            gfxSetQuadCorner1(x0 + w, y0 + h, w, h);
            drawStateQuadFinish(0);
            gfxDrawEnd();
        }
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    {
#if TARGET_PC
        const char* nm = personDisplayName(((void*)fe10_p32(*(u32*)(p->unit + 0xEC))));
#else
        const char* nm = personDisplayName(*(void**)(p->unit + 0xEC));
#endif
        DrawText(0xA6, 4, 1, nm);
    }
    if (*(u32*)(p->unit + 0x10C) & 0x10000000) {
        fn_80290DDC(buf, lbl_8036DE44);
        DrawText(0x7F, 0x1E, 1, buf);
        textDrawFormattedSized(1.0f, 0.0f, 0xD2, 0x1E, 1, 0, 0, lbl_8036DE44 + 3);
        fn_80290DDC(buf, lbl_8036DE44);
        DrawText(0xC4, 0x1E, 1, buf);
        fn_80290DDC(buf, lbl_8036DE44);
        DrawText(0xE6, 0x1E, 4, buf);
    } else {
        fn_80290DDC(buf, lbl_8036DE44 + 5, *(s8*)(p->unit + 0xFE));
        DrawText(0x7F, 0x1E, 1, buf);
        textDrawFormattedSized(1.0f, 0.0f, 0xD8, 0x1E, 1, 0, 0, lbl_8036DE44 + 3);
        fn_80290DDC(buf, lbl_8036DE44 + 5, *(s8*)(p->unit + 0x114));
        DrawText(0xC4, 0x1E, 1, buf);
        fn_80290DDC(buf, lbl_8036DE44 + 5, (int)unitEffectiveMaxHp(p->unit));
        DrawText(0xF1, 0x1E, 0xC, buf);
    }
    if (big) {
        if (unitGetExperience(p->unit) != 0xFF) fn_80290DDC(buf, lbl_8036DE44 + 5, unitGetExperience(p->unit));
        else strcpy(buf, lbl_8036DE44 + 8);
        DrawText(0x88, 0x37, 1, buf);
    }
    {
        int ic;
        int ly = 0x38;
        if (big) ly = 0x4E;
        if (skillTableHasName(p->unit + 0x12C, lbl_804CA4E8) != 0) {
            fn_80290DDC(buf, lbl_8036DE44 + 5, (int)unitGetTransformGauge(p->unit));
            DrawText(0x7C, (s16)ly + 2, 1, buf);
            {
                int r = skillTableHasName(p->unit + 0x12C, lbl_804CA4EC);
                ic = 0x38;
                if (r == 0) ic = 0x37;
            }
            gfxStateBegin();
            gfxStateLoadSheetTexture(lbl_804CB58C, ic, 0x11);
            gfxStateEnd();
            {
                int w = 106.0f * unitGetTransformGauge(p->unit) / 30.0f;
                int x0 = 0x92, h = 8;
                gfxDrawBegin(1);
                gfxSetQuadCorner0(x0, ly + 0xC, 0.0f, 0.0f);
                gfxSetQuadCorner1(x0 + w, ly + 0x14, 88.0f, h);
                drawStateQuadFinish(0);
                gfxDrawEnd();
            }
            {
#if TARGET_PC
                u8* j = ((u8*)fe10_p32(*(u32*)(p->unit + 0xF0)));
#else
                u8* j = *(u8**)(p->unit + 0xF0);
#endif
                u16 m;
#if TARGET_PC
                if (skillTableHasName(p->unit + 0x12C, lbl_804CA4EC) == 0) j = ((u8*)fe10_p32(*(u32*)(j + 0x18)));
#else
                if (skillTableHasName(p->unit + 0x12C, lbl_804CA4EC) == 0) j = *(u8**)(j + 0x18);
#endif
                m = *(u16*)(j + 0xEE);
                if (m & 0x40) ic = 0x34;
                else if (m & 0x100) ic = 0x35;
                else if (m & 0x80) ic = 0x36;
            }
            gfxStateBegin();
            gfxStateLoadSheetTexture(lbl_804CB58C, ic, 0x11);
            gfxStateEnd();
            {
                int x0 = 0x54, w = 0x18, h = 0x18;
                gfxDrawBegin(1);
                gfxSetQuadCorner0(x0, ly + 2, 0.0f, 0.0f);
                gfxSetQuadCorner1(x0 + w, ly + 2 + h, w, h);
                drawStateQuadFinish(0);
                gfxDrawEnd();
            }
        } else if (unitEquippedWeaponSlot(p->unit) != 0) {
            itemRowDrawIfPresent(unitEquippedWeaponSlot(p->unit), 1, 0x52, ly);
        }
    }
#if TARGET_PC
    fe10_panel_end();
#endif
    gfxStateBegin();
    gfxDepthAdd(0.1f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}
}
