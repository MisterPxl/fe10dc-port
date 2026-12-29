#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

extern "C" {
extern void* gActorOwnerMeshData(void*);
#if TARGET_PC
extern FE10_PROTO void gModelMaterialHookAddByName(void*, const char*, void*, p32arg);
#else
extern void gModelMaterialHookAddByName(void*, const char*, void*, int);
#endif
extern void gModelMaterialHookRemoveByName(void*, const char*, void*);
#if TARGET_PC
extern FE10_PROTO struct GEntry20 * gAnimAncestorFindEntry(void*, const char*);
#else
extern int gAnimAncestorFindEntry(void*, const char*);
#endif
extern void unitModelMaterialBuildPrimary(void* m, void* b, void* a, void* t);
extern void unitModelMaterialBuildSecondary(void* m, void* b, void* c, void* d);
extern void* animRecordAt(int);
extern void* residentRecordFindByName(const char*);
extern char* unitAnimSetName(MapUnit*);
extern void* unitEquippedWeaponSlot(MapUnit*);
extern int unitWeaponAnimKindId(void*, int);
extern void* unitAnimFilePathResolve(void*, int, int);
#if TARGET_PC
extern FE10_PROTO ptr32<void> fileTableDataOfName(void*);
#else
extern void* fileTableDataOfName(void*);
#endif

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

static inline void* Data(MapUnit* m) {
    char* s;
    void* r;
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
#pragma use_lmw_stmw on
void unitModelMaterialsSetup(MapUnit* m) {
    Model* mdl = (Model*)m->model;
    void* a = gActorOwnerMeshData(mdl);
    void* p;
    gModelMaterialHookAddByName(a, 0, unitModelMaterialBuildPrimary, 1);
    if (gAnimAncestorFindEntry(mdl, "m_haze")) {
        gModelMaterialHookAddByName(a, "m_haze1", unitModelMaterialBuildSecondary, 1);
        gModelMaterialHookAddByName(a, "m_haze2", unitModelMaterialBuildSecondary, 1);
        gModelMaterialHookAddByName(a, "m_light1", unitModelMaterialBuildSecondary, 1);
        gModelMaterialHookRemoveByName(a, "m_haze1", unitModelMaterialBuildPrimary);
        gModelMaterialHookRemoveByName(a, "m_haze2", unitModelMaterialBuildPrimary);
        gModelMaterialHookRemoveByName(a, "m_light1", unitModelMaterialBuildPrimary);
        {void* b=0;
        p = unitAnimFilePathResolve(Data(m), Weapon(m), 0);
        if (p) {
            b = fileTableDataOfName(p);
        }
        mdl->unk84 = b;}
    }
    mdl->owner = m;
}
#pragma use_lmw_stmw off
}
