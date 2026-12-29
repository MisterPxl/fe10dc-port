#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* item effect registrars; lbl_8038AB70: pooled file statics, the classes themselves are not reproduced here */
extern void residentSymbolAdd(const char* name, void* cls);
extern char lbl_8036E6D8[];
extern void itemUseEffectsRegisterKeys(void);
extern void itemUseEffectsRegisterStat(void);
#if TARGET_PC   /* host: the real tables, not zeroed stand-ins */
extern u8 lbl_8038AB70[];
#define p0 (lbl_8038AB70 + 0x0)
#define T0 (lbl_8038AB70 + 0x58)
#define T1 (lbl_8038AB70 + 0x6c)
#define T2 (lbl_8038AB70 + 0x80)
#define T3 (lbl_8038AB70 + 0x94)
#define T4 (lbl_8038AB70 + 0xa8)
#define T5 (lbl_8038AB70 + 0xbc)
#define T6 (lbl_8038AB70 + 0xd0)
#define T7 (lbl_8038AB70 + 0xe4)
#define T8 (lbl_8038AB70 + 0xf8)
#define T9 (lbl_8038AB70 + 0x10c)
#define T10 (lbl_8038AB70 + 0x120)
#define T11 (lbl_8038AB70 + 0x134)
#define T12 (lbl_8038AB70 + 0x148)
#define T13 (lbl_8038AB70 + 0x15c)
#define T14 (lbl_8038AB70 + 0x170)
#else
static u8 p0[0x58], T0[0x14], T1[0x14], T2[0x14], T3[0x14], T4[0x14], T5[0x14], T6[0x14], T7[0x14], T8[0x14], T9[0x14], T10[0x14], T11[0x14], T12[0x14], T13[0x14], T14[0x14];
#endif
void itemUseEffectsRegisterStaves(void) {
    const char* s = lbl_8036E6D8;
    residentSymbolAdd(s + 0x11E, T0);
    residentSymbolAdd(s + 0x12B, T0);
    residentSymbolAdd(s + 0x13A, T0);
    residentSymbolAdd(s + 0x149, T0);
    residentSymbolAdd(s + 0x159, T1);
    residentSymbolAdd(s + 0x169, T2);
    residentSymbolAdd(s + 0x176, T3);
    residentSymbolAdd(s + 0x186, T4);
    residentSymbolAdd(s + 0x194, T4);
    residentSymbolAdd(s + 0x1A4, T5);
    residentSymbolAdd(s + 0x1B4, T5);
    residentSymbolAdd(s + 0x1C6, T6);
    residentSymbolAdd(s + 0x1D6, T7);
    residentSymbolAdd(s + 0x1E3, T8);
    residentSymbolAdd(s + 0x1F2, T9);
    residentSymbolAdd(s + 0x201, T10);
    residentSymbolAdd(s + 0x210, T11);
    residentSymbolAdd(s + 0x221, T12);
    residentSymbolAdd(s + 0x22F, T13);
    residentSymbolAdd(s + 0x242, T14);
}
}
