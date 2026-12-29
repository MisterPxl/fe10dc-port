#include "game/names.h"
#include "game/rD_8008E3B4/types.h"

#pragma use_lmw_stmw on

void scriptRegisterCommand(const char* name, void* func, int nargs);
extern char lbl_80364968[];
#if TARGET_PC
FE10_PROTO int scriptEpilogue(void);
FE10_PROTO int scriptStaffRoll(void);
FE10_PROTO int scriptFinEffect(void);
FE10_PROTO int scriptWarRecord(void);
FE10_PROTO int scriptUnitRanking(void);
#else
void scriptEpilogue();
void scriptStaffRoll();
void scriptFinEffect();
void scriptWarRecord();
void scriptUnitRanking();
#endif

void scriptApiRegisterEpilogue(void)
{
    scriptRegisterCommand(lbl_80364968 + 0x14, scriptEpilogue, 0);
    scriptRegisterCommand(lbl_80364968 + 0x1d, scriptStaffRoll, 0);
    scriptRegisterCommand(lbl_80364968 + 0x27, scriptFinEffect, 0);
    scriptRegisterCommand(lbl_80364968 + 0x31, scriptWarRecord, 0);
    scriptRegisterCommand(lbl_80364968 + 0x3b, scriptUnitRanking, 0);
}
