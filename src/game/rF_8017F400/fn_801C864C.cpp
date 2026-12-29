#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* item effect registrars; lbl_8038AA20: pooled file statics, the classes themselves are not reproduced here */
extern void residentSymbolAdd(const char* name, void* cls);
extern char lbl_8036E538[];
extern void itemUseEffectsRegisterKeys(void);
extern void itemUseEffectsRegisterStat(void);
#if TARGET_PC   /* host: the real tables, not zeroed stand-ins */
extern u8 lbl_8038AA20[];
#define p0 (lbl_8038AA20 + 0x0)
#define T0 (lbl_8038AA20 + 0x38)
#define T1 (lbl_8038AA20 + 0x4c)
#define T2 (lbl_8038AA20 + 0x60)
#define T3 (lbl_8038AA20 + 0x74)
#define T4 (lbl_8038AA20 + 0x88)
#define T5 (lbl_8038AA20 + 0x9c)
#define T6 (lbl_8038AA20 + 0xb0)
#define T7 (lbl_8038AA20 + 0xc4)
#define T8 (lbl_8038AA20 + 0xd8)
#define T9 (lbl_8038AA20 + 0xec)
#define T10 (lbl_8038AA20 + 0x100)
#define T11 (lbl_8038AA20 + 0x114)
#define T12 (lbl_8038AA20 + 0x128)
#define T13 (lbl_8038AA20 + 0x13c)
#else
static u8 p0[0x38], T0[0x14], T1[0x14], T2[0x14], T3[0x14], T4[0x14], T5[0x14], T6[0x14], T7[0x14], T8[0x14], T9[0x14], T10[0x14], T11[0x14], T12[0x14], T13[0x14];
#endif
void itemUseEffectsRegisterConsumables(void) {
    const char* s = lbl_8036E538;
    residentSymbolAdd(s + 0x50, T0);
    residentSymbolAdd(s + 0x5D, T1);
    residentSymbolAdd(s + 0x6F, T2);
    residentSymbolAdd(s + 0x82, T3);
    residentSymbolAdd(s + 0x91, T4);
    residentSymbolAdd(s + 0x9F, T5);
    residentSymbolAdd(s + 0xB1, T6);
    residentSymbolAdd(s + 0xBF, T7);
    residentSymbolAdd(s + 0xD1, T8);
    residentSymbolAdd(s + 0xE3, T9);
    residentSymbolAdd(s + 0xF7, T9);
    residentSymbolAdd(s + 0x10C, T10);
    residentSymbolAdd(s + 0x11E, T11);
    residentSymbolAdd(s + 0x132, T11);
    residentSymbolAdd(s + 0x144, T11);
    residentSymbolAdd(s + 0x15A, T12);
    residentSymbolAdd(s + 0x16F, T13);
    itemUseEffectsRegisterKeys();
    itemUseEffectsRegisterStat();
}
}
