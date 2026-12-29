#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
void* saveSystemBlockAddress(); FE10_PROTO void conversationFlagTest(void*, char *);
#else
void* saveSystemBlockAddress(); void conversationFlagTest(void*, s32);
#endif
void scriptTstConversationFlag(s32 a){ conversationFlagTest(saveSystemBlockAddress(), FE10_I2P(a)); }
