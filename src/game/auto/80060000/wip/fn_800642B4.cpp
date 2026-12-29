#include "game/names.h"
/* Six words differ: yes and inner-loop counter registers are exchanged. */
#pragma use_lmw_stmw on
extern "C" {
struct Flags { int pad; unsigned int flags; };
Flags* itemSlotAttrsPtr(void*);
#if TARGET_PC
struct Slot { int pad; FE10_P32(void) item; unsigned char p8[0x24]; unsigned char enabled; unsigned char p2d[3]; };
#else
struct Slot { int pad; void* item; unsigned char p8[0x24]; unsigned char enabled; unsigned char p2d[3]; };
#endif
extern Slot lbl_803CB4D0[2][7];
struct O { unsigned char pad[0x40]; unsigned char a,b,pad42[2],mode; };
static inline void update(O* o) {
 /*P*/
 Slot* p;
 Slot* row;
 int j;
 int i;
 int yes;
/*E*/
 o->b=0; o->a=0;
 row=lbl_803CB4D0[0];
 for(i=0;i<2;i++,row+=7) {
  p=row;
  for(j=0;j<7;j++,p++) {
   if(o->mode) {
    yes=0;
    if(p->item) { if(itemSlotAttrsPtr(&p->item)->flags&0x60) yes=1; }
    p->enabled=yes;
   } else p->enabled=p->item!=0;
  }
 }
}
void tradeSelectBegin(O* o) { update(o); }
}
