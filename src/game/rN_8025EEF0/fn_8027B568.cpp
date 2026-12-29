#include "game/names.h"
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

void conversationRoomScrollEaseUpdate(void) {
    if (roomData()->m20 > 0) {
        roomData()->m20--;
        if (isProc(lbl_8037359C)) {
            f32 v = easeValue(roomData()->m1C, roomData()->m1E, roomData()->m22 - roomData()->m20, roomData()->m22, 0);
            setCurF(v);
        }
        if (isProc(lbl_8037359C + 0x13)) {
            roomData()->m14 = roomData()->m18 = easeValue(roomData()->m1C, roomData()->m1E, roomData()->m22 - roomData()->m20, roomData()->m22, 0);
        }
    }
}

}
