#include "game/rE_800E5DE4/mapunit.h"
#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "fe10/wgpipe.h"
#include "fe10/unitsprites.h"
#endif
#pragma auto_inline off

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
typedef struct Vec2f { f32 x, y; } Vec2f;
struct KBase { u8 pad[0x44]; };
#if TARGET_PC
class KVt : public KBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void Play(void* a0, void* a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    void Play2(void* a0, void* a1, int a2, int a3, int a4, int a5) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0, a1, a2, a3, a4, a5); }
};
#else
class KVt : public KBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Play(void*, void*, int);
    virtual void Play2(void*, void*, int, int, int, int);
};
#endif
typedef struct OptB { u8 pad[0x11]; u8 b11; } OptB;
#if TARGET_PC
typedef struct UProcM { u8 pad[0x30]; FE10_P32(MapUnit) u; } UProcM;
#else
typedef struct UProcM { u8 pad[0x30]; MapUnit* u; } UProcM;
#endif
#if TARGET_PC
typedef struct CD2 { u8 pad0[4]; FE10_P32(void) v4; FE10_P32(void) v8; FE10_P32(void) vC; FE10_P32(void) v10_; } CD2;
#else
typedef struct CD2 { u8 pad0[4]; void* v4; void* v8; void* vC; void* v10_; } CD2;
#endif
#if TARGET_PC
typedef struct Tile2 { u8 pad[7]; u8 b7; FE10_BP32(void) v8; FE10_BP32(void) vC; FE10_BP32(void) v10; } Tile2;   /* big-endian file data */
#else
typedef struct Tile2 { u8 pad[7]; u8 b7; void* v8; void* vC; void* v10; } Tile2;
#endif
#if TARGET_PC
typedef struct Tile { u8 pad[8]; FE10_BP32(Tile2) v8; } Tile;   /* TerrainData record: big-endian file data */
#else
typedef struct Tile { u8 pad[8]; Tile2* v8; } Tile;
#endif
#if TARGET_PC   /* character data file (fn_800F47F4): big-endian 32-bit pointers */
typedef struct CDI { u8 pad[4]; FE10_BP32(void) v4; FE10_BP32(void) v8; FE10_BP32(void) vC; u8 b10; } CDI;
typedef struct CD1 { u8 pad0[0x10]; FE10_BP32(CDI) v10; } CD1;
#else
typedef struct CD1 { u8 pad0[0x10]; struct { u8 pad[4]; void* v4; void* v8; void* vC; u8 b10; }* v10; } CD1;
#endif

extern "C" {
extern u8 lbl_803CAB38[];
extern KVt lbl_803E7290_obj;
extern u8 lbl_803E7290[];
extern u8 lbl_804CB740;
extern u8 lbl_804CA4AC;
extern Vec2f lbl_803E8FD8;
extern Vec2f lbl_803E8FE4;
extern u8 lbl_803EC898[];
extern void fn_80313460(Vec*, Vec*, Vec*);
#if TARGET_PC
extern FE10_PROTO void fn_80011B90(p32arg, Vec*, Vec*);
#else
extern void fn_80011B90(int, Vec*, Vec*);
#endif
extern void fn_80312654(Mtx34*, int, f32);
extern void fn_8031292C(Mtx34*, f32, f32, f32);
extern void fn_803128AC(Mtx34*, f32, f32, f32);
extern void fn_80312378(Mtx34*, Mtx34*, void*);
extern int fn_801196F0(u8);
extern OptB* fn_80060728(void*);
extern CD1* fn_800F47F4(MapUnit*);
extern int fn_80008C98(void*, int);
extern int fn_80118098(void*, int, int);
extern int fn_8011D260(u8);
extern Tile* fn_8010B240(u8);
extern Vec fn_800076E8(void*, s8);
extern void fn_800FB904(s16, f32, f32);
extern int fn_800E4588(void);
extern f32 fn_80113F00(void*, f32, f32);
extern u8* fn_8013B9A8(void);
#if TARGET_PC
extern FE10_PROTO unsigned char * fn_80068DE4(void);
extern FE10_PROTO void* fn_800E3810(void*, p32arg);
#else
extern int fn_80068DE4(void);
extern void* fn_800E3810(void*, int);
#endif
extern void fn_800E48AC(void*, f32, f32, f32);
extern void fn_800E49AC(void*, f32);
extern int fn_80008EB4(void*);
extern Vec fn_800F7790(MapUnit*);
extern Tile* fn_801181E8(void*, int, int);
extern void fn_802549C4(void*, Vec, f32);
#if TARGET_PC
extern FE10_PROTO void fn_80254F28(void*, const void*, f32, f32);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80254F28(a0, a1, a2, a3) fn_80254F28(a0, FE10_ADDR(a1), a2, a3)  /* FE10_PROTO */
#else
extern void fn_80254F28(void*, Vec, f32, f32);
#endif
extern void fn_800F172C(void*, Vec*);
extern void fn_800F1F88(void*);
extern void fn_8013C14C(int, int, void*, f32);

static inline BOOL InRect(Vec v, f32 f) {
    f32 a = -f;
    if (v.x > a && v.x < 608.0f + f && v.y > 1.25f * a && v.y < 1.5f * f + 448.0f) return 1;
    return 0;
}
static inline void Grow(Vec v) {
    if (lbl_803E8FD8.x > v.x) lbl_803E8FD8.x = v.x;
    if (lbl_803E8FD8.y > v.y) lbl_803E8FD8.y = v.y;
    if (lbl_803E8FE4.x < v.x) lbl_803E8FE4.x = v.x;
    if (lbl_803E8FE4.y < v.y) lbl_803E8FE4.y = v.y;
}

static inline u8 Kind(MapUnit* m) {
    u8 k = *((u8*)m + 0x118);
#if TARGET_PC
    if ((s8)k == -1) k = *(((u8*)fe10_p32(*(u32*)((u8*)m + 0xEC))) + 0xE1);
#else
    if ((s8)k == -1) k = *(*(u8**)((u8*)m + 0xEC) + 0xE1);
#endif
    return k;
}



#if TARGET_PC   /* mod: battle models on the map (port/rvl-extra/battlemodels.cpp) */
extern void* fn_800F43F0(MapUnit*);
extern f32 fe10_battle_model_scale(const void* charData);
extern f32 fe10_battle_model_unit_scale(const void* unit, const void* charData);
extern const char* (*fe10_unit_look)(void* unit, int use);   /* fn_800F3360.c */
extern void* fn_800F43F0(MapUnit*);
extern char* fn_800F416C(MapUnit*);
extern void fn_800F7410(MapUnit*, int);
extern void fn_800F6AEC(MapUnit*, u32);
extern void fn_800F4B94(MapUnit*, int);
/* A class that looks like another one with some weapons: takes the other map model once the unit holds one.
   Not during an attack or another motion that ends by itself: whoever started it waits for its end. */
static void LookOfWeapon(MapUnit* m) {
    if (!fe10_unit_look || !(m->flags & 2) || m->unkDA >= 0 || !fe10_unit_look(m, 2)) return;
    int k = m->unkC7;
    if (!((k >= 0 && k <= 3) || k == 27)) return;   /* wait, move, twait, walk, poise */
    void* had = m->unkDC;
    m->unkDC = NULL;   /* a unit without a model is asked for the one of its weapon */
    void* wanted = fn_800F43F0(m);
    m->unkDC = (struct UnitRef*)had;
    if (wanted == had) return;
    GXColor color = m->color;
    Vec off = *(Vec*)&m->offX;
    fn_800F7410(m, 0);
    fn_800F6AEC(m, 0);
    fn_800F4B94(m, k == 2 ? -1 : k);   /* tired or not is for the game to say */
    if (getenv("FE10_TRACE_LOOK")) fprintf(stderr, "fe10: unit at %d,%d looks like %s, motion %d\n", m->mapX, m->mapY, fn_800F416C(m), k);
    *(Vec*)&m->offX = off;
    m->color = color;
}
#endif
void fn_800F7A98(MapUnit* m) {
#if TARGET_PC
    LookOfWeapon(m);
#endif
    Mtx34 t, rx, ry, s;
    Vec a = *(Vec*)&m->x;
    Vec b = *(Vec*)&m->offX;
    f32 ang = 0.015625f * (f32)m->angle;
    f32 sc = 0.0001f * (0.06f * (f32)(m->unkC6 * lbl_804CA4AC));
#if TARGET_PC
    sc *= fe10_battle_model_unit_scale(m, fn_800F43F0(m));
#endif
    fn_80313460(&a, &b, &a);
    fn_80312654(&ry, 0x59, 0.017453292f * ang);
    fn_80312654(&rx, 0x58, 4.712389f);
    fn_8031292C(&s, sc, sc, sc);
    fn_803128AC(&t, a.x, a.y, a.z);
    fn_80312378(&ry, &s, &s);
    fn_80312378(&rx, &s, &s);
    fn_80312378(&t, &s, (u8*)m + 0x38);
}

#if TARGET_PC
/* ---- mod: weapons for battle models on the map (port/rvl-extra/battlemodels.cpp) ----
   A unit drawn with its battle model has no weapon (the map models carry it in their mesh, the
   battle scene attaches an xwp/ model to a hand node). Like the battle scene (rG fn_800BF148
   loads, fn_800BFA4C follows the bone): load xwp/<w>/<w>.cmp with its .gs/.g/.tpl into a model
   object, put it on the hand node's matrix every frame and draw it right after the unit. */
/* -1: no battle model; 1: weapon from settings.ini map.battle_models_weapons; 0: from the item */
extern int fe10_battle_weapon(const void* charData, char* weapon, int wn, char* node, int nn, float* scale);
extern float fe10_battle_weapon_unit_scale(const void* charData);
extern void* fn_8023F1A4(const char*, int);
extern FE10_PROTO void fn_8023F1A8(ptr32<const void>);
extern void* fn_80006E1C();
extern void fn_80006EE0(void*);
extern void fn_80006F20(void*);
extern void fn_80009214(void*, const char*, int);
extern void fn_80009274(void*, const char*, int);
extern void fn_800092D4(void*, const char*, int);
extern void fn_80009C7C(void*, int);
extern void fn_80008F54(void*, int);
extern void fn_80008F5C(void*, int);
extern void fn_80008F64(void*, int);
extern void fn_8001B254(void*);
extern void fn_80008F10(void*, u8, u8, u8);
extern void fn_80008F20(void*, u8);
extern void fn_800180F0(void*);
extern void fn_80011CBC(void*, void*);
extern int fn_80009BC8(void*, const char*);
extern void* fn_800078E4(void*, int);
extern void fn_80007860(void*, int, Mtx34*);
extern void fn_8000F328(void*, Mtx34*);
extern void fn_80007C58(void*);   /* actor pose: node matrices from the .g (and .ga), hierarchical */
extern int fn_8023F9F4(const char*);

typedef struct BMWeapon {
    MapUnit* unit; void* pack; void* obj; int node; f32 scale; const void* item;
    int bow;                     /* bow joints BW002..BW007 on both models: copied (BMW_Bow) */
    void* apack; void* aobj;     /* xwp/arrow, drawn in the right hand while drawing the bow */
    int nArFlag, nRHand, nGrip;  /* unit nodes: _cam_ (arrow flag, battle_retarget.py), _r_hand_, BW001 */
    f32 shot[3][4]; int shotOk;  /* the arrow's matrix in the last frame in the hand: it flies from there */
} BMWeapon;
extern void* (*fe10_item_look)(void* item);   /* fn_800A7528.cpp: a campaign's weapon has the model of the one it copies */
extern void* fn_8012759C(MapUnit*);       /* the unit's equipped item slot: +0 item data (32-bit) */
/* FE10BWeapon record of an item id, read by the port (battlemodels.cpp): the game's own table
   (rG fn_800A80F8, lbl_804CB674) is only loaded for full battle scenes */
extern int fe10_battle_weapon_of(const char* iid, char* model, int mn, int* type, float* scale);
/* FE10BWeapon (0x24): +8 model name ("IRONSWORD" -> xwp/ironsword/), +0x20 weapon type
   (FE10BWeaponType: 9 magic, 10 bow, 11 crossbow, ...), +0x22 big-endian attach scale (0x100) */
static const void* BMW_Item(MapUnit* m) {
    u8* slot = (u8*)fn_8012759C(m);
    void* item = slot ? fe10_p32(*(u32*)slot) : NULL;
    return item && fe10_item_look ? fe10_item_look(item) : item;
}
/* weapon of the equipped item, as the battle scene picks it (rG fn_800B4744: magic and bows
   in the left hand, everything else in the right) */
static int BMW_FromItem(const void* item, char* name, int nn, char* node, int ndn, f32* sc) {
    if (!item) return 0;
    const char* iid = (const char*)fe10_p32(*(const u32*)item);   /* item data +0: "IID_..." */
    int type = 0;
    if (!fe10_battle_weapon_of(iid, name, nn, &type, sc)) return 0;
    snprintf(node, ndn, "%s", type == 9 || type == 10 ? "_l_hand_" : "_r_hand_");
    return 1;
}
static int BMW_Trace(void) { static int t = -1; if (t < 0) t = getenv("FE10_TRACE_BMW") ? 1 : 0; return t; }
static BMWeapon sBMW[64];

static BMWeapon* BMW_Find(MapUnit* m) {
    for (int i = 0; i < 64; i++)
        if (sBMW[i].unit == m) return &sBMW[i];
    return NULL;
}
void fe10_bm_weapon_release(MapUnit* m) {
    BMWeapon* w = BMW_Find(m);
    if (!w) return;
    if (w->obj) fn_80011CBC((void*)fn_80006EE0, w->obj);
    if (w->pack) fn_80011CBC((void*)fn_8023F1A8, w->pack);
    if (w->aobj) fn_80011CBC((void*)fn_80006EE0, w->aobj);
    if (w->apack) fn_80011CBC((void*)fn_8023F1A8, w->apack);
    w->unit = NULL;
    w->obj = w->pack = w->aobj = w->apack = NULL;
}
static int BMW_Load(const char* name, void** pack, void** obj) {
    char buf[0x40];
    snprintf(buf, sizeof buf, "xwp/%s/%s.cmp", name, name);
    if (fn_8023F9F4(buf) == 0x40000) return 0;
    *pack = fn_8023F1A4(buf, 0x40);
    *obj = fn_80006E1C();
    snprintf(buf, sizeof buf, "xwp/%s/%s.gs", name, name);
    fn_80009214(*obj, buf, 0x40);
    snprintf(buf, sizeof buf, "xwp/%s/%s.g", name, name);
    fn_80009274(*obj, buf, 0x40);
    snprintf(buf, sizeof buf, "xwp/%s/%s.tpl", name, name);
    fn_800092D4(*obj, buf, 0x40);
    fn_80006F20(*obj);
    fn_80009C7C(*obj, 0x100);
    fn_80008F54(*obj, 0x87);
    fn_80008F5C(*obj, 2);
    fn_80008F64(*obj, 0xF0);
    return 1;
}
/* an actor's node matrix buffer (rA GActor +0x60, else the parent's: GActor_FindMtxBuf) */
static Mtx34* BMW_Buf(void* a) {
    while (a) {
        u32 p = *(u32*)((u8*)a + 0x60);
        if (p) return (Mtx34*)fe10_p32(p);
        a = fe10_p32(*(u32*)((u8*)a + 4));
    }
    return NULL;
}
/* bow joints: the weapon's BW00k = the unit's BW00k (both actors draw their node matrices
   with the same view, rA fn_80007860) */
static void BMW_Bow(BMWeapon* w, void* mdl) {
    static const char* const kJ[] = {"BW001", "BW002", "BW003", "BW004", "BW005", "BW006", "BW007"};
    Mtx34* bw = BMW_Buf(w->obj);
    Mtx34* bu = BMW_Buf(mdl);
    if (!bw || !bu) return;
    for (int k = 0; k < 7; k++) {
        int wi = fn_80009BC8(w->obj, kJ[k]), ui = fn_80009BC8(mdl, kJ[k]);
        if (wi >= 0 && ui >= 0) bw[wi] = bu[ui];
    }
}
static f32 BMW_Len(const Mtx34* m, int c) {
    return sqrtf(m->m[0][c] * m->m[0][c] + m->m[1][c] * m->m[1][c] + m->m[2][c] * m->m[2][c]);
}
/* where the arrow is: from the right hand towards the bow grip */
static const MapUnit* sAimBy; static const MapUnit* sAimAt;   /* who strikes whom in the map fight */
extern "C" void fe10_bm_aim(void* attacker, void* target) { sAimBy = (MapUnit*)attacker; sAimAt = (MapUnit*)target; }
/* the scale of _cam_: 0 no arrow, 1 in the hand, 2..3 on its way to the enemy (battle_attacks.py; the
   map motions have no flight, the arrow is only seen in the hand) */
static f32 BMW_ArrowFlag(BMWeapon* w, void* mdl) {
    Mtx34 f;
    fn_80007860(mdl, w->nArFlag, &f);
    f32 s = BMW_Len((const Mtx34*)((u8*)mdl + 0x10), 0);   /* (not the hand's: riders are scaled inside the model) */
    return s > 0.0f ? BMW_Len(&f, 0) / s : 0.0f;
}
static int BMW_ArrowFly(BMWeapon* w, void* mdl, f32 k, Mtx34* a) {
    if (!w->shotOk) return 0;
    memcpy(a, w->shot, sizeof w->shot);
    if (sAimBy != w->unit || !sAimAt || !sAimAt->model) return 0;
    const f32* t = (const f32*)((u8*)sAimAt->model + 0x10);
    const f32* u = (const f32*)((u8*)mdl + 0x10);
    /* map space: a tile is 1.0, up is -z */
    f32 d[3] = {t[3] - a->m[0][3], t[7] - a->m[1][3], t[11] + 0.9f * (a->m[2][3] - u[11]) - a->m[2][3]};
    f32 n = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (n < 1e-3f) return 0;
    f32 s = BMW_Len(a, 0), l = BMW_Len(a, 2);
    f32 z[3] = {d[0] / n, d[1] / n, d[2] / n};
    f32 x[3] = {z[1], -z[0], 0.0f};
    f32 q = sqrtf(x[0] * x[0] + x[1] * x[1]);
    if (q < 1e-3f) return 0;
    x[0] /= q, x[1] /= q;
    f32 y[3] = {z[1] * x[2] - z[2] * x[1], z[2] * x[0] - z[0] * x[2], z[0] * x[1] - z[1] * x[0]};
    f32 go = k * (n - 3.0f * l);   /* the tip reaches the enemy, not the feathers */
    if (go < 0.0f) go = 0.0f;
    for (int r = 0; r < 3; r++) {
        a->m[r][0] = x[r] * s, a->m[r][1] = y[r] * s, a->m[r][2] = z[r] * l;
        a->m[r][3] += z[r] * go;
    }
    return 1;
}
static int BMW_ArrowMtx(BMWeapon* w, void* mdl, Mtx34* a) {
    Mtx34 h, g;
    f32 fl = w->nArFlag >= 0 ? BMW_ArrowFlag(w, mdl) : 0.0f;
    if (fl > 1.9f) return BMW_ArrowFly(w, mdl, fl > 3.0f ? 1.0f : fl > 2.0f ? fl - 2.0f : 0.0f, a);
    fn_80007860(mdl, w->nRHand, &h);
    fn_80007860(mdl, w->nGrip, &g);
    f32 s = BMW_Len(&h, 0);
    if (s <= 0.0f) return 0;
    f32 z[3] = {g.m[0][3] - h.m[0][3], g.m[1][3] - h.m[1][3], g.m[2][3] - h.m[2][3]};
    f32 n = sqrtf(z[0] * z[0] + z[1] * z[1] + z[2] * z[2]);
    if (n < 1e-4f) return 0;
    for (int k = 0; k < 3; k++) z[k] /= n;
    /* the map pose draws about twice as far as the battle pose (hand to grip 5.7..7 against 2.8), the
       arrow's tip is at 4.3: make it longer so that it still reaches past the grip */
    f32 len = (n / s + 1.2f) / 4.3f;
    if (len < 1.0f) len = 1.0f;
    if (len > 2.0f) len = 2.0f;
    f32 up[3] = {0.0f, 1.0f, 0.0f};
    if (fabsf(z[1]) > 0.95f) up[1] = 0.0f, up[0] = 1.0f;
    f32 x[3] = {up[1] * z[2] - up[2] * z[1], up[2] * z[0] - up[0] * z[2], up[0] * z[1] - up[1] * z[0]};
    n = sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
    for (int k = 0; k < 3; k++) x[k] /= n;
    f32 y[3] = {z[1] * x[2] - z[2] * x[1], z[2] * x[0] - z[0] * x[2], z[0] * x[1] - z[1] * x[0]};
    for (int r = 0; r < 3; r++) {
        a->m[r][0] = x[r] * s;
        a->m[r][1] = y[r] * s;
        a->m[r][2] = z[r] * s * len;
        a->m[r][3] = h.m[r][3];
    }
    memcpy(w->shot, a, sizeof w->shot), w->shotOk = 1;
    return 1;
}
/* the arrow is drawn while the unit's _cam_ node has scale 1 */
static void BMW_Arrow(BMWeapon* w, void* mdl, GXColor c, u8 pass) {
    Mtx34* a = (Mtx34*)((u8*)w->aobj + 0x10);
    if (BMW_ArrowFlag(w, mdl) < 0.5f || !BMW_ArrowMtx(w, mdl, a)) return;
    for (int r = 0; r < 3; r++) a->m[r][0] *= 2.0f, a->m[r][1] *= 2.0f;   /* a hair line from the map's camera otherwise */
    fn_80007C58(w->aobj);
    fn_8001B254(w->aobj);
    fn_80008F10(w->aobj, c.r, c.g, c.b);
    fn_80008F20(w->aobj, c.a);
    u8 save = ((Model*)w->aobj)->unk82;
    ((Model*)w->aobj)->unk82 = pass;
    fn_800180F0(w->aobj);
    ((Model*)w->aobj)->unk82 = save;
}
/* rJ fn_800785FC creates a game heap at `heap` (the top of the heap stack): whatever lived from
   there up, and the overflow blocks lent to those heaps (heapover.cpp), is gone. A weapon whose
   actor, pack or model data was allocated there (it was loaded while such a heap was the current
   one, e.g. after a weapon broke in a battle) is forgotten without releasing it: releasing would
   write into the dead heap. The next draw loads it again. (Crash in 3-7: fn_80007C58 on a weapon
   actor whose model pointer pointed into freed memory.) */
extern "C" uint32_t fe10_heap_overflow_owner_of(uint32_t a);
static int BMW_Dead(u32 a, u32 lo) {
    if (!a) return 0;
    if (a >= lo && a < 0x81800000u) return 1;
    u32 o = fe10_heap_overflow_owner_of(a);
    return o != 0 && o >= lo && o < 0x81800000u;
}
static int BMW_ActorDead(void* obj, u32 lo) {
    if (!obj) return 0;
    if (BMW_Dead(fe10_c32(obj), lo)) return 1;
    for (int off = 0x40; off <= 0x50; off += 4)   /* GActor model, x44 anim, x48 shapes, x4C tex, x50 */
        if (BMW_Dead(*(u32*)((u8*)obj + off), lo)) return 1;
    return 0;
}
extern "C" void fe10_bm_heap_reset(void* heap) {
    u32 lo = fe10_c32(heap);
    for (int i = 0; i < 64; i++) {
        BMWeapon* w = &sBMW[i];
        if (!w->unit) continue;
        if (BMW_ActorDead(w->obj, lo) || BMW_ActorDead(w->aobj, lo) ||
            (w->pack && BMW_Dead(fe10_c32(w->pack), lo)) || (w->apack && BMW_Dead(fe10_c32(w->apack), lo))) {
            if (BMW_Trace()) fprintf(stderr, "fe10: bmw unit %p: weapon in a dropped heap, forgotten\n", (void*)w->unit);
            memset(w, 0, sizeof *w);
        }
    }
}
static BMWeapon* BMW_Get(MapUnit* m) {
    BMWeapon* w = BMW_Find(m);
    char name[32], node[32], buf[0x40];
    f32 sc = 1.0f;
    int over = fe10_battle_weapon(fn_800F43F0(m), name, sizeof name, node, sizeof node, &sc);
    if (over < 0) return NULL;   /* not a battle-model unit */
    const void* item = over ? NULL : BMW_Item(m);
    if (w && w->item == item) return w->obj ? w : NULL;
    if (w) fe10_bm_weapon_release(m);   /* equipment changed */
    if (!over && !BMW_FromItem(item, name, sizeof name, node, sizeof node, &sc)) name[0] = 0;
    w = NULL;
    for (int i = 0; i < 64 && !w; i++)
        if (!sBMW[i].unit) w = &sBMW[i];
    if (!w) return NULL;
    w->unit = m;   /* also marks "no weapon" / a failed load, so it is not retried every frame */
    w->item = item;
    w->obj = w->pack = w->aobj = w->apack = NULL;
    w->bow = 0;
    if (!name[0]) return NULL;
    if (BMW_Trace()) fprintf(stderr, "fe10: bmw unit %p: xwp/%s at %s, scale %.2f\n", (void*)m, name, node, sc);
    w->node = fn_80009BC8((void*)m->model, node);
    if (w->node < 0) return NULL;
    if (!BMW_Load(name, &w->pack, &w->obj)) return NULL;
    w->scale = sc * fe10_battle_weapon_unit_scale(fn_800F43F0(m));   /* units.txt ^f */
    /* archers: the battle model carries bow joints (BW001..BW007, its own bow mesh "AR"
       hangs on them) that battle_retarget.py bends like the map bow; the attached xwp bow has
       the same joints and copies them. While the map model shows its arrow, the retargeted
       motion sets the scale of the unit's _cam_ node to 1: xwp/arrow goes in the right hand. */
    w->bow = fn_80009BC8(w->obj, "BW002") >= 0 && fn_80009BC8((void*)m->model, "BW002") >= 0;
    w->nArFlag = fn_80009BC8((void*)m->model, "_cam_");
    w->nRHand = fn_80009BC8((void*)m->model, "_r_hand_");
    w->nGrip = fn_80009BC8((void*)m->model, "BW001");
    if (w->bow && w->nArFlag >= 0 && w->nRHand >= 0 && w->nGrip >= 0) BMW_Load("arrow", &w->apack, &w->aobj);
    return w;
}
/* rE fn_800F91B8, right after the unit model is drawn (its node matrices are current) */
/* put weapon w on node w->node of model mdl and draw it in the pass of that model */
/* a Wii address the weapon actor's data can live at (game MEM1, MEM2 + file cache extension,
   heap overflow region) */
static int BMW_Plausible(u32 a) {
    return (a >= 0x80000000u && a < 0x81800000u) || (a >= 0x90000000u && a < 0x98000000u) ||
           (a >= 0x40000000u && a < 0x50000000u);
}
/* the weapon's matrices for the pose model mdl has now */
static void BMW_Pose(BMWeapon* w, void* mdl) {
    Mtx34 nw, bl, sc;
    u8* b = (u8*)fn_800078E4(mdl, w->node);
    fn_80007860(mdl, w->node, &nw);
    fn_8000F328(b, &bl);
    fn_80312378(&nw, &bl, (u8*)w->obj + 0x10);
    if (w->scale != 1.0f) {
        fn_8031292C(&sc, w->scale, w->scale, w->scale);
        fn_80312378((Mtx34*)((u8*)w->obj + 0x10), &sc, (u8*)w->obj + 0x10);
    }
    fn_80007C58(w->obj);   /* no motion: fn_800081D4-style updates skip it, so build the pose here */
}
static void BMW_DrawOn(BMWeapon* w, void* mdl, GXColor c, u8 pass) {
    /* guard: a weapon whose model data is gone is skipped (and dropped) instead of crashing */
    u32 model = *(u32*)((u8*)w->obj + 0x40);
    if (!BMW_Plausible(model) || (w->aobj && !BMW_Plausible(*(u32*)((u8*)w->aobj + 0x40)))) {
        if (BMW_Trace()) fprintf(stderr, "fe10: bmw unit %p: weapon model %#x invalid, dropped\n", (void*)w->unit, model);
        memset(w, 0, sizeof *w);
        return;
    }
    BMW_Pose(w, mdl);
    if (w->bow) BMW_Bow(w, mdl);
    fn_8001B254(w->obj);
    fn_80008F10(w->obj, c.r, c.g, c.b);   /* tint like the unit (greyed after moving, flashes) */
    fn_80008F20(w->obj, c.a);
    u8 save = ((Model*)w->obj)->unk82;
    ((Model*)w->obj)->unk82 = pass;
    fn_800180F0(w->obj);
    ((Model*)w->obj)->unk82 = save;
    if (w->aobj) BMW_Arrow(w, mdl, c, pass);
}
/* The swing trail (map battle motion events 0x50 / 0x51, fn_800FD368 -> rR fn_80179040) is drawn
   between two nodes of the map model (name = "sw1" for "_sw1_"): "_sw1_" / "_sw2_" at the ends of the blade, "_bw1_" / "_bw2_"
   on the arrow, "_ex1_".."_ex4_" on hands, paws and claws. A battle model has none of them: take the
   ends of the weapon in its hand (xwp nodes _tr1_ / _tr2_ or _sw1_ / _sw2_), of the arrow, or the
   limb itself. arch = the actor the trail belongs to. Returns -1: not a battle-model unit, 0: no
   trail, 1: a and b set (world). */
typedef struct BMVec { f32 x, y, z; } BMVec;
static BMVec BMW_At(const Mtx34* m, f32 z) {
    BMVec v = {m->m[0][2] * z + m->m[0][3], m->m[1][2] * z + m->m[1][3], m->m[2][2] * z + m->m[2][3]};
    return v;
}
static BMVec BMW_Node(void* actor, int node) {   /* world position of an actor's node */
    Mtx34 m;
    fn_80007860(actor, node, &m);
    return BMW_At(&m, 0.0f);
}
extern "C" int fe10_bm_trail(void* arch, const char* name, float* a, float* b) {
    BMWeapon* w = NULL;
    BMVec p, q;
    for (int i = 0; i < 64 && !w; i++)
        if (sBMW[i].unit && (void*)sBMW[i].unit->model == arch) w = &sBMW[i];
    if (!w) return -1;
    if (!strncmp(name, "ex", 2)) {
        /* hand or paw: from the joint on, as far as it is long; claws of a bird: from the knee to the foot */
        const int left = name[2] >= '3';
        const char *from, *to;
        f32 k = 0.0f;
        if (fn_80009BC8(arch, "RightFingerBase") >= 0) from = left ? "LeftHand" : "RightHand", to = left ? "LeftFingerBase" : "RightFingerBase", k = 1.0f;
        else if (fn_80009BC8(arch, "_r_hand_") >= 0) from = left ? "LeftHand" : "RightHand", to = left ? "_l_hand_" : "_r_hand_", k = 1.0f;
        else if (fn_80009BC8(arch, "RightArm") < 0) from = left ? "LeftLeg" : "RightLeg", to = left ? "LeftFoot" : "RightFoot";
        else return 0;   /* dragons: the map models have no trail either */
        int f = fn_80009BC8(arch, from), t = fn_80009BC8(arch, to);
        if (f < 0 || t < 0) return 0;
        p = BMW_Node(arch, f), q = BMW_Node(arch, t);
        q.x += k * (q.x - p.x), q.y += k * (q.y - p.y), q.z += k * (q.z - p.z);
    } else {
        if (!w->obj || !BMW_Plausible(*(u32*)((u8*)w->obj + 0x40))) return 0;
        if (!strncmp(name, "bw", 2) && w->bow && w->nRHand >= 0 && w->nGrip >= 0) {
            Mtx34 m;
            if (BMW_ArrowFlag(w, arch) < 0.5f || !BMW_ArrowMtx(w, arch, &m)) return 0;
            if (BMW_ArrowFlag(w, arch) > 1.9f) {   /* flying: a band across its way, from the feathers */
                p = q = BMW_At(&m, 0.0f);
                f32 wd = 0.35f;
                p.x += wd * m.m[0][0], p.y += wd * m.m[1][0], p.z += wd * m.m[2][0];
                q.x -= wd * m.m[0][0], q.y -= wd * m.m[1][0], q.z -= wd * m.m[2][0];
            } else {
                p = BMW_At(&m, 3.9f), q = BMW_At(&m, 2.6f);
            }
        } else {
            BMW_Pose(w, arch);
            int f = fn_80009BC8(w->obj, "_tr1_"), t = fn_80009BC8(w->obj, "_tr2_");
            if (f < 0 || t < 0) f = fn_80009BC8(w->obj, "_sw1_"), t = fn_80009BC8(w->obj, "_sw2_");
            if (f >= 0 && t >= 0) {
                p = BMW_Node(w->obj, f), q = BMW_Node(w->obj, t);
                if (!strncmp(name, "sp", 2) || !strncmp(name, "ja", 2)) {   /* lances: only the blade, the nodes span the whole shaft */
                    q.x = p.x + 0.2f * (q.x - p.x), q.y = p.y + 0.2f * (q.y - p.y), q.z = p.z + 0.2f * (q.z - p.z);
                }
            } else {
                const Mtx34* m = (const Mtx34*)((u8*)w->obj + 0x10);
                p = BMW_At(m, 5.6f), q = BMW_At(m, !strncmp(name, "sw", 2) ? 0.9f : 3.5f);
            }
        }
    }
    a[0] = p.x, a[1] = p.y, a[2] = p.z;
    b[0] = q.x, b[1] = q.y, b[2] = q.z;
    return 1;
}
/* rE fn_800F91B8 / fn_800F93E4, right after the unit model is drawn (its node matrices are current) */
void fe10_bm_weapon_draw(MapUnit* m) {
    BMWeapon* w = BMW_Get(m);
    if (!w) return;
    if (BMW_Trace()) {
        static int n;
        if (n++ % 240 == 0) {
            const f32* u = (const f32*)((u8*)m->model + 0x10);
            fprintf(stderr, "fe10: bmw node %d obj %p unit(%.2f %.2f %.2f)\n", w->node, w->obj, u[3], u[7], u[11]);
        }
    }
    BMW_DrawOn(w, (void*)m->model, m->color, 0x8E);   /* the unit's main pass */
}

/* ---- mod: 2.5D sprites (port/rvl-extra/unitsprites.cpp, docs/port/UNIT_SPRITES.md) ----
   The unit keeps its model, motion and events; the mod's picture of the motion is drawn in its place, as
   a panel that stands upright on the tile and looks to the camera. */
extern int fn_800F43B0(MapUnit*);
extern char* fn_800F47FC(MapUnit*, u8);
extern const char* fn_800F0CBC(void*, int, int);
extern char lbl_803E8F98[];               /* path buffer of the two above */
extern f32* fn_8000FB88(void);            /* view matrix */
extern void fn_80010788(int, u8, void*, void*);
extern void fn_80011838(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80304314(int, int, int);
extern void fn_80307E48(f32*, int);
extern void fn_800217CC(int);
extern void fn_80021784(int);
extern void fn_80021808(int, u8, int, int, u8);
extern void fn_80021860(int, int, u8);
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_80021B2C(int);
extern void fn_80021B68(int);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80021BF4(int);
extern void fn_80021C34(int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021D18(int, int, int, int, u8, int);
extern void fn_80021D9C(int, int, int, int, u8, int);
extern void fn_80021E20(int, int, int, int, int);
extern void fn_80021E8C(int, int, int, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80022158(int, int, int);   /* swap tables of a stage */
extern void fn_80022254(const void*, int);
extern void fn_80306FD8(int, int, int, int, int);
extern int fn_801092C4(void*);            /* the unit is in a pulsing state */
extern int fn_8017FA1C(void);
extern u8 fn_8001F060(int, int, int, int);
extern u8* fn_80010BB0(int);              /* light set: ambient at +2 */
extern u8* fn_80010DA4(u8*, int);         /* its light of a type: colour at +4 */

/* the running motion of a unit's model (rA GActor +0x58 frame, +0x44 motion: start +0x14, end +0x18) */
static f32 SPR_Phase(MapUnit* m) {
    const u8* anim = (const u8*)fe10_p32(*(u32*)((u8*)m->model + 0x44));
    if (!anim) return 0.0f;
    int start = *(const s32*)(anim + 0x14), end = *(const s32*)(anim + 0x18);
    return end > start ? (*(f32*)((u8*)m->model + 0x58) - start) / (end - start) : 0.0f;
}
/* degrees from the front of the model (+z) to the camera, seen from above */
static f32 SPR_Yaw(const Mtx34* model, const Mtx34* view) {
    f32 x = 0.0f, z = 0.0f;
    for (int r = 0; r < 3; r++) {
        x += view->m[2][r] * model->m[r][0];
        z += view->m[2][r] * model->m[r][2];
    }
    return atan2f(x, z) * 57.29578f;
}
/* What the player does with the unit. The player phase is a process (script lbl_8037DB60, src/game/rB_8002E1C4/
   fn_80047DCC.cpp); its position in the script says how far an order is: 0x10..0x2C the free cursor (as
   rewind.cpp), from 0x5C the unit that was chosen, 0x80 its move range, 0xD0 the way, 0xF4 the command menu,
   from 0x130 the end of its turn. (The flag for a shown range, lbl_804CB700 & 0x400, is no help: the menu
   sets it too when an enemy is in reach.) */
extern u8 lbl_803CA870[];                 /* +0 the unit that was chosen last */
extern u8 lbl_803D9A58[];                 /* the processes: 0x100 of 0xB0 bytes; +0 script, +4 position */
extern char lbl_8037DB60[];
static int SPR_State(MapUnit* m) {
    if (m->unkF4->unk8 != 0 || lbl_803CAB38[0x11] != 0 || m->flags2 & 1) return FE10_SPRITE_IDLE;
    const u32 script = fe10_c32(lbl_8037DB60);
    u32 at = 0;
    for (int i = 0; i < 0x100; i++) {
        const u32* p = (const u32*)(void*)(lbl_803D9A58 + i * 0xB0);
        if (p[0] == script) { at = p[1] - p[0]; break; }
    }
    if (at >= 0x5C && at < 0x130)
        return *(const u32*)(void*)lbl_803CA870 != fe10_c32(m) ? FE10_SPRITE_IDLE
             : at < 0xD0 ? FE10_SPRITE_SELECTED : FE10_SPRITE_ORDER;
    const bool under = m->mapX == (int)*(const f32*)(void*)(lbl_803CAB38 + 0x934) && m->mapY == (int)*(const f32*)(void*)(lbl_803CAB38 + 0x938);
    return under && at >= 0x10 && at <= 0x2C ? FE10_SPRITE_CURSOR : FE10_SPRITE_IDLE;
}
static int SPR_Get(MapUnit* m, Fe10Sprite* s) {
    char keep[0x40], tex[0x40], motion[0x40];
    memcpy(keep, lbl_803E8F98, sizeof keep);
    const char* t = fn_800F47FC(m, m->unkF4->unk8);
    snprintf(tex, sizeof tex, "%s", t ? t : "");
    const char* a = fn_800F0CBC(fn_800F43F0(m), fn_800F43B0(m), m->unkC7 < 0 ? 0 : m->unkC7);
    snprintf(motion, sizeof motion, "%s", a ? a : "");
    memcpy(lbl_803E8F98, keep, sizeof keep);
    Fe10SpriteUnit u = {NULL, NULL, m->unkF4->unk8, motion, tex, SPR_Yaw((Mtx34*)((u8*)m + 0x38), (Mtx34*)fn_8000FB88()),
                        SPR_Phase(m), (unsigned)fn_8017FA1C(), m, SPR_State(m)};
    if (!(m->flags & 4)) {                /* 4: transformed, only its model says what it is */
        const u32* person = (const u32*)(void*)m->tbl;
        const u32* job = (const u32*)(void*)m->data;
        if (person) u.person = (const char*)fe10_p32(person[1]);
        if (job) u.job = (const char*)fe10_p32(job[0]);
    }
    return fe10_sprite_get(&u, s);
}
static inline void SPR_Vtx(const f32* p, u32 c, f32 u, f32 v) {
    for (int k = 0; k < 3; k++) fe10_wgpipe.f32 = p[k];
    fe10_wgpipe.u8 = c >> 24; fe10_wgpipe.u8 = c >> 16; fe10_wgpipe.u8 = c >> 8; fe10_wgpipe.u8 = c;
    fe10_wgpipe.f32 = u; fe10_wgpipe.f32 = v;
}
/* How much of a distant light (fn_8000F48C.cpp GLight) the visible side of a round body gets on average:
   2/3 with the light behind the camera, less the more it shines from behind the unit */
static f32 SPR_Lit(const u8* light, const Mtx34* view) {
    if (!light) return 0.0f;
    const f32* pos = (const f32*)(light + 8);         /* the light shines along this direction */
    f32 len = sqrtf(pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2]);
    if (!(len > 1e-6f)) return 0.5f;
    f32 c = -(view->m[2][0] * pos[0] + view->m[2][1] * pos[1] + view->m[2][2] * pos[2]) / len;
    c = c > 1.0f ? 1.0f : c < -1.0f ? -1.0f : c;
    f32 angle = acosf(c);
    return 2.0f / (3.0f * 3.14159265f) * (sinf(angle) + (3.14159265f - angle) * c) * (light[2] ? light[2] / 100.0f : 1.0f);
}
static int SPR_Draw(MapUnit* m) {
    Fe10Sprite s;
    if (!(m->flags & 2) || !SPR_Get(m, &s)) return 0;
    const Mtx34* view = (const Mtx34*)fn_8000FB88();
    const Mtx34* model = (const Mtx34*)((u8*)m + 0x38);
    /* The picture shows the unit from above as the camera does. Standing upright it would look
       shorter, so it is stretched by the angle of the camera; the part below the feet lies on the
       ground towards the camera. On the screen both give the picture as it was drawn, in the depth
       they are where the unit stands: walls behind it do not cut it. */
    f32 up = -view->m[1][2], down = -view->m[2][2];   /* map: up is -z */
    f32 stand = 1.0f / (up > 0.35f ? up : 0.35f), lie = 1.0f / (down > 0.35f ? down : 0.35f);
    /* 1 for a unit of 100 %; the larger scale of a battle model on the map is not for the sprite */
    f32 size = BMW_Len(model, 0) / (0.06f * fe10_battle_model_scale(fn_800F43F0(m)));
    f32 fx = view->m[2][0], fy = view->m[2][1];       /* on the ground, towards the camera */
    f32 fn = sqrtf(fx * fx + fy * fy);
    if (fn > 1e-4f) fx /= fn, fy /= fn;
    f32 row[3][3];                                    /* top, feet, bottom: offset from the unit */
    f32 t = s.top * stand * size, b = -s.bottom * lie * size;
    row[0][0] = 0.0f, row[0][1] = 0.0f, row[0][2] = -t;
    row[1][0] = 0.0f, row[1][1] = 0.0f, row[1][2] = 0.0f;
    row[2][0] = fx * b, row[2][1] = fy * b, row[2][2] = 0.0f;
    f32 vtx[3][2][3];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 2; c++) {
            f32 side = (c ? s.right : s.left) * size, w[3], v[3];
            for (int k = 0; k < 3; k++) w[k] = model->m[k][3] + row[r][k] + view->m[0][k] * side;
            for (int k = 0; k < 3; k++) v[k] = view->m[k][0] * w[0] + view->m[k][1] * w[1] + view->m[k][2] * w[2] + view->m[k][3];
            /* a little nearer on the line to the eye: same place on the screen, but in front of the ground */
            f32 near_ = v[2] < -1.0f ? 1.0f + 0.12f / v[2] : 1.0f;
            for (int k = 0; k < 3; k++) vtx[r][c][k] = v[k] * near_;
        }
    f32 vm = s.top - s.bottom > 0.0f ? s.v0 + (s.v1 - s.v0) * s.top / (s.top - s.bottom) : s.v1;
    /* the colour of the model (0x80 = as it is; grey after its turn, flashes, fades) in the light of the map */
    u8* set = fn_80010BB0(((const s8*)m->model)[0x81]);   /* the lights of the map */
    u8* light = fn_80010DA4(set, 1);
    const f32 lit = SPR_Lit(light, view);
    const u8* tint = (const u8*)m->model + 8;
    /* the states of a unit that fn_800FB9D0 shows on the model: one colour, grey after its turn, pulsing */
    u8* state = (u8*)m + 0x110;
    const bool plain = *(const u16*)state & 1, acted = !plain && *(const u32*)((const u8*)m + 0x10C) & 1;
    const int pulse = !plain && fn_801092C4(state) ? (u8)fn_8001F060(0x40, 0x80, 0x80, fn_8017FA1C()) : 0x80;
    u32 c = 0;
    for (int k = 0; k < 3; k++) {
        int l = light ? set[2 + k] + (int)(light[4 + k] * lit) : set[2 + k] * 2;
        l = (int)(l * s.brightness);
        int t = tint[k] * pulse >> 7;
        if (plain || acted) t = t < 0x80 ? t * 2 : 255;    /* these two do not double the colour later */
        c = c << 8 | (u32)(t * (l > 255 ? 255 : l) / 255);
    }
    c = c << 8 | tint[3];
    static const bool trace = getenv("FE10_TRACE_SPRITES") != NULL;
    static int traced;
    if (trace && traced++ % 200 == 0)
        fprintf(stderr, "fe10: sprite at %d,%d: camera %.1f degrees above the ground, ambient %d %d %d, light %d %d %d x %.2f, tint %d %d %d %d\n",
                m->mapX, m->mapY, asinf(-view->m[2][2]) * 57.29578f, set[2], set[3], set[4], light ? light[4] : 0,
                light ? light[5] : 0, light ? light[6] : 0, lit, tint[0], tint[1], tint[2], tint[3]);
    fn_80011838(-1);
    fn_80022254(s.tex, 0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    fn_80021C34(1);
    fn_80021F7C(0, 1, 4, 0x3C);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 1, 1, 0, 0, 2);
    fn_80021BF4(1);
    fn_80021CB4(0, 0, 0, 4);
    fn_80021B68(0);
    if (plain) {
        fn_80021E20(0, 0xF, 0xA, 0xA, 0xF);
        fn_80021D18(0, 0, 0, 3, 1, 0);
    } else if (acted) {                   /* the green of the texture for all three */
        fn_80306FD8(1, 1, 1, 1, 3);
        fn_80022158(0, 0, 1);
        fn_80021E20(0, 0xF, 8, 0xA, 0xA);
        fn_80021D18(0, 0, 2, 3, 1, 0);
    } else {
        fn_80021E20(0, 0xF, 8, 0xA, 0xF); /* texture * colour * 2 */
        fn_80021D18(0, 0, 0, 1, 1, 0);
    }
    fn_80021E8C(0, 7, 4, 5, 7);
    fn_80021D9C(0, 0, 0, 0, 1, 0);
    fn_80021BA4(1, 4, 5, 7);
    fn_800217CC(0);                       /* depth after the alpha test: the empty part hides nothing */
    fn_80021808(4, 0, 1, 0, 0);
    fn_80021860(1, 3, 1);
    Mtx34 one = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}};
    fn_80307E48(&one.m[0][0], 0);
    fn_80021784(0);
    fn_80304314(0x98, 0, 6);
    for (int r = 0; r < 3; r++) {
        f32 v = r == 0 ? s.v0 : r == 1 ? vm : s.v1;
        SPR_Vtx(vtx[r][0], c, s.u0, v);
        SPR_Vtx(vtx[r][1], c, s.u1, v);
    }
    if (acted) fn_80022158(0, 0, 0);
    fn_80011838(-1);
    return 1;
}
/* The draw queue keeps Wii code addresses, so it only takes functions of the game: a sprite is queued as
   the first draw list of its model (fn_800183F0), which asks here before it draws. */
extern void fn_800183F0(void*);
static MapUnit* sSprite[256];
static int sSprites;
int fe10_sprite_actor(void* actor) {
    for (int i = 0; i < sSprites; i++)
        if ((void*)sSprite[i]->model == actor) {
            MapUnit* m = sSprite[i];
            sSprite[i] = sSprite[--sSprites];
            return SPR_Draw(m);
        }
    return 0;
}
/* rE fn_800F91B8 / fn_800F93E4: 1 = a sprite is queued, the model is not drawn */
int fe10_sprite_unit(MapUnit* m) {
    Fe10Sprite s;
    if (!fe10_sprites_active() || !SPR_Get(m, &s)) return 0;
    if (!((const u8*)m->model)[8 + 3]) return 1;     /* faded out */
    int i = 0;
    while (i < sSprites && sSprite[i] != m) i++;   /* still there when the last frame was not drawn */
    if (i == 256) return 0;
    if (i == sSprites) sSprite[sSprites++] = m;
    fn_80010788(1, 0x8E, (void*)fn_800183F0, m->model);
    return 1;
}
#endif
}
