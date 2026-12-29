#include "game/names.h"
/* Conversation room, and assorted small procs in the back half of the region. */
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

extern char lbl_8037359C[];
extern u8* lbl_804CC06C;
extern u8* lbl_804CC074;
extern u8* lbl_804CC068;
extern u8 lbl_80392840[];

class V14 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(int del);
};
#if TARGET_PC
struct Rooms { u8 pad[0x28]; FE10_P32(V14) obj; };
#else
struct Rooms { u8 pad[0x28]; V14* obj; };
#endif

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

struct Pad28 { u8 pad[0x28]; };
#if TARGET_PC
class DtorObj : public Pad28 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void dtor(int del) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, del); }
};
#else
class DtorObj : public Pad28 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void dtor(int del);
};
#endif

void procConversationRoomDtor(void) {
#if TARGET_PC
    DtorObj* o = ((DtorObj*)fe10_p32(*(u32*)(roomData() + 0x58)));
#else
    DtorObj* o = *(DtorObj**)(roomData() + 0x58);
#endif
    if (o != 0) {
        o->dtor(1);
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(lbl_804CC06C + 4))) != 0)
#else
    if (*(void**)(lbl_804CC06C + 4) != 0)
#endif
    {
#if TARGET_PC
        residentFileReleaseRef(((void*)fe10_p32(*(u32*)(lbl_804CC06C + 4))));
#else
        residentFileReleaseRef(*(void**)(lbl_804CC06C + 4));
#endif
#if TARGET_PC
        *(u32*)(lbl_804CC06C + 4) = fe10_c32((const void*)(0));
#else
        *(void**)(lbl_804CC06C + 4) = 0;
#endif
    }
    tplRelease(lbl_804CC06C + 0x164);
#if TARGET_PC
    gameHeapFree(((void*)fe10_p32(*(u32*)(lbl_804CC068 + 0x30))));
#else
    gameHeapFree(*(void**)(lbl_804CC068 + 0x30));
#endif
#if TARGET_PC
    *(u32*)(lbl_804CC068 + 0x30) = fe10_c32((const void*)(0));
#else
    *(void**)(lbl_804CC068 + 0x30) = 0;
#endif
}

void conversationRoomSpawn(void* parent) {
    lbl_804CC068 = (u8*)spriteCreateActive(lbl_80392840, parent);
#if TARGET_PC
    *(u32*)(lbl_804CC068 + 0x30) = fe10_c32((const void*)(heapAllocActive(0x1F0, lbl_8037359C + 0x16B, 0)));
#else
    *(void**)(lbl_804CC068 + 0x30) = heapAllocActive(0x1F0, lbl_8037359C + 0x16B, 0);
#endif
#if TARGET_PC
    lbl_804CC06C = ((u8*)fe10_p32(*(u32*)(lbl_804CC068 + 0x30)));
#else
    lbl_804CC06C = *(u8**)(lbl_804CC068 + 0x30);
#endif
}

BOOL conversationRoomProcExists(void) { return nodeTableFindByName(lbl_8037359C) != 0; }

int entryPickerGetWord0C(u8* p) { return *(int*)(p + 0xC); }
int entryPickerGetWord20(u8* p) { return *(int*)(p + 0x20); }
int entryPickerGetWord28(u8* p) { return *(int*)(p + 0x28); }
int entryPickerGetWord0CAlt(u8* p) { return *(int*)(p + 0xC); }
int entryPickerGetWord08(u8* p) { return *(int*)(p + 8); }
int entryPickerGetWord14(u8* p) { return *(int*)(p + 0x14); }
int entryPickerGetWord24(u8* p) { return *(int*)(p + 0x24); }
int entryPickerGetWord10(u8* p) { return *(int*)(p + 0x10); }
int entryPickerGetWord1C(u8* p) { return *(int*)(p + 0x1C); }
int entryPickerGetWord18(u8* p) { return *(int*)(p + 0x18); }

f64 fn_80295CF0(f64 v);
f64 mathSqrtOfS32(int v) { return fn_80295CF0(v); }

extern char lbl_804CAB10[8];
void* conversationRoomAlloc(int size) { return heapAllocActive(size, lbl_804CAB10, 0); }

void scrollbarCtor(void* p);
extern u8 lbl_80392578[];
void* conversationRoomScrollbarCtor(u8* p) {
    scrollbarCtor(p);
#if TARGET_PC
    *(u32*)(p + 0x28) = fe10_c32((const void*)(lbl_80392578));
#else
    *(void**)(p + 0x28) = lbl_80392578;
#endif
    return p;
}

void fxEntityDestroy(void* p);
void fxDataUnload(void);
void procBUnitInfoDtor(void* p) {
    fxEntityDestroy(p);
    fxDataUnload();
}

extern u8 lbl_80392958[];
struct FadeBar {
    u8 pad[0x78];
    int m78;
    u8 pad7C[0x9C - 0x7C];
    int m9C;
    int mA0;
    s16 mA4, mA6, mA8, mAA, mAC;
    u8 mAE, mAF;
};

void procBUnitInfoSpawn(int a, void* parent) {
    FadeBar* f = (FadeBar*)procCreate(lbl_80392958, parent);
    f->m9C = a;
    f->m78 = 0;
    f->mA4 = 0x140;
    f->mA6 = 0x50;
    f->mA8 = 0xC3;
    f->mAA = 0x10B;
    f->mAC = 0x1F4;
    f->mAE = 0xFF;
    f->mAF = 0;
    f->mA0 = 0;
}

void bUnitInfoDepthSet(int v) {
    FadeBar* f = (FadeBar*)procFindByScript(lbl_80392958);
    if (f != 0) {
        f->mAC = v;
    }
}

void bUnitInfoAlphaSet(int v) {
    FadeBar* f = (FadeBar*)procFindByScript(lbl_80392958);
    if (f != 0) {
        f->mAE = v;
    }
}

void bUnitInfoDestroy(void) { nodeTableDestroyByScript(lbl_80392958); }

void freeCameraOffsetSet(u8* p, f32 a, f32 b, f32 c) {
    *(f32*)(p + 0x4C) = a;
    *(f32*)(p + 0x50) = b;
    *(f32*)(p + 0x54) = c;
}

void procGViewCameraDtor(void) {}

void recordRoomScissorMain(void) { fn_803080DC(0, 0x18, 0x260, 0x190); }
void recordRoomScissorMainAlt(void) { fn_803080DC(0, 0x18, 0x260, 0x190); }
void recordRoomScissorTop(void) { fn_803080DC(0, 0, 0x260, 0x68); }
void recordRoomScissorBottom(void) { fn_803080DC(0, 0x190, 0x260, 0x30); }

extern const char* lbl_803929B0[][2];
void warRecordSheetPreload(void) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    filePreloadByName(lbl_803929B0[lang][widescreenFlagGet()], 0);
}
void warRecordSheetWait(void* p) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady(lbl_803929B0[lang][widescreenFlagGet()]) != 0) {
        nodeUnblock(p);
    }
}

extern u8* lbl_804CC0A8;
extern u8* lbl_804CC0AC;
extern u8 lbl_80392A68[];
extern u8 lbl_803CAB38[];
extern char lbl_803738BC[];

void deadCountShowNow(void) {
    *(s16*)(lbl_804CC0A8 + 4) = 0x22C;
    *(s16*)(lbl_804CC0A8 + 6) = 0x3F;
    *(s16*)(lbl_804CC0A8 + 0x18) = 0xFF;
    *(s16*)(lbl_804CC0A8 + 0x12) = 8;
    nodeUnblock(lbl_804CC0AC);
}

void deadCountHideNow(void) {
    *(s16*)(lbl_804CC0A8 + 4) = 0x22C;
    *(s16*)(lbl_804CC0A8 + 6) = 0x3F;
    *(s16*)(lbl_804CC0A8 + 0x18) = 0;
    *(s16*)(lbl_804CC0A8 + 0x12) = 0;
    nodeUnblock(lbl_804CC0AC);
}

void procDeadCountDtor(void) {
    u8* p = lbl_804CC0A8 + 0x20;
    if (*(int*)p != 0) {
        tplRelease(p);
    }
#if TARGET_PC
    gameHeapFree(((void*)fe10_p32(*(u32*)(lbl_804CC0AC + 0x30))));
#else
    gameHeapFree(*(void**)(lbl_804CC0AC + 0x30));
#endif
#if TARGET_PC
    *(u32*)(lbl_804CC0AC + 0x30) = fe10_c32((const void*)(0));
#else
    *(void**)(lbl_804CC0AC + 0x30) = 0;
#endif
    lbl_804CC0AC = 0;
    lbl_804CC0A8 = 0;
}

void deadCountDestroy(void) { nodeTableDestroyByScript(lbl_80392A68); }


void deadCountFadeIn(void) {
    if (procFindByScript(lbl_80392A68) != 0) {
        procScriptGotoState(lbl_804CC0AC, 2);
    }
}
void deadCountFadeOut(void) {
    if (procFindByScript(lbl_80392A68) != 0) {
        procScriptGotoState(lbl_804CC0AC, 3);
    }
}
void deadCountHide(void) {
    if (procFindByScript(lbl_80392A68) != 0) {
        procScriptGotoState(lbl_804CC0AC, 5);
    }
}

void clearRecordScissorListArea(void) { fn_803080DC(0x38, 0x6A, 0x1F0, 0x11B); }

extern u8 lbl_80392B18[];
struct Fx282 {
    u8 pad[0x3C];
    f32 a, b, c;
    s16 m48, m4A;
    u8 m4C, m4D, m4E;
    u8 pad4F[0x54 - 0x4F];
    int m54, m58, m5C;
};
void clearRecordSpawn(void* parent) {
    Fx282* f = (Fx282*)spriteCreateActive(lbl_80392B18, parent);
    if (f != 0) {
        f->a = 0.0f;
        f->b = 0.0f;
        f->c = 0.0f;
        f->m48 = 0;
        f->m4A = 4;
        f->m4C = 0;
        f->m4D = 0;
        f->m4E = 0;
        f->m54 = 0;
        f->m58 = 0;
        f->m5C = 0;
    }
}

extern u8 lbl_80430920[];
void procSysMessWinDtor(void) {
    *(s16*)(lbl_80430920 + 0x14) = 0x12C;
    *(s16*)lbl_80430920 = 0;
}

void sysMessWinPanelStep(void* p);
void sysMessWinPanelDraw(void* p);
void procSysMessWinDraw(void) {
    sysMessWinPanelStep(lbl_80430920);
    sysMessWinPanelDraw(lbl_80430920);
}

extern u8 lbl_80392C18[];
static inline BOOL procAlive(void) { return procFindByScript(lbl_80392C18) != 0; }
void sysMessWinDestroy(void) {
    if (procAlive()) {
        nodeTableDestroyByScript(lbl_80392C18);
    }
}

extern const char* lbl_80392C58[][2];
void unitRankingSheetPreload(void) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    filePreloadByName(lbl_80392C58[lang][widescreenFlagGet()], 0);
}

void unitRankingScissorListArea(void) { fn_803080DC(0, 0x50, 0x260, 0x154); }
#if TARGET_PC
FE10_PROTO void screenRectDrawCornerAlpha(int a, int b, int c, int d, p32arg);
#else
void screenRectDrawCornerAlpha(int a, int b, int c, int d, int e);
#endif
void recordRoomCornerAlphaFill(void) { screenRectDrawCornerAlpha(0, 0, 0x260, 0x1C0, 0); }

void recordRoomUnitScissorSet(void) {
    int x = widescreenFlagGet() != 0 ? 0x84 : 0x74;
    fn_803080DC(x, 0x52, widescreenFlagGet() != 0 ? 0x78 : 0x9E, 0x96);
}

void fn_80312318(void* p);
void fn_80307E48(void* p, int a);
void gfxSetCurrentMatrixCached(int a);
void screenRectDepthFill(int a, int b, int c, int d, f32 v);
void screenDepthResetFull(void) {
    u8 m[0x38];
    fn_80312318(m);
    fn_80307E48(m, 0);
    gfxSetCurrentMatrixCached(0);
    screenRectDepthFill(0, 0, 0x260, 0x1C0, 950.0f);
}

extern u8 lbl_80392D50[];
extern const char* lbl_80392DC8[][2];
void procStaffRollSheetPreload(void) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    filePreloadByName(lbl_80392DC8[lang][widescreenFlagGet()], 0);
}

extern u8 lbl_80392F10[];
#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CC0F0;
#else
extern int lbl_804CC0F0;
#endif
void procHomeButtonMenuShotSpawn(void) {
    u8* p = (u8*)procCreate(lbl_80392F10, (void*)7);
    *(int*)(p + 0x54) = lbl_804CC0F0;
}

void fn_803047B0(int a, int b, int c, int d);
void fn_80304814(int a, int b, int c, int d);
void fn_80305020(void* a, int b);
void fn_80303D74(void);
void fn_803061BC(void);
void procHomeButtonMenuShotStep(u8* p) {
    fn_803047B0(0, 0, 0x260, 0x1C0);
    fn_80304814(0x260, 0x1C0, 4, 0);
#if TARGET_PC
    fn_80305020(((void*)fe10_p32(*(u32*)(p + 0x54))), 0);
#else
    fn_80305020(*(void**)(p + 0x54), 0);
#endif
    fn_80303D74();
    fn_803061BC();
}

extern int lbl_804CAB78;
extern int lbl_804CC100;
extern u8 lbl_804CC104;
void procHomeButtonMenuBanStep(void) {
    lbl_804CAB78 = 0;
    lbl_804CC100 = 0;
    lbl_804CC104 = 0;
}
void procHomeButtonMenuBanDtor(void) {
    lbl_804CAB78 = -1;
    lbl_804CC100 = 0;
    lbl_804CC104 = 0;
}

extern u8 lbl_80392F30[];
void homeButtonMenuBanOpen(void) { procCreate(lbl_80392F30, (void*)7); }
void homeButtonMenuBlock(void) { lbl_804CB700 |= 0x800000; }
void homeButtonMenuUnblock(void) { lbl_804CB700 &= ~0x800000; }


extern u8* lbl_804CC070;
void fileEntryReleaseInternal(const char* s);
static inline u8* roomData2(void) {
    const char* s = lbl_8037359C;
    fileEntryReleaseInternal(s + 0x13E);
    if (isProc(s)) {
        return lbl_804CC06C + 0x108;
    }
    if (isProc(s + 0x13)) {
        return lbl_804CC074 + 0xC;
    }
    return 0;
}

void procConversationRoomFe8Dtor(void) {
#if TARGET_PC
    DtorObj* o = ((DtorObj*)fe10_p32(*(u32*)(roomData2() + 0x58)));
#else
    DtorObj* o = *(DtorObj**)(roomData2() + 0x58);
#endif
    if (o != 0) {
        o->dtor(1);
    }
    tplRelease(lbl_804CC074 + 0x68);
#if TARGET_PC
    gameHeapFree(((void*)fe10_p32(*(u32*)(lbl_804CC070 + 0x30))));
#else
    gameHeapFree(*(void**)(lbl_804CC070 + 0x30));
#endif
#if TARGET_PC
    *(u32*)(lbl_804CC070 + 0x30) = fe10_c32((const void*)(0));
#else
    *(void**)(lbl_804CC070 + 0x30) = 0;
#endif
}

extern u8 lbl_803928F8[];
void conversationRoomFe8Spawn(void* parent) {
    lbl_804CC070 = (u8*)spriteCreateActive(lbl_803928F8, parent);
#if TARGET_PC
    *(u32*)(lbl_804CC070 + 0x30) = fe10_c32((const void*)(heapAllocActive(0xF4, lbl_8037359C + 0x16B, 0)));
#else
    *(void**)(lbl_804CC070 + 0x30) = heapAllocActive(0xF4, lbl_8037359C + 0x16B, 0);
#endif
#if TARGET_PC
    lbl_804CC074 = ((u8*)fe10_p32(*(u32*)(lbl_804CC070 + 0x30)));
#else
    lbl_804CC074 = *(u8**)(lbl_804CC070 + 0x30);
#endif
}


void conversationRoomSceneStart(void* p);
void mapVisualizeHoldRaise(void);
void displayClose(void);
void unitAnimSystemTeardown(void);

/* conversation list: current slot's entry */
void conversationRoomSceneBegin(void) {
    *(s16*)lbl_804CC06C |= 1;
    s16* t = (s16*)(roomData() + 0x24);
    int i = t[*(s16*)(roomData() + 0x30)];
#if TARGET_PC
    conversationRoomSceneStart(((void*)fe10_p32(*(u32*)(lbl_804CC06C + i * 4 + 0x24))));
#else
    conversationRoomSceneStart(*(void**)(lbl_804CC06C + i * 4 + 0x24));
#endif
}

void conversationRoomSceneEnd(void) {
    *(s16*)lbl_804CC06C &= ~1;
    s16* t = (s16*)(roomData() + 0x24);
    int i = t[*(s16*)(roomData() + 0x30)];
#if TARGET_PC
    if (*(int*)(((u8*)fe10_p32(*(u32*)(lbl_804CC06C + i * 4 + 0x24))) + 8) == 0)
#else
    if (*(int*)(*(u8**)(lbl_804CC06C + i * 4 + 0x24) + 8) == 0)
#endif
    {
        mapVisualizeHoldRaise();
    }
    displayClose();
    unitAnimSystemTeardown();
}

void bUnitInfoRectSet(int x, int y, int w, int h) {
    FadeBar* f = (FadeBar*)procFindByScript(lbl_80392958);
    if (f != 0) {
        f->mA4 = x;
        f->mA6 = y;
        f->mA8 = w;
        f->mAA = h;
    }
}

void procGViewCameraStep(u8* p) {
    f32* f = (f32*)p;
    f[0x34 / 4] = 0.0f;
    f[0x38 / 4] = 10.0f;
    f[0x3C / 4] = 60.0f;
    f[0x40 / 4] = -3.0f;
    f[0x44 / 4] = 0.0f;
    f[0x48 / 4] = 0.0f;
    f[0x58 / 4] = 36.0f;
    f[0x5C / 4] = 1.3571428f;
    f[0x60 / 4] = 2.0f;
    f[0x64 / 4] = 2000.0f;
    p[0x30] = 1;
    f[0x4C / 4] = 0.0f;
    f[0x50 / 4] = 0.0f;
    f[0x54 / 4] = 0.0f;
}

}
