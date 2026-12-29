#include "game/names.h"
/* animEventSoundPlay: functionally equal (renamed, 18 of 96 words differ in registers only). Written in round 18 as C++ (reference parameter and assignment copies), although its neighbours in fn_800F080C.c are C. Evs() and the declaration order only set the entry schedule. */
/* animEventSoundPlay: plays the up to four sound events of a model (ids at +0x8C, with a condition word:
   1000 = only while the frame counter is not negative, 2000 = only while it is not positive) at the
   position of its "se" joint, or at (x, y, z) when it has none. Below z = -1000 the sound is not positional. */
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct SeEv { u16 id; u16 cond; } SeEv;
typedef struct SeHost { u8 pad[0x5C]; f32 frame; u8 pad60[0x2C]; SeEv ev[4]; } SeHost;

extern "C" {
extern u8 lbl_803674B4[];
extern u32 animEventTagResolve(u32 id);
extern int gActorFindBoneByName(void*, char*);
extern Vec gActorBoneWorldPosition(void*, int);
#if TARGET_PC
extern FE10_PROTO void soundSfxStartAt(p32arg, const Vec&, f32);
extern FE10_PROTO void soundSfxStart(p32arg, f32);
#else
extern void soundSfxStartAt(u32, const Vec&, f32);
extern void soundSfxStart(u32, f32);
#endif

static inline void SePlay(u32 s, const Vec& v) {
    Vec w;
    w = v;
    soundSfxStartAt(s, w, 0.0f);
}
static inline SeEv* Evs(SeHost* h) { return h->ev; }
static inline char* Base() { return (char*)lbl_803674B4; }
void animEventSoundPlay(f32 x, f32 y, f32 z, SeHost* h) {
    SeEv* e = Evs(h);
    char* base = (char*)lbl_803674B4;
    f32 lim = -1000.0f;
    f32 zero = 0.0f;
    int i;
    for (i = 0; i < 4; i++, e++) {
        u32 s = animEventTagResolve(e->id);
        if (s) {
            if (e->cond == 1000 && h->frame < zero) continue;
            if (e->cond == 2000 && h->frame > zero) continue;
            {
                Vec p;
                int j;
                p.x = x;
                p.y = y;
                p.z = z;
                j = gActorFindBoneByName(h, base + 0x592);
                if (j >= 0) {
                    p = gActorBoneWorldPosition(h, j);
                }
                if (p.z > lim) {
                    SePlay(s, p);
                } else {
                    soundSfxStart(s, 0.0f);
                }
            }
        }
    }
}
}
