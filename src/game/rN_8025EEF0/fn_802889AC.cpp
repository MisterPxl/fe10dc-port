#include "game/names.h"
// Create the process with a normal call and return, as in the original.
#pragma push
#pragma optimize_tail_call off
extern "C" {
extern unsigned char lbl_80392D50[];
void* spriteCreateActive(void*, void*);

void resultReportSpawn(void* parent) {
    spriteCreateActive(lbl_80392D50, parent);
}
}
#pragma pop
