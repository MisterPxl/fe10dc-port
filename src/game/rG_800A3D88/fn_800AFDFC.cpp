#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Footstep effect: spawns pooled models when the tracked bone touches the ground.
extern "C" {
typedef f32 Mt[3][4];
struct Vec { f32 x, y, z; };
struct W3 { u32 a, b, c; };
struct MdlF { u32 flags; };
#if TARGET_PC
struct PNode { FE10_P32(PNode) next; FE10_P32(PNode) prev; MdlF m; };
#else
struct PNode { PNode* next; PNode* prev; MdlF m; };
#endif
#if TARGET_PC
struct Pool { u8 p[8]; FE10_P32(PNode*) sp; FE10_P32(PNode) head; FE10_P32(PNode) tail; int count; };
#else
struct Pool { u8 p[8]; PNode** sp; PNode* head; PNode* tail; int count; };
#endif
#if TARGET_PC
struct ChrU { u8 p[0x30]; FE10_P32(void) mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[0x58 - 0x54]; s16 m58; };
#else
struct ChrU { u8 p[0x30]; void* mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[0x58 - 0x54]; s16 m58; };
#endif
struct Ct { u8 p[0xE]; u8 me; };
#if TARGET_PC
struct Eo { u8 p[0x30]; FE10_P32(Ct) m30; };
#else
struct Eo { u8 p[0x30]; Ct* m30; };
#endif
#if TARGET_PC
struct Fx {
    u8 p[0x30];
    FE10_P32(void) m30;
    FE10_P32(ChrU) m34;
    u8 p38[4];
    u8 m3c;
    u8 p3d[3];
    f32 m40, m44, m48, m4c;
    u16 m50, m52;
    u8 p54[2];
    s16 m56;
    FE10_P32(Pool) m58;
};
#else
struct Fx {
    u8 p[0x30];
    void* m30;
    ChrU* m34;
    u8 p38[4];
    u8 m3c;
    u8 p3d[3];
    f32 m40, m44, m48, m4c;
    u16 m50, m52;
    u8 p54[2];
    s16 m56;
    Pool* m58;
};
#endif
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int fxEntityJointPosition(ChrU*, int, Vec*, int, int);
void* battleMapActorGetTableEntry(void*);
void* fxEntryPtrAt(void*, int);
Eo* effectNodeCreateByName(void*, Fx*);
void effectSetPositionFromVec(Eo*, Vec*);
f32 fixedS16ToFloat(int);
void effectSetAngleYOrRandom(Eo*, f32);
int battleMapActorHasFootprints(void*);
int gActorFindBoneByName(void*, const char*);
void fn_803128AC(Mt, f32, f32, f32);
u32 randStir();
void fn_80312654(Mt, int, f32);
void fn_80312378(const void*, const void*, void*);
void gAnimSetTime(MdlF*, f32);
void gActorSetMatrix(MdlF*, Mt);
void gAnimClockAdvance(MdlF*);
void gActorUpdateAndQueueDraw(MdlF*);
static inline int Node(ChrU* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
static inline PNode* Alloc(Pool* l) {
    PNode* n = *l->sp;
    if (n == NULL) return NULL;
    n->prev = l->tail;
    n->next = NULL;
    if (l->tail != NULL) l->tail->next = n;
    if (l->head == NULL) l->head = n;
    l->tail = n;
    l->sp++;
    l->count++;
    return n;
}
static inline void Free(Pool* l, PNode* n) {
    if (n == NULL) return;
    if (n->next != NULL) n->next->prev = n->prev;
    if (n->prev != NULL) n->prev->next = n->next;
    if (n == l->head) l->head = n->next;
    if (n == l->tail) l->tail = n->prev;
    *--l->sp = n;
    l->count--;
}
void procBParticleGroundFxStep(Fx* f) {
    Mt mb0, m80, m50;
    Vec p, v38, v2c, a20, v14, v8;
MdlF* m;
Eo* o;
ChrU* c2;
PNode* n;
MdlF* m2;
    if (f->m30 == NULL) return;
    ChrU* c = f->m34;
    if (c == NULL) return;
    if (!(c->m50 & 0x8000) && fxEntityJointPosition(c, f->m56, &p, -1, 0)) {
        if (p.y >= f->m48 + f->m4c && p.y > f->m40) f->m40 = p.y;
        if (p.y <= f->m44 + f->m4c && f->m44 < f->m40) {
            *(W3*)&v38 = *(W3*)&p;
            void* q = fxEntryPtrAt(battleMapActorGetTableEntry(f->m30), 0);
            if (q != NULL) {
                o = effectNodeCreateByName(q, f);
                if (o != NULL) {
                    v38.y = f->m4c;
                    *(W3*)&a20 = *(W3*)&v38;
                    effectSetPositionFromVec(o, &a20);
                    effectSetAngleYOrRandom(o, fixedS16ToFloat(f->m34->m58));
                    o->m30->me = 3;
                }
            }
            f->m40 = 0.0f;
        }
        if (battleMapActorHasFootprints(f->m30)) {
            if (p.y < f->m4c) {
                if (f->m50 % f->m52 == 0) {
                    Pool* l = f->m58;
                    *(W3*)&v2c = *(W3*)&p;
                    if (l != NULL) {
                        PNode* e = Alloc(l);
                        if (e != NULL) {
                            m = &e->m;
                            v2c.y = f->m4c;
                            if (f->m3c == 3) {
                                c2 = f->m34;
                                *(u32*)&v14.x = 0;
                                *(u32*)&v14.y = 0;
                                *(u32*)&v14.z = 0;
                                fxEntityJointPosition(c2, Node(c2, STR(0x26)), &v14, -1, 0);
                                *(W3*)&v8 = *(W3*)&v14;
                                v2c.x = 0.5f * (v2c.x + v8.x);
                                v2c.z = 0.5f * (v2c.z + v8.z);
                            }
                            fn_803128AC(m50, v2c.x, v2c.y, v2c.z);
                            fn_80312654(m80, 0x79, 0.017453292f * (f32)(randStir() % 360));
                            fn_80312378(m50, m80, mb0);
                            gAnimSetTime(m, 0.0f);
                            gActorSetMatrix(m, mb0);
                        }
                    }
                }
                f->m50++;
            } else {
                f->m50 = 0;
            }
        }
    }
    if (f->m58 != NULL) {
        n = NULL;
        goto L;
        do {
            m2 = &n->m;
            gAnimClockAdvance(m2);
            gActorUpdateAndQueueDraw(m2);
            if (m2->flags & 2) Free(f->m58, n);
L:          Pool* pp = f->m58;
            if (n == NULL) n = pp->head; else n = n->next;
        } while (n != NULL);
    }
}
}
