#include "game/names.h"
/* Dispatch the low two state bits to the process transition. */
extern "C" {
struct State { unsigned char pad[0x34]; unsigned short flags; };
void procScriptGotoState(void*,int);
void warpEffectChainStateStep(State* p) {
 switch(p->flags & 3) {
 case 0: case 1: procScriptGotoState(p,1);break;
 case 2: procScriptGotoState(p,2);break;
 }
}
}
