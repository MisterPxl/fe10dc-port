/* game_cxx.cpp: host definitions of game C++ methods that no compilable game file
 * defines (P3, docs/port/P3_BOOT.md 4). Each class declaration repeats the one in the game
 * header named in the comment (same member order, so the clang layout is the one the game
 * code compiled against).
 */
#include <stdint.h>

extern "C" {
void OSInitMutex(void* m);
void OSLockMutex(void* m);
void OSUnlockMutex(void* m);
int OSTryLockMutex(void* m);
}
typedef uint8_t u8;

/* rS sndmgr.h. Wii: the inlined constructor in __sinit soundManagerObjectsStaticInit stores the vtable
   lbl_80380888 {mutexObjectLock lock, mutexObjectTryLock try-lock, mutexObjectUnlock unlock} at +0 and calls
   OSInitMutex(this + 4). The host keeps the same behaviour with a host vtable (the m2c
   bodies fn_800773xx take `this` as s32 and cannot run on the host). The OSMutex is the
   first bytes of `pad` (os_rvl keeps the mutex state in a side table keyed by address). */
class SndLockable {
public:
    SndLockable();
    virtual void lock();   /* +0x08 */
    virtual void v0C();
    virtual void unlock(); /* +0x10 */
    u8 pad[0x5C];
};
SndLockable::SndLockable() { OSInitMutex(pad); }
void SndLockable::lock() { OSLockMutex(pad); }
void SndLockable::v0C() { OSTryLockMutex(pad); }
void SndLockable::unlock() { OSUnlockMutex(pad); }

class SndCmdLock {
public:
    SndCmdLock();
    virtual void lock();
    virtual void v0C();
    virtual void unlock();
    u8 pad[0x1C];
};
SndCmdLock::SndCmdLock() { OSInitMutex(pad); }
void SndCmdLock::lock() { OSLockMutex(pad); }
void SndCmdLock::v0C() { OSTryLockMutex(pad); }
void SndCmdLock::unlock() { OSUnlockMutex(pad); }

/* rS wip/r22/fn_8024C57C.cpp: Elem18::Reset is the Wii function clearRecordMarkEmpty (x8 = -1),
   called through a pointer to member; no compilable file defines it */
typedef int8_t s8;
struct Elem18 {
    u8 pad0[8];
    s8 x8;
    u8 pad9[0xF];
    void Reset();
};
void Elem18::Reset() { x8 = -1; }
/* rS fn_80244D90.cpp: `LogE::clear` is that file's placeholder name for the same pointer to
   member (lbl_8039110C = {0, -1, clearRecordMarkEmpty}); the save log entries are the 0x18-byte Elem18 */
struct LogE {
    void clear();
};
void LogE::clear() { ((Elem18*)this)->Reset(); }

/* rS sound manager: the player pools (Wii lbl_8042ED88.., 32-bit slots) hold host pointers on
   the host; one shared copy for every file that names them (sndmgr.h, equiv soundSystemInit) */
extern "C" {
void* fe10_snd_sPoolA[4];
void* fe10_snd_sPoolB[16];
void* fe10_snd_sPoolC[16];
void* fe10_snd_sPoolD[4];
}
