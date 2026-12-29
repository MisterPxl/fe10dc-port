#include "game/names.h"
/* NEAR MISS: 6 lines: end-of-function temporaries r26, should be r27. */
/* Conversation room (FE8): support list input */
#include "game/rN_8025EEF0/calls.h"

extern "C" {

extern char lbl_8037359C[];
extern u8* lbl_804CC074;
extern u8* lbl_804CC070;
u8* conversationRoomDataGet(void);
u8* conversationRoomCursorRecord(void);
u8* conversationRoomScrollRecord(void);
void conversationRoomSlideUpdate(void);
void conversationRoomScrollEaseUpdate(void);
f32 conversationRoomScrollGet(void);
int conversationRoomCursorGet(void);
void conversationRoomCursorSet(int a, int b, int c);
void soundSfxStart(const char* s, f32 v);
#if TARGET_PC
FE10_PROTO int conversationRoomFlagTest(ptr32<const void>);
#else
int conversationRoomFlagTest(void* p);
#endif
void conversationRoomCursorStore(int v);
f64 mathSqrtOfS32(int v);
void conversationRoomScrollStart(int a, f32 b);
int conversationSpeakerCount(void* p);
void conversationRoomMessageLogOpen(void* p);
#if TARGET_PC
FE10_PROTO ptr32<void> entryPickerGetWord0CAlt(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord08(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord14(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord10(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord1C(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord18(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord20(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord28(void* p);
FE10_PROTO ptr32<void> entryPickerGetWord24(void* p);
#else
void* entryPickerGetWord0CAlt(void* p);
void* entryPickerGetWord08(void* p);
void* entryPickerGetWord14(void* p);
void* entryPickerGetWord10(void* p);
void* entryPickerGetWord1C(void* p);
void* entryPickerGetWord18(void* p);
void* entryPickerGetWord20(void* p);
void* entryPickerGetWord28(void* p);
void* entryPickerGetWord24(void* p);
#endif

static inline void clampC(u8* q) {
#if TARGET_PC
    int c = conversationSpeakerCount(((u8*)fe10_p32(*(u32*)(lbl_804CC074 + 8))) + *(s16*)(q + 8) * 0x2C);
#else
    int c = conversationSpeakerCount(*(u8**)(lbl_804CC074 + 8) + *(s16*)(q + 8) * 0x2C);
#endif
    if (conversationRoomCursorGet() > c - 1) conversationRoomCursorStore(c - 1);
}
static inline void go(f32 v) { conversationRoomCursorSet(conversationRoomCursorGet(), (int)v, 4); }

static inline void go2(void) { int vv = (int)conversationRoomScrollGet(); conversationRoomCursorSet(conversationRoomCursorGet(), vv, 4); }

void conversationRoomFe8Input(void) {
    void* b[6];
    void* a[6];
/*P*/
    void** pb;
    int held;
    u8* q;
    int i;
    int k;
    int pr;
    void* e;
    s16 old;
    int n;
/*E*/
    pr = lbl_804CB5B8->v48();
    held = lbl_804CB5B8->v3C();
    *(s16*)conversationRoomDataGet() = 2;
    conversationRoomSlideUpdate();
    conversationRoomScrollEaseUpdate();
    if (*(s16*)(conversationRoomScrollRecord() + 0x1C) > 0) return;
    if (*(s16*)(conversationRoomCursorRecord() + 0x12) > 0) return;
    if (pr & 0x800) {
        soundSfxStart(lbl_8037359C + 0xA2, 0.0f);
        procScriptGotoState(lbl_804CC070, 5);
        return;
    }
    n = *(int*)(lbl_804CC074 + 4);
    if (*(s16*)(conversationRoomCursorRecord() + 0xC) != 5) return;
    q = conversationRoomCursorRecord();
    if (pr & 0x400) {
#if TARGET_PC
        e = ((u8*)fe10_p32(*(u32*)(lbl_804CC074 + 8))) + *(s16*)(conversationRoomCursorRecord() + 8) * 0x2C;
#else
        e = *(u8**)(lbl_804CC074 + 8) + *(s16*)(conversationRoomCursorRecord() + 8) * 0x2C;
#endif
        b[0] = entryPickerGetWord0CAlt(e);
        b[1] = entryPickerGetWord08(e);
        b[2] = entryPickerGetWord14(e);
        b[3] = entryPickerGetWord10(e);
        b[4] = entryPickerGetWord1C(e);
        b[5] = entryPickerGetWord18(e);
        a[0] = entryPickerGetWord20(e);
        a[1] = entryPickerGetWord20(e);
        a[2] = entryPickerGetWord24(e);
        a[3] = entryPickerGetWord24(e);
        a[4] = entryPickerGetWord28(e);
        a[5] = entryPickerGetWord28(e);
        pb = b;
        k = 0;
        for (i = 0; i < 6; i++, pb++) {
            if (*pb != 0) {
                if (k == conversationRoomCursorGet()) {
                    if (conversationRoomFlagTest(a[i])) {
                        soundSfxStart(lbl_8037359C + 0xCE, 0.0f);
                        conversationRoomMessageLogOpen(b[i]);
                    } else {
                        soundSfxStart(lbl_8037359C + 0xDE, 0.0f);
                    }
                    break;
                }
                k++;
            }
        }
        return;
    }
    old = *(s16*)(q + 8);
    if (old == 0) {
        if (pr & 0x800008) {
            f32 v;
            *(s16*)(q + 8) = n - 1;
            v = n - 7;
            if (v < 0.0f) v = 0.0f;
            conversationRoomScrollStart((s16)(int)mathSqrtOfS32(n * 4), v);
            clampC(q);
            go(v);
        }
    } else if (held & 0x800008) {
        f32 v;
        *(s16*)(q + 8) = old - 1;
        if (*(s16*)(q + 8) - (int)conversationRoomScrollGet() <= 1 && conversationRoomScrollGet() > 0.0f) {
            v = (int)(conversationRoomScrollGet() - 1.0f);
            conversationRoomScrollStart(4, v);
        } else {
            v = (int)conversationRoomScrollGet();
        }
        clampC(q);
        go(v);
    }
    if (*(s16*)(q + 8) == n - 1) {
        if (pr & 0x400004) {
            f32 v = 0.0f;
            s16 s;
            *(s16*)(q + 8) = 0;
            s = (int)mathSqrtOfS32(n * 4);
            conversationRoomScrollStart(s, 0.0f);
            clampC(q);
            go(v);
        }
    } else if (held & 0x400004) {
        f32 v;
        *(s16*)(q + 8) = *(s16*)(q + 8) + 1;
        if (*(s16*)(q + 8) - (int)conversationRoomScrollGet() >= 5 && conversationRoomScrollGet() < (f32)(n - 7)) {
            v = (int)(1.0f + conversationRoomScrollGet());
            conversationRoomScrollStart(4, v);
        } else {
            v = (int)conversationRoomScrollGet();
        }
        clampC(q);
        go(v);
    }
    if (old != *(s16*)(q + 8)) soundSfxStart(lbl_8037359C + 0xB2, 0.0f);
    if (held & 0x100001) {
#if TARGET_PC
        n = conversationSpeakerCount(((u8*)fe10_p32(*(u32*)(lbl_804CC074 + 8))) + *(s16*)(conversationRoomCursorRecord() + 8) * 0x2C) - 1;
#else
        n = conversationSpeakerCount(*(u8**)(lbl_804CC074 + 8) + *(s16*)(conversationRoomCursorRecord() + 8) * 0x2C) - 1;
#endif
        int d2 = conversationRoomCursorGet();
        if (d2 != n) {
            conversationRoomCursorStore(conversationRoomCursorGet() + 1);
            go2();
            soundSfxStart(lbl_8037359C + 0xB2, 0.0f);
        }
    } else if ((held & 0x200002) && conversationRoomCursorGet() > 0) {
        conversationRoomCursorStore(conversationRoomCursorGet() - 1);
        go2();
        soundSfxStart(lbl_8037359C + 0xB2, 0.0f);
    }
}

}
