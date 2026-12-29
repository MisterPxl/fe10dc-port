#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procHoldCountInc(void *); FE10_PROTO void * rectNodeFindByName(char *); void procLockInc(s8*); void dictionaryStartListView(s8*);
#else
void procHoldCountInc(s32); s32 rectNodeFindByName(s32); void procLockInc(s8*); void dictionaryStartListView(s8*);
#endif
#if TARGET_PC   /* +0x4C / +0x40: 32-bit slots (Wii addresses) */
void procBaseGlossaryEnterHold(s8 *p){ s32 t; procHoldCountInc(fe10_i2p(*(s32*)(p+0x4C))); t = *(s32*)(p+0x40); if (t != 0) { procHoldCountInc(rectNodeFindByName((char*)fe10_i2p(t))); } procLockInc(p); dictionaryStartListView(p); }
#else
void procBaseGlossaryEnterHold(s8 *p){ s32 t; procHoldCountInc(*(s32*)(p+0x4C)); t = *(s32*)(p+0x40); if (t != 0) { procHoldCountInc(rectNodeFindByName(t)); } procLockInc(p); dictionaryStartListView(p); }
#endif
