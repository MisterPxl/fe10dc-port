#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on
extern "C" {
void effectRecordPreload(const char* s);
void facePreloadForId(const char* s, int n);
#if TARGET_PC
FE10_PROTO void unitTurnStartHealQueue(void* u);
#else
int unitTurnStartHealQueue(void* u);
#endif
int scriptGetRnd(int n);
typedef struct Cell { s8 x; s8 y; u8 fc; u8 p3; int a4; int a8; } Cell;
Cell* recordListAppendEmpty(Word* w);
void lavaTurnEntriesCollect(void);
}
extern u8 lbl_8037DD88[];
extern s8 lbl_804CB460; extern void* lbl_804CB464; extern u8 lbl_8037EDC0[];
extern s8 lbl_804CB468; extern void* lbl_804CB46C; extern u8 lbl_8037ED68[];
extern s8 lbl_804CB470; extern void* lbl_804CB474; extern u8 lbl_8037ED10[];
extern s8 lbl_804CB478; extern void* lbl_804CB47C; extern u8 lbl_8037ECB8[];
extern s8 lbl_804CB480; extern Lazy2 lbl_804CB488; extern u8 lbl_8037E184[]; extern u8 lbl_8037F200[];
extern "C" int menuSelectShop(void* a, Menu* m, MenuEntry* e) {
    if (!shopPersonLookup()) {
        HELP_XY();
        procBasePopupHelpSpawn(lbl_8037F518, m, x, y);
        return 0;
    }
    {
    MenuProc* p;
    effectRecordPreload(lbl_8037F50C);
    effectRecordPreload(lbl_8037F500);
    facePreloadForId(lbl_8037F4F0, 0);
    facePreloadForId(lbl_8037F4E4, 0);
    facePreloadForId(lbl_8037F4D4, 0);
    facePreloadForId(lbl_8037F4C8, 0);
    facePreloadForId(lbl_8037F4B8, 0);
    facePreloadForId(lbl_8037F4AC, 0);
    actionStateSet(&lbl_803CA870, 0x87);
    lbl_804CB550 = 0x87;
    p = m->proc;
    LAZY1(lbl_804CB460, lbl_804CB464, lbl_8037EDC0);
    LAZY1(lbl_804CB468, lbl_804CB46C, lbl_8037ED68);
    LAZY1(lbl_804CB470, lbl_804CB474, lbl_8037ED10);
    LAZY1(lbl_804CB478, lbl_804CB47C, lbl_8037ECB8);
    LAZY2(lbl_804CB480, lbl_804CB488, lbl_8037E184, lbl_8037F200);
    actionStateSet(&lbl_803CA870, 0);
    menuNodeCreate(&lbl_804CB488, p, 0);
    return 5;
    }
}
