#include "game/names.h"
/* Tail-call stubs and small procs */
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

int dictionaryFlagOpByName(const char* s, int mode);
int dictionaryFlagTest(const char* s) { return dictionaryFlagOpByName(s, 0); }
int dictionaryFlagSet(const char* s) { return dictionaryFlagOpByName(s, 1); }
int dictionaryFlagClear(const char* s) { return dictionaryFlagOpByName(s, 2); }

/* Rect from a stored s16 box */
struct Box { s16 x, y, w, h; };
void glossaryScissorSetRect(void*, Box* b) { fn_803080DC(b->x, b->y, b->w, b->h); }
void soundRoomScissorSetRect(void*, Box* b) { fn_803080DC(b->x, b->y, b->w, b->h); }
void conversationRoomScissorSetRect(void*, Box* b) { fn_803080DC(b->x, b->y, b->w, b->h); }
void resultReportScissorSetRect(void*, Box* b) { fn_803080DC(b->x, b->y, b->w, b->h); }

void procDivForceXinfoNop(void) {}

#if TARGET_PC
FE10_PROTO void procXinfoSpawn(ptr32<const void>, void* b, int c, ptr32<const void>, int d);
#else
void procXinfoSpawn(void* a, void* b, int c, void (*cb)(void), int d);
#endif
void procUnitListWithoutFadeSpawn(int a, void* b);
extern u8 lbl_804CC031;
extern u8 lbl_804CC038;
extern u8 lbl_803CAB38[];
extern u8 lbl_803CA870[];

void procDivForceXinfoCountInc(void) { lbl_804CC031++; }

#if TARGET_PC
void procDivForceXinfoSpawn(u8* p) { procXinfoSpawn(((void*)fe10_p32(*(u32*)(p + 0x30))), p, 2, procDivForceXinfoCountInc, 0); }
#else
void procDivForceXinfoSpawn(u8* p) { procXinfoSpawn(*(void**)(p + 0x30), p, 2, procDivForceXinfoCountInc, 0); }
#endif

void procDivForceXinfoDtor(void) { lbl_804CC031--; }
void divForceHoldCountInc(void) { lbl_804CC031++; }

void divForceUnitListOpen(u8* p) {
#if TARGET_PC
    void* v = ((void*)fe10_p32(*(u32*)(p + 0x30)));
#else
    void* v = *(void**)(p + 0x30);
#endif
#if TARGET_PC
    *(u32*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28) = fe10_c32((const void*)(v));
#else
    *(void**)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28) = v;
#endif
#if TARGET_PC
    procUnitListWithoutFadeSpawn(*(((u8*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(p + 0x30))) + 0xF4))) + 8), p);
#else
    procUnitListWithoutFadeSpawn(*(*(u8**)(*(u8**)(p + 0x30) + 0xF4) + 8), p);
#endif
}

void divForceHoldCountDec(void) { lbl_804CC031--; }

int unitLinkChainLength(void* p);
extern u8* lbl_804CB814;
extern u8 lbl_80391B30[];
extern u8 lbl_80391C0C[];

#if TARGET_PC
struct SlotMenuInit {
    u8 pad[0x30];
    FE10_P32(void) vt;
    int m34, m38, m3C, m40, m44;
    u8 m48, m49, m4A, m4B;
    s16 m4C, m4E, m50, m52, m54, m56;
};
#else
struct SlotMenuInit {
    u8 pad[0x30];
    void* vt;
    int m34, m38, m3C, m40, m44;
    u8 m48, m49, m4A, m4B;
    s16 m4C, m4E, m50, m52, m54, m56;
};
#endif

void* procDivForceSpawn(void* parent) {
    if (unitLinkChainLength(lbl_804CB814 + 0x60) == 0 && unitLinkChainLength(lbl_804CB814 + 0x6C) == 0 && unitLinkChainLength(lbl_804CB814 + 0x78) == 0) {
        return 0;
    }
    SlotMenuInit* m = (SlotMenuInit*)spriteCreateActive(lbl_80391B30, parent);
    if (m != 0) {
        m->vt = lbl_80391C0C;
        m->m34 = 0;
        m->m38 = 0;
        m->m3C = 0;
        m->m40 = 0;
        m->m44 = 0;
        m->m48 = 1;
        m->m49 = 0;
        m->m4A = 1;
        m->m4C = 0;
        m->m4E = 0;
        m->m50 = 0;
        m->m52 = 0;
        m->m54 = -0x8000;
        m->m56 = -0x8000;
    }
    return m;
}

void soundSfxStart(void* p, f32 v);
extern u8 lbl_80391E38[];
int divForceAskNoChosen(void) {
    *(int*)(lbl_803CA870 + 0x18) = 0;
    soundSfxStart(lbl_80391E38, 0.0f);
    return 1;
}

int divForceMenuReturnOne(void) { return 1; }

extern char lbl_804CAAD0[8];
extern char lbl_804CAAD8[8];
extern char lbl_804CAAE0[8];
const char* divForceAskNoText(void) { return messageTextResolve(lbl_804CAAD0); }
int divForceAskYesChosen(void) {
    *(int*)(lbl_803CA870 + 0x18) = 1;
    return 5;
}
int divForceMenuReturnZero(void) { return 0; }
const char* divForceAskYesText(void) { return messageTextResolve(lbl_804CAAD8); }
const char* divForceAskQuestionText(void) { return messageTextResolve(lbl_804CAAE0); }
void divForceAskAnswerClear(void) { *(int*)(lbl_803CA870 + 0x18) = 0; }
void introSelectionIndexReset(void) { lbl_804CC038 = 0; }

int saveGetRoundCount(void* p);
void introSelectionIndexAdvance(void) {
    int n = saveGetRoundCount(saveSystemBlockAddress());
    if (n > 6) {
        n = 6;
    }
    if (++lbl_804CC038 > n) {
        lbl_804CC038 = 0;
    }
}

extern u8 lbl_80391E80[];
extern u8 lbl_80392068[];
void* introSpawn(void* parent) { return spriteCreateActive(lbl_80391E80, parent); }
void procTitleUpdate(void) {}
void procTitleMovieDtor(void) {}
void* titleMovieSpawn(void* parent) { return spriteCreateActive(lbl_80392068, parent); }

void fe8DataReaderInit(void** p, u8* a) {
    p[0] = a;
    p[1] = a + 8;
}


void unitModelPreviewLoad(void* p);
void unitModelPreviewDraw(void* p);
void freeCameraControllerStep(void* p);
extern u8 lbl_80392988[];
void procBUnitInfoStep(void* p) { unitModelPreviewLoad(p); }
void procBUnitInfoUpdate(void* p) { unitModelPreviewDraw(p); }
void procGViewCameraUpdate(u8* p) {
    if (p[0x30] != 0) {
        freeCameraControllerStep(p);
    }
}
void* procGViewCameraSpawn(void* parent) { return procCreate(lbl_80392988, parent); }

}
