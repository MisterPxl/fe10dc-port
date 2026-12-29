#include "game/names.h"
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

void talkScriptPushVoiceByName(const char* name) {
    scriptVmFrameInit(lbl_8041EEB8);
    Ev* e = (Ev*)scriptNodeNext(NULL);
    while (e != NULL) {
        if ((int)e->kind == 0x10) {
            if (fn_80291188(name, scriptNodeStringAt(e, e->s14)) == 0) {
                scriptVmPushFrame((VM*)lbl_8041EEB8, (u8*)e);
                return;
            }
        }
        e = (Ev*)scriptNodeNext(e);
    }
}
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
void procBaseRelationChartMode1LeaveRelease(TitleP* p) {
    procHoldCountDec(p->s4C);
    MusicOut(p);
    procLockDec(p);
    int c = p->s50->cur;
    menuNodeRebuildRows(p->s50);
    p->s50->cur = c;
    nodeUnblock(p);
}
void procBaseProcRebuildLeaveReleaseA(TitleP* p) {
    procHoldCountDec(p->s4C);
    procLockDec(p);
    int c = p->s50->cur;
    menuNodeRebuildRows(p->s50);
    p->s50->cur = c;
    nodeUnblock(p);
}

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
#if TARGET_PC
void fe10_scripts_screen(int screen, int open, const char* label); /* port/mods (lot E3): base and shop screens */
#endif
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
FE10_PROTO void * residentFileLoadLinkedFlags(const char*, int);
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

int scriptTfxTstSignal() {
    if (*(volatile u32*)&lbl_804CB878 & 0x800) {
        *(volatile u32*)&lbl_804CB878 &= ~0x800;
        return 1;
    }
    return 0;
}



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


void procBaseProcRebuildLeaveReleaseB(TitleP* p) {
    procHoldCountDec(p->s4C);
    procLockDec(p);
    int c = p->s50->cur;
    menuNodeRebuildRows(p->s50);
    p->s50->cur = c;
    nodeUnblock(p);
}

void basesItemShopOpen(void* a) {
    char buf[0x20];
#if TARGET_PC
    fn_80290D04(buf, 0x20, lbl_8038C140, (char*)fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38)))  /* chapter record: big-endian */);
#else
    fn_80290D04(buf, 0x20, lbl_8038C140, *(int*)gameDataCurrentChapterRecord(lbl_803CAB38));
#endif
#if TARGET_PC
    fe10_scripts_screen(3, 1, buf); /* item shop: before it reads its stock list */
#endif
    procBaseItemShopSpawn(a, buf);
}

void basesWeaponShopOpen(void* a) {
    char buf[0x20];
#if TARGET_PC
    fn_80290D04(buf, 0x20, lbl_8038C130, (char*)fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38)))  /* chapter record: big-endian */);
#else
    fn_80290D04(buf, 0x20, lbl_8038C130, *(int*)gameDataCurrentChapterRecord(lbl_803CAB38));
#endif
#if TARGET_PC
    fe10_scripts_screen(2, 1, buf); /* weapon shop: before it reads its stock list */
#endif
    procBaseWeaponShopSpawn(a, buf);
}

void basesConfirmExitOpen(TitleP* p) {
    procChildCountInc(p->s4C);
    u8* o = (u8*)askWindowBuild(lbl_8038C164);
    o[0x24] = 1;
    menuNodeCreate(o, p, 0);
    void* w = uiTaskWindowFindById(p, -0x1000, 0);
    if (w != NULL) F(w, void*, 0x64) = lbl_8038C150;
}

void basesUnitArmyChangeStart() {
    if ((int)lbl_803CAB38[0x9D] == 0) {
        {
            u8* next;
            u32 last = F(lbl_804CB814, u32, 0x3C);
            u8* u = F(lbl_804CB814, u8*, 0x40);
            while (u != NULL) {
                next = F(u, u8*, 0xE4);
                if (skillTableHasName(u + 0x12C, lbl_804CA4D8) != 0) unitChangeArmy(u, 5);
                if ((u32)u == last) break;
                u = next;
            }
        }
        {
            u32 last;
            u8* u;
            u8* next;
            last = F(lbl_804CB814, u32, 0x3C);
            u = F(lbl_804CB814, u8*, 0x40);
            while (u != NULL) {
                next = F(u, u8*, 0xE4);
                if (F(u, int, 0x10C) & 0x100) unitChangeArmy(u, 5);
                if ((u32)u == last) break;
                u = next;
            }
        }
    }
}

void procBaseDtor(TitleP* p) {
#if TARGET_PC
    fe10_scripts_screen(0, 0, 0); /* the base process ends */
#endif
    baseCardSheetsRelease();
    residentFileReleaseRef(p->s44);
    residentFileReleaseRef(p->s48);
    if (p != NULL) {
        RefObj* o = p->s54;
        if (o != NULL) {
            if (--o->refs == 0 && o != NULL) o->dtor(1);
            p->s54 = NULL;
        }
        if (p != NULL) uiWindowTaskDestroy(p, 0);
    }
    if (!(lbl_804CB700 & 0x10)) {
        soundEnvVolumeRamp(6, 1.0f, 250.0f);
        Snd* s = (Snd*)soundBgmSlotGet(0);
        if (s != NULL && s->v10() != 0) {
            s->v24(0x1F4);
            s->v0C();
        }
    }
    lbl_804CB700 &= 0xFFF0FFFF;
}

void* basesProcCreate(void* parent) {
    u8* p = (u8*)spriteCreateActive(lbl_8038B160, parent);
    if (p != NULL) {
        uiWindowTaskInit(p);
        F(p, int, 0x40) = 0;
        F(p, int, 0x44) = 0;
        F(p, int, 0x48) = 0;
        F(p, int, 0x4C) = 0;
        F(p, int, 0x50) = 0;
        F(p, int, 0x54) = 0;
    }
    procCreate(lbl_8038B0F0, p);
#if TARGET_PC
    fe10_scripts_screen(0, 1, 0); /* the base process starts */
#endif
    return p;
}



int baseMenuRowStateForgeShop() { return (shopPersonLookupForge() == 0) ? 2 : 0; }
int baseMenuRowStateSellShop() { return (shopPersonLookupSell() == 0) ? 2 : 0; }
int baseMenuRowStateShop() { return (shopPersonLookup() == 0) ? 2 : 0; }

void basesSubmenuOnClose(void* a, void* b) {
    void* w = uiTaskWindowFindById(procFindByScript(lbl_8038B160), -0x1000, 0);
    if (w != NULL) F(w, void*, 0x64) = lbl_8038BDD0;
    menuNodeCloseDestroy(a, b);
}

#pragma push
#pragma auto_inline off
void baseCardLoadSheets() {
    if (lbl_804CBE0C++ == 0) {
        s8 lang = saveSystemBlockAddress()[0x1BC8];
        tplLoadAndBindFlags(&lbl_804CBDF8, (const char*)lbl_8038C1F0[lang][widescreenFlagGet()], 0x2080);
        tplLoadAndBindFlags(&lbl_804CBDFC, lbl_8036ECF8, 0x2080);
        tplLoadAndBindFlags(&lbl_804CBE00, lbl_8036ECF8 + 0x15, 0x2080);
        tplLoadAndBindFlags(&lbl_804CBE04, (const char*)lbl_8038C228[(s8)saveSystemBlockAddress()[0x1BC8]], 0x2080);
        tplLoadAndBindFlags(&lbl_804CBE08, lbl_8036ECF8 + 0x25, 0x2080);
    }
}
#pragma pop

void baseCardSheetsPreload() {
    s8 lang = saveSystemBlockAddress()[0x1BC8];
    filePreloadByName((const char*)lbl_8038C1F0[lang][widescreenFlagGet()], 0x2080);
    filePreloadByName(lbl_8036ECF8, 0x2080);
    filePreloadByName(lbl_8036ECF8 + 0x15, 0x2080);
    filePreloadByName((const char*)lbl_8038C228[(s8)saveSystemBlockAddress()[0x1BC8]], 0x2080);
    filePreloadByName(lbl_8036ECF8 + 0x25, 0x2080);
    effectRecordPreload(lbl_8036ECF8 + 0x3A);
    effectRecordPreload(lbl_8036ECF8 + 0x45);
}

#pragma use_lmw_stmw on
int baseCardSheetsAreReady() {
    int r = 0, d = 0, c = 0, b = 0;
    s8 lang = saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady((const char*)lbl_8038C1F0[lang][widescreenFlagGet()]) != 0 && fileTableIsReady(lbl_8036ECF8) != 0) b = 1;
    if (b != 0 && fileTableIsReady(lbl_8036ECF8 + 0x15) != 0) c = 1;
    if (c != 0 && fileTableIsReady((const char*)lbl_8038C228[(s8)saveSystemBlockAddress()[0x1BC8]]) != 0) d = 1;
    if (d != 0 && fileTableIsReady(lbl_8036ECF8 + 0x25) != 0) r = 1;
    return r;
}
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
TITLE_END(procBaseGlossaryLeaveRelease)
TITLE_END(procBaseRectRebuildLeaveRelease)
TITLE_END(procBaseResultReportLeaveRelease)

void basesMenuRestoreModel() {
    TitleP* p = (TitleP*)procFindByScript(lbl_8038B160);
    if (p != NULL) {
        outfitModelRestore(p);
        MusicOut(p);
        uiWindowsDrawLockDec();
    }
    if (0.0f != F(soundEnvRampGet(6), f32, 0x10)) soundEnvVolumeRamp(6, 0.0f, 500.0f);
    int v = soundMapBgmBaseFind(gameDataCurrentChapterRecord(lbl_803CAB38));
    if (soundBgmFindByName(v) != 0) soundBgmStartInSlot(0, v, 500.0f);
}


}
