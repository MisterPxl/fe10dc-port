#include "game/names.h"
#include "game/rules.h"
/* Weapon rank gain, 8012C260. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern s16 unitWeaponRankAdjust(Unit*, int, int);
extern s16 difficultyWeaponExpPercent(void);
extern s16 weaponExpToRankFloor(int);
extern void* lbl_804CA67C;
static inline s16 Lv(s16 r) { return weaponExpToRankFloor(r); }
static inline s16 Rk(const Unit* u, int i) { return u->s2D4[i]; }
static inline s16 Rk2(Unit* u, u8 i) { return u->s2D4[i]; }
static inline void Wk(Unit* u, u8 i, s16 v) { u->s2D4[i] = v; }
BOOL unitGainWeaponExp(Unit* u, u8* it) {
    u8 i = it[0x12];
    s16 old = unitWeaponRankAdjust(u, i, ((const Unit*)u)->s2D4[i]);
    s16 now;
    s16 g;
    int v;
    if (old >= 0x14b) return 0;
    if (skillTableHasName(u->skills, lbl_804CA67C)) g = it[0x1a] * 2; else g = it[0x1a];
    v = (s16)(old + (s16)((f32)g * ((f32)difficultyWeaponExpPercent() / 100.0f)));
#if TARGET_PC
    v = old + fe10_rule_weapon_exp(u, v - old);
#endif
    if (v > 0x14b) v = 0x14b;
    now = unitWeaponRankAdjust(u, i, v);
    u->s2D4[i] = now;
    old = weaponExpToRankFloor(old); now = weaponExpToRankFloor(now); return old != now;
}
}
