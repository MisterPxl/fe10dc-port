#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle character: spawn the attack effect named by a battle event at the character's root.
extern "C" {
struct Vec { f32 x, y, z; };
struct W3 { u32 a, b, c; };
#if TARGET_PC
struct ChrU { u8 p[0x30]; FE10_P32(void) mdl; u8 p34[0x58 - 0x34]; s16 m58; };
#else
struct ChrU { u8 p[0x30]; void* mdl; u8 p34[0x58 - 0x34]; s16 m58; };
#endif
struct Ct { u8 p[0xE]; u8 me; };
#if TARGET_PC
struct Eo { u8 p[0x30]; FE10_P32(Ct) m30; };
#else
struct Eo { u8 p[0x30]; Ct* m30; };
#endif
#if TARGET_PC
struct EfE { u8 p[8]; FE10_P32(void) m8; };
#else
struct EfE { u8 p[8]; void* m8; };
#endif
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int battleEventListFindSkillCode(void*);
#if TARGET_PC
FE10_PROTO void * battleEventSkillRecordForCode(void*, int);
FE10_PROTO EfE* battleSkillBySecondName(p32arg);
#else
int battleEventSkillRecordForCode(void*, int);
EfE* battleSkillBySecondName(int);
#endif
Eo* effectNodeCreateByName(void*, ChrU*);
int gActorFindBoneByName(void*, const char*);
int fxEntityJointPosition(ChrU*, int, Vec*, int, int);
void effectSetPositionFromVec(Eo*, Vec*);
f32 fixedS16ToFloat(int);
void effectSetAngleYOrRandom(Eo*, f32);
static inline void* Find(void* ev) {
    if (ev == NULL) return NULL;
    if (battleEventListFindSkillCode(ev)) {
        EfE* e = battleSkillBySecondName(battleEventSkillRecordForCode(ev, battleEventListFindSkillCode(ev)));
        if (e != NULL && e->m8 != NULL) return e->m8;
    }
    return NULL;
}
static inline int Node(ChrU* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
int effectStartForEntry(ChrU* c, void* ev) {
    Vec a, t;
    void* s = Find(ev);
    if (s == NULL) return 0;
    Eo* o = effectNodeCreateByName(s, c);
    if (o != NULL) {
        *(u32*)&t.x = 0;
        *(u32*)&t.y = 0;
        *(u32*)&t.z = 0;
        fxEntityJointPosition(c, Node(c, STR(0x26)), &t, -1, 0);
        *(W3*)&a = *(W3*)&t;
        effectSetPositionFromVec(o, &a);
        effectSetAngleYOrRandom(o, fixedS16ToFloat(c->m58));
        o->m30->me = 3;
        return 1;
    }
    return 0;
}
}
