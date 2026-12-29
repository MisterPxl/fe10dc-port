#include "game/names.h"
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

static inline CData* Data(MapUnit* m) {
    char* s;
    CData* r;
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
static inline int Weapon(MapUnit* m) {
    return m->unkD8 >= 0 ? m->unkD8 : unitWeaponAnimKindId(unitEquippedWeaponSlot(m), 0);
}
static inline int Pick(MapUnit* m) {
    int v = m->unk114;
    int ok;
    if (v * 100 < unitEffectiveMaxHp(m) * 20) {
        ok = 1;
    } else {
        ok = unitStatusAnyActiveAlt(m->unk110);
    }
    if (ok && unitAnimSlotHasEntry(Data(m), Weapon(m), 2)) {
        return 2;
    }
    return 0;
}
static inline void SA2(MapUnit* m, int k) {
        void* q = (u8*)m + 0x28; void* p;
        p = unitAnimFilePathResolve(Data(m), Weapon(m), k);
        if (p) {
            gActorBlendDelete(q);
            gActorClipSwap(q, p);
            m->unkC7 = k;
            unitAnimStateRebuild(m);
        }
}
static inline void SetAnim(MapUnit* m, int k) {
    if (m->flags & 2) {
        if (k < 0) k = Pick(m);
        m->unkDC = (UnitRef*)Data(m);
        SA2(m,k);
    }
}
static inline void SetAnimN(MapUnit* m, const char* s) {
    SetAnim(m, animModeIndexByName(s));
}
#pragma pool_strings off
#pragma pool_strings on
void unitModelStart(MapUnit* m, u32 fl) {
    if (*(volatile u16*)&m->flags & 2) return;
    m->flags = (m->flags & 0xFFFE) | 2;
    {
        CData* d = Data(m);
        void* mdl = m->model;
        u8 w;
        const char** q;
        int i;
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
                SetAnimN(m, "\x8d""\\\x82""\xa6""");
            } else {
                SetAnimN(m, "\x8e""\x80""\x96""S");
                if (m->flags & 2) {
                    void* q = (u8*)m + 0x28;
                    AnimInfo* a = gActorOwnerClip(q);
                    if (a && a->v10 == 0) gAnimSetTime(q, 0.0f);
                }
            }
            m->flags &= ~0x10;
        } else {
            SetAnim(m, -1);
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
    }
}
}
