#include "game/names.h"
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
#if TARGET_PC
FE10_PROTO ptr32<void> battleMotionIndexByName(void*);
#else
void* battleMotionIndexByName(void*);
#endif
#if TARGET_PC
FE10_PROTO void fxSeqReplaceEntry(void*, void*, ptr32<const void>);
#else
void fxSeqReplaceEntry(void*, void*, void*);
#endif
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
class Obj3C {   /* MWCC vptr at +4, getModel = slot 0x7C */
public:
    u8 pad0[4];
    uint32_t fe10_vt;
    void* getModel() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x7C); }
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

s32 tutorialMenuRowOnConfirm(void* self, Holder* h, Arg3A* a) {
    lbl_804CB630 = a->b;
    if (h->obj->getModel()) {
        soundSfxStart(h->obj->getModel(), lbl_804CD264);
    }
    return 5;
}

void* tutorialMenuReplayText() { return messageTextResolve(lbl_80382100); }
void* tutorialMenuQuitText() { return messageTextResolve(lbl_8038210C); }
void* tutorialMenuContinueText() { return messageTextResolve(lbl_80382118); }

struct Flags {
    u8 pad[0xC];
    u8 c, d;
};

void answerItemSetStyle(Flags* f, u8 v) { f->c = v; }
void styleClearFlags(Flags* f, u8 m) { f->d &= ~m; }

void tutorialArrowBobRestore(WobbleProc* p) {
    Target* t = p->target;
    f32 y = p->y;
    t->x = p->x;
    t->y = y;
}

void tutorialArrowBobStep(WobbleProc* p) {
    Target* t = p->target;
    p->x = rectFloatGet(t, 0);
    p->y = rectFloatGet(t, 1);
}

struct WobbleProc2 {
    u8 pad[0x38];
    s32 a;
    f32 b, c, d;
};

void scriptTut3SArrowUAnim(void* x, s32 a, s32 b) {
    void* o = rectNodeFindByName(x);
    if (o != NULL) {
        WobbleProc2* p = (WobbleProc2*)procCreate(lbl_80381E58, o);
        p->a = a;
        p->b = -b;
    }
}

void scriptTut3SArrowDAnim(void* x, s32 a, s32 b) {
    void* o = rectNodeFindByName(x);
    if (o != NULL) {
        WobbleProc2* p = (WobbleProc2*)procCreate(lbl_80381E58, o);
        p->a = a;
        p->b = b;
    }
}

void scriptTut3SArrowABAnim(void* x, s32 a, s32 b) {
    void* o = rectNodeFindByName(x);
    if (o != NULL) {
        WobbleProc2* p = (WobbleProc2*)procCreate(lbl_80381E80, o);
        p->a = a;
        p->b = b;
        p->c = lbl_804CD284;
        p->d = lbl_804CD284;
    }
}

void scriptTut3SArrowBCAnim(void* x, s32 a, s32 b) {
    void* o = rectNodeFindByName(x);
    if (o != NULL) {
        WobbleProc2* p = (WobbleProc2*)procCreate(lbl_80381E80, o);
        p->a = a;
        p->b = b;
        p->c = lbl_804CD288;
        p->d = lbl_804CD264;
    }
}

void scriptTut3SArrowCAAnim(void* x, s32 a, s32 b) {
    void* o = rectNodeFindByName(x);
    if (o != NULL) {
        WobbleProc2* p = (WobbleProc2*)procCreate(lbl_80381E80, o);
        p->a = a;
        p->b = b;
        p->c = lbl_804CD284;
        p->d = lbl_804CD28C;
    }
}

} // extern "C"
