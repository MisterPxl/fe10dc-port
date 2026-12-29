#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: regs): tutorialArrowBobVerticalUpdate. Self-contained. Parent fn_800A3EFC.cpp with exported bodies removed plus the draft from wip/fn_800A3FA4.cpp; changed: y and x are read into locals before the stores (the original loads p->y before storing t->x). */
#include "game/rG_800A3D88/types.h"

extern "C" {

extern u8 lbl_804CB630;
extern const f32 lbl_804CD264;
extern const f32 lbl_804CD270;
extern const f32 lbl_804CD284;
extern const f32 lbl_804CD288;
extern const f32 lbl_804CD28C;
extern const f32 lbl_804CD298;
extern u8 lbl_80381E58[];
extern u8 lbl_80381E80[];
extern u8 lbl_80382100[];
extern u8 lbl_8038210C[];
extern u8 lbl_80382118[];
extern u8 lbl_80382138[];

void soundSfxStart(void*, f32);
void* messageTextResolve(void*);
s32 timeCycleMs(s32, s32);
double fn_80295940(double);
f32 rectFloatGet(void*, s32);
void* rectNodeFindByName(void*);
void* procCreate(void*, void*);
void* procFindByScript(void*);
void nodeDestroy(void*);
void gActorDestroy(void*);
u32 randStir();
void cameraAnglesFromDirection(void*);
void* battleMotionIndexByName(void*);
void fxSeqReplaceEntry(void*, void*, void*);
void fxSeqActorCreate(void*, void*, void*);
void soundRequestsFlushOne(void*);

struct Target {
    u8 pad[0x40];
    f32 x, y;
};

#if TARGET_PC
struct WobbleProc {
    u8 pad[0x18];
    FE10_P32(Target) target;
    u8 pad1c[0x30 - 0x1C];
    f32 x, y;
    s32 period;
    f32 amp;
};
#else
struct WobbleProc {
    u8 pad[0x18];
    Target* target;
    u8 pad1c[0x30 - 0x1C];
    f32 x, y;
    s32 period;
    f32 amp;
};
#endif

#if TARGET_PC
class Obj3C {
public:
    u8 pad0[4];
                                             
    VP16(a) VP8(b) VP4(c) virtual void d();                 
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void* getModel() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x08); }           
};
#else
class Obj3C {
public:
    u8 pad0[4];
    /* vptr at +4; first slot is vtable +8 */
    VP16(a) VP8(b) VP4(c) VP1(d) /* 0x08..0x78 */
    virtual void* getModel(); /* 0x7C */
};
#endif

#if TARGET_PC
struct Holder {
    u8 pad[0x3C];
    FE10_P32(Obj3C) obj;
};
#else
struct Holder {
    u8 pad[0x3C];
    Obj3C* obj;
};
#endif

struct Arg3A {
    u8 pad[0x3A];
    u8 b;
};
s32 tutorialMenuRowOnConfirm(void* self, Holder* h, Arg3A* a);

void* tutorialMenuReplayText();

void* tutorialMenuQuitText();

void* tutorialMenuContinueText();


struct Flags {
    u8 pad[0xC];
    u8 c, d;
};
void answerItemSetStyle(Flags* f, u8 v);

void styleClearFlags(Flags* f, u8 m);

void tutorialArrowBobRestore(WobbleProc* p);

void tutorialArrowBobStep(WobbleProc* p);


struct WobbleProc2 {
    u8 pad[0x38];
    s32 a;
    f32 b, c, d;
};
void scriptTut3SArrowUAnim(void* x, s32 a, s32 b);

void scriptTut3SArrowDAnim(void* x, s32 a, s32 b);

void scriptTut3SArrowABAnim(void* x, s32 a, s32 b);

void scriptTut3SArrowBCAnim(void* x, s32 a, s32 b);

void scriptTut3SArrowCAAnim(void* x, s32 a, s32 b);


} // extern "C"


#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800A3FA4.cpp ---- */
extern "C" {
void tutorialArrowBobVerticalUpdate(WobbleProc* p) {
    Target* t = p->target;
    f32 s = fn_80295940(lbl_804CD270 * ((f32)timeCycleMs(0, p->period) / (f32)p->period));
    f32 a = p->amp * s;
    f32 y = p->y + a;
    f32 x = p->x;
    t->x = x;
    t->y = y;
}

}
