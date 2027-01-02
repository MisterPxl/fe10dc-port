#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rF_8017F400/types.h"
#pragma inline_depth(30)
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" {
typedef struct SInfo { u8 pad[0x28]; s64 time; u8 x30[4]; u8 x34, x35, x36, x37; u8 pad38[8]; u32 x40; } SInfo;
typedef struct SEnt { s16 flags; s16 x2; s16 x4; s16 x6; s16 x8; s16 xa; u8 padc[0x14-0xc]; s16 x14; u8 pad16[0x1a-0x16]; s16 x1a; u8 pad1c[0x26-0x1c]; s16 x26; int x28, x2c, x30; s16 x34; s16 x36; char x38[0x40]; f32 x78; } SEnt;
#if TARGET_PC
/* host: the shared function statics themselves (rF fn_801945C0.cpp uses them by label) */
extern "C" u8 lbl_8041C9F8[], lbl_8041CA08[], lbl_8041DA78[], lbl_8041DA88[];
#define s_c1 lbl_8041C9F8
#define s_b1 lbl_8041CA08
#define s_c2 lbl_8041DA78
#define s_b2 lbl_8041DA88
#else
static u8 s_c1[0x10]; static u8 s_b1[0x1070]; static u8 s_c2[0x10]; static u8 s_b2[0x1070];
#endif
extern s8 lbl_804CB938;
extern s8 lbl_804CB939;
extern int lbl_804CBFCC;
#if TARGET_PC
FE10_PROTO extern u8 lbl_804CB778[];   /* the bank object; rP reads its first word as a host pointer */
#else
extern char lbl_804CB778[8];
#endif
extern void* memset(void*, int, u32);
extern char* strcpy(char*, const char*);
extern void saveSlotHeaderInit(void*);
extern void saveBufferFreeIfPositive(void*, int);
extern void __register_global_object(void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void saveStartReadSlotHeaderA(int, ptr32<const void>, p32arg);
extern FE10_PROTO void saveStartReadSuspendHeader(int, ptr32<const void>, p32arg);
#else
extern void saveStartReadSlotHeaderA(int, void*, int);
extern void saveStartReadSuspendHeader(int, void*, int);
#endif
extern void saveWaitUntilReady(void);
extern int chapterPreviousPlayableFind(int);
extern void* saveBlockFindById(void*, int);
extern int saveFileHeaderCheck(void*);
extern int saveHeaderIsLoadable(void*);
extern void playTimeSplit(void*, int*, int*, int*);
extern void* saveHeaderDataPtr(void*);
extern int saveBlocksCountUsed(void*);
extern char lbl_803889DC[], lbl_803889CC[], lbl_803889BC[], lbl_803889AC[], lbl_803889A0[], lbl_80388994[], lbl_80388988[], lbl_8038897C[], lbl_80388970[], lbl_80388964[], lbl_80388958[], lbl_8038894C[], lbl_80388940[], lbl_80388934[], lbl_80388928[];
#if TARGET_PC
#define OS_BUS_CLOCK (*(u32*)FE10_ABS(0x800000F8))
#else
#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#endif
static inline SInfo* Sv1(int slot) {
    if (!lbl_804CB938) {
        saveSlotHeaderInit(s_b1);
        __register_global_object(s_b1, saveBufferFreeIfPositive, s_c1);
        lbl_804CB938 = 1;
    }
    saveStartReadSlotHeaderA(slot, s_b1, 0);
    saveWaitUntilReady();
    if (lbl_804CBFCC == 0) return (SInfo*)(s_b1);
    return 0;
}
static inline SInfo* Sv2(int slot) {
    if (!lbl_804CB939) {
        saveSlotHeaderInit(s_b2);
        __register_global_object(s_b2, saveBufferFreeIfPositive, s_c2);
        lbl_804CB939 = 1;
    }
    saveStartReadSuspendHeader(slot, s_b2, 0);
    saveWaitUntilReady();
    if (lbl_804CBFCC == 0) return (SInfo*)(s_b2);
    return 0;
}
static inline void P2(SEnt* e) { void* p = saveBlockFindById(lbl_804CB778, e->x4);
        if (p == 0) return;
        if (saveFileHeaderCheck(p) == 0) return;
        e->flags |= 4;
        if (saveHeaderIsLoadable(p)) e->flags |= 8;
        e->x26 = *((u8*)p + 0x64);
        playTimeSplit(p, &e->x28, &e->x2c, &e->x30);
        if (e->x28 >= 0x63) { e->x28 = 0x63; e->x2c = 0x3b; e->x30 = 0x3b; }
        e->x34 = *((u8*)p + 0x66);
        e->x36 = (u8)saveBlocksCountUsed(saveHeaderDataPtr(p)) - 1;
        if (e->x36 < 0) e->x36 = 0;
        if (e->x26 == 0x20) e->flags |= 0x10; }
static inline void Fill(SEnt* e) {
    if (e->x2 == 0) {
        SInfo* s = Sv1(e->x4);
        SInfo* s2 = Sv2(e->x4);
        if (s == 0) return;
        e->flags |= 4;
        if (s2) { e->flags |= 8; s = s2; }
        e->x26 = s->x36;
        switch (s->x37) {
        case 3: e->flags |= 0x40; break;
        case 1: strcpy(e->x38, lbl_803889DC); break;
        case 2:
            if (s->x40 & 8) strcpy(e->x38, lbl_803889CC);
            else if (s->x40 & 0x10) strcpy(e->x38, lbl_803889BC);
            else if (s->x40 & 0x20) strcpy(e->x38, lbl_803889AC);
            else if (s->x40 & 0x40) {
                switch (e->x26) {
                case 0x32: strcpy(e->x38, lbl_803889A0); break;
                case 0x34: strcpy(e->x38, lbl_80388994); break;
                case 0x33:
                default: strcpy(e->x38, lbl_80388988); break;
                }
            } else strcpy(e->x38, lbl_8038897C);
            break;
        case 5: strcpy(e->x38, lbl_80388970); break;
        case 6: strcpy(e->x38, lbl_80388964); break;
        case 7: strcpy(e->x38, lbl_80388958); break;
        case 9:
            if (e->x26 != 0x37) { e->x26 = (u8)chapterPreviousPlayableFind(e->x26); strcpy(e->x38, lbl_8038894C); }
            else e->x38[0] = 0;
            break;
        case 8:
            if (s->x40 & 8) strcpy(e->x38, lbl_80388940);
            else if (s->x40 & 0x10) strcpy(e->x38, lbl_80388934);
            else if (s->x40 & 0x20) strcpy(e->x38, lbl_80388928);
            else e->x38[0] = 0;
            break;
        default: e->x38[0] = 0; break;
        }
        {
        u32 sec = s->time / (OS_BUS_CLOCK / 4);
        e->x30 = sec % 60;
        e->x2c = (sec / 60) % 60;
        e->x28 = sec / 3600;
        if (e->x28 > 0x63) { e->x28 = 0x63; e->x2c = 0x3b; e->x30 = 0x3b; }
        }
        e->x34 = s->x35;
        e->x36 = s->x34 - 1;
        if (s->x40 & 4) e->flags |= 0x10;
    } else {
        P2(e);
    }
}

typedef struct TexH { u16 x0, x2; } TexH;
extern void* lbl_804CB92C;
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxSetRgbScale(int);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void tplEntryQuadDraw(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern f32 easeValue(int, f32, f32, f32, f32);
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxSetColourPacked(GXColor);
extern void gfxSetQuadCorner1Y(f32);
extern void gfxAppendText(const char*);
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSimple(s16, s16, int, const char*, ...);
extern int fn_80290DDC(char*, const char*, ...);
extern void* chapterDataFind(int);
extern const char* nameStringBuildSuffix0(void*);
extern const char* nameStringBuildSuffix1(void*);
extern const char* nameStringBuildSuffix2(void*);
extern char lbl_804CA7F8[8], lbl_804CA7F0[8], lbl_804CA7E8[8], lbl_804CA7E0[8], lbl_804CA7D8[8];
extern char lbl_8038891C[], lbl_80388910[], lbl_803888FC[], lbl_803888EC[], lbl_803888D8[], lbl_803888C4[], lbl_803888B0[], lbl_8038889C[], lbl_80388888[];
static inline void Refresh(SEnt* e) {
    e->flags &= ~4;
    e->flags &= ~8;
    e->flags &= ~0x10;
    e->flags &= ~0x40;
    Fill(e);
}
static inline GXColor mk(const u8* p, u8 a) { GXColor c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }
static inline void Sprite(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    u8* p = textColourGet(col);
    GXColor c;
    TexH** t;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    t = (TexH**)tplGetEntry(lbl_804CB92C, tile);
    {
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(lbl_804CB92C, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
    }
}
static inline void A0(SEnt* e, int ox, int oy) {
    s16 y, u, v, x;
    s16 fr;
    e->x78 += 0.35f;
    y = e->xa + oy;
    x = e->x8 + ox;
    if (e->x78 >= 32.0f) e->x78 -= 32.0f;
    fr = (int)e->x78;
    u = (fr % 16) * 32;
    v = (fr / 16) * 32;
    tplEntryQuadDraw(lbl_804CB92C, 0x10, *(GXColor*)textColourGet(1), 0x11, 0, x, y, x + 0x20, y + 0x20, u, v, u + 0x20, v + 0x20);
}
static inline void B0(SEnt* e, int ox, int oy) {
    s16 y2, u2, v2, x2;
    s16 fr;
    e->x78 += 0.35f;
    y2 = e->xa + oy;
    x2 = e->x8 + ox;
    if (e->x78 >= 32.0f) e->x78 -= 32.0f;
    fr = (int)e->x78;
    u2 = (fr % 16) * 32;
    v2 = (fr / 16) * 32;
    tplEntryQuadDraw(lbl_804CB92C, 0x10, *(GXColor*)textColourGet(1), 0x11, 0, x2, y2, x2 + 0x20, y2 + 0x20, u2, v2, u2 + 0x20, v2 + 0x20);
}
#define WA(N,B) static inline void N(SEnt* e, int ox, int oy) { B(e, ox, oy); }
WA(B1,B0) WA(B2,B1) WA(B3,B2) WA(B4,B3) WA(B5,B4) WA(B6,B5) WA(B7,B6) WA(B8,B7) WA(B9,B8) WA(Anim2,B9)
WA(A1,A0) WA(A2,A1) WA(A3,A2) WA(A4,A3) WA(A5,A4) WA(A6,A5) WA(A7,A6) WA(A8,A7) WA(A9,A8) WA(Anim,A9)
#define TextAt(S, X, Y) textDrawFormattedSimple(X, Y, 1, S)
static inline void TextP(SEnt* e, const char* const& s, int ox, int oy) {
    if (s) textDrawFormattedSimple(e->x8 + ox, e->xa + oy, 1, messageTextResolve(s));
}
#define WR(N,B) static inline void N(u8 alpha, int tile, f32 x, f32 y, f32 w, f32 h) { B(1, alpha, tile, 0, x, y, w, h); }
static inline void S0(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { Sprite(col, alpha, tile, fl, x, y, w, h); }
#define WW(N,B) static inline void N(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { B(col, alpha, tile, fl, x, y, w, h); }
WW(S1,S0) WW(S2,S1) WW(S3,S2) WW(S4,S3) WW(S5,S4) WW(S6,S5) WW(S7,S6) WW(S8,S7)
static inline void Tile(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB92C, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    S8(col, alpha, tile, fl, x, y, w, h);
}
static inline void Fade(SEnt* e, int a) {
        gfxDepthAddInState(-2.0f);
        { f32 x, y; y = e->xa; x = e->x8; S7(1, a, 0x11, 0, x, y, 8.0f, 56.0f); }
        { f32 x, y; y = e->xa; x = e->x8 + 8; S6(1, a, 0x12, 0, x, y, 503.0f, 56.0f); }
        { f32 x, y; y = e->xa; x = e->x8 + 0x1ff; S5(1, a, 0x13, 0, x, y, 8.0f, 56.0f); }
        gfxDepthAddInState(2.0f);
}
static inline void Frame(SEnt* e) {
    int tile;
    tile = 4;
    if (e->flags & 4) {
        if (e->x2 == 0) {
            switch (e->x34) {
            case 0: tile = 4; break;
            case 1: tile = 5; break;
            case 2: tile = 6; break;
            default: tile = 4; break;
            }
        } else if (e->x2 == 1) {
            switch (e->x34) {
            case 3: tile = 4; break;
            case 0: tile = 5; break;
            case 1: tile = 6; break;
            case 2:
            default: tile = 4; break;
            }
        }
    } else {
        tile = 7;
    }
    { f32 x, y; y = e->xa + 3; x = e->x8 + 0xc; S4(1, 0xFF, tile, 0, x, y, 496.0f, 48.0f); }
    gfxDepthAddInState(-1.0f);
    { f32 x, y; y = e->xa; x = e->x8; S3(1, 0xFF, 9, 0, x, y, 16.0f, 56.0f); }
    { f32 x, y; y = e->xa; x = e->x8 + 0x1fb; S2(1, 0xFF, 0xa, 0, x, y, 16.0f, 56.0f); }
    { f32 x, y; y = e->xa; x = e->x8 + 0xc; S1(1, 0xFF, 0xb, 0, x, y, 495.0f, 8.0f); }
    { f32 x, y; y = e->xa + 0x30; x = e->x8 + 0xc; S0(1, 0xFF, 0xc, 0, x, y, 495.0f, 8.0f); }
}
void fileMenuDrawSlots(SEnt* e) {
    /*P*/
    int a;
    /*E*/
    char buf[0x40];
    if (!(e->flags & 1)) return;
#if TARGET_PC
    fe10_menu_begin(e, e, FE10_FILE_SLOT);
#endif
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 120.0f, 1.0f);
    gfxStateEnd();
    gfxStateBegin();
    gfxSetAlphaScale((u8)e->x1a);
    if (e->flags & 2) gfxSetRgbScale(0x80);
    else if (e->x2 == 0) gfxSetRgbScale(0x40);
    else if (e->x2 == 1) {
        if (e->flags & 0x10) gfxSetRgbScale(0x40);
        else gfxSetRgbScale(0x14);
    }
    gfxStateEnd();
    gfxDepthAddInState(-1.0f);
    Frame(e);
    gfxDepthAddInState(1.0f);
    if (e->flags & 0x20) {
        if (e->x6 >= 0x23) a = easeValue(0, 172.0f, 0.0f, e->x6 - 0x23, 35.0f);
        else a = easeValue(0, 0.0f, 172.0f, e->x6, 35.0f);
        Fade(e, a);
        e->x6--;
        if (e->x6 == 0x23) Refresh(e);
        if (e->x6 <= 0) e->flags &= ~0x20;
    }
    if (e->x2 == 0) {
        gfxDepthAddInState(-2.0f);
        if (e->flags & 4) {
            Tile(1, 0xFF, 0xd, 0, e->x8 + 0x54, e->xa + 6);
            Tile(1, 0xFF, 0xe, 0, e->x8 + 0x6c, e->xa + 0x1e);
            Tile(1, 0xFF, 0xf, 0, e->x8 + 0x128, e->xa + 0x1e);
            if (e->flags & 8) {
                const char* s;
                Anim(e, 0x188, 0x14);
                gfxSelectScreenMatrix();
                gfxDrawBegin(5);
                if (e->x34 == 2) s = messageTextResolve(lbl_804CA7F8);
                else s = messageTextResolve(lbl_8038891C);
                {
                int w = textWidthEscaped(s, -1, 1.0f);
                f32 fx = e->x8 + 0x1cd - w / 2; gfxSetQuadPos(fx, e->xa + 0x18);
                }
                gfxSetColour(0xa4, 0x39, 0x39, 0xff);
                gfxAppendText(messageTextResolve(s));
                gfxDrawEnd();
            }
            gfxSelectScreenMatrix();
            {
            void* p = chapterDataFind(e->x26);
            if (!(e->flags & 0x10)) {
                gfxDrawBegin(5);
                gfxSetQuadPos(e->x8 + 0x14, e->xa + 4);
                gfxSetColour(0xd8, 0xb8, 0x80, 0xff);
                gfxAppendText(nameStringBuildSuffix0(p));
                gfxDrawEnd();
                TextAt(nameStringBuildSuffix1(p), e->x8 + 0x6c, e->xa + 4);
                if (!(e->flags & 0x40)) TextAt(nameStringBuildSuffix2(p), e->x8 + 0xd4, e->xa + 4);
            } else {
                TextAt(messageTextResolve(lbl_80388910), e->x8 + 0xcc, e->xa + 4);
            }
            }
            gfxDrawBegin(5);
            gfxSetQuadPos(e->x8 + 0x1a7, e->xa + 4);
            gfxSetQuadCorner1Y(0.8f);
            gfxSetColour(0xff, 0xbc, 0x75, 0xff);
            gfxAppendText(messageTextResolve(e->x38));
            gfxDrawEnd();
            fn_80290DDC(buf, lbl_803888FC, e->x28, e->x2c, e->x30);
            TextAt(messageTextResolve(buf), e->x8 + 0xa0, e->xa + 0x18);
            fn_80290DDC(buf, lbl_804CA7F0, e->x36);
            TextAt(messageTextResolve(buf), e->x8 + 0x16b, e->xa + 0x18);
        }
        gfxDepthAddInState(2.0f);
    } else if (e->x2 == 1) {
        gfxDepthAddInState(-2.0f);
        if (e->flags & 4) {
            Tile(1, 0xFF, 0xe, 0, e->x8 + 0x148, e->xa + 0xa);
            Tile(1, 0xFF, 0xf, 0, e->x8 + 0x148, e->xa + 0x1e);
            if (e->flags & 8) {
                Anim2(e, 0x1a7, 0x16);
                gfxSelectScreenMatrix();
                gfxDrawBegin(5);
                {
                int w = textWidthEscaped(messageTextResolve(lbl_804CA7E8), -1, 1.0f);
                f32 fx = e->x8 + 0x1db - w / 2; gfxSetQuadPos(fx, e->xa + 0x18);
                }
                gfxSetColour(0xa4, 0x39, 0x39, 0xff);
                gfxAppendText(messageTextResolve(lbl_804CA7E0));
                gfxDrawEnd();
            }
            gfxSelectScreenMatrix();
            fn_80290DDC(buf, lbl_803888EC, e->x26);
            TextP(e, buf, 0xf, 4);
            fn_80290DDC(buf, lbl_803888D8, e->x26);
            TextP(e, buf, 0x6a, 4);
            gfxDrawBegin(5);
            gfxSetQuadPos(e->x8 + 0x6a, e->xa + 0x1c);
            gfxSetQuadCorner1Y(0.8f);
            switch (e->x34) {
            case 3:
                gfxSetColourPacked(*(GXColor*)textColourGet(4));
                gfxAppendText(messageTextResolve(lbl_803888C4));
                break;
            case 0:
                gfxSetColourPacked(*(GXColor*)textColourGet(7));
                gfxAppendText(messageTextResolve(lbl_803888B0));
                break;
            case 1:
                gfxSetColourPacked(*(GXColor*)textColourGet(3));
                gfxAppendText(messageTextResolve(lbl_8038889C));
                break;
            case 2:
            default:
                break;
            }
            gfxDrawEnd();
            fn_80290DDC(buf, lbl_80388888, e->x28, e->x2c, e->x30);
            TextAt(messageTextResolve(buf), e->x8 + 0x18b, e->xa + 4);
            fn_80290DDC(buf, lbl_804CA7D8, e->x36);
            TextAt(messageTextResolve(buf), e->x8 + 0x18b, e->xa + 0x18);
        }
        gfxDepthAddInState(2.0f);
    }
    gfxDepthAddInState(1.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
