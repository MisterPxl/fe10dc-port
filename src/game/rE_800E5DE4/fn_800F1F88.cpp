#include "game/names.h"
/* C++ TU: the virtual calls only schedule like the original (vtable slot
 * loaded straight into r12) when compiled as real C++ virtual calls. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

#if TARGET_PC
class SndMgr {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v00() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v04() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); }
    void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); }
    void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); }
    void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); }
    void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); }
    void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); }
    void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); }
    void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); }
    void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); }
    void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); }
    void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); }
    void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); }
    void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); }
    void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); }
    void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); }
    void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); }
    void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); }
    void v9C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); }
    void play(u16 id) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8, id); }
    void stop() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xAC); }
};
#else
class SndMgr {
public:
    /* 40 placeholder slots so play/stop land at vtable offsets 0xA8/0xAC */
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void play(u16 id);
    virtual void stop();
};
#endif

extern "C" {
extern SndMgr* lbl_804CB5B8;
int gActorHasEventId(u32*, int);
u16 gActorEventSlotValue(u32*, int);

BOOL animEventSlotValueCheck(u32* f) {
    u16 v;
    if (!f) {
        return 0;
    }
    if (gActorHasEventId(f, 0x2F)) {
        v = gActorEventSlotValue(f, 0x2F);
        if (v == 0) {
            lbl_804CB5B8->stop();
        } else {
            lbl_804CB5B8->play(v);
        }
        return 1;
    }
    return 0;
}
}
