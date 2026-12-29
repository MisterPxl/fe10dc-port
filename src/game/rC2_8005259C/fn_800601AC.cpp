#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int dialogDD0Slot20BackCode(void) {
    return helpWindowIsOpen(lbl_8041EB20) ? 0x40 : 0x10;
}
