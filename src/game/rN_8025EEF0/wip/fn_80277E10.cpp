#include "game/names.h"
/* Same instructions and stack as the original (1599 words), registers only: score about 138. bx/i want r19 and tx plus the string base want r25. Rect and flag blocks swap r3/r4/r0. */
/* Conversation room: "other" topics list draw */
#include "game/rN_8025EEF0/roomdraw.h"

extern "C" {
extern s8 lbl_804CC088;
extern RC lbl_804CC090;

static inline int roomFlag(int k) {
    if (isProc(lbl_8037359C)) {
        return conversationFlagTest(((ConvSt*)lbl_804CC06C)->m8, k);
    }
    if (isProc(lbl_8037359C + 0x13)) {
#if TARGET_PC
        return conversationFlagTest(((void*)fe10_p32(*(u32*)(lbl_804CC074))), k);
#else
        return conversationFlagTest(*(void**)lbl_804CC074, k);
#endif
    }
    return 0;
}

static inline BOOL roomFlagB(int k) { return roomFlag(k) != 0; }
static inline int rAlign(int r, const char* s) { return r - textWidthEscaped(s, -1, 1.0f); }

static inline int rAlign2(const int& r, void* e) { return r - textWidthEscaped(nameStringBuildSuffix0(e), -1, 1.0f); }
static inline void label(int x, int y, const int& b, int n) {
    textDrawFormattedSized(x, y, b, 1, 0, 1.0f, 0.0f, messageTextResolve(((ConvItem*)((ConvSt*)lbl_804CC06C)->items[n])->m4));
}

static inline void rcSet(RC* r, int x, int y, int w, int h) { r->x = x; r->y = y; r->w = w; r->h = h; }
static inline void rcSet2(int x, int y, int w, int h) { lbl_804CC090.x = x; lbl_804CC090.y = y; lbl_804CC090.w = w; lbl_804CC090.h = h; }
static inline void pA(int i, int x, int y) {
    GXC t;
    GXC c;
/*P*/
    f32 ww;
    f32 hh;
    f32 h2;
    f32 w2;
/*E*/
    texSize(i, ww, hh);
    { const u8* p = textColourGet(1); c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; }
    texSize(i, w2, h2);
    { void* tx = roomTex();
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(x, y, x + ww, y + hh, 0.0f, 0.0f, w2, h2, tx, i, &t, 0x11, 0); }
}
static inline void pB(int x, int y, f32 w, f32 h, int i) {
    GXC c;
    GXC t;
/*P*/
    f32 w2;
    f32 h2;
/*E*/
    { const u8* p = textColourGet(1); c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; }
    texSize(i, w2, h2);
    { void* tx = roomTex();
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, w2, h2, tx, i, &t, 0x11, 0); }
}
void conversationRoomTextListDraw(void) {
/*P*/
    int tx;
    int bx;
    int i;
    int x;
    int y;
    int w;
    int h;
    int by;
/*E*/
    x = roomData()->m40;
    y = roomData()->m42;
    w = roomData()->m44;
    h = roomData()->m46;
    if (roomData()->m54 > 0) {
        roomData()->m54--;
        roomData()->m50 = easeValue(0.0f, 1.0f, 5 - roomData()->m54, 5.0f, 0);
    }
    gfxStateBegin();
    transformSetTranslateScale(roomData()->m48, roomData()->m4C, 100.0f, roomData()->m50);
    gfxStateEnd();
    gfxDepthAddInState(-1.0f);
    pB(x + 4, y + 3, w - 8, h - 6, 0xC);
    gfxDepthAddInState(-1.0f);
    windowFrameDrawFull(x, y, w, h);
    gfxDepthAddInState(-1.0f);
    {
        bx = x + 0x62;
        by = y - 0x10;
        int ww = 0xFA;
        int hh = 0x1A;
        int bw = 0xF2;
        gfxStateBegin();
        gfxStateLoadTexture(0, 0x12);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRect(bx + 3, by + 3, ww, hh);
        gfxSetColour(0x15, 8, 5, 0xFF);
        gfxDrawEnd();
        gfxDepthAddInState(-1.0f);
        pA(9, bx, by);
        pA(0xA, bx + 0xF8, by);
        pB(bx + 7, by, bw, 8.0f, 0xB);
        pB(bx + 7, by + 0x1C, bw, 8.0f, 0xB);
        gfxSelectScreenMatrix();
        {
            const char* s = ((ConvSt*)lbl_804CC06C)->text;
            textDrawFormattedSized(bx + 0x80 - textWidthEscaped(s, -1, 1.0f) / 2, by + 4, 0x35, 1, 0, 1.0f, 0.0f, s);
        }
    }
    if (!lbl_804CC088) {
        lbl_804CC088 = 1;
    }
    {
        f32 hh = 196.0f * roomData()->m50;
        int yy = (int)(roomData()->m4C - hh * 0.5f);
        lbl_804CC090.x = 0;
        lbl_804CC090.y = yy;
        lbl_804CC090.w = 0x260;
        lbl_804CC090.h = (int)hh;
    }
    gfxStateBegin();
    gfxSetStateCallback(conversationRoomScissorSetRect, &lbl_804CC090);
    gfxStateEnd();
    {
/*P*/
    f32 sc;
    f32 fr;
/*E*/
    sc = roomData()->m4[3];
    tx = x + 0xC;
    fr = sc - (f32)(int)sc;
    {
        for (i = 0; i < 8; i++) {
/*P*/
            int ty = (int)(28.0f * ((f32)i - fr) + (f32)(y + 0x1C));
            int n = (int)(sc + (f32)i);
/*E*/
            if (n >= ((ConvSt*)lbl_804CC06C)->count) break;
            infoCardFrameDraw(tx, ty + 0x12, 0x18A, 0x80);
            gfxDepthAddInState(-1.0f);
            {
                int b = roomFlag(((ConvItem*)((ConvSt*)lbl_804CC06C)->items[n])->mC) ? 1 : 0;
                textDrawFormattedSized(tx + 8, ty, b, 1, 0, 1.0f, 0.0f, messageTextResolve(((ConvItem*)((ConvSt*)lbl_804CC06C)->items[n])->m4));
            }
            if (roomData()->m24[0] == 1) {
/*P*/
                void* e = chapterRecordByName(((ConvItem*)((ConvSt*)lbl_804CC06C)->items[n])->m0);
                const char* s = nameStringBuildSuffix3(e);
                int rx;
/*E*/
                rx = rAlign(tx + 0x182, nameStringBuildSuffix3(e));
                textDrawFormattedSized(rx, ty, 0x34, 1, 0, 1.0f, 0.0f, s);
                s = nameStringBuildSuffix0(e);
                { int k = 8; rx = tx + 0x182 - textWidthEscaped(nameStringBuildSuffix3(e), -1, 1.0f) - k - textWidthEscaped(nameStringBuildSuffix0(e), -1, 1.0f); }
                textDrawFormattedSized(rx, ty, 0x34, 1, 0, 1.0f, 0.0f, s);
            }
            gfxDepthAddInState(1.0f);
        }
    }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(-1.0f);
    captionLabelDraw(x + 0xCE, roomData()->m34 + 0xC, 0x188, 0x17, 0x19, 0x64, 1);
    gfxDepthAddInState(-1.0f);
    cursorArrowBounceDraw(roomData()->m32, roomData()->m34, 1);
    gfxDepthAddInState(2.0f);
    scrollbarSetRect(roomData()->m58, (int)((f32)(x + w - 0x16) + roomData()->m48), (int)((f32)(y + 0xC) + roomData()->m4C), h - 0x18);
    scrollbarSetScrollRow(roomData()->m58, (int)(28.0f * curF()));
    scrollbarSetTotalRows(roomData()->m58, ((ConvSt*)lbl_804CC06C)->count * 0x1C);
    scrollbarSetPageRows(roomData()->m58, 0xC4);
    scrollbarSetAlpha(roomData()->m58, (u8)*(s16*)(lbl_804CC06C + 0x1E8));
    scrollbarSetDepth(roomData()->m58, 95.0f);
    if (1.0f == roomData()->m50) {
        scrollGaugeDraw(roomData()->m58);
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxStateEnd();
}

}
