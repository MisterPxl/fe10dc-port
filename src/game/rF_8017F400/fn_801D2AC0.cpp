#include "game/names.h"
/* shopLoadItemTable (round 19): self-contained copy of the helpers of rR_80175E5C/fn_801D0A40.cpp plus the function.
   The three checks are one `if (!a || !b || !c) return;` (gives the `bne next; b end` tail). */
/* Title and extras screen processes around the window sheet, event text lookup. */
#include "game/rR_80175E5C/types.h"

struct MenuP {
    u8 pad[0xA6];
    s8 cur;
};

#if TARGET_PC
struct RefObj {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void dtor(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    int refs;
};
#else
struct RefObj {
    virtual void dtor(int);
    int refs;
};
#endif

#if TARGET_PC
struct TitleP {
    u8 pad[0x40];
    FE10_P32(char) s40;
    int s44;
    int s48;
    int s4C;
    FE10_P32(MenuP) s50;
    FE10_P32(RefObj) s54;
};
#else
struct TitleP {
    u8 pad[0x40];
    char* s40;
    int s44;
    int s48;
    int s4C;
    MenuP* s50;
    RefObj* s54;
};
#endif

#if TARGET_PC
struct Snd {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
};
#else
struct Snd {
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(int);
};
#endif

extern "C" {
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB6A8;
#else
extern int lbl_804CB6A8;
#endif
extern char lbl_8036EA88[];
extern u8 lbl_8041EEB8[];
extern u32 lbl_804CB700;
extern u8 lbl_8038C100[], lbl_8038C10C[], lbl_8038C150[], lbl_8038BDD0[], lbl_8038B160[], lbl_8038B0F0[];
#if TARGET_PC
FE10_PROTO void procHoldCountDec(p32arg);
#else
void procHoldCountDec(int);
#endif
#if TARGET_PC
FE10_PROTO p32ret rectNodeFindByName(char*);
#else
int rectNodeFindByName(char*);
#endif
void rectNodeUnlinkNamed(char*);
void* menuObjectSpawn(const char*, void*);
void rectFloatSet(void*, int, f32);
void procLockDec(void*);
void menuNodeRebuildRows(MenuP*);
void nodeUnblock(void*);

void scriptVmFrameInit(void*);
void* scriptNodeNext(void*);
const char* scriptNodeStringAt(void*, u16);
int fn_80291188(const char*, const char*);
struct VM;
void scriptVmPushFrame(VM*, u8*);

struct Ev {
    u8 pad[0xC];
    u8 kind;
    u8 pad2[7];
    u16 s14;
};
void talkScriptPushVoiceByName(const char* name);

}

static inline void MusicOut(TitleP* p) {
    if (p->s40 != NULL) {
        int h = rectNodeFindByName(p->s40);
        if (h == 0) {
            char* s = p->s40;
            if (s != NULL) rectNodeUnlinkNamed(s);
            if (s != NULL) {
                p->s40 = s;
                void* a = menuObjectSpawn(s, p);
                rectFloatSet(a, 2, 90.0f);
                void* b = menuObjectSpawn(lbl_8036EA88, a);
                rectFloatSet(b, 2, 89.9f);
            }
        } else {
            procHoldCountDec(h);
        }
    }
}

extern "C" {
void procBaseRelationChartMode1LeaveRelease(TitleP* p);

void procBaseProcRebuildLeaveReleaseA(TitleP* p);


#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif
extern u32 lbl_804CB878;
extern u8 lbl_803CAB38[];
extern void* lbl_804CB814;
extern char* lbl_804CA4D8;
void unitChangeArmy(void*, int);
int skillTableHasName(void*, char*);
#if TARGET_PC
FE10_PROTO void procChildCountInc(p32arg);
#else
void procChildCountInc(int);
#endif
void* askWindowBuild(void*);
extern u8 lbl_8038C164[];
void* menuNodeCreate(void*, void*, int);
void* uiTaskWindowFindById(void*, int, int);
void* gameDataCurrentChapterRecord(void*);
void fn_80290D04(char*, int, void*, ...);
void procBaseItemShopSpawn(void*, char*);
void procBaseWeaponShopSpawn(void*, char*);
extern u8 lbl_8038C140[], lbl_8038C130[];
void baseCardSheetsRelease();
#if TARGET_PC
FE10_PROTO void residentFileReleaseRef(p32arg);
#else
void residentFileReleaseRef(int);
#endif
void uiWindowTaskDestroy(void*, int);
void soundEnvVolumeRamp(int, f32, f32);
void* soundBgmSlotGet(int);
void* spriteCreateActive(void*, void*);
void uiWindowTaskInit(void*);
void procCreate(void*, void*);
void menuNodeCloseDestroy(void*, void*);
void* procFindByScript(void*);
void outfitModelRestore(void*);
void uiWindowsDrawLockDec();
const char* basesRectFileNameByLanguage();
void baseCardLoadSheets();
int baseCardSheetsAreReady();
int fileTableIsReady(const char*);
void* gameDataSettingsPtr(void*);
char* strcpy(char*, const char*);
#if TARGET_PC
FE10_PROTO p32ret residentFileLoadLinkedFlags(const char*, int);
#else
int residentFileLoadLinkedFlags(const char*, int);
#endif
extern char lbl_8038C0EC[], lbl_8038C0D8[], lbl_8038C0C4[];
void* soundEnvRampGet(int);
int soundMapBgmBaseFind(void*);
#if TARGET_PC
FE10_PROTO s8 soundBgmFindByName(p32arg);
FE10_PROTO void soundBgmStartInSlot(int, p32arg, f32);
#else
s8 soundBgmFindByName(int bgm);
void soundBgmStartInSlot(int, int, f32);
#endif
u8* saveSystemBlockAddress();
int widescreenFlagGet();
void tplLoadAndBindFlags(void*, const char*, int);
void filePreloadByName(const char*, int);
void effectRecordPreload(const char*);
extern void* lbl_8038C1F0[][2];
extern void* lbl_8038C228[];
extern char lbl_8036ECF8[];
extern int lbl_804CBE0C;
extern void* lbl_804CBDF8, *lbl_804CBDFC, *lbl_804CBE00, *lbl_804CBE04, *lbl_804CBE08;
u8 shopPersonLookupForge();
u8 shopPersonLookupSell();
u8 shopPersonLookup();
int scriptTfxTstSignal();




#if TARGET_PC
struct VM {
    int stack;
    int s04;
    FE10_P32(u8) fn;
    int pc;
    int s10;
    FE10_P32(u8) locals;
    FE10_P32(int) sp;
};
#else
struct VM {
    int stack;
    int s04;
    u8* fn;
    int pc;
    int s10;
    u8* locals;
    int* sp;
};
#endif
void procBaseProcRebuildLeaveReleaseB(TitleP* p);

void basesItemShopOpen(void* a);

void basesWeaponShopOpen(void* a);

void basesConfirmExitOpen(TitleP* p);

void basesUnitArmyChangeStart();

void procBaseDtor(TitleP* p);

void* basesProcCreate(void* parent);

int baseMenuRowStateForgeShop();

int baseMenuRowStateSellShop();

int baseMenuRowStateShop();

void basesSubmenuOnClose(void* a, void* b);


#pragma push
#pragma auto_inline off

void baseCardLoadSheets();

#pragma pop

void baseCardSheetsPreload();


#pragma use_lmw_stmw on

int baseCardSheetsAreReady();

#pragma use_lmw_stmw off

void procLockInc(void*);
#if TARGET_PC
FE10_PROTO void procHoldCountInc(p32arg);
#else
void procHoldCountInc(int);
#endif
void numberReadoutDrawThunk(int, int, f32, f32);


#define TITLE_END(name) \
void name(TitleP* p) { \
    procHoldCountDec(p->s4C); \
    MusicOut(p); \
    procLockDec(p); \
    int c = p->s50->cur; \
    menuNodeRebuildRows(p->s50); \
    p->s50->cur = c; \
    nodeUnblock(p); \
}

void basesMenuRestoreModel();



}

/* ---- from rR_80175E5C/wip/fn_801D0A40.cpp ---- */
extern "C" {


/* shopLoadItemTable: 18 of 60 words differ */
static inline int Chk(const char* b) { if (fileTableIsReady(b)) return 1; return 0; }
void shopLoadItemTable(TitleP* p) {
    char buf[0x40];
    switch (*(u8*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x11)) {
    case 3:
    case 0:
        strcpy(buf, lbl_8038C0EC);
        break;
    case 1:
        strcpy(buf, lbl_8038C0D8);
        break;
    case 2:
        strcpy(buf, lbl_8038C0C4);
        break;
    }
    if (baseCardSheetsAreReady() == 0 || fileTableIsReady(basesRectFileNameByLanguage()) == 0 || fileTableIsReady(buf) == 0) return;
        baseCardLoadSheets();
        p->s44 = residentFileLoadLinkedFlags(basesRectFileNameByLanguage(), 0x80);
        p->s48 = residentFileLoadLinkedFlags(buf, 0x80);
        nodeUnblock(p);
}
}
