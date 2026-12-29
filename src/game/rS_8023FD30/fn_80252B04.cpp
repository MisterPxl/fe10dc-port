#include "game/names.h"
#include "game/rS_8023FD30/audio.h"
/* Sound thread main loop, and setting one value on every player of pool A. */
#if TARGET_PC
class SndObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isActive() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    int isReady() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void setA(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); }
};
#else
class SndObj {
public:
    virtual void destroy(int);
    virtual void v0C();
    virtual int isActive();
    virtual void v14();
    virtual int isReady();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setA(s32);
};
#endif
extern "C" {
#if TARGET_PC
#define lbl_8042ED88 fe10_snd_sPoolA   /* host pool (see fn_8024F3FC.cpp) */
#endif
extern SndObj* lbl_8042ED88[];
void soundBgmPauseAll(f32 v) {
    /*P*/
    SndObj* s;
    SndObj** q;
    SndMutex* m;
    s32 i;
/*E*/
    SndLock l(lbl_8042E798);
    q = lbl_8042ED88;
    i = 0;
loop:
    m = &lbl_8042E798;
    {
        m->lock();
        s = 0;
        if ((s8)i >= 0 && (s8)i < 4) s = *q;
        m->unlock();
        if (s != 0 && s->isActive()) {
            s->setA((s32)v);
        }
        i++;
        q++;
    if (i < 4) goto loop;
    }
}
}
