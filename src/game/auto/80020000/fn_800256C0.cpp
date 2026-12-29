#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class VObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    s32 vcall() { return fe10_vcall_vt<s32>(this, this->fe10_vt, 0x48); }
};
#else
class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual s32 vcall();
};
#endif
extern "C" {
void procScriptGotoState(s8*,s32);
#if TARGET_PC
FE10_PROTO p32ret messageTextResolve(u8*, ...);
#else
s32 messageTextResolve(u8*,u8*);
#endif
void sysMessWinRequestClose();
extern u8 lbl_80361260[0xa8];
extern VObj *lbl_804CB5B8;
extern s32 lbl_804CB700;

void cardStatusCorruptWaitClose(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x34) = messageTextResolve(lbl_80361260 + 0x2C, lbl_80361260);
    if (lbl_804CB5B8->vcall() & 0xC00) {
        sysMessWinRequestClose();
        lbl_804CB700 &= 0xFFDFFEFF;
        procScriptGotoState(arg0, 6);
    }
}


}
