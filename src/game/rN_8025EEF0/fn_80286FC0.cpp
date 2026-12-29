#include "game/names.h"
/* Item preview model draw */
#include "game/rN_8025EEF0/prim2d.h"
#if TARGET_PC
#include "fe10/calm.h"
#endif

struct Vec3 { f32 x, y, z; };
struct Mtx34 { f32 m[3][4]; };

extern "C" {

void fn_80312654(Mtx34* m, int axis, f32 a);
void fn_80312378(Mtx34* a, Mtx34* b, Mtx34* c);
void fn_80312954(Mtx34* a, Mtx34* b, f32 x, f32 y, f32 z);
void fn_803128E0(Mtx34* a, void* b, f32 x, f32 y, f32 z);
Vec3 unitModelCardOffset(void* a, f32 s);
void gActorSetRgb(void* m, int r, int g, int b);
void gActorSetAlpha(void* m, int a);
void gActorSetAltAlpha(void* m, int a);
void gAnimClockAdvance(void* m);
void gActorPoseUpdate(void* m);
void unitModelHideListedParts(void* a, void* m);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void* f, void* m);
#endif
void gModelDrawAllLayers(void* p);
void screenDepthResetFull(void);

void recordRoomUnitModelPlace(void* const* p, f32 a, f32 b) {
    void* o;
    u8* mdl;
    Vec3 v;
    Mtx34 m2;
    Mtx34 m1;
#if TARGET_PC   /* the caller's Pair is Wii layout (recordRoomDrawRecords): two 32-bit window addresses */
    o = fe10_p32(((const u32*)p)[0]);
#else
    o = p[0];
#endif
    fn_80312654(&m1, 0x79, -0.5235988f);
    fn_80312654(&m2, 0x78, 3.6651914f);
    fn_80312378(&m2, &m1, &m2);
    fn_80312954(&m2, &m2, 4.0f, 4.0f, 4.0f);
#if TARGET_PC
    mdl = (u8*)fe10_p32(((const u32*)p)[1]);
    v = unitModelCardOffset(fe10_p32(((const volatile u32*)p)[0]), 1.0f);
#else
    mdl = (u8*)p[1];
    v = unitModelCardOffset(*(void* volatile*)p, 1.0f);
#endif
    fn_803128E0(&m2, mdl + 0x10, a + v.x, b + v.y, 200.0f);
    gActorSetRgb(mdl, 0x80, 0x80, 0x80);
    gActorSetAlpha(mdl, 0xFF);
    gActorSetAltAlpha(mdl, 0xFF);
#if TARGET_PC
    fe10_calm_step(mdl);   /* standing model in a list */
#else
    gAnimClockAdvance(mdl);
#endif
    gActorPoseUpdate(mdl);
    if (o != 0) {
        unitModelHideListedParts(o, mdl);
    }
    gfxDrawBegin(0xB);
    drawStateCallbackSet(gModelDrawAllLayers, mdl);
    gfxDrawEnd();
    gfxDrawBegin(0xB);
    drawStateCallbackSet(screenDepthResetFull, 0);
    gfxDrawEnd();
}

}
