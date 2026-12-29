#include "game/names.h"
/* unitAnimModeRefresh (17 of 158 words), unitAnimModeApply (7 of 157), unitAnimModeApplyByName (15 of 160): registers only. These three are the same inline, which unitModelStart also expands.
 * The original gives the Pick locals r30/r29 (Data1 r30); this version gives them the same register as k. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct AnimInfo { u8 pad[0x10]; FE10_P32(void) v10; } AnimInfo;
#else
typedef struct AnimInfo { u8 pad[0x10]; void* v10; } AnimInfo;
#endif
typedef struct CF2 { u8 pad[0x10]; u8 b10; u8 b11; } CF2;
#if TARGET_PC
typedef struct CData { u8 pad[0x10]; FE10_BP32(CF2) v10; } CData;
#else
typedef struct CData { u8 pad[0x10]; CF2* v10; } CData;
#endif

extern "C" {
extern CData* animRecordAt(int);
extern CData* residentRecordFindByName(const char*);
extern char* unitAnimSetName(MapUnit*);
extern void* unitEquippedWeaponSlot(MapUnit*);
extern int unitWeaponAnimKindId(void*, int);
extern void gActorReset(void*);
extern char* unitModelFilePathBuild(void*, int);
extern char* unitModelSkeletonPathBuild(void*);
extern char* unitModelBodyPathBuild(void*);
extern void* fileLoadByName(char*, int);
extern void gActorSkeletonReplace(void*, char*);
extern void gActorMaterialsReplace(void*, char*);
extern char* unitVoiceSheetPath(MapUnit*, u8);
extern void gActorSheetReplaceWithPaletteIndex(void*, char*, int);
extern void gActorBuffersAllocate(void*);
extern s16 unitEffectiveMaxHp(MapUnit*);
extern int unitStatusAnyActiveAlt(void*);
extern int unitAnimSlotHasEntry(void*, int, int);
extern void* unitAnimFilePathResolve(void*, int, int);
extern void gActorBlendDelete(void*);
extern void gActorClipSwap(void*, void*);
extern void unitAnimStateRebuild(MapUnit*);
extern int animModeIndexByName(const char*);
extern AnimInfo* gActorOwnerClip(void*);
extern void gAnimSetTime(void*, f32);
extern int gActorFindBoneByName(void*, const char*);
extern void gActorBonesShiftStateSet(void*, int);
extern void unitModelMaterialsSetup(MapUnit*);
extern void gActorSetAlpha(void*, u8);
extern void gActorSetDrawPriority(void*, int);
extern void gActorLightGroupSet(void*, u8);

#pragma pool_strings on
void pool_7ba4() {
    const char* volatile s;
    s = "zmap/common.tpl"; /* 0x0 */
    s = ""; /* 0x10 */
    s = "AID_DUMMY"; /* 0x11 */
    s = "sw"; /* 0x1b */
    s = "sp"; /* 0x1e */
    s = "ja"; /* 0x21 */
    s = "ax"; /* 0x24 */
    s = "ha"; /* 0x27 */
    s = "bw"; /* 0x2a */
    s = "ar"; /* 0x2d */
    s = "rd"; /* 0x30 */
    s = "bg"; /* 0x33 */
    s = "ex"; /* 0x36 */
    s = "long"; /* 0x39 */
    s = "short"; /* 0x3e */
    s = "m_haze"; /* 0x44 */
    s = "m_haze1"; /* 0x4b */
    s = "m_haze2"; /* 0x53 */
    s = "m_light1"; /* 0x5b */
    s = "\x8d""\\\x82""\xa6"""; /* 0x64 */
    s = "\x8e""\x80""\x96""S"; /* 0x69 */
    s = "root"; /* 0x6e */
    s = ""; /* 0x73 */
}

static inline CData* Data(MapUnit* m, char*& s, CData*& r) {
    if (m->unkDA >= 0) {
        return animRecordAt(m->unkDA);
    }
    s = unitAnimSetName(m);
    if (s == 0 || *s == 0) {
        return residentRecordFindByName("AID_DUMMY");
    }
    r = residentRecordFindByName(s);
    if (r == 0) {
        r = residentRecordFindByName("AID_DUMMY");
    }
    return r;
}
#if TARGET_PC
void fe10_bm_weapon_held(const void* m);   /* battlemodels.cpp */
#endif
static inline int Weapon(MapUnit* m) {
#if TARGET_PC   /* mod: in a fight the set is fixed, no lookup */
    if (m->unkD8 >= 0) fe10_bm_weapon_held(m);
#endif
    return m->unkD8 >= 0 ? m->unkD8 : unitWeaponAnimKindId(unitEquippedWeaponSlot(m), 0);
}
static inline int Pick(MapUnit* m, int& v, int& ok, char*& s, CData*& r) {
    v = m->unk114;
    if (v * 100 < unitEffectiveMaxHp(m) * 20) {
        ok = 1;
    } else {
        ok = unitStatusAnyActiveAlt(m->unk110);
    }
    if (ok && unitAnimSlotHasEntry(Data(m, s, r), Weapon(m), 2)) {
        return 2;
    }
    return 0;
}
#define SETANIM(m, k) \
    if (!(m->flags & 2)) return; \
    if (k < 0) k = Pick(m, v, ok, s1, r1); \
    m->unkDC = (UnitRef*)Data(m, s2, r2); \
    q = (u8*)m + 0x28; \
    e = Data(m, s3, r3); \
    p = unitAnimFilePathResolve(e, Weapon(m), k); \
    if (p) { \
        gActorBlendDelete(q); \
        gActorClipSwap(q, p); \
        m->unkC7 = k; \
        unitAnimStateRebuild(m); \
    }

void unitAnimModeRefresh(MapUnit* m) {
    /*P*/
    int k;
    int v;
    int ok;
    char* s1;
    CData* r1;
    char* s2;
    CData* r2;
    char* s3;
    CData* r3;
    void* q;
    void* p;
    CData* e;
    /*E*/
    k = m->unkC7;
    SETANIM(m, k)
}
void unitAnimModeApply(MapUnit* m, int k) {
    /*P*/
    int v;
    int ok;
    char* s1;
    CData* r1;
    char* s2;
    CData* r2;
    char* s3;
    CData* r3;
    void* q;
    void* p;
    CData* e;
    /*E*/
    SETANIM(m, k)
}
void unitAnimModeApplyByName(MapUnit* m, const char* st) {
    /*P*/
    int k;
    int v;
    int ok;
    char* s1;
    CData* r1;
    char* s2;
    CData* r2;
    char* s3;
    CData* r3;
    void* q;
    void* p;
    CData* e;
    /*E*/
    k = animModeIndexByName(st);
    SETANIM(m, k)
}
}
