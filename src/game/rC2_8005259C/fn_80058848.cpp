#include "game/names.h"
#include "game/rC2_8005259C/types.h"
#pragma use_lmw_stmw on
#if TARGET_PC
struct BgObj { u8 pad[0x44]; FE10_P32(void) a44; FE10_P32(void) a48; };
#else
struct BgObj { u8 pad[0x44]; void* a44; void* a48; };
#endif
extern "C" {
extern char lbl_80361F9C[316];
extern u8 lbl_803CAB38[];
struct Opt58 { u8 pad[0x11]; u8 b11; };
Opt58* gameDataSettingsPtr(void*);
void nodeUnblock(void*);
void* basesRectFileNameByLanguage(void);
int fileTableIsReady(const char* s);
int baseCardSheetsAreReady(void);
void baseCardLoadSheets(void);
void* residentFileLoadLinkedFlags(const void* p, int n);
char* strcpy(char* d, const char* s);
}

extern "C" void shopItemListLoad(BgObj* o) {
    char buf[0x40];
    switch (gameDataSettingsPtr(lbl_803CAB38)->b11) {
    case 0:
    case 3:
        strcpy(buf, lbl_80361F9C + 0x26);
        break;
    case 1:
        strcpy(buf, lbl_80361F9C + 0x3a);
        break;
    case 2:
        strcpy(buf, lbl_80361F9C + 0x4e);
        break;
    }
    if (fileTableIsReady((const char*)basesRectFileNameByLanguage()) && baseCardSheetsAreReady() && fileTableIsReady(buf)) {
    } else {
        return;
    }
    baseCardLoadSheets();
    o->a44 = residentFileLoadLinkedFlags(basesRectFileNameByLanguage(), 0x80);
    o->a48 = residentFileLoadLinkedFlags(buf, 0x80);
    nodeUnblock(o);
}
