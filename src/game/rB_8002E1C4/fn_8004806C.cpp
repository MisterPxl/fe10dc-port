#include "game/names.h"
/* Support conversation start: builds the line name from the pair table and the support level suffix (names guessed). */
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
int unitSupportIndexOfUnit(Unit*, Unit*);
int unitSupportRankAt(Unit*, int);
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
void* personDisplayName(void*);
void messageArgSetString(int, const void*);
void talkOpenById(char*, void*);
void talkWindowResetForMessage(char*);
extern char lbl_804CCE88[];
extern char lbl_804CCE8C[];
extern char lbl_804CCE90[];
extern char lbl_804CCE94[];
#if TARGET_PC
struct Seq { FE10_P32(char) s0; FE10_P32(char) s4; FE10_P32(char) s8; };
#else
struct Seq { char* s0; char* s4; char* s8; };
#endif
#if TARGET_PC
struct SeqTbl {
    u8 pad[0x38];
    FE10_P32(u8) base;
    int n;
};
#else
struct SeqTbl {
    u8 pad[0x38];
    u8* base;
    int n;
};
#endif
/* Entry (row, col) of the support conversation table; the word at +0x10 / +0x14. */
static inline u8* cellAt(SeqTbl* p, s8 row, s8 col) {
    int rr = row * 0xc;
    u8* r = p->base + rr * (p->n + 1);
    r += col * 0xc;
    return r;
}
static inline char* textA(SeqTbl* p, Unit* a, Unit* b) {
    s8 x = unitSupportIndexOfUnit(a, b);
    s8 y = unitSupportIndexOfUnit(b, a);
#if TARGET_PC
    return ((char*)fe10_p32(fe10_ld32(cellAt(p, y, x) + 0x10)));   /* file data: big-endian (supportConvoFilesPreload) */
#else
    return *(char**)(cellAt(p, y, x) + 0x10);
#endif
}
static inline char* textB(SeqTbl* p, Unit* a, Unit* b, int& x) {
    x = (s8)unitSupportIndexOfUnit(a, b);
    s8 y = unitSupportIndexOfUnit(b, a);
#if TARGET_PC
    return ((char*)fe10_p32(fe10_ld32(cellAt(p, x, y) + 0x14)));   /* file data: big-endian (supportConvoFilesPreload) */
#else
    return *(char**)(cellAt(p, x, y) + 0x14);
#endif
}

void supportConvoTalkOpen(SeqTbl* p) {
    const char* t[4] = {lbl_804CCE88, lbl_804CCE8C, lbl_804CCE90, lbl_804CCE94};
    char buf[0x40];
    int k = unitSupportRankAt(lbl_803CA870.unit, (s8)unitSupportIndexOfUnit(lbl_803CA870.unit, lbl_803CA870.unit2)) & 0xFF;
    strcpy(buf, textA(p, lbl_803CA870.unit, lbl_803CA870.unit2));
    fn_80291110(buf, t[k]);
    messageArgSetString(0, personDisplayName(lbl_803CA870.unit2->ec));
    talkOpenById(buf, p);
}

void supportConvoSecondTalkShow(SeqTbl* p) {
    const char* t[4] = {lbl_804CCE88, lbl_804CCE8C, lbl_804CCE90, lbl_804CCE94};
    char buf[0x40];
    int k = unitSupportRankAt(lbl_803CA870.unit2, (s8)unitSupportIndexOfUnit(lbl_803CA870.unit2, lbl_803CA870.unit)) & 0xFF;
    int x;
    strcpy(buf, textB(p, lbl_803CA870.unit, lbl_803CA870.unit2, x));
    fn_80291110(buf, t[k]);
    messageArgSetString(0, personDisplayName(lbl_803CA870.unit->ec));
    talkWindowResetForMessage(buf);
}
}
