#include "game/names.h"
/* Apply both rows of seven slots, update units, then clear temporary slots. */
#pragma use_lmw_stmw on
extern "C" {
struct Slot { int x; unsigned char item[0x28]; unsigned char enabled,pad[3]; };
extern Slot lbl_803CB4D0[2][7];
extern unsigned char lbl_803CA870[];
extern unsigned char lbl_804CB728;
#if TARGET_PC
struct O { unsigned char pad[0x28]; short state; unsigned char p2a[6]; FE10_P32(void) a;FE10_P32(void) b;unsigned char p38[9];unsigned char phase,p42,mode; };
#else
struct O { unsigned char pad[0x28]; short state; unsigned char p2a[6]; void* a;void* b;unsigned char p38[9];unsigned char phase,p42,mode; };
#endif
void actionStateSet(void*,int);
void unitSetItemSlot(void*,unsigned char,void*);
int unitEquippedWeaponIndex(void*);
void unitEquipWeapon(void*,int);
void unitAccessorySlotIndexNone(void*);
void itemSlotClear(void*);
void tradeStep4(O* o) {
 /*P*/
 Slot* row;
 unsigned char* q;
 Slot* p;
 Slot* first;
 int z;
 int k;
 int i;
 int j;
/*E*/
 if(!o->mode) {actionStateSet(lbl_803CA870,0x24);lbl_804CB728=9;}
 else {
 first=lbl_803CB4D0[0];q=lbl_803CB4D0[1][0].item;
 for(k=0;k<7;first++,q+=0x30,k++) {unitSetItemSlot(o->a,k,first->item);unitSetItemSlot(o->b,k,q);}
 if((signed char)unitEquippedWeaponIndex(o->a)<0)unitEquipWeapon(o->a,-1);
 unitAccessorySlotIndexNone(o->a);
 if((signed char)unitEquippedWeaponIndex(o->b)<0)unitEquipWeapon(o->b,-1);
 unitAccessorySlotIndexNone(o->b);
 lbl_804CB728=5;
 }
 o->phase=2;o->state=4;
 row=lbl_803CB4D0[0];z=0;
 for(i=0;i<2;i++,row+=7){p=row;for(j=0;j<7;j++,p++){itemSlotClear(p->item);p->enabled=z;}}
}
}
