#include "game/names.h"
#include "game/rS_8023FD30/audio.h"

extern "C" {

int fn_8031F6BC(void*);
void fn_8031FF98(void*);
void fn_802B24A8(void);
void fn_802B15D8(void*);
void* fn_8029C7D8(void);
void fn_8029CF8C(void*, s32);
int fn_8029D084(void*);
void fn_8029D870(void*);
void fn_802B2524(void);
extern u8 lbl_804CBFF0;
#if TARGET_PC
FE10_PROTO void fn_8030E3F4(ptr32<const void>, void*);
#else
void fn_8030E3F4(void*, void*);
#endif
extern void* lbl_804CBFDC;
extern char lbl_803916C0[];
extern char lbl_80391540[];
extern char lbl_803913C0[];
extern char lbl_80391240[];
extern char lbl_80391780[];

#if TARGET_PC
#define SND_SETVT(p, v) FE10_SETVT(p, v)
#else
#define SND_SETVT(p, v) *(void**)p = v
#endif
#if TARGET_PC
class SndBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void stop() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }     void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void shutdown() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } /* +0x14 */
};
#else
class SndBase {
public:
    virtual void v08();
    virtual void stop();     /* +0x0C */
    virtual void v10();
    virtual void shutdown(); /* +0x14 */
};
#endif

/* Destructors of the four sound player classes. The vtable is stored by hand. */
#define PLAYER_DTOR(addr, vtbl) \
    SndBase* fn_##addr(SndBase* self, s32 del) { \
        if (self != 0) { \
            SND_SETVT(self, vtbl); \
            self->stop(); \
            if ((u8*)self + 0x5c != 0) { \
                fn_802B15D8((u8*)self + 0x5c); \
            } \
            if (self != 0) { \
                SND_SETVT(self, lbl_80391780); \
                self->shutdown(); \
            } \
            if (del > 0) { \
                SndLock l(lbl_8042E798); \
                fn_8030E3F4(lbl_804CBFDC, self); \
            } \
        } \
        return self; \
    }

void soundWorkerThreadShutdown(void) {
    SndLock l(lbl_8042E798);
    if (fn_8031F6BC(lbl_8042F1B0) == 0) {
        fn_8031FF98(lbl_8042F1B0);
    }
    fn_802B24A8();
}

void soundHandleDetachKindA(u8* p) {
    SndLock l(lbl_8042E798);
    fn_802B15D8(p + 0x5c);
}

PLAYER_DTOR(8024D898, lbl_803916C0)
PLAYER_DTOR(8024D9F0, lbl_80391540)
void soundHandleDetachKindB(u8* p) {
    SndLock l(lbl_8042E798);
    fn_802B15D8(p + 0x5c);
}
PLAYER_DTOR(8024DB48, lbl_803913C0)
void soundHandleDetachKindC(u8* p) {
    SndLock l(lbl_8042E798);
    fn_802B15D8(p + 0x5c);
}
PLAYER_DTOR(8024DCA0, lbl_80391240)
void soundHandleDetachKindD(u8* p) {
    SndLock l(lbl_8042E798);
    fn_802B15D8(p + 0x5c);
}

void soundSetOutputMode(s32 a) {
    SndLock l(lbl_8042E798);
    fn_8029CF8C(fn_8029C7D8(), a);
}

int soundOutputModeGetLocked(void) {
    SndLock l(lbl_8042E798);
    return fn_8029D084(fn_8029C7D8());
}

void soundPrepareResetLocked(void) {
    SndLock l(lbl_8042E798);
    fn_8029D870(fn_8029C7D8());
    lbl_804CBFF0 = 1;
}

void soundWaitResetReadyLocked(void) {
    SndLock l(lbl_8042E798);
    fn_802B2524();
}

}
