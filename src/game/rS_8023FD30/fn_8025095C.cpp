#include "game/rS_8023FD30/audio.h"

/* Volume faders of the sound manager. One per category plus per-channel arrays. */
struct SndFader {
    s32 t;
    s32 frames;
    f32 cur;
    f32 from;
    f32 to;
};

extern "C" {

#if TARGET_PC
/* views of the sound manager block (audio.h SND_AT): soundParamsRampUpdate and soundBgmRampValue read
   these faders at lbl_8042E798 + 0x6E0.. (sndmgr.h) */
typedef SndFader fe10_t_sndChan[8];
#define lbl_8042EE78 SND_AT(SndFader, 0x6E0)
#define lbl_8042EE8C SND_AT(SndFader, 0x6F4)
#define lbl_8042EEA0 SND_AT(SndFader, 0x708)
#define lbl_8042EEB4 SND_AT(SndFader, 0x71C)
#define lbl_8042EEC8 SND_AT(SndFader, 0x730)
#define lbl_8042EEDC SND_AT(SndFader, 0x744)
#define lbl_8042EEF0 SND_AT(fe10_t_sndChan, 0x758)
#define lbl_8042EF90 SND_AT(fe10_t_sndChan, 0x7F8)
#define lbl_8042F030 SND_AT(fe10_t_sndChan, 0x898)
#define lbl_8042F0D0 SND_AT(fe10_t_sndChan, 0x938)
#else
extern SndFader lbl_8042EE78;
extern SndFader lbl_8042EE8C;
extern SndFader lbl_8042EEA0;
extern SndFader lbl_8042EEB4;
extern SndFader lbl_8042EEC8;
extern SndFader lbl_8042EEDC;
extern SndFader lbl_8042EEF0[8];
extern SndFader lbl_8042EF90[8];
extern SndFader lbl_8042F030[8];
extern SndFader lbl_8042F0D0[8];
#endif

#define FADE_SET(addr, fd) \
    void fn_##addr(f32 target, f32 ms) { \
        SndMutex& m = lbl_8042E798; \
        m.lock(); \
        fd.t = 0; \
        fd.frames = ms / 16.666666f; \
        fd.from = fd.cur; \
        fd.to = target; \
        m.unlock(); \
    }

FADE_SET(8025095C, lbl_8042EE78)
FADE_SET(80250A08, lbl_8042EE8C)
FADE_SET(80250AB4, lbl_8042EEA0)
FADE_SET(80250B60, lbl_8042EEB4)
FADE_SET(80250C0C, lbl_8042EEC8)
FADE_SET(80250CB8, lbl_8042EEDC)

#define FADE_SET_I(addr, arr) \
    void fn_##addr(s8 i, f32 target, f32 ms) { \
        SndMutex& m = lbl_8042E798; \
        m.lock(); \
        if (i >= 0 && i < 8) { \
            arr[i].t = 0; \
            arr[i].frames = ms / 16.666666f; \
            arr[i].from = arr[i].cur; \
            arr[i].to = target; \
        } \
        m.unlock(); \
    }

FADE_SET_I(80250D64, lbl_8042EEF0)
FADE_SET_I(80250E38, lbl_8042EF90)
FADE_SET_I(80250F0C, lbl_8042F030)
FADE_SET_I(80250FE0, lbl_8042F0D0)

}
