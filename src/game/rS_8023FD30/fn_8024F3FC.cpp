#include "game/names.h"
#include "game/rS_8023FD30/audio.h"

/* Sound player pools of the sound manager at lbl_8042E798. Each pool is a table of
   pointers, indexed by a signed byte and guarded by the manager's mutex. */
#if TARGET_PC
class SndObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isActive() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }       void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    int isReady() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }        void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void stop(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }     void setA(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); }     void setB(s32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); }     void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    int canSetB() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }      void fadeTo(f32 a0, f32 a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0, a1); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); }
    void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); }
    void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); }
    void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); }
    void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); }
    void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); }
    void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); }
    void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); }
    void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); }
    void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); }
    void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); }
    void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); }
    void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); }
    s64 startTime() { return fe10_vcall_vt<s64>(this, this->fe10_vt, 0x94); }      /* +0x94 */
    u8 pad04[8];
    FE10_P32(FE10_BP32(const char)) name;            /* +0x0C */
};
#else
class SndObj {
public:
    virtual void destroy(int);    /* +0x08 */
    virtual void v0C();
    virtual int isActive();       /* +0x10 */
    virtual void v14();
    virtual int isReady();        /* +0x18 */
    virtual void v1C();
    virtual void v20();
    virtual void stop(s32);     /* +0x24 */
    virtual void setA(s32);     /* +0x28 */
    virtual void setB(s32);     /* +0x2C */
    virtual void v30();
    virtual int canSetB();      /* +0x34 */
    virtual void fadeTo(f32, f32); /* +0x38 */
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
    virtual s64 startTime();      /* +0x94 */
    u8 pad04[8];
    const char** name;            /* +0x0C */
};
#endif

extern "C" {

#if TARGET_PC
/* Host: the four player pools hold host pointers; they are the shared host globals of
   sndmgr.h (port/rvl-extra/game_cxx.cpp), not the Wii words at lbl_8042ED88.. */
#define lbl_8042ED88 fe10_snd_sPoolA
#define lbl_8042ED98 fe10_snd_sPoolB
#define lbl_8042EDD8 fe10_snd_sPoolC
#define lbl_8042EE18 fe10_snd_sPoolD
#endif
extern SndObj* lbl_8042ED88[4];
extern SndObj* lbl_8042ED98[16];
extern SndObj* lbl_8042EDD8[16];
extern SndObj* lbl_8042EE18[4];
int fn_80291188(const char*, const char*);
s64 OSGetTime(void);

}

static inline SndObj* slotGet(SndMutex& m, SndObj** tbl, int n, int i) {
    SndObj* s;
    m.lock();
    s = 0;
    if ((s8)i >= 0 && (s8)i < n) {
        s = tbl[i];
    }
    m.unlock();
    return s;
}

#pragma use_lmw_stmw on
static inline SndObj* slotGetS(SndMutex& m, SndObj** tbl, int n, int i) {
    SndObj* s;
    m.lock();
    s = 0;
    if ((s8)i >= 0 && (s8)i < n) {
        s = tbl[(s8)i];
    }
    m.unlock();
    return s;
}

static inline SndObj* slotGetG(SndObj** tbl, int n, int i) {
    SndObj* s;
    SndMutex& m = lbl_8042E798;
    m.lock();
    s = 0;
    if ((s8)i >= 0 && (s8)i < n) {
        s = tbl[(s8)i];
    }
    m.unlock();
    return s;
}

extern "C" {

SndObj* soundBgmSlotGet(s8 i) {
    return slotGetG(lbl_8042ED88, 4, i);
}

SndObj* soundEnvSlotGet(s8 i) {
    return slotGetG(lbl_8042ED98, 16, i);
}

SndObj* soundSfxSlotGet(s8 i) {
    return slotGetG(lbl_8042EDD8, 16, i);
}

SndObj* soundVoiceSlotGet(s8 i) {
    return slotGetG(lbl_8042EE18, 4, i);
}

int soundBgmFindByName(const char*);
SndObj* soundBgmObjectByName(const char* name) {
    SndLock l(lbl_8042E798);
    SndObj* s;
    s32 i = soundBgmFindByName(name);
    if ((s8)i >= 0) {
        s = slotGetG(lbl_8042ED88, 4, i);
    } else {
        s = 0;
    }
    return s;
}

int soundSfxFindByName(const char*);
SndObj* soundSfxObjectByName(const char* name) {
    SndLock l(lbl_8042E798);
    SndObj* s;
    s32 i = soundSfxFindByName(name);
    if ((s8)i >= 0) {
        s = slotGetG(lbl_8042EDD8, 16, i);
    } else {
        s = 0;
    }
    return s;
}

int soundBgmFindByName(const char* name) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    for (s32 i = 0; i < 4; i++) {
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042ED88, 4, i);
        if (s != 0 && s->isReady() && s->isActive()) {
            if (name == 0 || fn_80291188(name, *s->name) == 0) {
                found = i;
                break;
            }
        }
    }
    return found;
}

int soundSfxFindByName(const char* name) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    for (s32 i = 0; i < 16; i++) {
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042EDD8, 16, i);
        if (s != 0 && s->isReady() && s->isActive()) {
            if (name == 0 || fn_80291188(name, *s->name) == 0) {
                found = i;
                break;
            }
        }
    }
    return found;
}

int soundVoiceFindByName(const char* name) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    for (s32 i = 0; i < 4; i++) {
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042EE18, 4, i);
        if (s != 0 && s->isReady() && s->isActive()) {
            if (name == 0 || fn_80291188(name, *s->name) == 0) {
                found = i;
                break;
            }
        }
    }
    return found;
}

int soundEnvOldestPlaying(const char* name) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    s64 best = OSGetTime();
    s32 i = 0;
loop:
    m = &lbl_8042E798;
    SndObj* s = slotGet(*m, lbl_8042ED98, 16, i);
    if (s != 0 && s->isReady() && s->isActive() && s->startTime() < best) {
        if (name == 0 || fn_80291188(name, *s->name) == 0) {
            found = i;
            best = s->startTime();
        }
    }
    i++;
    if (i < 16) goto loop;
    return found;
}

int soundSfxOldestPlaying(const char* name) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    s64 best = OSGetTime();
    s32 i = 0;
loop:
    m = &lbl_8042E798;
    SndObj* s = slotGet(*m, lbl_8042EDD8, 16, i);
    if (s != 0 && s->isReady() && s->isActive() && s->startTime() < best) {
        if (name == 0 || fn_80291188(name, *s->name) == 0) {
            found = i;
            best = s->startTime();
        }
    }
    i++;
    if (i < 16) goto loop;
    return found;
}

int soundVoiceOldestPlaying(const char* name) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    s64 best = OSGetTime();
    s32 i = 0;
loop:
    m = &lbl_8042E798;
    SndObj* s = slotGet(*m, lbl_8042EE18, 4, i);
    if (s != 0 && s->isReady() && s->isActive() && s->startTime() < best) {
        if (name == 0 || fn_80291188(name, *s->name) == 0) {
            found = i;
            best = s->startTime();
        }
    }
    i++;
    if (i < 4) goto loop;
    return found;
}

s8 soundEnvCountPlaying(const char* name) {
    SndMutex* m;
    s32 count;
    {
        SndLock l(lbl_8042E798);
        count = 0;
        s32 i = 0;
    loop:
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042ED98, 16, i);
        if (s != 0 && s->isReady() && s->isActive()) {
            if (name == 0 || fn_80291188(name, *s->name) == 0) {
                count++;
            }
        }
        i++;
        if (i < 16) goto loop;
    }
    return count;
}

s8 soundSfxCountPlaying(const char* name) {
    SndMutex* m;
    s32 count;
    {
        SndLock l(lbl_8042E798);
        count = 0;
        s32 i = 0;
    loop:
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042EDD8, 16, i);
        if (s != 0 && s->isReady() && s->isActive()) {
            if (name == 0 || fn_80291188(name, *s->name) == 0) {
                count++;
            }
        }
        i++;
        if (i < 16) goto loop;
    }
    return count;
}

s8 soundVoiceCountPlaying(const char* name) {
    SndMutex* m;
    s32 count;
    {
        SndLock l(lbl_8042E798);
        count = 0;
        s32 i = 0;
    loop:
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042EE18, 4, i);
        if (s != 0 && s->isReady() && s->isActive()) {
            if (name == 0 || fn_80291188(name, *s->name) == 0) {
                count++;
            }
        }
        i++;
        if (i < 4) goto loop;
    }
    return count;
}

int soundEnvFreeSlot(void) {
    SndMutex* m;
    SndMutex* m2;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    for (s32 i = 0; i < 16; i++) {
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042ED98, 16, i);
        if (slotGet(*m, lbl_8042ED98, 16, i) == 0) {
            found = i;
            break;
        }
        if (s->isActive() == 0) {
            m2 = &lbl_8042E798;
            m2->lock();
            if ((s8)i >= 0 && (s8)i < 16) {
                lbl_8042ED98[(s8)i] = 0;
            }
            m2->unlock();
            if (s) {
                if (s) {
                    s->destroy(1);
                }
            }
            found = i;
            break;
        }
    }
    return found;
}

int soundSfxFreeSlot(void) {
    SndMutex* m;
    SndMutex* m2;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    for (s32 i = 0; i < 16; i++) {
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042EDD8, 16, i);
        if (slotGet(*m, lbl_8042EDD8, 16, i) == 0) {
            found = i;
            break;
        }
        if (s->isActive() == 0) {
            m2 = &lbl_8042E798;
            m2->lock();
            if ((s8)i >= 0 && (s8)i < 16) {
                lbl_8042EDD8[(s8)i] = 0;
            }
            m2->unlock();
            if (s) {
                if (s) {
                    s->destroy(1);
                }
            }
            found = i;
            break;
        }
    }
    return found;
}

int soundVoiceFreeSlot(void) {
    SndMutex* m;
    SndMutex* m2;
    SndLock l(lbl_8042E798);
    s32 found = -1;
    for (s32 i = 0; i < 4; i++) {
        m = &lbl_8042E798;
        SndObj* s = slotGet(*m, lbl_8042EE18, 4, i);
        if (slotGet(*m, lbl_8042EE18, 4, i) == 0) {
            found = i;
            break;
        }
        if (s->isActive() == 0) {
            m2 = &lbl_8042E798;
            m2->lock();
            if ((s8)i >= 0 && (s8)i < 4) {
                lbl_8042EE18[(s8)i] = 0;
            }
            m2->unlock();
            if (s) {
                if (s) {
                    s->destroy(1);
                }
            }
            found = i;
            break;
        }
    }
    return found;
}

void soundBgmStopByName(const char* name, f32 ms) {
    s32 i;
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndMutex* m2;
    SndLock l(*m);
    i = soundBgmFindByName(name);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042ED88, 4, i);
        s->stop(ms);
        m2 = &lbl_8042E798;
        m2->lock();
        if ((s8)i >= 0 && (s8)i < 4) {
            lbl_8042ED88[(s8)i] = 0;
        }
        m2->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
}

void soundSfxStopByName(const char* name, f32 ms) {
    s32 i;
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndMutex* m2;
    SndLock l(*m);
    i = soundSfxFindByName(name);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042EDD8, 16, i);
        s->stop(ms);
        m2 = &lbl_8042E798;
        m2->lock();
        if ((s8)i >= 0 && (s8)i < 16) {
            lbl_8042EDD8[(s8)i] = 0;
        }
        m2->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
}

void soundVoiceStopByName(const char* name, f32 ms) {
    s32 i;
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndMutex* m2;
    SndLock l(*m);
    i = soundVoiceFindByName(name);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042EE18, 4, i);
        s->stop(ms);
        m2 = &lbl_8042E798;
        m2->lock();
        if ((s8)i >= 0 && (s8)i < 4) {
            lbl_8042EE18[(s8)i] = 0;
        }
        m2->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
}

void soundBgmStopInSlot(s32 i, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndMutex* m2;
    SndLock l(*m);
    s = slotGetS(*m, lbl_8042ED88, 4, i);
    if (s != 0 && s->isActive()) {
        s->stop(ms);
        m2 = &lbl_8042E798;
        m2->lock();
        if ((s8)i >= 0 && (s8)i < 4) {
            lbl_8042ED88[(s8)i] = 0;
        }
        m2->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
}

void soundBgmSlotMute(s32 i, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndLock l(*m);
    s = slotGetS(*m, lbl_8042ED88, 4, i);
    if (s != 0 && s->isActive()) {
        s->setA(ms);
    }
}

void soundBgmSlotUnmute(s32 i, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndLock l(*m);
    s = slotGetS(*m, lbl_8042ED88, 4, i);
    if (s != 0 && s->isActive() && s->canSetB()) {
        s->setB(ms);
    }
}

void soundBgmStopAll(f32 ms) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 i = 0;
loop:
    m = &lbl_8042E798;
    SndObj* s = slotGet(*m, lbl_8042ED88, 4, i);
    if (s != 0 && s->isActive()) {
        s->stop(ms);
        m->lock();
        if ((s8)i >= 0 && (s8)i < 4) {
            lbl_8042ED88[i] = 0;
        }
        m->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
    i++;
    if (i < 4) goto loop;
}

void soundSfxStopAll(f32 ms) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 i = 0;
loop:
    m = &lbl_8042E798;
    SndObj* s = slotGet(*m, lbl_8042EDD8, 16, i);
    if (s != 0 && s->isActive()) {
        s->stop(ms);
        m->lock();
        if ((s8)i >= 0 && (s8)i < 16) {
            lbl_8042EDD8[i] = 0;
        }
        m->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
    i++;
    if (i < 16) goto loop;
}

void soundVoiceStopAll(f32 ms) {
    SndMutex* m;
    SndLock l(lbl_8042E798);
    s32 i = 0;
loop:
    m = &lbl_8042E798;
    SndObj* s = slotGet(*m, lbl_8042EE18, 4, i);
    if (s != 0 && s->isActive()) {
        s->stop(ms);
        m->lock();
        if ((s8)i >= 0 && (s8)i < 4) {
            lbl_8042EE18[i] = 0;
        }
        m->unlock();
        if (s) {
            if (s) {
                s->destroy(1);
            }
        }
    }
    i++;
    if (i < 4) goto loop;
}

int soundBgmStartInSlot(s32, void*, f32);
int soundEnvStart(void*, f32);
int soundEnvStartAt(void*, void*, f32);
int soundSfxStartAt(void*, void*, f32);

int soundBgmStartInSlotWithLevels(s32 i, void* b, f32 vol, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndLock l(*m);
    i = soundBgmStartInSlot((s8)i, b, ms);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042ED88, 4, i);
        s->fadeTo(vol, 0.0f);
    }
    return i;
}

int soundEnvStartWithLevels(void* a, f32 vol, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndLock l(*m);
    s32 i = soundEnvStart(a, ms);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042ED98, 16, i);
        s->fadeTo(vol, 0.0f);
    }
    return i;
}

int soundEnvStartWithArgAndLevels(void* a, void* b, f32 vol, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndLock l(*m);
    s32 i = soundEnvStartAt(a, b, ms);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042ED98, 16, i);
        s->fadeTo(vol, 0.0f);
    }
    return i;
}

int soundSfxStartWithArgAndLevels(void* a, void* b, f32 vol, f32 ms) {
    SndObj* s;
    SndMutex* m = &lbl_8042E798;
    SndLock l(*m);
    s32 i = soundSfxStartAt(a, b, ms);
    if ((s8)i >= 0) {
        s = slotGetS(*m, lbl_8042EDD8, 16, i);
        s->fadeTo(vol, 0.0f);
    }
    return i;
}

}
