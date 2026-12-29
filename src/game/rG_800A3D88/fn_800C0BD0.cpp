#include "game/names.h"
#include "game/rG_800A3D88/types.h"
extern "C" {
struct C4 { u8 r, g, b, a; };
struct Ef2 { u8 p[0x50]; u8 m50; u8 p51[5]; s16 m56; };
#if TARGET_PC
struct Eg { u8 p[0x34]; FE10_P32(void) m34; FE10_P32(void) m38; u8 p3c[4]; FE10_P32(Ef2) m40; };
#else
struct Eg { u8 p[0x34]; void* m34; void* m38; u8 p3c[4]; Ef2* m40; };
#endif
u8 fxKindForMode(void*, int);
#if TARGET_PC
FE10_PROTO Ef2* trailCreateFromBonePair(void*, ptr32<const void>, int, Eg*);
#else
Ef2* trailCreateFromBonePair(void*, const char*, int, Eg*);
#endif
#if TARGET_PC
FE10_PROTO void trailColourSet(Ef2*, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80177FCC(a0, a1) trailColourSet(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
void trailColourSet(Ef2*, C4*);
#endif
void trailRebuildSelect(Ef2*, int);
f32 battleSetupValue(const char*);
s16 floatToFixedS16(f32);
void trailSetMaxSegments(Ef2*, int);
void trailSetStepsPerSegment(Ef2*, int);
#if TARGET_PC
FE10_PROTO void procAutoSpawn(ptr32<const void>, Ef2*);
#else
void procAutoSpawn(void*, Ef2*);
#endif
void fxWeaponTrailUpdate(void*);
extern char lbl_80365B64[];
extern C4 lbl_804CD4AC;
static inline const char* Nm(Eg* e) {
    if (e->m34 == NULL) return NULL;
    switch (fxKindForMode(e->m38, -1)) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 14: case 15:
        return lbl_80365B64 + 0xB7;
    case 0: case 9: case 12: case 13: return NULL;
    default: return NULL;
    }
}
void fxWeaponTrailCreate(Eg* e, int a) {
    Ef2* q;
    if (e->m40 != NULL) return;
    const char* n = Nm(e);
    if (n != NULL) {
        e->m40 = trailCreateFromBonePair(e->m34, n, 1, e);
        if (e->m40 != NULL) {
            C4 c = lbl_804CD4AC;
            trailColourSet(e->m40, &c);
            trailRebuildSelect(e->m40, 1);
            f32 t = battleSetupValue(lbl_80365B64 + 0xBA);
            q = e->m40;
            q->m56 = floatToFixedS16(t);
            if (a != 0) {
                e->m40->m50 |= 0x20;
            } else {
                trailSetMaxSegments(e->m40, 0x18);
                trailSetStepsPerSegment(e->m40, 8);
                procAutoSpawn((void*)fxWeaponTrailUpdate, e->m40);
            }
        }
    }
}
int gActorHasEventId(void*, int);
s16 gActorEventSlotValue(void*, int);
void trailProcStop(Ef2*);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Eg3_m3c { u8 p[0x30]; FE10_P32(void) m30; };
struct Eg3 { u8 p[0x34]; FE10_P32(void) m34; FE10_P32(void) m38; FE10_P32(Eg3_m3c) m3c; FE10_P32(Ef2) m40; };
#else
struct Eg3 { u8 p[0x34]; void* m34; void* m38; struct { u8 p[0x30]; void* m30; }* m3c; Ef2* m40; };
#endif
#define KILL(e) if ((e)->m40 != NULL) { trailProcStop((e)->m40); (e)->m40 = NULL; }
void fxWeaponTrailStepByEvent(Eg3* e) {
    if (e->m34 == NULL) return;
    void* m = e->m3c->m30;
    if (gActorHasEventId(m, 0x50) != 0) {
        switch (fxKindForMode(e->m38, -1)) {
        case 0xF:
            if (gActorEventSlotValue(m, 0x50) != 0) fxWeaponTrailCreate((Eg*)e, 0);
            break;
        case 10: case 11:
            if (gActorEventSlotValue(m, 0x50) == 0) fxWeaponTrailCreate((Eg*)e, 0);
            break;
        default:
            fxWeaponTrailCreate((Eg*)e, 0);
            break;
        }
    }
    if (gActorHasEventId(m, 0x51) != 0) {
        switch (fxKindForMode(e->m38, -1)) {
        case 0xF:
            if (gActorEventSlotValue(m, 0x51) != 0) KILL(e);
            break;
        case 10: case 11:
            if (gActorEventSlotValue(m, 0x51) == 0) KILL(e);
            break;
        default:
            KILL(e);
            break;
        }
    }
}
}
