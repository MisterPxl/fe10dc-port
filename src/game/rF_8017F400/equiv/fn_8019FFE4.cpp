#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* symcheck: r21 review, flag was an artefact. helpWindowDraw: (a) 12 blocks: our `@stringBase0` is lbl_8036CA00 (111
   bytes equal); block 49: stale f9 before tplEntryQuadDraw (reads r3-r7, f1-f8). See docs/SCHED_REVIEW.md. */
/* r20: `sched` (check_regs.py). helpWindowDraw: help window draw, with the item stat block.
   Change against the r13 wip: the first tile-4 frame piece is the plain DRAW(e, col, 4, 72.0f, 11.0f, w - 72.0f - 11.0f,
   13.0f); the draft's named `y_` kept 11.0f + 13.0f as a run-time add (one instruction too many), the original folds it.
   What moves: float constant loads, `fmr`, `li`, `lhz` of the texture size and the int-to-float conversions in the
   thirteen frame-piece blocks before tplEntryQuadDraw, and saved-register choice in the item block. Checked block by block
   with a symbolic comparison (build/tmp/r20fnh/symcheck.py --anon): all 302 blocks compute the same stores, stack
   bytes, live-out values and branch conditions. StringPool is the documented dump of the file's string pool. */
/* helpWindowDraw: help window draw, with the item stat block. StringPool is scaffolding for the file's pool. */
#include "game/rF_8017F400/types.h"
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "%s";
    p[1] = "%d";
    p[2] = "MP_WGT";
    p[3] = "MP_RNG";
    p[4] = "IID_GODDESSROD";
    p[5] = "MP_RNG_ALL";
    p[6] = " %d";
    p[7] = "%d\x81|%d";
    p[8] = "%d\x81|%s";
    p[9] = "MP_MPOW_HF";
    p[10] = "MP_POW";
    p[11] = "MP_HIT";
    p[12] = "MP_CRIT";
    p[13] = "MD_IMPOSSIBLE";
}
#if TARGET_PC
FE10_PROTO extern void *(*fe10_item_original)(void *);
#endif
typedef struct TexH { u16 x0, x2; } TexH;
typedef struct TwoC { GXColor a, b; } TwoC;
#if TARGET_PC
typedef struct IData { FE10_P32(const char) x0; u8 pad4[0x12-4]; u8 x12; u8 pad13[0x18-0x13]; s16 x18; } IData;
#else
typedef struct IData { const char* x0; u8 pad4[0x12-4]; u8 x12; u8 pad13[0x18-0x13]; s16 x18; } IData;
#endif
#if TARGET_PC
typedef struct Slot { FE10_P32(IData) d; } Slot;
#else
typedef struct Slot { IData* d; } Slot;
#endif
typedef struct IInfo { u32 x0, x4; } IInfo;
#if TARGET_PC
typedef struct HWin {
    u32 flags; char lines[3][0x40]; u8 pad[0xc4-0xc4];
    FE10_P32(void) arch; FE10_P32(Slot) item; int xcc; u8 padd0[0xd8-0xd0]; s16 xd8; u8 padda[0xdc-0xda];
    f32 xdc, xe0, xe4, xe8, xec, xf0, xf4, xf8, xfc, x100, x104, x108, x10c, x110, x114, x118, x11c, x120;
} HWin;
#else
typedef struct HWin {
    u32 flags; char lines[3][0x40]; u8 pad[0xc4-0xc4];
    void* arch; Slot* item; int xcc; u8 padd0[0xd8-0xd0]; s16 xd8; u8 padda[0xdc-0xda];
    f32 xdc, xe0, xe4, xe8, xec, xf0, xf4, xf8, xfc, x100, x104, x108, x10c, x110, x114, x118, x11c, x120;
} HWin;
#endif
extern void nodeUnblock(void*);
extern f32 easeValue(int, f32, f32, f32, f32);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxSetAlphaScale(int);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void transformApply2D(f32, f32, f32, f32, f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, int);
#else
extern void gfxStateLoadTexture(int, int);
extern void gfxSetStateCallback(void*, int);
#endif
extern void gfxClearStateCallback(void);
extern void cursorArrowBounceDraw(int, int, int);
extern u8* textColourGet(int);
extern void* tplGetEntry(void*, int);
extern void tplEntryQuadDraw(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void helpWindowSetScissorFromRect(void);
extern IInfo* itemSlotAttrsPtr(Slot*);
extern const char* weaponTypeNameForKind(int, int);
extern char* messageTextResolve(const char*);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetColourPacked(GXColor);
extern void gfxTextSetOffsetYColour(int, const GXColor*, f32);
extern void gfxAppendText(const char*);
extern void gfxDrawEnd(void);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern const char* weaponRankTextFromExp(int);
extern u8 itemSlotWeight(Slot*);
extern u8 itemSlotMight(Slot*);
extern u8 itemSlotHit(Slot*);
extern u8 itemSlotCrit(Slot*);
extern int fn_80290DDC(char*, const char*, ...);
extern int fn_80291188(const char*, const char*);
extern char* strcpy(char*, const char*);
extern u8 itemMinRangeByte(IData*, int);
extern u8 itemMaxRangeByte(IData*);
extern u8 itemMinRangeBase(IData*, int);
extern u8 itemMaxRangeBase(IData*);
static inline u8 Kind(IData* d) { return d ? d->x12 : 0x13; }
static inline void Label(char* s, s16 x, s16 y) {
    GXColor a = { 0xff, 0xff, 0xff, 0xff };
    GXColor b = { 0x24, 0x24, 0x24, 0xff };
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColourPacked(a);
    gfxTextSetOffsetYColour(1, &b, 1.0f);
    gfxAppendText(s);
    gfxDrawEnd();
}
#define TXT(X, Y, ...) textDrawFormattedSized(1.0f, 0.0f, X, Y, 2, 0, 0, __VA_ARGS__)
static inline void Lines3(HWin* e, int x, s16 y) {
    int i;
    for (i = 0; i < 3; i++) {
        if (e->lines[i]) TXT(x, y + i * 0x18, e->lines[i]);
    }
}
#if TARGET_PC   /* item/unit flags: two native words in Wii order (fe10/endian.h fe10_wii_u64) */
#define FE10_WU64 fe10_wii_u64
#else
#define FE10_WU64 u64
#endif
#define DRAWHEAD(TILE) GXColor t = col; TexH** p = (TexH**)tplGetEntry(e->arch, TILE); t.a = 0xe6; f32 tw = (*p)->x2, th = (*p)->x0;
#define DRAW(e, col, TILE, X, Y, W, H) { DRAWHEAD(TILE) tplEntryQuadDraw(e->arch, TILE, t, 0x11, 0, X, Y, (X) + (W), (Y) + (H), 0.0f, 0.0f, tw, th); }
void helpWindowDraw(HWin* e, void* proc) {
    /*P*/
    s16 w2;
    char* s2;
    const char* key2;
    char* s4;
    char* s5;
    char* s6;
    char* s7;
    char* s8;
    char* s9;
    const char* key1;
    char* s3;
    int tw1;
    int tw2;
    char* s1;
    s16 w3;
    s16 w4;
    int xc;
    u32 mn;
    IData* d0;
    s16 xx;
    int x;
    int y;
    int tile;
    f32 w;
    f32 h;
    f32 sx;
    f32 sy;
/*E*/
    GXColor col;
    char buf[0x18];
    if ((e->flags & 1) && e->xcc <= 0) {
        nodeUnblock(proc);
        return;
    }
    if (e->xcc > 0) {
        int d, t;
        e->xcc--;
        d = 8;
        t = 8 - e->xcc;
        e->xdc = easeValue(4, e->xe4, e->xec, t, d);
        e->xe0 = easeValue(4, e->xe8, e->xf0, t, d);
        e->xf4 = easeValue(4, e->xfc, e->x104, t, d);
        e->xf8 = easeValue(4, e->x100, e->x108, t, d);
        e->x10c = easeValue(4, e->x114, e->x11c, t, d);
        e->x110 = easeValue(4, e->x118, e->x120, t, d);
    }
#if TARGET_PC
    fe10_menu_begin(e, proc, FE10_HELP_BOX);
#endif
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
    if (!(e->flags & 1) && !(e->flags & 2)) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 3.0f, 1.0f);
        gfxStateEnd();
        cursorArrowBounceDraw(36.0f + e->xdc - 8.0f, 3.0f + e->xe0, 1);
    }
    sx = 1.0f;
    sy = sx;
    w = e->x10c;
    h = e->x110;
    switch (e->xd8) {
    case 1: { GXColor t2 = { 0xe9, 0xb7, 0x99, 0xff }; col = t2; break; }
    default: col = *(GXColor*)textColourGet(1); break;
    }
    if (e->x10c < 112.0f) { sx = e->x10c / 112.0f; w = 112.0f; }
    if (e->x110 < 57.0f) { sy = e->x110 / 57.0f; h = 57.0f; }
    gfxStateBegin();
    transformApply2D(e->xf4, e->xf8, 2.0f, 0.0f, 0.0f, sx, sy, 0.0f);
    gfxStateEnd();
    tile = 0;
    if (e->xd8 == 1) tile = 9;
    DRAW(e, col, tile, 0.0f, 0.0f, 72.0f, 24.0f);
    DRAW(e, col, 1, 72.0f, 0.0f, w - 72.0f - 11.0f, 16.0f);
    DRAW(e, col, 2, w - 11.0f, 0.0f, 16.0f, 16.0f);
    DRAW(e, col, 4, 72.0f, 11.0f, w - 72.0f - 11.0f, 13.0f);
    DRAW(e, col, 5, w - 11.0f, 11.0f, 16.0f, 13.0f);
    DRAW(e, col, 3, 0.0f, 24.0f, 16.0f, h - 24.0f - 32.0f);
    { DRAWHEAD(4) f32 h_ = h - 24.0f - 32.0f; f32 x_ = 11.0f; tplEntryQuadDraw(e->arch, 4, t, 0x11, 0, x_, 24.0f, (x_) + (w - 11.0f - 11.0f), (24.0f) + (h_), 0.0f, 0.0f, tw, th); }
    DRAW(e, col, 5, w - 11.0f, 24.0f, 16.0f, h - 24.0f - 32.0f);
    DRAW(e, col, 3, 0.0f, h - 32.0f, 16.0f, 21.0f);
    DRAW(e, col, 4, 11.0f, h - 32.0f, w - 11.0f - 40.0f, 21.0f);
    DRAW(e, col, 6, 0.0f, h - 11.0f, 16.0f, 16.0f);
    { DRAWHEAD(7) f32 x2_ = (11.0f) + (w - 11.0f - 40.0f); f32 y2_ = (h - 11.0f) + (16.0f); tplEntryQuadDraw(e->arch, 7, t, 0x11, 0, 11.0f, h - 11.0f, x2_, y2_, 0.0f, 0.0f, tw, th); }
    tile = 8;
    if (e->xd8 == 1) tile = 0xa;
    DRAW(e, col, tile, w - 40.0f, h - 32.0f, 40.0f, 32.0f);
#if TARGET_PC
    fe10_menu_end();
#endif
    if (e->flags & 1) return;
#if TARGET_PC
    fe10_menu_begin(e, proc, FE10_HELP_TEXT);
#endif
    x = 15.0f + e->xf4;
    y = 20.0f + e->xf8;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 1.0f, 1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxSetStateCallback((void*)helpWindowSetScissorFromRect, 0);
    gfxStateEnd();
    if (e->item) {
        if (Kind(e->item->d) == 0xb && (itemSlotAttrsPtr(e->item)->x4 & 0x10)) {
            key1 = weaponTypeNameForKind(Kind(e->item->d), 0);
            s1 = messageTextResolve(key1); Label(s1, x, y);
            tw1 = textWidthEscaped(messageTextResolve(key1), -1, 1.0f);
            xx = tw1 + x + 6;
            {
            IData* d = e->item->d;
            TXT(xx, y, "%s", weaponRankTextFromExp(d ? d->x18 : 0));
            }
            xx += 0x1e;
            fn_80290DDC(buf, "%d", itemSlotWeight(e->item));
            {
            w2 = textWidthEscaped(buf, -1, 1.0f);
            s2 = messageTextResolve("MP_WGT"); Label(s2, xx, y);
            xx += 0x37;
            TXT(xx - w2 / 2, y, "%d", itemSlotWeight(e->item));
            }
            xx += 0x19;
            s3 = messageTextResolve("MP_RNG"); Label(s3, xx, y);
            xx += 0x46;
            {
            IData* d = e->item->d;
#if TARGET_PC   /* fn_8010F4F0.c: a campaign's staff is a copy */
            IData* o = d && fe10_item_original ? (IData*)fe10_item_original(d) : d;
            if (fn_80291188(o ? o->x0 : 0, "IID_GODDESSROD") == 0) {
#else
            if (fn_80291188(d ? d->x0 : 0, "IID_GODDESSROD") == 0) {
#endif
                strcpy(buf, messageTextResolve("MP_RNG_ALL"));
            } else {
                mn = d ? itemMinRangeByte(d, 0) : 0;
                if (mn == itemMaxRangeByte(e->item->d)) {
                    d = e->item->d;
                    fn_80290DDC(buf, " %d", d ? itemMinRangeByte(d, 0) : 0);
                } else {
                    if (itemMaxRangeByte(e->item->d) != 0xff) {
                        IData* d2 = e->item->d;
                        u32 m2 = d2 ? itemMinRangeByte(d2, 0) : 0;
                        fn_80290DDC(buf, "%d\x81|%d", m2, itemMaxRangeByte(d2));
                    } else {
                        IData* d2 = e->item->d;
                        u32 m2 = d2 ? itemMinRangeByte(d2, 0) : 0;
                        fn_80290DDC(buf, "%d\x81|%s", m2, messageTextResolve("MP_MPOW_HF"));
                    }
                    xx += 0xc;
                }
            }
            }
            {
            w3 = textWidthEscaped(buf, -1, 1.0f);
            TXT(xx - w3 / 2, y, buf);
            }
            {
            int i;
            for (i = 0; i < 2; i++) {
                if (e->lines[i]) TXT(x, i * 0x18 + y + 0x18, e->lines[i]);
            }
            }
        } else {
            d0 = e->item->d;
            if (Kind(d0) == 0xf || Kind(d0) == 0xe) {
                Lines3(e, x, y);
            } else {
                xc = x;
                if (Kind(d0) != 5 && Kind(d0) != 0xd) {
                    key2 = weaponTypeNameForKind(Kind(d0), 0);
                    s4 = messageTextResolve(key2); Label(s4, x, y);
                    tw2 = textWidthEscaped(messageTextResolve(key2), -1, 1.0f);
                    xc = (s16)(tw2 + x + 6);
                    {
                    IData* d2 = e->item->d;
                    TXT(xc, y, "%s", weaponRankTextFromExp(d2 ? d2->x18 : 0));
                    }
                    xc = (s16)(xc + 0x1e);
                }
                fn_80290DDC(buf, "%d", itemSlotMight(e->item));
                w4 = textWidthEscaped(buf, -1, 1.0f);
                s5 = messageTextResolve("MP_POW"); Label(s5, xc, y);
                xc = (s16)(xc + 0x37);
                TXT(xc - w4 / 2, y, buf);
                xc = (s16)(xc + 0x19);
                fn_80290DDC(buf, "%d", itemSlotHit(e->item));
                w4 = textWidthEscaped(buf, -1, 1.0f);
                s6 = messageTextResolve("MP_HIT"); Label(s6, xc, y);
                xc = (s16)(xc + 0x37);
                TXT(xc - w4 / 2, y, buf);
                xc = (s16)(xc + 0x19);
                fn_80290DDC(buf, "%d", itemSlotCrit(e->item));
                w4 = textWidthEscaped(buf, -1, 1.0f);
                s7 = messageTextResolve("MP_CRIT"); Label(s7, xc, y);
                xc = (s16)(xc + 0x37);
                if (*(FE10_WU64*)itemSlotAttrsPtr(e->item) & 0x8000ULL) {
                    char* s = messageTextResolve("MD_IMPOSSIBLE");
                    int w5 = textWidthEscaped(messageTextResolve("MD_IMPOSSIBLE"), -1, 1.0f);
                    TXT(xc - w5 / 2, y, s);
                } else {
                    TXT(xc - w4 / 2, y, buf);
                }
                xc = (s16)(xc + 0x19);
                fn_80290DDC(buf, "%d", itemSlotWeight(e->item));
                w4 = textWidthEscaped(buf, -1, 1.0f);
                s8 = messageTextResolve("MP_WGT"); Label(s8, xc, y);
                xc = (s16)(xc + 0x37);
                TXT(xc - w4 / 2, y, "%d", itemSlotWeight(e->item));
                xc = (s16)(xc + 0x19);
                s9 = messageTextResolve("MP_RNG"); Label(s9, xc, y);
                {
                IData* d3 = e->item->d;
                u32 m8 = d3 ? itemMaxRangeBase(d3) : 0;
                d3 = e->item->d;
                u32 m10 = d3 ? itemMinRangeBase(d3, 0) : 0;
                if (m10 == m8) {
                    d3 = e->item->d;
                    fn_80290DDC(buf, " %d", d3 ? itemMinRangeBase(d3, 0) : 0);
                } else if (itemMaxRangeBase(e->item->d) != 0xff) {
                    IData* d4 = e->item->d;
                    u32 m9 = d4 ? itemMinRangeBase(d4, 0) : 0;
                    fn_80290DDC(buf, "%d\x81|%d", m9, itemMaxRangeBase(d4));
                } else {
                    IData* d4 = e->item->d;
                    u32 m9 = d4 ? itemMinRangeBase(d4, 0) : 0;
                    fn_80290DDC(buf, "%d\x81|%s", m9, messageTextResolve("MP_MPOW_HF"));
                }
                }
                w4 = textWidthEscaped(buf, -1, 1.0f);
                TXT((s16)(xc + 0x46) - w4 / 2, y, buf);
                {
                int i;
                for (i = 0; i < 2; i++) {
                    if (e->lines[i]) TXT(x, i * 0x18 + y + 0x18, e->lines[i]);
                }
                }
            }
        }
    } else {
        Lines3(e, x, y);
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
