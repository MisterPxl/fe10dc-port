#include "game/names.h"
/* Show the disabled-entry hint or create the command process. */
#pragma use_lmw_stmw on
struct Base { int value; };
#if TARGET_PC
struct Widget : Base { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60); } int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); } };
#else
struct Widget : Base { virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(); virtual int v64(); };
#endif
#if TARGET_PC
struct Parent { unsigned char pad[0x3c]; FE10_P32(Widget) widget; };
#else
struct Parent { unsigned char pad[0x3c]; Widget* widget; };
#endif
struct Entry { unsigned char pad[0x30]; short x,y; unsigned char p34[5]; unsigned char disabled; };
extern "C" {
extern char lbl_80379300[];
extern char lbl_80379048[];
const char* messageTextResolve(const char*);
void helpWindowOpenForMessage(int,int,const char*,Parent*);
void* spriteCreateActive(void*,void*);
int menuSelectMapIntr(void*,Parent* parent,Entry* entry) {
 /*P*/
 int wy;
 const char* text;
 short y;
 short x;
 Widget* w;
 int wx;
/*E*/
 if(entry->disabled) {
  text=messageTextResolve(lbl_80379300);
  w=parent->widget;
  y=entry->y;
  x=entry->x;
  wy=(short)w->v64();
  wx=(short)w->v60();
  helpWindowOpenForMessage(wx+x,wy+y,text,parent);
  return 0;
 }
 spriteCreateActive(lbl_80379048,parent);
 return 4;
}
}
