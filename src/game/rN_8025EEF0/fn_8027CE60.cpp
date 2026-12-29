#include "game/names.h"
/* Conversation room setup (normal and FE8 data) */
#include "game/rN_8025EEF0/prim2d.h"
#if TARGET_PC
#include "fe10/extras_tables.h"
#endif

struct C4 { u8 r, g, b, a; };
#if TARGET_PC
struct RoomA { u8 pad[0x40]; s16 m40, m42, m44, m46; f32 m48, m4C, m50; s16 m54; u8 pad56[2]; FE10_P32(void) m58; };
#else
struct RoomA { u8 pad[0x40]; s16 m40, m42, m44, m46; f32 m48, m4C, m50; s16 m54; u8 pad56[2]; void* m58; };
#endif
struct RoomB { s16 m[8]; };
struct RoomC { f32 m[8]; };
#if TARGET_PC
struct Bar { u8 pad[0x28]; FE10_P32(void) vt; };
#else
struct Bar { u8 pad[0x28]; void* vt; };
#endif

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
int entryPickerGetWord0C(void* p);
void entryPickerGetWord20(void* p);
void entryPickerGetWord24(void* p);
void entryPickerGetWord28(void* p);
int conversationRoomFlagTest(int id);
int conversationSpeakerCount(void* p);
f32 conversationRoomScrollGet(void);
int conversationRoomCursorGet(void);

void conversationRoomLoadData(void) {
    char buf[0x60];
/*P*/
    int off;
    void* rr;
    int i;
    int* f;
    f32 c;
    f32 n;
/*E*/
    memset(lbl_804CC06C, 0, 0x1F0);
    *(s16*)(lbl_804CC06C + 0x1E8) = 0xFF;
    conversationRoomDataGet()->m48 = 304.0f;
    conversationRoomDataGet()->m4C = 244.0f;
    conversationRoomDataGet()->m50 = 1.0f;
    conversationRoomDataGet()->m54 = 5;
    conversationRoomCursorSlideStart(-100, -100, 0);
#if TARGET_PC
    *(u32*)(lbl_804CC06C + 8) = fe10_c32((const void*)(saveSystemBlockAddress()));
#else
    *(u8**)(lbl_804CC06C + 8) = saveSystemBlockAddress();
#endif
#if TARGET_PC
    *(u32*)(lbl_804CC06C + 4) = fe10_c32((const void*)(residentFileLoadLinked(lbl_8037359C + 0xEC)));
#else
    *(void**)(lbl_804CC06C + 4) = residentFileLoadLinked(lbl_8037359C + 0xEC);
#endif
    {
#if TARGET_PC
        int* fp = ((int*)fe10_p32(*(u32*)(lbl_804CC06C + 4)));
        if (!fe10_table_is_native(fp)) {   /* u32 n, names[n], u32 m, names[m] */
            u32* w = (u32*)fp;
            for (int part = 0; part < 2; part++) {
                fe10_native32(w);
                u32 cnt = *w++;
                for (; cnt != 0; cnt--) fe10_native32(w++);
            }
        }
#else
        int* fp = *(int**)(lbl_804CC06C + 4);
#endif
        int j;
        *(int*)(lbl_804CC06C + 0x14) = *fp++;
#if TARGET_PC
        *(u32*)(lbl_804CC06C + 0x18) = fe10_c32((const void*)(fp));
#else
        *(int**)(lbl_804CC06C + 0x18) = fp;
#endif
        for (j = 0; j < *(int*)(lbl_804CC06C + 0x14); j++, fp++) {
        }
        *(int*)(lbl_804CC06C + 0x1C) = *fp;
#if TARGET_PC
        *(u32*)(lbl_804CC06C + 0x20) = fe10_c32((const void*)(fp + 1));
#else
        *(int**)(lbl_804CC06C + 0x20) = fp + 1;
#endif
    }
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
    tplLoadAndBind(lbl_804CC06C + 0x164, buf);
    f = (int*)residentSymbolFind(lbl_8037359C + 0x12F);
#if TARGET_PC
    /* the base conversations read the same table big-endian: the room gets a copy */
    static Fe10TableCopy conv;
    *(int*)(lbl_804CC06C + 0xC) = (int)fe10_ld32(f);
    *(u32*)(lbl_804CC06C + 0x10) = fe10_c32(fe10_table_copy(conv, f + 1, fe10_ld32(f), 0x30 / 4));
#else
    *(int*)(lbl_804CC06C + 0xC) = *f;
    *(int**)(lbl_804CC06C + 0x10) = f + 1;
#endif
    conversationRoomWindowSetup();
    *(s16*)(conversationRoomCursorRecord() + 0xC) = 1;
    conversationRoomCursorSet(0, 0, 0);
    i = 0;
    off = 0;
    c = 0.0f;
    n = *(int*)(lbl_804CC06C + 0xC);
    for (; i < *(int*)(lbl_804CC06C + 0xC); off += 0x30, i++) {
#if TARGET_PC
        if (conversationRoomFlagTest(entryPickerGetWord0C(((u8*)fe10_p32(*(u32*)(lbl_804CC06C + 0x10))) + off)) != 0) c += 1.0f;
#else
        if (conversationRoomFlagTest(entryPickerGetWord0C(*(u8**)(lbl_804CC06C + 0x10) + off)) != 0) c += 1.0f;
#endif
    }
    *(int*)(lbl_804CC06C + 0x1EC) = (int)(100.0f * (c / n));
}

}
