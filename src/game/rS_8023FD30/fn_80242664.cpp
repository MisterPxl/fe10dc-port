#include "game/names.h"
#include "game/rS_8023FD30/types.h"
#if TARGET_PC
class TalkItem2 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void* v14() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x14); }
    int kind;
    struct Info_t { u8 pad[4]; FE10_P32(void) a; FE10_P32(void) b; };
    FE10_P32(Info_t) info;
};
#else
class TalkItem2 {
public:
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    virtual void* v14();
    int kind;
    struct { u8 pad[4]; void* a; void* b; }* info;
};
#endif
#if TARGET_PC
struct Proc18 { u8 pad[0x18]; FE10_P32(void) v18; u8 pad1C[0x44 - 0x1C]; FE10_P32(void) v44; };
#else
struct Proc18 { u8 pad[0x18]; void* v18; u8 pad1C[0x44 - 0x1C]; void* v44; };
#endif
extern "C" {
extern u8 lbl_803CAB38[];
void* uiTaskWindowFindById(void*, s32, s32);
TalkItem2* conversationListSelectedEntry(void*);
BOOL sallyProcIsRunning(void);
BOOL reinforceProcIsRunning(void);
void basesBackdropRelease(void*);
void* rectNodeFindByName(const char*);
void procHoldCountDec(void* proc);
void* saveSystemBlockAddress(void);
void uiWindowsDrawLockDec(void);
extern char lbl_803728A8[];
#if TARGET_PC
FE10_PROTO void mapVisualizeHoldCountSet(ptr32<const void>);
#else
void mapVisualizeHoldCountSet(void*);
#endif
void* unitFindByPersonName(void*);
s8 unitSupportIndexOfUnit(void*, void*);
void unitSupportMarkTalked(void*, int);
void conversationFlagSet(void*, void*);
void unitsStartModelsActiveArmies(void);
void unitsStartModelsArmy5(void);
f32* soundEnvRampGet(int);
void soundEnvVolumeRamp(f32, f32, int);
void* gameDataCurrentChapterRecord(void*);
#if TARGET_PC
FE10_PROTO ptr32<void> soundMapBgmBaseFind(void* chap);
FE10_PROTO ptr32<void> soundMapBgmPrepFind(void* chap);
#else
void* soundMapBgmBaseFind(void* chap);
void* soundMapBgmPrepFind(void* chap);
#endif
s8 soundBgmFindByName(void* bgm);
void soundBgmStartInSlot(f32, int, void*);

/* After the talk: applies its result, then restarts the map music. */
void conversationTalkFinish(Proc18* self) {
    TalkItem2* t;
    void* sv;
    void* a;
    void* b;
    int x;
    int y;
    void* c;
    t = conversationListSelectedEntry(uiTaskWindowFindById(self, 0x81, 0));
    if (sallyProcIsRunning() == 0 && reinforceProcIsRunning() == 0) {
        basesBackdropRelease(self->v18);
    } else {
        void* proc = rectNodeFindByName(lbl_803728A8 + 0x7A);
        if (proc) {
            procHoldCountDec(proc);
        }
    }
    sv = saveSystemBlockAddress();
    uiWindowsDrawLockDec();
    switch (t->kind) {
    case 0: {
        a = unitFindByPersonName(t->info->a);
        b = unitFindByPersonName(t->info->b);
        x = unitSupportIndexOfUnit(a, b);
        y = unitSupportIndexOfUnit(b, a);
        unitSupportMarkTalked(a, x);
        unitSupportMarkTalked(b, y);
        conversationFlagSet(sv, t->v14());
        break;
    }
    case 1:
        mapVisualizeHoldCountSet(self->v44);
        conversationFlagSet(sv, t->v14());
        break;
    }
    unitsStartModelsActiveArmies();
    unitsStartModelsArmy5();
    if (sallyProcIsRunning()) {
        c = soundMapBgmPrepFind(gameDataCurrentChapterRecord(lbl_803CAB38));
        if (soundBgmFindByName(c)) {
            soundBgmStartInSlot(500.0f, 0, c);
        }
    } else {
        if (0.0f != soundEnvRampGet(6)[4]) {
            soundEnvVolumeRamp(0.0f, 500.0f, 6);
        }
        void* d = soundMapBgmBaseFind(gameDataCurrentChapterRecord(lbl_803CAB38));
        if (soundBgmFindByName(d)) {
            soundBgmStartInSlot(500.0f, 0, d);
        }
    }
}
}
