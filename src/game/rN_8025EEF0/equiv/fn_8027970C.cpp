#include "game/names.h"
/* functionally equal (check_regs: regs, 79 of 1396 words, registers only).
   Conversation room (E_ConversationRoomFe8): support pair list draw. Round 18, written from the asm;
   same skeleton as conversationRoomTextListDraw (wip). */
#include "game/rN_8025EEF0/roomdraw.h"

extern "C" {
extern s8 lbl_804CC098;
extern RC lbl_804CC0A0;
int fn_80291188(const char* a, const char* b);
const char* messageTextResolve(const char* id);

#if TARGET_PC
struct Fe8Item {
    FE10_P32(char) a;        FE10_P32(char) b;        /* 0x04 second unit */
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int k20;        /* flag ids for the C / B / A conversations */
    int k24;
    int k28;
};
#else
struct Fe8Item {
    char* a;        /* 0x00 first unit */
    char* b;        /* 0x04 second unit */
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int k20;        /* flag ids for the C / B / A conversations */
    int k24;
    int k28;
};
#endif
#if TARGET_PC
struct Fe8St {
    FE10_P32(void) flags;
    int n;
    FE10_P32(Fe8Item) items;
    Room room;
};
#else
struct Fe8St {
    void* flags;
    int n;
    Fe8Item* items;
    Room room;
};
#endif
#define ST ((Fe8St*)lbl_804CC074)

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
/* true when every pair this unit belongs to has its first conversation seen */
static inline BOOL allSeen(const char* nm) {
    int i;
    for (i = 0; i < ST->n; i++) {
        Fe8Item* e = &ST->items[i];
        if (fn_80291188(nm, e->a) == 0 || fn_80291188(nm, e->b) == 0) {
            if (roomFlag(e->k20) == 0) return 0;
        }
    }
    return 1;
}
static inline void pB(int x, int y, f32 w, f32 h, int i) {
    GXC c;
    GXC t;
    f32 w2;
    f32 h2;
    { const u8* p = textColourGet(1); c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; }
    texSize(i, w2, h2);
    { void* tx = roomTex();
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, w2, h2, tx, i, &t, 0x11, 0); }
}

void conversationRoomFe8ListDraw(void) {
    int x;
    int y;
    int w;
    int h;
    int i;
    int tx;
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
    if (!lbl_804CC098) {
        lbl_804CC098 = 1;
    }
    {
        f32 hh = 196.0f * roomData()->m50;
        int yy = (int)(roomData()->m4C - hh * 0.5f);
        lbl_804CC0A0.x = 0;
        lbl_804CC0A0.y = yy;
        lbl_804CC0A0.w = 0x260;
        lbl_804CC0A0.h = (int)hh;
    }
    gfxStateBegin();
    gfxSetStateCallback(conversationRoomScissorSetRect, &lbl_804CC0A0);
    gfxStateEnd();
    {
    f32 sc;
    f32 fr;
    sc = roomData()->m14;
    fr = sc - (f32)(int)sc;
    for (i = 0; i < 8; i++) {
        tx = x + 0xC;   /* inside the loop: hoisted after the pool base, as in the original */
        int ty = (int)(28.0f * ((f32)i - fr) + (f32)(y + 0x1C));
        int n = (int)(sc + (f32)i);
        Fe8Item* it;
        int b;
        u8 c;
        int px;
        BOOL r;
        if (n >= ST->n) break;
        infoCardFrameDraw(tx, ty + 0x12, 0x180, 0x80);
        gfxDepthAddInState(-1.0f);
        px = tx + 8;
        it = &ST->items[n];
        b = roomFlag(it->k28) != 0;
        r = allSeen(it->a);
        c = 0x14;
        if (!r) c = b;
        textDrawFormattedSized(px, ty, c, 1, 0, 1.0f, 0.0f, messageTextResolve(it->a));
        px = textWidthEscaped(messageTextResolve(it->a), -1, 1.0f) + px + 6;
        textDrawFormattedSized(px, ty, b, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x46);
        px = textWidthEscaped(messageTextResolve(lbl_8037359C + 0x46), -1, 1.0f) + px + 6;
        r = allSeen(it->b);
        c = 0x14;
        if (!r) c = b;
        textDrawFormattedSized(px, ty, c, 1, 0, 1.0f, 0.0f, messageTextResolve(it->b));
        px = tx + 0x168;
        if (it->fC) {
            textDrawFormattedSized(px, ty, roomFlag(it->k20) != 0, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x48);
            px -= 0x1A;
        }
        if (it->f8) {
            textDrawFormattedSized(px, ty, roomFlag(it->k20) != 0, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x48);
            px -= 0x1A;
        }
        if (it->f14) {
            textDrawFormattedSized(px, ty, roomFlag(it->k24) != 0, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x4A);
            px -= 0x1A;
        }
        if (it->f10) {
            textDrawFormattedSized(px, ty, roomFlag(it->k24) != 0, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x4A);
            px -= 0x1A;
        }
        if (it->f1C) {
            textDrawFormattedSized(px, ty, roomFlag(it->k28) != 0, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x4C);
            px -= 0x1A;
        }
        if (it->f18) {
            textDrawFormattedSized(px, ty, roomFlag(it->k28) != 0, 1, 0, 1.0f, 0.0f, lbl_8037359C + 0x4C);
        }
        gfxDepthAddInState(1.0f);
    }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(-1.0f);
    captionLabelDraw(x + 0x82, roomData()->m34 + 0xC, 0xEC, 0x17, 0x19, 0x64, 1);
    gfxDepthAddInState(-1.0f);
    cursorArrowBounceDraw(roomData()->m32, roomData()->m34, 1);
    gfxDepthAddInState(2.0f);
    scrollbarSetRect(roomData()->m58, (int)((f32)(x + w - 0x16) + roomData()->m48), (int)((f32)(y + 0xC) + roomData()->m4C), h - 0x18);
    scrollbarSetScrollRow(roomData()->m58, (int)(28.0f * curF()));
    scrollbarSetTotalRows(roomData()->m58, ST->n * 0x1C);
    scrollbarSetPageRows(roomData()->m58, 0xC4);
    scrollbarSetAlpha(roomData()->m58, (u8)*(s16*)(lbl_804CC074 + 0xEC));
    scrollbarSetDepth(roomData()->m58, 95.0f);
    if (1.0f == roomData()->m50) {
        scrollGaugeDraw(roomData()->m58);
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxStateEnd();
}

}
