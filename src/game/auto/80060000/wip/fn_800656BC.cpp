#include "game/names.h"
/* WIP: 6 of 189 words differ; size and references match.
 * Availability outer counter wants r29 (currently r28); Boolean wants r28
 * (currently r29). Offsets: 0x10C, 0x12C, 0x14C, 0x150, 0x17C, 0x184.
 */
extern "C" {
typedef unsigned char u8;
struct F { int pad; unsigned int flags; };
struct Slot {short x,y;u8 item[0x28];u8 enabled,pad[3];};
#if TARGET_PC
struct O {u8 pad[0x28];short state;u8 p2a[6];FE10_P32(u8) a;FE10_P32(u8) b;short x38,x3a;u8 side,index,oldSide,oldIndex,flag,phase,x42,mode,filter,x45,p46[2];FE10_P32(void) child;};
#else
struct O {u8 pad[0x28];short state;u8 p2a[6];u8* a;u8* b;short x38,x3a;u8 side,index,oldSide,oldIndex,flag,phase,x42,mode,filter,x45,p46[2];void* child;};
#endif
extern Slot lbl_803CB4D0[2][7];
#if TARGET_PC
struct Context {FE10_P32(u8) a;FE10_P32(u8) b;u8 pad8[4];u8 mode,padD,index;};
#else
struct Context {u8* a;u8* b;u8 pad8[4];u8 mode,padD,index;};
#endif
extern Context lbl_803CA870;
extern u8 lbl_803CAB38[],lbl_8037F800[],lbl_8037F8E4[];
extern char lbl_804CA380[8];
extern float lbl_804CCF54,lbl_804CCF88,lbl_804CCF8C;
#if TARGET_PC
struct Pad { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88, a0); } };
#else
struct Pad { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(int); };
#endif
extern Pad* lbl_804CB5B8;
O* spriteCreateActive(void*,void*);
void itemSlotAssign(void*,void*);
void unitRefreshTransformItemFlag(void*);
F* itemSlotAttrsPtr(void*);
void ctrlInfoStripStartHideNow();
void* heapAllocActive(int,const char*,int);
void* textEffectCtor(void*);
void captionPanelSetPosition(void*,float,float,float);
void captionPanelSetLabel(void*,const void*);
void procScriptGotoState(void*,int);
#if TARGET_PC   /* item pointer is a 32-bit slot: an 8-byte read also took uses/flags (+4..+7) */
#define ITEMP(it) (*(unsigned int*)(it))
#else
#define ITEMP(it) (*(void**)(it))
#endif
static inline int find(int row) {
 Slot* p=lbl_803CB4D0[0];int i=0;
 for(;;p++,i++) {if(i>=7){i=-1;break;}if(p[row*7].enabled)break;} return i;
}
void mapMenuTradeOpen(void* parent) {
/*P*/
 O* o;
 int j;
 int x;
 int i;
 Slot* p;
 Slot* row2;
 Slot* p2;
 Slot* row;
 int y;
 int off;
/*E*/
 o=spriteCreateActive(lbl_8037F800,parent);
 u8* a=lbl_803CA870.a;u8* b=lbl_803CA870.b;o->a=a;o->b=b;
 o->x3a=-1;o->x38=-1;o->mode=0;o->flag=0;
 row=lbl_803CB4D0[0];x=0x26;
 for(i=0;i<2;i++,row+=7){
 p=row;j=0;y=0x77;off=0;
 for(;j<7;j++,p++,y+=0x1c,off+=0x28) {
 p->x=x;p->y=y;if(i)p->x+=0x12a;
 if(i)itemSlotAssign(p->item,o->b+off+0x1bc);else itemSlotAssign(p->item,o->a+off+0x1bc);
 }}
 o->filter=0;unitRefreshTransformItemFlag(o->a);unitRefreshTransformItemFlag(o->b);
 row2=lbl_803CB4D0[0];
 for(x=0;x<2;x++,row2+=7){p2=row2;for(j=0;j<7;j++,p2++){
 if(o->filter){i=0;if(ITEMP(p2->item)){if(itemSlotAttrsPtr(p2->item)->flags&0x60)i=1;}p2->enabled=i;}
 else p2->enabled=ITEMP(p2->item)!=0;
 }}
 o->side=0;o->index=find(0);if((signed char)o->index<0){o->side=1;o->index=find(1);}
 o->oldSide=0;o->oldIndex=0;ctrlInfoStripStartHideNow();lbl_803CAB38[0x92c]=15;
 void* m=heapAllocActive(0x30,lbl_804CA380,0);if(m)m=textEffectCtor(m);o->child=m;
 captionPanelSetPosition(m,lbl_804CCF54,lbl_804CCF88,lbl_804CCF8C);captionPanelSetLabel(o->child,lbl_8037F8E4);
 o->phase=1;o->state=4;o->x45=0x9a;o->x42=0;
 if(lbl_803CA870.mode==0x29){lbl_804CB5B8->v88(0x400);o->side=0;o->index=lbl_803CA870.index;procScriptGotoState(o,3);}
}
}
