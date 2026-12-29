#include "game/names.h"
/* conversationRoomDraw (0x278) and conversationRoomFe8Draw (0x1F0): exact (round m12). From wip/fn_8027ACDC.cpp.
   Lever: the three name lookups of each sprintf are nested call arguments (no x/y/s locals), which puts the
   string base in r26 and the lookup results in r27/r28; a, b, c are declared c, b, a (r29, r30, r31). */
/* Conversation room: top-level draw, value animation */
#include "game/rN_8025EEF0/room.h"
#include "game/rN_8025EEF0/prim2d.h"

extern "C" {

void conversationRoomNamePlateDraw(int a, const char* s, void* tex);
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
    const char* c;
    const char* b;
    const char* a;
    if (*(s16*)lbl_804CC06C & 1) {
        return;
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale((u8)*(s16*)(lbl_804CC06C + 0x1E8));
    gfxStateEnd();
    if (isProc(lbl_8037359C)) {
        conversationRoomNamePlateDraw(1, lbl_8037359C + 0x4E, *(void**)(lbl_804CC06C + 0x1EC));
    }
    if (isProc(lbl_8037359C + 0x13)) {
        conversationRoomNamePlateDraw(2, lbl_8037359C + 0x5E, *(void**)(lbl_804CC074 + 0xF0));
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
        fn_80290DDC((char*)lbl_804CC06C + 0x168, lbl_8037359C + 0x72, a, messageTextResolve(lbl_8037359C + 0x81), c, messageTextResolve(lbl_8037359C + 0x8C), b,
                    messageTextResolve(lbl_8037359C + 0x97));
    }
    if (isProc(lbl_8037359C + 0x13)) {
        fn_80290DDC((char*)lbl_804CC074 + 0x6C, lbl_8037359C + 0x72, a, messageTextResolve(lbl_8037359C + 0x81), c, messageTextResolve(lbl_8037359C + 0x8C), b,
                    messageTextResolve(lbl_8037359C + 0x97));
    }
    textDrawWithShadowThunk((char*)lbl_804CC06C + 0x168, 0xFF, 0xFF, 0);
    gfxDepthAddInState(1.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

void conversationRoomFe8Draw(void) {
    const char* c;
    const char* b;
    const char* a;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale((u8)*(s16*)(lbl_804CC074 + 0xEC));
    gfxStateEnd();
    if (isProc(lbl_8037359C)) {
        conversationRoomNamePlateDraw(1, lbl_8037359C + 0x4E, *(void**)(lbl_804CC06C + 0x1EC));
    }
    if (isProc(lbl_8037359C + 0x13)) {
        conversationRoomNamePlateDraw(2, lbl_8037359C + 0x5E, *(void**)(lbl_804CC074 + 0xF0));
    }
    conversationRoomFe8ListDraw();
    gfxDepthAddInState(-1.0f);
    a = controlGlyphPlus();
    controlGlyphPlus();
    b = controlGlyphA();
    c = controlGlyphB();
    if (isProc(lbl_8037359C)) {
        fn_80290DDC((char*)lbl_804CC06C + 0x168, lbl_8037359C + 0x72, a, messageTextResolve(lbl_8037359C + 0x81), c, messageTextResolve(lbl_8037359C + 0x8C), b,
                    messageTextResolve(lbl_8037359C + 0x97));
    }
    if (isProc(lbl_8037359C + 0x13)) {
        fn_80290DDC((char*)lbl_804CC074 + 0x6C, lbl_8037359C + 0x72, a, messageTextResolve(lbl_8037359C + 0x81), c, messageTextResolve(lbl_8037359C + 0x8C), b,
                    messageTextResolve(lbl_8037359C + 0x97));
    }
    textDrawWithShadowThunk((char*)lbl_804CC074 + 0x6C, 0xFF, 0xFF, 0);
    gfxDepthAddInState(1.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

}
