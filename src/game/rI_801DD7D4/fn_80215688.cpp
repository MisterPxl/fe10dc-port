#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
extern "C" {
void* unitListWindowEntryAtCursor(void*);
void* uiTaskWindowFindById(void*, int, int);
void* unitFindSupportTargetUnit(void*);
u8* messageWindowBuildYesNo(const char*, const char*);
u8* menuNodeCreate(void*, void*, int);
s8 unitSupportIndexOfUnit(void*, void*);
int unitSupportAtThreshold(void*, int);
u8 unitSupportRankAt(void*, int);
void* nodeTableAt(int);
void menuNodeRebuildRows(void*);
#if TARGET_PC
struct WV { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58, a0); } };
#else
struct WV { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(int); };
#endif
#if TARGET_PC
struct H1 { u8 p[0x44]; FE10_P32(void) x44; FE10_P32(void) x48; };
#else
struct H1 { u8 p[0x44]; void* x44; void* x48; };
#endif
/* Places the earlier strings of the file's pool so later offsets are right. Not original code here. */
void dummy1(const char** p) {
    *p = "MESS_SUPPORT_ASK_SELUNIT";
    *p = "";
    *p = "MESS_SUPPORT_HELP00";
    *p = "MH_SUPPORT_NOSUPPORT_NG";
    *p = "SFX_SYS_SELECT1";
    *p = "SFX_SYS_CANCEL1";
    *p = "MESS_SUPPORT_ASK_TGTUNIT";
    *p = "MESS_SUPPORT_HELP01";
    *p = "MH_SUPPORT_NOUNIT_NG";
    *p = "MH_SUPPORT_NOREL_NG";
}
static inline u8* mkD(const char* a, const char* b) { return messageWindowBuildYesNo(a, b); }
static inline void setHelp(void* o, const char* const& s) {
    u8* w = (u8*)uiTaskWindowFindById(o, -0x1000, 0);
#if TARGET_PC
    if (w != NULL) *(u32*)(w + 0x64) = fe10_c32((const void*)s);   /* help text: 32-bit slot */
#else
    if (w != NULL) *(const char**)(w + 0x64) = s;
#endif
}
void supportTalkAskOpen(H1* o) {
    void* c;
    void* d;
    u8* t;
    u8* m;
    c = unitListWindowEntryAtCursor(o->x44);
    d = unitListWindowEntryAtCursor(o->x48);
    t = (u8*)uiTaskWindowFindById(o, 0x80, 0);
    if (unitFindSupportTargetUnit(c) == d) {
#if TARGET_PC
        *(u32*)(t + 0x40) = fe10_c32((const void*)("MESS_SUPPORT_ASK_TGTUNIT"));
#else
        *(const char**)(t + 0x40) = "MESS_SUPPORT_ASK_TGTUNIT";
#endif
        u8* b = mkD("MMM_SUP_UP", "MMM_SUP_DEL");
        *(s16*)(b + 0xa) = 0x1b;
        b[0x24] = 1;
        *(s16*)(b + 0xc) = 0xe0;
        *(s16*)(b + 8) = 0x168;
        m = menuNodeCreate(b, o, 0);
        s8 k = unitSupportIndexOfUnit(c, d);
        if (unitSupportAtThreshold(c, k) == 0 || unitSupportRankAt(c, k) == 3) {
#if TARGET_PC   /* proc +0x34: 32-bit object slot */
            ((WV*)fe10_p32(*(u32*)((u8*)nodeTableAt(m[0x40]) + 0x34)))->v58(2);
            ((WV*)fe10_p32(*(u32*)((u8*)nodeTableAt(m[0x41]) + 0x34)))->v58(1);
#else
            ((WV*)*(void**)((u8*)nodeTableAt(m[0x40]) + 0x34))->v58(2);
            ((WV*)*(void**)((u8*)nodeTableAt(m[0x41]) + 0x34))->v58(1);
#endif
            menuNodeRebuildRows(m);
        }
    } else {
#if TARGET_PC
        *(u32*)(t + 0x40) = fe10_c32((const void*)("MESS_SUPPORT_ASK_ON"));
#else
        *(const char**)(t + 0x40) = "MESS_SUPPORT_ASK_ON";
#endif
        u8* b = messageWindowBuildYesNo(0, 0);
        *(s16*)(b + 8) = 0x180;
        *(s16*)(b + 0xa) = 0x1b;
        b[0x24] = 1;
        menuNodeCreate(b, o, 0);
    }
    setHelp(o, "MESS_COMMON_HELP00");
}
}
