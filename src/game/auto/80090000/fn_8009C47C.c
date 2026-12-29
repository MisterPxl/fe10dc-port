#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC   /* the chapter record (FE10Data) is big-endian: its name pointer too */
#define FE10_CHAPNAME(p) ((char*)fe10_p32(fe10_ld32(p)))
#else
#define FE10_CHAPNAME(p) *p
#endif
s32 * gameDataCurrentChapterRecord();
#if TARGET_PC
FE10_PROTO int fn_80291188(char *, char *);
#else
s32 fn_80291188();
#endif
extern u8 lbl_803CAB38[0x988];
extern u8 lbl_804CA0A4[0x7];

s32 gameChapterIsFinal(void) {
#if TARGET_PC
    return fn_80291188((char *)lbl_804CA0A4, (char *)fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38)))) == 0;   /* chapter record: big-endian */
#else
    return fn_80291188(lbl_804CA0A4, FE10_CHAPNAME(gameDataCurrentChapterRecord(lbl_803CAB38))) == 0;
#endif
}
