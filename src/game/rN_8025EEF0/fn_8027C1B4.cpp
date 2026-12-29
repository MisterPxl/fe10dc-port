#include "game/names.h"
/* Conversation room: list input */
#include "game/rN_8025EEF0/calls.h"

extern "C" {

extern char lbl_8037359C[];
extern u8* lbl_804CC06C;
extern u8* lbl_804CC068;
u8* conversationRoomDataGet(void);
u8* conversationRoomCursorRecord(void);
u8* conversationRoomScrollRecord(void);
void conversationRoomSlideUpdate(void);
void conversationRoomScrollEaseUpdate(void);
void conversationRoomWindowSetup(void);
f32 conversationRoomScrollGet(void);
int conversationRoomCursorGet(void);
void conversationRoomCursorSet(int a, int b, int c);
void soundSfxStart(const char* s, f32 v);
int entryPickerGetWord0C(void* p);
int conversationRoomFlagTest(int id);
void conversationRoomCursorStore(int v);
f64 mathSqrtOfS32(int v);
void conversationRoomScrollStart(int a, f32 b);

static inline void go(f32 v) { conversationRoomCursorSet(conversationRoomCursorGet(), (int)v, 4); }
static inline void goK(const f32& v) { conversationRoomCursorSet(conversationRoomCursorGet(), (int)v, 4); }
static inline void scrollUp(int n, int pr, int held) {
    if (conversationRoomCursorGet() == 0) {
        if (pr & 0x800008) {
            f32 v;
            conversationRoomCursorStore(n - 1);
            v = n - 7;
            if (v < 0.0f) v = 0.0f;
            conversationRoomScrollStart((s16)(int)mathSqrtOfS32(n * 4), v);
            go(v);
        }
    } else if (held & 0x800008) {
        f32 v;
        conversationRoomCursorStore(conversationRoomCursorGet() - 1);
        if (conversationRoomCursorGet() - (int)conversationRoomScrollGet() <= 1 && conversationRoomScrollGet() > 0.0f) {
            v = (int)(conversationRoomScrollGet() - 1.0f);
            conversationRoomScrollStart(4, v);
        } else {
            v = (int)conversationRoomScrollGet();
        }
        go(v);
    }
}
static inline void scrollDown(int n, int pr, int held) {
    if (n - 1 == conversationRoomCursorGet()) {
        if (pr & 0x400004) {
            conversationRoomCursorStore(0);
            {
                f32 v = 0.0f;
                s16 s = (int)mathSqrtOfS32(n * 4);
                conversationRoomScrollStart(s, 0.0f);
                go(v);
            }
        }
    } else if (held & 0x400004) {
        f32 v;
        conversationRoomCursorStore(conversationRoomCursorGet() + 1);
        if (conversationRoomCursorGet() - (int)conversationRoomScrollGet() >= 5 && conversationRoomScrollGet() < (f32)(n - 7)) {
            v = (int)(1.0f + conversationRoomScrollGet());
            conversationRoomScrollStart(4, v);
        } else {
            v = (int)conversationRoomScrollGet();
        }
        go(v);
    }
}

void conversationRoomEntryListInput(void) {
/*P*/
    int old;
    int held;
    int pr;
    int n;
/*E*/
    pr = lbl_804CB5B8->v48();
    held = lbl_804CB5B8->v3C();
    *(s16*)conversationRoomDataGet() = 1;
    conversationRoomSlideUpdate();
    conversationRoomScrollEaseUpdate();
    if (*(s16*)(conversationRoomScrollRecord() + 0x1C) > 0) return;
    if (*(s16*)(conversationRoomCursorRecord() + 0x12) > 0) return;
    if (pr & 0x800) {
        conversationRoomWindowSetup();
        { int vv = (int)conversationRoomScrollGet(); conversationRoomCursorSet(conversationRoomCursorGet(), vv, 4); }
        soundSfxStart(lbl_8037359C + 0xA2, 0.0f);
        procScriptGotoState(lbl_804CC068, 0);
    } else if (pr & 0x400) {
#if TARGET_PC
        if (conversationRoomFlagTest(entryPickerGetWord0C(((void*)fe10_p32(*(u32*)(lbl_804CC06C + conversationRoomCursorGet() * 4 + 0x24))))))
#else
        if (conversationRoomFlagTest(entryPickerGetWord0C(*(void**)(lbl_804CC06C + conversationRoomCursorGet() * 4 + 0x24))))
#endif
        {
            soundSfxStart(lbl_8037359C + 0xCE, 0.0f);
            procScriptGotoState(lbl_804CC068, 2);
        } else {
            soundSfxStart(lbl_8037359C + 0xDE, 0.0f);
        }
    } else {
        n = *(int*)(lbl_804CC06C + 0xC4);
        old = conversationRoomCursorGet();
        scrollUp(n, pr, held);
        scrollDown(n, pr, held);
        if (old != conversationRoomCursorGet()) soundSfxStart(lbl_8037359C + 0xB2, 0.0f);
    }
}

}
