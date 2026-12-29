#include "game/names.h"
/* Combat stats with bonus struct returned in registers, 801209D0..801278B8. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {
struct Bon7 {
    s8 v[7];
};
extern int skillTableHasName(void*, void*);
extern s16 unitEffectiveSkill(Unit*);
extern f32 unitBiorhythmValue(Unit*);
extern Bon7 unitBiorhythmBonus(Unit*, f32);
extern void bioParamRowPick(Bon7*, u8*, f32);
#if TARGET_PC
extern void fe10_scripts_biorhythm(void* u, f32 bio, s8* bonus);   /* script mods (port/mods): fe10.battle on_biorhythm */
#endif
extern void* lbl_804CA4F8;
extern void* lbl_804CA4FC;

static inline BOOL NoHit(Unit* b) {
    if (skillTableHasName(b->skills, lbl_804CA4F8)) {
        return 1;
    }
    return skillTableHasName(b->skills, lbl_804CA4FC);
}

#define HITF(name)                                                      \
u8 name(Unit* a, Unit* b) {                                             \
    int v;                                                              \
    if (NoHit(b)) {                                                     \
        return 0;                                                       \
    }                                                                   \
    v = unitEffectiveSkill(a);                                                 \
    f32 bio = unitBiorhythmValue(a);                                           \
    {                                                                   \
        Bon7 t = unitBiorhythmBonus(a, bio);                                   \
        int r = v / 2 + t.v[5];                                         \
        if (r > 100) {                                                  \
            r = 100;                                                    \
        }                                                               \
        if (r < 0) {                                                    \
            r = 0;                                                      \
        }                                                               \
        return r;                                                       \
    }                                                                   \
}

HITF(unitSkillBiorhythmRate)
HITF(unitLethalityRate)
HITF(unitBaneRate)

Bon7 unitBiorhythmBonus(Unit* u, f32 bio) {
    Bon7 t;
    bioParamRowPick(&t, u->skills, bio);
#if TARGET_PC
    fe10_scripts_biorhythm(u, bio, t.v);
#endif
    return t;
}

}
