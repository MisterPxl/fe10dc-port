#include "game/names.h"
/* Base-conversation menus and small destructor helpers. */
#include "game/rN_8025EEF0/types.h"

#pragma use_lmw_stmw on

extern "C" {

void* spriteCreateActive(void* cls, void* parent);
void* heapAllocActive(int size, const char* name, int a);
void gameHeapFree(void* p);
void fn_80079210(void* p);
void scrollbarDtor(void* p, int a);
#if TARGET_PC
FE10_PROTO void fn_803080DC(int x, int y, int w, int h);
#else
int fn_803080DC(int x, int y, int w, int h);
#endif
void soundBgmStopInSlot(int a, f32 v);
void soundBgmStartInSlot(int a, const char* s, f32 v);
void* residentDataFindByName(const char* s);
#if TARGET_PC
FE10_PROTO p32ret unitFindByPersonName(p32arg);
FE10_PROTO p32ret personRecordByName(p32arg);
#else
int unitFindByPersonName(int a);
int personRecordByName(int a);
#endif
void epilogueNodeSpawn(void* a, void* b);
int epilogueNodeExists(void* a);
void* residentFileLoadLinked(const char* s);
u8* saveSystemBlockAddress(void);
void tplLoadAndBind(void* p, const char* s);
int fileTableIsReady(const char* s);
void filePreloadByName(const char* s, int a);
void nodeUnblock(void* p);
#if TARGET_PC
FE10_PROTO void* soundEnvSlotGet(ptr32<const void>);
#else
void* soundEnvSlotGet(void* p);
#endif
void eventStartFromResident(void* a, void* b);

extern u8 lbl_80392520[];
extern char lbl_8037340C[];
extern u8* lbl_804CC040;
extern u8* lbl_804CC044;
extern char lbl_8039280C[];
extern char lbl_803927E8[];
extern char lbl_803927D4[];
extern char lbl_803927C0[];
extern char lbl_803927AC[];
extern char lbl_80392798[];
extern char lbl_80392784[];
extern char lbl_80392774[];
extern const char* lbl_80392590[];
extern u8 lbl_80392648[];
extern u8 lbl_8039282C[];
extern u8 lbl_8039281C[];

void soundRoomSpawn(void* parent) {
    lbl_804CC040 = (u8*)spriteCreateActive(lbl_80392520, parent);
#if TARGET_PC
    *(u32*)(lbl_804CC040 + 0x30) = fe10_c32((const void*)(heapAllocActive(0x170, lbl_8037340C + 0xC1, 0)));
#else
    *(void**)(lbl_804CC040 + 0x30) = heapAllocActive(0x170, lbl_8037340C + 0xC1, 0);
#endif
#if TARGET_PC
    lbl_804CC044 = ((u8*)fe10_p32(*(u32*)(lbl_804CC040 + 0x30)));
#else
    lbl_804CC044 = *(u8**)(lbl_804CC040 + 0x30);
#endif
}

void* soundRoomScrollbarDeletingDtor(void* p, int del) {
    if (p != 0) {
        scrollbarDtor(p, 0);
        if (del > 0) {
            gameHeapFree(p);
        }
    }
    return p;
}

int soundRoomReturnZeroA(void) { return 0; }
int soundRoomReturnOne(void) { return 1; }
int soundRoomReturnZeroB(void) { return 0; }

void epilogueBgmStop(void*, int v) {
    soundBgmStopInSlot(1, v);
}

void tutEventRunAfterEpilogue(void* parent) { eventStartFromResident(lbl_8039282C, parent); }

void epilogueActiveSideToggle(u8* p) { *(int*)(p + 0x40) ^= 1; }

#if TARGET_PC   /* EPILOGUE_DATA is game file data: big-endian words */
struct Ent2C { be32 id; u8 pad[0x24]; u8 last; u8 pad29[3]; };
#else
struct Ent2C { int id; u8 pad[0x24]; u8 last; u8 pad29[3]; };
#endif

struct EntTbl { u32 n; Ent2C e[1]; };
BOOL epilogueEntryAvailable(u8* p) {
    Ent2C* e;
    u32* tbl;
    int a;
    int b;
    u32 i;

    tbl = (u32*)residentDataFindByName(lbl_8039280C);
    i = *(u32*)(p + 0x3C);
    a = 0;
    b = 0;
    e = &((EntTbl*)tbl)->e[i];
#if TARGET_PC
    for (; i < fe10_ld32_fd(tbl); e++, i++) {
#else
    for (; i < *tbl; e++, i++) {
#endif
        a = unitFindByPersonName(e->id);
        if (a != 0) {
            break;
        }
        if (e->last != 0) {
            b = personRecordByName(e->id);
            break;
        }
    }
    BOOL r = 0;
    if (a != 0 || b != 0) {
        r = 1;
    }
    return r;
}

#if TARGET_PC
struct UnitBox { u8 pad[0xEC]; FE10_P32(void) mEC; u8 padF0[8]; FE10_P32(UnitBox) mF8; FE10_P32(void) mFC; };
#else
struct UnitBox { u8 pad[0xEC]; void* mEC; u8 padF0[8]; UnitBox* mF8; void* mFC; };
#endif

void epilogueCharEventStart(u8* p) {
#if TARGET_PC
    UnitBox* u = ((UnitBox*)fe10_p32(*(u32*)(p + *(int*)(p + 0x40) * 4 + 0x60)));
#else
    UnitBox* u = *(UnitBox**)(p + *(int*)(p + 0x40) * 4 + 0x60);
#endif
    void* a;
    if (u == 0) {
        return;
    }
    if (u->mF8 != 0) {
        a = u->mF8->mEC;
    } else {
        a = u->mFC;
    }
    if (a == 0) {
        return;
    }
    epilogueNodeSpawn(a, p);
}

int epilogueCharEventExists(u8* p) {
#if TARGET_PC
    UnitBox* u = ((UnitBox*)fe10_p32(*(u32*)(p + *(int*)(p + 0x40) * 4 + 0x60)));
#else
    UnitBox* u = *(UnitBox**)(p + *(int*)(p + 0x40) * 4 + 0x60);
#endif
    void* a;
    if (u == 0) {
        return 0;
    }
    if (u->mF8 != 0) {
        a = u->mF8->mEC;
    } else {
        a = u->mFC;
    }
    if (a == 0) {
        return 0;
    }
    return epilogueNodeExists(a);
}

void* epiloguePortraitDtor(void* p, int del) {
    if (p != 0) {
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void* epilogueMessageBlockDtor(u8* p, int del) {
    if (p != 0) {
#if TARGET_PC
        if (fe10_ld32(p + 0x14) >> 31) {
#else
        if (p + 0x14 != 0 && *(u32*)(p + 0x14) >> 31) {
#endif
#if TARGET_PC
            fn_80079210(((void*)fe10_p32(*(u32*)(p + 0x1C))));
#else
            fn_80079210(*(void**)(p + 0x1C));
#endif
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void tutEventRunBeforeEpilogue(void* parent) { eventStartFromResident(lbl_8039281C, parent); }

void epilogueFilesLoad(u8* p) {
#if TARGET_PC
    *(u32*)(p + 0x30) = fe10_c32((const void*)(residentFileLoadLinked(lbl_803927E8)));
#else
    *(void**)(p + 0x30) = residentFileLoadLinked(lbl_803927E8);
#endif
#if TARGET_PC
    *(u32*)(p + 0x34) = fe10_c32((const void*)(residentFileLoadLinked(lbl_80392590[(s8)saveSystemBlockAddress()[0x1BC8]])));
#else
    *(void**)(p + 0x34) = residentFileLoadLinked(lbl_80392590[(s8)saveSystemBlockAddress()[0x1BC8]]);
#endif
    tplLoadAndBind(p + 0x38, lbl_803927D4);
}

void epilogueFilesReadyWait(void* p) {
    if (fileTableIsReady(lbl_803927C0) != 0) {
        if (fileTableIsReady(lbl_80392590[(s8)saveSystemBlockAddress()[0x1BC8]]) != 0) {
            if (fileTableIsReady(lbl_803927AC) != 0) {
                nodeUnblock(p);
            }
        }
    }
}

void epilogueFilesPreload(void) {
    filePreloadByName(lbl_80392798, 0);
    filePreloadByName(lbl_80392590[(s8)saveSystemBlockAddress()[0x1BC8]], 0);
    filePreloadByName(lbl_80392784, 0);
}

void epiloguePlayBgm(void*, int v) {
    soundBgmStartInSlot(1, lbl_80392774, v);
}

void* epilogueFrameDtor(void* p, int del) {
    if (p != 0) {
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

struct ConvRoom {
    u8 pad[0x30];
    int m30, m34, m38, m3C, m40, m44, m48, m4C, m50, m54, m58, m5C, m60, m64, m68, m6C;
};

void procEpilogueSpawn(void* parent) {
    ConvRoom* r = (ConvRoom*)spriteCreateActive(lbl_80392648, parent);
    if (r != 0) {
        r->m30 = 0;
        r->m34 = 0;
        r->m38 = 0;
        r->m3C = 0;
        r->m40 = 0;
        r->m44 = 0;
        r->m48 = 0;
        r->m50 = 0;
        r->m58 = 0;
        r->m60 = 0;
        r->m68 = 0;
        r->m4C = 0;
        r->m54 = 0;
        r->m5C = 0;
        r->m64 = 0;
        r->m6C = 0;
    }
}


/* Conversation-room menu lookups. Two different procs own the same data. */
#if TARGET_PC
FE10_PROTO struct Proc * nodeTableFindByName(const char* s);
FE10_PROTO int conversationFlagTest(p32arg, p32arg);
#else
int nodeTableFindByName(const char* s);
int conversationFlagTest(int a, int b);
#endif
extern char lbl_8037359C[];
extern u8* lbl_804CC06C;
extern u8* lbl_804CC074;

static inline BOOL isProc(const char* s) { return nodeTableFindByName(s) != 0; }

static inline u8* roomData(void) {
    if (isProc(lbl_8037359C)) {
        return lbl_804CC06C + 0x108;
    }
    if (isProc(lbl_8037359C + 0x13)) {
        return lbl_804CC074 + 0xC;
    }
    return 0;
}

u8* conversationRoomDataGet(void) { return roomData(); }
u8* conversationRoomCursorRecord(void) { return roomData() + 0x24; }
u8* conversationRoomScrollRecord(void) { return roomData() + 4; }
int conversationRoomCursorGet(void) {
    s16* t = (s16*)(roomData() + 0x24);
    return t[*(s16*)(roomData() + 0x30)];
}
int conversationRoomFlagTest(int a) {
    if (isProc(lbl_8037359C)) {
        return conversationFlagTest(*(int*)(lbl_804CC06C + 8), a);
    }
    if (isProc(lbl_8037359C + 0x13)) {
        return conversationFlagTest(*(int*)lbl_804CC074, a);
    }
    return 0;
}

void conversationRoomCursorStore(int v) {
    s16* t = (s16*)(roomData() + 0x24);
    t[*(s16*)(roomData() + 0x30)] = v;
}
f32 conversationRoomScrollGet(void) {
    f32* t = (f32*)(roomData() + 4);
    return t[*(s16*)(roomData() + 0x30)];
}

}
