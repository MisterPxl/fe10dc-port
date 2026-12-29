#include "game/names.h"
/* unitModelStart: functionally equal (regs, 17 of 585 words differ in registers only). From wip/fn_800F6AEC_r14.cpp with the gAnimSetTime argument corrected to -1.0f. */
/* NEAR MISS: unitModelStart, registers only: k and w want r28, the third Data result r27. The checker score also counts the pool label differences. See NOTES.md round 14. */
/* unitModelStart: same length and layout, 48 of 585 words differ in registers only. Everything else is right.
 * fl is r27 (r26 in the original), w is r26 (r28), and k/Data/Pick locals inside SetAnim take r26 instead of r27/r28. Declaration order of w has no effect. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct AnimInfo { u8 pad[0x10]; FE10_P32(void) v10; } AnimInfo;
#else
typedef struct AnimInfo { u8 pad[0x10]; void* v10; } AnimInfo;
#endif
typedef struct CF2 { u8 pad[0x10]; u8 b10; u8 b11; } CF2;
#if TARGET_PC
typedef struct CData { u8 pad[0x10]; FE10_BP32(CF2) v10; } CData;   /* character data file: big-endian */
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
#define SA(k, n, PK) \
    if (m->flags & 2) { \
        PK; \
        m->unkDC = (UnitRef*)Data(m, sb##n, rb##n); \
        q##n = (u8*)m + 0x28; \
        e##n = Data(m, sc##n, rc##n); \
        p##n = unitAnimFilePathResolve(e##n, Weapon(m), k); \
        if (p##n) { \
            gActorBlendDelete(q##n); \
            gActorClipSwap(q##n, p##n); \
            m->unkC7 = k; \
            unitAnimStateRebuild(m); \
        } \
    }
#define PKN(k, n) if (k < 0) k = Pick(m, v##n, ok##n, sa##n, ra##n)
#pragma pool_strings off
#pragma pool_strings on
#if TARGET_PC
extern void unitFigureMatrixUpdate(MapUnit* m);
extern void fe10_battle_model_loaded(const void* unit, const void* charData);
#endif
void unitModelStart(MapUnit* m, u32 fl) {
    /*P*/
    CData* d;
    void* mdl;
    u8 w;
    int k1;
    int k2;
    int k3;
    int i;
    CData* r0;
    char* s0;
    int v1;
    int ok1;
    char* sa1;
    CData* ra1;
    char* sb1;
    CData* rb1;
    char* sc1;
    CData* rc1;
    void* q1;
    const char** q;
    void* p1;
    CData* e1;
    int v2;
    int ok2;
    char* sa2;
    CData* ra2;
    char* sb2;
    CData* rb2;
    char* sc2;
    CData* rc2;
    void* q2;
    void* p2;
    CData* e2;
    int v3;
    int ok3;
    char* sa3;
    CData* ra3;
    char* sb3;
    CData* rb3;
    char* sc3;
    CData* rc3;
    void* q3;
    void* p3;
    CData* e3;
    void* qq;
    AnimInfo* aa;
/*E*/
    if (*(volatile u16*)&m->flags & 2) return;
    m->flags = (m->flags & 0xFFFE) | 2;
    {
        d = Data(m, s0, r0);
        mdl = m->model;
        m->unkDC = (UnitRef*)d;
        fl |= 0x40;
        w = m->unkF4->unk8;
        gActorReset(mdl);
        m->unkE0 = fileLoadByName(unitModelFilePathBuild(d, -1), fl);
        gActorSkeletonReplace(mdl, unitModelSkeletonPathBuild(d));
        gActorMaterialsReplace(mdl, unitModelBodyPathBuild(d));
        gActorSheetReplaceWithPaletteIndex(mdl, unitVoiceSheetPath(m, w), fl);
        gActorBuffersAllocate(mdl);
        if (m->flags & 0x10) {
            if (d->v10->b10 & 8) {
                k1 = animModeIndexByName("\x8d""\\\x82""\xa6""");
                SA(k1, 1, PKN(k1, 1))
            } else {
                k2 = animModeIndexByName("\x8e""\x80""\x96""S");
                SA(k2, 2, PKN(k2, 2))
                if (m->flags & 2) {
                    qq = (u8*)m + 0x28;
                    aa = gActorOwnerClip(qq);
                    if (aa && aa->v10 == 0) gAnimSetTime(qq, -1.0f);
                }
            }
            m->flags &= ~0x10;
        } else {
            SA(k3, 3, k3 = Pick(m, v3, ok3, sa3, ra3))
        }
        *(u32*)mdl |= 0x2040;
        { f32 z = 0.0f; m->offX = z; m->offY = z; m->offZ = z; }
        m->unkC6 = d->v10->b11;
        m->unkC8 = gActorFindBoneByName(mdl, "root");
        {
#pragma pool_strings off
            const char* tbl[] = {"s1", "s2", "s3", "s4"};
#pragma pool_strings on
            q = tbl;
            for (i = 0; i < 4; i++, q++) {
                m->joints[10 + i] = gActorFindBoneByName(mdl, *q);
            }
        }
        gActorBonesShiftStateSet(mdl, 1);
        unitModelMaterialsSetup(m);
        gActorSetAlpha(m->model, 0);
        gActorSetDrawPriority(mdl, 0x8E);
        gActorLightGroupSet(m->model, 1);
#if TARGET_PC
        fe10_battle_model_loaded(m, d);   /* mod battle models: the size belongs to this model */
        unitFigureMatrixUpdate(m);
#endif
    }
}
}
