#include "game/names.h"
/* conversationRoomDraw 29, conversationRoomFe8Draw 26 words: the string base should be r26 all through (a,b,c r29..r31), it takes r31. */
/* Conversation room: top-level draw, value animation */
#include "game/rN_8025EEF0/room.h"
#include "game/rN_8025EEF0/prim2d.h"

extern "C" {

#if TARGET_PC
FE10_PROTO void conversationRoomNamePlateDraw(int a, const char* s, ptr32<const void>);
#else
void conversationRoomNamePlateDraw(int a, const char* s, void* tex);
#endif
void conversationRoomListWindowDraw(void);
void conversationRoomTextListDraw(void);
void conversationRoomFe8ListDraw(void);
void gfxDepthAddInState(f32 v);
const char* controlGlyphPlus(void);
const char* controlGlyphA(void);
const char* controlGlyphB(void);
void textDrawWithShadowThunk(const char* s, int a, int b, int c);
f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);

void conversationRoomDraw(void) {
        /*P*/
    const char* b;
    const char* a;
    const char* y;
    const char* x;
    const char* c;
    const char* x2;
    const char* y2;
    const char* s;
/*E*/
    if (*(s16*)lbl_804CC06C & 1) {
        return;
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale((u8)*(s16*)(lbl_804CC06C + 0x1E8));
    gfxStateEnd();
    if (isProc(lbl_8037359C)) {
#if TARGET_PC
        conversationRoomNamePlateDraw(1, lbl_8037359C + 0x4E, ((void*)fe10_p32(*(u32*)(lbl_804CC06C + 0x1EC))));
#else
        conversationRoomNamePlateDraw(1, lbl_8037359C + 0x4E, *(void**)(lbl_804CC06C + 0x1EC));
#endif
    }
    if (isProc(lbl_8037359C + 0x13)) {
#if TARGET_PC
        conversationRoomNamePlateDraw(2, lbl_8037359C + 0x5E, ((void*)fe10_p32(*(u32*)(lbl_804CC074 + 0xF0))));
#else
        conversationRoomNamePlateDraw(2, lbl_8037359C + 0x5E, *(void**)(lbl_804CC074 + 0xF0));
#endif
    }
    switch (roomData()->m0) {
    case 0:
        conversationRoomListWindowDraw();
        break;
    case 1:
        conversationRoomTextListDraw();
        break;
    }
    gfxDepthAddInState(-1.0f);
    a = controlGlyphPlus();
    controlGlyphPlus();
    b = controlGlyphA();
    c = controlGlyphB();
    if (isProc(lbl_8037359C)) {
        s = lbl_8037359C;
        x = messageTextResolve(s + 0x97);
        y = messageTextResolve(s + 0x8C);
        fn_80290DDC((char*)lbl_804CC06C + 0x168, s + 0x72, a, messageTextResolve(s + 0x81), c, y, b, x);
    }
    if (isProc(lbl_8037359C + 0x13)) {
        x2 = messageTextResolve(lbl_8037359C + 0x97);
        y2 = messageTextResolve(lbl_8037359C + 0x8C);
        fn_80290DDC((char*)lbl_804CC074 + 0x6C, lbl_8037359C + 0x72, a, messageTextResolve(lbl_8037359C + 0x81), c, y2, b, x2);
    }
    textDrawWithShadowThunk((char*)lbl_804CC06C + 0x168, 0xFF, 0xFF, 0);
    gfxDepthAddInState(1.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

void conversationRoomFe8Draw(void) {
        /*P*/
    const char* b;
    const char* a;
    const char* y;
    const char* x;
    const char* c;
    const char* x2;
    const char* y2;
    const char* s;
/*E*/
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale((u8)*(s16*)(lbl_804CC074 + 0xEC));
    gfxStateEnd();
    if (isProc(lbl_8037359C)) {
#if TARGET_PC
        conversationRoomNamePlateDraw(1, lbl_8037359C + 0x4E, ((void*)fe10_p32(*(u32*)(lbl_804CC06C + 0x1EC))));
#else
        conversationRoomNamePlateDraw(1, lbl_8037359C + 0x4E, *(void**)(lbl_804CC06C + 0x1EC));
#endif
    }
    if (isProc(lbl_8037359C + 0x13)) {
#if TARGET_PC
        conversationRoomNamePlateDraw(2, lbl_8037359C + 0x5E, ((void*)fe10_p32(*(u32*)(lbl_804CC074 + 0xF0))));
#else
        conversationRoomNamePlateDraw(2, lbl_8037359C + 0x5E, *(void**)(lbl_804CC074 + 0xF0));
#endif
    }
    conversationRoomFe8ListDraw();
    gfxDepthAddInState(-1.0f);
    a = controlGlyphPlus();
    controlGlyphPlus();
    b = controlGlyphA();
    c = controlGlyphB();
    if (isProc(lbl_8037359C)) {
        s = lbl_8037359C;
        x = messageTextResolve(s + 0x97);
        y = messageTextResolve(s + 0x8C);
        fn_80290DDC((char*)lbl_804CC06C + 0x168, s + 0x72, a, messageTextResolve(s + 0x81), c, y, b, x);
    }
    if (isProc(lbl_8037359C + 0x13)) {
        x2 = messageTextResolve(lbl_8037359C + 0x97);
        y2 = messageTextResolve(lbl_8037359C + 0x8C);
        fn_80290DDC((char*)lbl_804CC074 + 0x6C, lbl_8037359C + 0x72, a, messageTextResolve(lbl_8037359C + 0x81), c, y2, b, x2);
    }
    textDrawWithShadowThunk((char*)lbl_804CC074 + 0x6C, 0xFF, 0xFF, 0);
    gfxDepthAddInState(1.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

}
