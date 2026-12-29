#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* item effect registrars */
extern void residentSymbolAdd(const char* name, void* cls);
extern char lbl_8036E3E0[], lbl_8036E538[], lbl_8036E6D8[];
extern u8 lbl_8038A990[], lbl_8038AA20[], lbl_8038AB70[];
extern void itemUseEffectsRegisterKeys(void);
extern void itemUseEffectsRegisterStat(void);
/* lbl_8038A990: pooled file statics, the classes themselves are not reproduced here */
#if TARGET_PC   /* host: register the real hook tables (wii_data: 32-bit code slots), not zeroed stand-ins */
#define s0 (lbl_8038A990 + 0x00)
#define s1 (lbl_8038A990 + 0x14)
#define s2 (lbl_8038A990 + 0x28)
#define s3 (lbl_8038A990 + 0x3C)
#define s4 (lbl_8038A990 + 0x50)
#define s5 (lbl_8038A990 + 0x64)
#else
static u8 s0[0x14], s1[0x14], s2[0x14], s3[0x14], s4[0x14], s5[0x14];
#endif
void itemUseEffectsRegisterStat(void) {
    const char* s;
    residentSymbolAdd(lbl_8036E3E0, s0);
    s = lbl_8036E3E0;
    residentSymbolAdd(s + 0x14, s1);
    residentSymbolAdd(s + 0x28, s1);
    residentSymbolAdd(s + 0x3A, s2);
    residentSymbolAdd(s + 0x4C, s2);
    residentSymbolAdd(s + 0x5F, s2);
    residentSymbolAdd(s + 0x74, s2);
    residentSymbolAdd(s + 0x87, s2);
    residentSymbolAdd(s + 0x99, s2);
    residentSymbolAdd(s + 0xAD, s2);
    residentSymbolAdd(s + 0xC2, s2);
    residentSymbolAdd(s + 0xD3, s3);
    residentSymbolAdd(s + 0xE1, s3);
    residentSymbolAdd(s + 0xF5, s4);
    residentSymbolAdd(s + 0x108, s5);
}



}
