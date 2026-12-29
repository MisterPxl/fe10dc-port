#include "game/names.h"
/* conversationRoomFe8LoadData: exact (round m27a). The RoomB/RoomC stores and the 802732FC call are written as expressions
 * (sibling conversationRoomFe8Input's cntm1/go2 spellings) instead of named locals; i = 0 before off = 0. */
/* Conversation room setup (normal and FE8 data) */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };
struct RoomA { u8 pad[0x40]; s16 m40, m42, m44, m46; f32 m48, m4C, m50; s16 m54; u8 pad56[2]; void* m58; };
struct RoomB { s16 m[8]; };
struct RoomC { f32 m[8]; };
struct Bar { u8 pad[0x28]; void* vt; };

extern "C" {

extern u8* lbl_804CC06C;
extern u8* lbl_804CC074;
extern char lbl_8037359C[];
void* memset(void* p, int v, u32 n);
RoomA* conversationRoomDataGet(void);
u8* conversationRoomCursorRecord(void);
f32* conversationRoomScrollRecord(void);
void conversationRoomCursorSlideStart(int a, int b, int c);
void* conversationRoomAlloc(int n);
void* conversationRoomScrollbarCtor(void* p);
void scrollbarArrowsReplace(void* p, int a);
C4* textColourGet(int i);
void scrollbarSetColour(void* p, C4* c);
void pathBuildLanguage(const char* a, const char* b, char* c);
void tplLoadAndBind(void* a, char* b);
void* residentSymbolFind(const char* s);
void conversationRoomWindowSetup(void);
void conversationRoomCursorSet(int a, int b, int c);
void entryPickerGetWord0C(void* p);
int entryPickerGetWord20(void* p);
int entryPickerGetWord24(void* p);
int entryPickerGetWord28(void* p);
int conversationRoomFlagTest(int id);
int conversationSpeakerCount(void* p);
f32 conversationRoomScrollGet(void);
int conversationRoomCursorGet(void);

static inline int cntm1(void) { return conversationSpeakerCount(*(u8**)(lbl_804CC074 + 8) + *(s16*)(conversationRoomCursorRecord() + 8) * 0x2C) - 1; }

void conversationRoomFe8LoadData(void) {
    char buf[0x60];
    int off;
    int* f;
    void* rr;
    int i;
    s16 v1;
    s16 v2;
    u8* e;
    f32 c;
    f32 n;
    memset(lbl_804CC074, 0, 0xF4);
    *(s16*)(lbl_804CC074 + 0xEC) = 0xFF;
    conversationRoomDataGet()->m48 = 304.0f;
    conversationRoomDataGet()->m4C = 244.0f;
    conversationRoomDataGet()->m50 = 1.0f;
    conversationRoomCursorSlideStart(-100, -100, 0);
    *(u8**)lbl_804CC074 = saveSystemBlockAddress();
    {
        rr = conversationRoomAlloc(0x2C);
        if (rr != 0) rr = conversationRoomScrollbarCtor(rr);
        conversationRoomDataGet()->m58 = rr;
    }
    scrollbarArrowsReplace(conversationRoomDataGet()->m58, 1);
    {
        C4 cc = *textColourGet(4);
        scrollbarSetColour(conversationRoomDataGet()->m58, &cc);
    }
    pathBuildLanguage(lbl_8037359C + 0x101, lbl_8037359C + 0x12A, buf);
    tplLoadAndBind(lbl_804CC074 + 0x68, buf);
    residentFileLoadLinked(lbl_8037359C + 0x13E);
    {
        f = (int*)residentSymbolFind(lbl_8037359C + 0x150);
        *(int*)(lbl_804CC074 + 4) = *f;
        *(int**)(lbl_804CC074 + 8) = f + 1;
    }
    conversationRoomDataGet()->m44 = 0x1B0;
    conversationRoomDataGet()->m46 = 0xF8;
    { v1 = conversationRoomDataGet()->m44; conversationRoomDataGet()->m40 = -v1 / 2; }
    { v2 = conversationRoomDataGet()->m46; conversationRoomDataGet()->m42 = -v2 / 2; }
    conversationRoomDataGet()->m54 = 0;
    *(s16*)(conversationRoomCursorRecord() + 0xC) = 5;
    *(s16*)(conversationRoomCursorRecord() + *(s16*)(conversationRoomCursorRecord() + 0xC) * 2) = cntm1();
    *(f32*)((u8*)conversationRoomScrollRecord() + *(s16*)(conversationRoomCursorRecord() + 0xC) * 4) = 0.0f;
    conversationRoomCursorSet(conversationRoomCursorGet(), (int)conversationRoomScrollGet(), 0);
    c = 0.0f;
    n = 3.0f * (f32)*(int*)(lbl_804CC074 + 4);
    i = 0;
    off = 0;
    for (; i < *(int*)(lbl_804CC074 + 4); off += 0x2C, i++) {
        e = *(u8**)(lbl_804CC074 + 8) + off;
        if (conversationRoomFlagTest(entryPickerGetWord20(e)) != 0) c += 1.0f;
        if (conversationRoomFlagTest(entryPickerGetWord24(e)) != 0) c += 1.0f;
        if (conversationRoomFlagTest(entryPickerGetWord28(e)) != 0) c += 1.0f;
    }
    *(int*)(lbl_804CC074 + 0xF0) = (int)(100.0f * (c / n));
}

}
