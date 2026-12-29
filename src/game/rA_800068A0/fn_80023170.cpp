#include "game/names.h"
#include "game/rA_800068A0/types.h"
extern "C" {
extern u8 lbl_803C0210[];
extern u8* fn_8031F69C(void);
extern int fn_8031F6BC(u8*);
extern void fn_8031FF98(u8*);
void discErrorThreadCancel(void) {
    u8* cur = fn_8031F69C();
    u8* t = lbl_803C0210;
    if (cur == t) return;
    if (fn_8031F6BC(t) != 0) return;
    fn_8031FF98(t);
}
extern void* basesRectFileNameByLanguage(void);
extern int fileTableIsReady(void*);
extern int baseCardSheetsAreReady(void);
extern void baseCardLoadSheets(void);
extern void* residentFileLoadLinkedFlags(void*, int);
extern void nodeUnblock(void*);
#if TARGET_PC
struct P { u8 x0[0x4C]; FE10_P32(void) x4c; };
#else
struct P { u8 x0[0x4C]; void* x4c; };
#endif
void reinforceProcUpdate(P* p) {
    if (fileTableIsReady(basesRectFileNameByLanguage()) == 0 || baseCardSheetsAreReady() == 0) return;
    baseCardLoadSheets();
    p->x4c = residentFileLoadLinkedFlags(basesRectFileNameByLanguage(), 0x80);
    nodeUnblock(p);
}
}
