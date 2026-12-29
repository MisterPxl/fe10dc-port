#ifndef RS_8023FD30_SNDMGR_H
#define RS_8023FD30_SNDMGR_H
#include "game/rS_8023FD30/types.h"
#include "game/rS_8023FD30/sndlit.h"

/* The sound manager's state, written as the file statics the original seems to have used.
   CodeWarrior pools statics of one file behind a shared base register, which is what the
   `addi rN, rBase, 0x0` in the original comes from. sMutex is at lbl_8042E798. */
/* The two locks: classes with virtual functions (vtable pointer at +0, OSMutex at +4). The
   original constructs them in the unit's __sinit (soundManagerObjectsStaticInit, hand-written). So that the block
   needs no compiler-made constructor, the storage is a POD (SndLockRaw) and sMutex/sCmdMutex
   name it through the class type, which keeps the virtual calls as the original makes them. */
struct SndLockRaw {
    void* vt;
    u8 mutex[0x18];        /* OSMutex */
};

class SndLockable {
public:
    virtual void lock();   /* +0x08 */
    virtual void v0C();
    virtual void unlock(); /* +0x10 */
    u8 mutex[0x18];
};

#if TARGET_PC
class SndPlayer {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isActive() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    int isReady() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }     void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void stop(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }    void setA(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); }    void setB(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); }    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    int canSetB() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }     /* +0x34 */
    u8 pad04[8];
    FE10_P32(FE10_BP32(const char)) name;         /* +0x0C */
};
#else
class SndPlayer {
public:
    virtual void destroy(int); /* +0x08 */
    virtual void v0C();
    virtual int isActive();    /* +0x10 */
    virtual void v14();
    virtual int isReady();     /* +0x18 */
    virtual void v1C();
    virtual void v20();
    virtual void stop(s32);    /* +0x24 */
    virtual void setA(s32);    /* +0x28 */
    virtual void setB(s32);    /* +0x2C */
    virtual void v30();
    virtual int canSetB();     /* +0x34 */
    u8 pad04[8];
    const char** name;         /* +0x0C */
};
#endif

struct SndFader {
    s32 t;
    s32 frames;
    f32 cur;
    f32 from;
    f32 to;
};

/* A queued command for the sound thread. */
struct SndCmd {
    u8 type;
    s8 busy;
    s8 cancel;
    u8 pad03;
    s32 result;
    u32 id;
    u32 arg;
};

class SndCmdLock {
public:
    virtual void lock();
    virtual void v0C();
    virtual void unlock();
    u8 mutex[0x18];
};

#if TARGET_PC
/* Host: the statics of the Wii sound-manager unit are one object, lbl_8042E798 (also named
   by soundManagerObjectsStaticInit, soundFlagBitTestLocked, ...); every file that includes this header must see the same
   memory, so they are views of it (offsets as on the Wii). The player pools keep host
   pointers (8 bytes) and stay per-file statics. */
extern "C" u8 fe10_snd_base[] FE10_ASM_SYM("lbl_8042E798");   /* = lbl_8042E798 */
#define sMutex (*(SndLockable*)(fe10_snd_base + 0x0))
/* P4 merge: the names main's fn_8025EBF0.cpp (__sinit) uses for the same block */
#define sMutexRaw (*(SndLockRaw*)(fe10_snd_base + 0x0))
typedef u32 fe10_t_sChain3[3];
typedef u32 fe10_t_sChain4[4];
#define sChain01C (*(fe10_t_sChain3*)(fe10_snd_base + 0x1C))
typedef u8 fe10_t_sHeap[0x54 - 0x28];
#define sHeap (*(fe10_t_sHeap*)(fe10_snd_base + 0x28))
#define sChain054 (*(fe10_t_sChain3*)(fe10_snd_base + 0x54))
#define sChain088 (*(fe10_t_sChain4*)(fe10_snd_base + 0x88))
#define sChain0F0 (*(fe10_t_sChain3*)(fe10_snd_base + 0xF0))
#define sChain288 (*(fe10_t_sChain3*)(fe10_snd_base + 0x288))
#define sChain380 (*(fe10_t_sChain3*)(fe10_snd_base + 0x380))
typedef u8 fe10_t_sEffA[0x518 - 0x38C];
#define sEffA (*(fe10_t_sEffA*)(fe10_snd_base + 0x38C))
#define sChain518 (*(fe10_t_sChain3*)(fe10_snd_base + 0x518))
typedef u8 fe10_t_sEffB[0x5F0 - 0x524];
#define sEffB (*(fe10_t_sEffB*)(fe10_snd_base + 0x524))
#define sCmdMutexRaw (*(SndLockRaw*)(fe10_snd_base + 0x1DB0))
typedef u8 fe10_t_sMember60[0x98 - 0x60];
#define sMember60 (*(fe10_t_sMember60*)(fe10_snd_base + 0x60))
typedef u8 fe10_t_sPad098[0xFC - 0x98];
#define sPad098 (*(fe10_t_sPad098*)(fe10_snd_base + 0x98))
typedef u8 fe10_t_sGroups[0x288 - 0xFC];
#define sGroups (*(fe10_t_sGroups*)(fe10_snd_base + 0xFC))
typedef u8 fe10_t_sPad288[0xC];
#define sPad288 (*(fe10_t_sPad288*)(fe10_snd_base + 0x288))
typedef u8 fe10_t_sEffect[0x5F0 - 0x294];
#define sEffect (*(fe10_t_sEffect*)(fe10_snd_base + 0x294))
#define sPoolA fe10_snd_sPoolA
extern "C" SndPlayer* fe10_snd_sPoolA[4];
#define sPoolB fe10_snd_sPoolB
extern "C" SndPlayer* fe10_snd_sPoolB[16];
#define sPoolC fe10_snd_sPoolC
extern "C" SndPlayer* fe10_snd_sPoolC[16];
#define sPoolD fe10_snd_sPoolD
extern "C" SndPlayer* fe10_snd_sPoolD[4];
#define sFaderDefault (*(SndFader*)(fe10_snd_base + 0x690))
#define sFader6A4 (*(SndFader*)(fe10_snd_base + 0x6A4))
#define sFader6B8 (*(SndFader*)(fe10_snd_base + 0x6B8))
#define sFader6CC (*(SndFader*)(fe10_snd_base + 0x6CC))
#define sFader6E0 (*(SndFader*)(fe10_snd_base + 0x6E0))
#define sFader6F4 (*(SndFader*)(fe10_snd_base + 0x6F4))
#define sFader708 (*(SndFader*)(fe10_snd_base + 0x708))
#define sFader71C (*(SndFader*)(fe10_snd_base + 0x71C))
#define sFader730 (*(SndFader*)(fe10_snd_base + 0x730))
#define sFader744 (*(SndFader*)(fe10_snd_base + 0x744))
typedef SndFader fe10_t_sChanA[8];
#define sChanA (*(fe10_t_sChanA*)(fe10_snd_base + 0x758))
typedef SndFader fe10_t_sChanB[8];
#define sChanB (*(fe10_t_sChanB*)(fe10_snd_base + 0x7F8))
typedef SndFader fe10_t_sChanC[8];
#define sChanC (*(fe10_t_sChanC*)(fe10_snd_base + 0x898))
typedef SndFader fe10_t_sChanD[8];
#define sChanD (*(fe10_t_sChanD*)(fe10_snd_base + 0x938))
#define sFader9D8 (*(SndFader*)(fe10_snd_base + 0x9D8))
#define sFader9EC (*(SndFader*)(fe10_snd_base + 0x9EC))
#define sFaderA00 (*(SndFader*)(fe10_snd_base + 0xA00))
typedef u8 fe10_t_sPadA14[0x1D30 - 0xA14];
#define sPadA14 (*(fe10_t_sPadA14*)(fe10_snd_base + 0xA14))
typedef u8 fe10_t_sCmdQueue[0x1DB0 - 0x1D30];
#define sCmdQueue (*(fe10_t_sCmdQueue*)(fe10_snd_base + 0x1D30))
#define sCmdMutex (*(SndCmdLock*)(fe10_snd_base + 0x1DB0))
typedef SndCmd fe10_t_sCmds[24];
#define sCmds (*(fe10_t_sCmds*)(fe10_snd_base + 0x1DD0))
typedef u8 fe10_t_sPad1F50[0x1000];
#define sPad1F50 (*(fe10_t_sPad1F50*)(fe10_snd_base + 0x1F50))
#else
/* The block at lbl_8042E798 ("...bss.0" of every file including this header), in the
   original's order. The sChain... arrays are the compiler's destructor-chain records that
   soundManagerObjectsStaticInit (__sinit) registers; the byte arrays stand for library objects whose classes are
   not declared here.
   The objects that start at a symbols.txt label are global and carry that label as their name,
   so that a generated TU that also holds the files declaring them `extern` (audio.h, the
   pools/faders of fn_8024F3FC.cpp, fn_8025095C.cpp, ...) defines each label once, and so that
   soundWorkerThreadMain (outside the link unit) finds lbl_8042E798. MWCC pools globals and statics of one
   section alike (same code as all statics). lbl_8042E798 sits in a namespace because audio.h
   declares it with its class type at global scope (MWCC accepts the other declaration there).
   force_active: the whole block must stay in the object (MWLD keeps every symbol of an
   object's .bss once code references "...bss.0", and drops unreferenced statics otherwise; the
   statics only asm functions use would be dropped and shift the rest). */
#pragma push
#pragma force_active on
namespace sndmgr_bss {
extern "C" {
SndLockRaw lbl_8042E798;            /* +0x000 sMutexRaw */
}
}
#define sMutexRaw sndmgr_bss::lbl_8042E798
static u32 sChain01C[3];            /* +0x01C */
static u8 sHeap[0x54 - 0x28];       /* +0x028 */
static u32 sChain054[3];            /* +0x054 */
static u8 sMember60[0x88 - 0x60];   /* +0x060 passed to fn_802AB9E4 */
static u32 sChain088[4];            /* +0x088 */
extern "C" {
u8 lbl_8042E830[0xF0 - 0x98];       /* +0x098 sPad098 */
}
#define sPad098 lbl_8042E830
static u32 sChain0F0[3];            /* +0x0F0 */
extern "C" {
u8 lbl_8042E894[0x288 - 0xFC];      /* +0x0FC sGroups; size not 8-divisible or it aligns to 8 */
}
#define sGroups lbl_8042E894
static u32 sChain288[3];            /* +0x288 */
static u8 sEffect[0x380 - 0x294];   /* +0x294 effect object (fields at +0x8, +0xC, +0xE0..) */
static u32 sChain380[3];            /* +0x380 */
extern "C" {
u8 lbl_8042EB24[0x518 - 0x38C];     /* +0x38C sEffA */
}
#define sEffA lbl_8042EB24
static u32 sChain518[3];            /* +0x518 */
extern "C" {
u8 lbl_8042ECBC[0x5F0 - 0x524];     /* +0x524 sEffB */
SndPlayer* lbl_8042ED88[4];         /* +0x5F0 sPoolA */
SndPlayer* lbl_8042ED98[16];        /* +0x600 sPoolB */
SndPlayer* lbl_8042EDD8[16];        /* +0x640 sPoolC */
SndPlayer* lbl_8042EE18[4];         /* +0x680 sPoolD */
}
#define sEffB lbl_8042ECBC
#define sPoolA lbl_8042ED88
#define sPoolB lbl_8042ED98
#define sPoolC lbl_8042EDD8
#define sPoolD lbl_8042EE18
static SndFader sFaderDefault;      /* +0x690 */
static SndFader sFader6A4;          /* +0x6A4 */
static SndFader sFader6B8;          /* +0x6B8 */
static SndFader sFader6CC;          /* +0x6CC */
extern "C" {
SndFader lbl_8042EE78;              /* +0x6E0 */
SndFader lbl_8042EE8C;              /* +0x6F4 */
SndFader lbl_8042EEA0;              /* +0x708 */
SndFader lbl_8042EEB4;              /* +0x71C */
SndFader lbl_8042EEC8;              /* +0x730 */
SndFader lbl_8042EEDC;              /* +0x744 */
SndFader lbl_8042EEF0[8];           /* +0x758 sChanA */
SndFader lbl_8042EF90[8];           /* +0x7F8 sChanB */
SndFader lbl_8042F030[8];           /* +0x898 sChanC */
SndFader lbl_8042F0D0[8];           /* +0x938 sChanD */
SndFader lbl_8042F170;              /* +0x9D8 */
SndFader lbl_8042F184;              /* +0x9EC */
SndFader lbl_8042F198;              /* +0xA00 */
u8 lbl_8042F1B0[0x1D30 - 0xA18];    /* +0xA18 thread and its stack (8-aligned: +0xA14 is padding) */
}
#define sFader6E0 lbl_8042EE78
#define sFader6F4 lbl_8042EE8C
#define sFader708 lbl_8042EEA0
#define sFader71C lbl_8042EEB4
#define sFader730 lbl_8042EEC8
#define sFader744 lbl_8042EEDC
#define sChanA lbl_8042EEF0
#define sChanB lbl_8042EF90
#define sChanC lbl_8042F030
#define sChanD lbl_8042F0D0
#define sFader9D8 lbl_8042F170
#define sFader9EC lbl_8042F184
#define sFaderA00 lbl_8042F198
static u8 sCmdQueue[0x1DB0 - 0x1D30]; /* +0x1D30 OSMessageQueue and its buffer */
extern "C" {
SndLockRaw lbl_80430548;            /* +0x1DB0 sCmdMutexRaw */
SndCmd lbl_80430568[24];            /* +0x1DD0 sCmds (8-aligned) */
}
#define sCmdMutexRaw lbl_80430548
#define sCmds lbl_80430568
#pragma pop
#define sMutex (*(SndLockable*)&sMutexRaw)
#define sCmdMutex (*(SndCmdLock*)&sCmdMutexRaw)
#endif

extern "C" {
extern char lbl_80391888[];
}

struct SndCmdGuard {
    void* vt;
    SndCmdLock* m;
    SndCmdGuard(SndCmdLock& x) {
        vt = lbl_80391888;
        m = &x;
        x.lock();
    }
    ~SndCmdGuard() {
        vt = lbl_80391888;
        m->unlock();
    }
};

struct SndGuard {
    void* vt;
    SndLockable* m;
    SndGuard(SndLockable& x) {
        vt = lbl_80391888;
        m = &x;
        x.lock();
    }
    ~SndGuard() {
        vt = lbl_80391888;
        m->unlock();
    }
};

#endif
