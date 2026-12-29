#include "game/names.h"
/* Conversation room: cursor position */
#include "game/rN_8025EEF0/room.h"

#pragma use_lmw_stmw on

extern "C" {

#if TARGET_PC
struct RoomEntry { FE10_P32(const char) name; u8 pad4[8]; FE10_P32(const char) tag; u8 pad10[0x20]; };
#else
struct RoomEntry { const char* name; u8 pad4[8]; const char* tag; u8 pad10[0x20]; };
#endif
#if TARGET_PC
struct RoomList { u8 pad0[0xC]; int n; FE10_P32(RoomEntry) tbl; };
#else
struct RoomList { u8 pad0[0xC]; int n; RoomEntry* tbl; };
#endif
#if TARGET_PC
struct RoomArg { FE10_P32(const char) name; u8 pad4[4]; int m8; FE10_P32(const char) tag; };
#else
struct RoomArg { const char* name; u8 pad4[4]; int m8; const char* tag; };
#endif
void* chapterRecordByName(const char* s);
void armiesInit(void* u);
void mapHeapSetupForConversation(void* u);
void chapterStartInitForGameData(void);
void mapVisualizeHoldDrop(void);
void conversationNodeSpawn(int i, void* p);

void conversationRoomSceneStart(RoomArg* a) {
    int off;
    int n;
    RoomList* l;
    int i;
    int c;
    void* u;
    u = chapterRecordByName(a->name);
    armiesInit(u);
    mapHeapSetupForConversation(u);
    chapterStartInitForGameData();
    if (a->m8 == 0) {
        mapVisualizeHoldDrop();
    }
    l = (RoomList*)lbl_804CC06C;
    c = 0;
    n = l->n;
    for (i = 0, off = 0; i < n; off += 0x30, i++) {
        RoomEntry* e = (RoomEntry*)((u8*)l->tbl + off);
        if (fn_80291188(a->name, e->name) == 0) {
            if (fn_80291188(a->tag, e->tag) == 0) {
                break;
            }
            c++;
        }
    }
    conversationNodeSpawn(c, lbl_804CC068);
}

void conversationRoomCursorSlideStart(int x, int y, int z) {
    Room* r;
    r = roomData();
    r->m38 = roomData()->m32;
    r = roomData();
    r->m3A = roomData()->m34;
    roomData()->m3C = x;
    roomData()->m3E = y;
    roomData()->m36 = z;
    if (z == 0) {
        roomData()->m32 = x;
        roomData()->m34 = y;
    }
}

}
