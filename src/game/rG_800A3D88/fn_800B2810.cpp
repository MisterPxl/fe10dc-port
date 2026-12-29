#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle character: face the opponent and step back by a tuned distance.
extern "C" {
struct Vec { f32 x, y, z; };
struct ChrU { u8 p[0x44]; Vec m44; u8 p50[4]; u8 m54; u8 p55[3]; s16 m58; };
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
f32 battleSetupValue(const char*);
s16 floatToFixedS16(f32);
void fxEntityPoseRefresh(ChrU*, int);
void fxEntityStartPositionSet(ChrU* c, int k, f32 v) {
    if (0.0f == v) {
        switch (k) {
        case 0:
            v = battleSetupValue(STR(0x114));
            break;
        case 1:
            v = battleSetupValue(STR(0x11F));
            break;
        case 2:
            v = battleSetupValue(STR(0x12A));
            break;
        case 3:
            v = battleSetupValue(STR(0x135));
            break;
        case 4:
            v = battleSetupValue(STR(0x140));
            break;
        default:
            v = battleSetupValue(STR(0x114));
            break;
        }
    }
    f32 m = -v;
    f32 a = 90.0f;
    if ((int)c->m54 == 1) {
        a *= -1.0f;
        m *= -1.0f;
    }
    c->m58 = floatToFixedS16(a);
    fxEntityPoseRefresh(c, 1);
    c->m44.x = m;
    c->m44.y = 0.0f;
    c->m44.z = 0.0f;
    fxEntityPoseRefresh(c, 1);
}
}
