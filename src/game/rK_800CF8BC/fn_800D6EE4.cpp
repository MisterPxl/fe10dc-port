#include "game/names.h"
/* Battle effect pops for triangle attacks, guardian and support (names guessed). */
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;
#pragma use_lmw_stmw on

struct C4 { u8 r, g, b, a; };
struct Glob {
    u8 pad0[0x3F0];
    u32 u3F0;
    u8 pad3F4[0x48B - 0x3F4];
    u8 b48B;
    u8 pad48C[0x49C - 0x48C];
    u32 u49C;
    u8 pad4A0[0x890 - 0x4A0];
    u32 u890;
    u8 pad894[0xD30 - 0x894];
    u32 uD30;
    u8 padD34[0x15EC - 0xD34];
    u32 fl;
    u32 u15F0;
    u32 u15F4;
};
#if TARGET_PC
struct Item { u32 w0; u8 pad4[0xC]; FE10_P32(const char) o10; };
#else
struct Item { u32 w0; u8 pad4[0xC]; const char* o10; };
#endif
struct Pop { u8 pad[0x30]; int x; int y; int k; u8 pad3C[4]; int t; C4 col; };
struct PU { u8 pad[0x102]; s8 x; s8 y; };

extern "C" {
extern u8 lbl_803C8E80[];
extern char lbl_8036651C[];
extern u8 lbl_80383FF8[];
extern const char* lbl_804CA65C;
extern const char* lbl_804CA660;
extern const char* lbl_804CA664;
extern const char* lbl_804CA6B8;
Item* skillRecordByName(const char*);
#if TARGET_PC   /* skill name key, Unit* results (host pointers) */
int unitAdjacentAlliesWithSkill(void*, const void*, void**);
#else
int unitAdjacentAlliesWithSkill(void*, u32, u32*);
#endif
int unitFindNearbyDaunters(void*, u32*);
void* effectSpawnByName(const char*, void*);
#if TARGET_PC
FE10_PROTO void effectAimAtUnit(void*, p32arg);
#else
void effectAimAtUnit(void*, u32);
#endif
#if TARGET_PC
FE10_PROTO void effectAimAtPair(void*, p32arg, p32arg);
#else
void effectAimAtPair(void*, u32, u32);
#endif
Pop* spriteCreateActive(void*, void*);
const char* skillGetName(Item*);
int sceneryMapProcGet();
void effectNameBannerSpawn(const char*, int, int);
const char* messageTextResolve(const char*);
#if TARGET_PC
FE10_PROTO void unitTurnTowardUnit(p32arg, p32arg, int, int, p32arg);
#else
void unitTurnTowardUnit(u32, u32, int, int, void*);
#endif
void triangleAttackTalkOpen(void*);

static inline void ChatMsg(Glob* g, const char* s) {
    if (g) {
        int t = sceneryMapProcGet();
        if (g->b48B) {
            effectNameBannerSpawn(s, 9, t);
        } else {
            effectNameBannerSpawn(s, 10, t);
        }
    }
}

static inline void Eff(const char* s, u32 u, void* p) {
    if (u) {
        void* m = effectSpawnByName(s, p);
        if (m) effectAimAtUnit(m, u);
    }
}

#if TARGET_PC
static inline void X(Glob* a, Item* v, void* p, u32* buf, int& n, int& j, const char*& s, C4 c, int& r) {
    /* host: the skill record is big-endian file data (+0 name, +0x10 effect name); the
       neighbour list holds host Unit pointers */
    void* ub[0x40];
    n = unitAdjacentAlliesWithSkill(a, fe10_p32(fe10_ld32(&v->w0)), ub);
    if (n > 0) {
        for (j = 0; j < n; j++) {
            Eff((const char*)fe10_p32(fe10_ld32((const u8*)v + 0x10)), fe10_c32(ub[j]), p);
            PU* u = (PU*)ub[j];
            Pop* o = spriteCreateActive(lbl_80383FF8, p);
            o->x = u->x;
            o->y = u->y;
            o->k = 1;
            o->t = 0x3C;
            C4 t = c;
            o->col = t;
        }
        s = skillGetName(v);
        ChatMsg(a, s);
        r = 1;
    }
}
#else
static inline void X(Glob* a, Item* v, void* p, u32* buf, int& n, int& j, const char*& s, C4 c, int& r) {
    n = unitAdjacentAlliesWithSkill(a, v->w0, buf);
    if (n > 0) {
        for (j = 0; j < n; j++) {
            Eff(v->o10, buf[j], p);
            u32 u = buf[j];
            Pop* o = spriteCreateActive(lbl_80383FF8, p);
            o->x = ((PU*)u)->x;
            o->y = ((PU*)u)->y;
            o->k = 1;
            o->t = 0x3C;
            C4 t = c;
            o->col = t;
        }
        s = skillGetName(v);
        ChatMsg(a, s);
        r = 1;
    }
}
#endif
#pragma push
#pragma auto_inline off
int adjacentAlliesSkillEffectStart(Glob* a, void* p) {
    u32 buf[0x40];
    const char* names[4] = {lbl_804CA660, lbl_804CA65C, lbl_804CA664, 0};
    C4 col[3] = {{255, 255, 255, 0x20}, {255, 0, 0, 0x20}, {0, 0, 0, 0x20}};
    /*P*/
    int n;
    int r;
    Item* v;
    int j;
    const char* s;
    int i;
/*E*/
    r = 0;
    for (i = 0; names[i]; i++) {
        v = skillRecordByName(names[i]);
        X(a, v, p, buf, n, j, s, col[i], r);
    }
    return r;
}
#pragma pop

#pragma inline_max_size(4000)
#pragma inline_depth(10)
#pragma push
#pragma auto_inline off
int triangleAttackEffectStart(void*);
#pragma pop
extern C4 lbl_804CD878;
static inline void Eff2(const char* const& s, u32 u, void* p) {
    if (u) {
        void* m = effectSpawnByName(s, p);
        if (m) effectAimAtUnit(m, u);
    }
}
#if TARGET_PC
static inline void Sup(Glob* a, Item* v, void* p, u32* buf, const C4& src, int& n, int& j, u32& u, const char*& s) {
    /* host: unitFindNearbyDaunters fills host Unit pointers; the skill record is big-endian file data
       (+0x10 effect name), as in X above */
    C4 k = src;
    void* ub[0x40];
    (void)buf;
    n = unitFindNearbyDaunters(a, (u32*)(void*)ub);
    if (n > 0) {
    for (j = 0; j < n; j++) {
        Eff((const char*)fe10_p32(fe10_ld32((const u8*)v + 0x10)), fe10_c32(ub[j]), p);
        u = fe10_c32(ub[j]);
        PU* pu = (PU*)ub[j];
        Pop* o = spriteCreateActive(lbl_80383FF8, p);
        o->x = pu->x;
        o->y = pu->y;
        o->k = 3;
        o->t = 0x3C;
        C4 t = k;
        o->col = t;
    }
        s = skillGetName(v);
        ChatMsg(a, s);
    }
}
#else
static inline void Sup(Glob* a, Item* v, void* p, u32* buf, const C4& src, int& n, int& j, u32& u, const char*& s) {
    C4 k = src;
    n = unitFindNearbyDaunters(a, buf);
    if (n > 0) {
    for (j = 0; j < n; j++) {
        Eff(v->o10, buf[j], p);
        u = buf[j];
        Pop* o = spriteCreateActive(lbl_80383FF8, p);
        o->x = ((PU*)u)->x;
        o->y = ((PU*)u)->y;
        o->k = 3;
        o->t = 0x3C;
        C4 t = k;
        o->col = t;
    }
        s = skillGetName(v);
        ChatMsg(a, s);
    }
}
#endif
static inline void W1(Glob* a, Item* v, void* p, u32* buf, const C4& c, int& n, int& j, u32& u, const char*& s) { Sup(a, v, p, buf, c, n, j, u, s); }
static inline void W2(Glob* a, Item* v, void* p, u32* buf, const C4& c, int& n, int& j, u32& u, const char*& s) { W1(a, v, p, buf, c, n, j, u, s); }
static inline void W3(Glob* a, Item* v, void* p, u32* buf, const C4& c, int& n, int& j, u32& u, const char*& s) { W2(a, v, p, buf, c, n, j, u, s); }
static inline int Guard(void* p) {
    Glob* g = (Glob*)lbl_803C8E80;
    if (!(g->fl & 0x40000)) return 0;
    u32 u2;
    u32 u1;
    u1 = g->u890;
    u2 = g->uD30;
    if (!u1 || !u2) return 0;
    Eff2(lbl_8036651C + 0x50, u1, p);
    Eff2(lbl_8036651C + 0x50, u2, p);
    ChatMsg((Glob*)(lbl_803C8E80 + 0x4A0), messageTextResolve(lbl_8036651C + 0x5D));
    return 1;
}
static inline void Sup2(Glob* a, void* p) {
    if (!a) return;
    u32 u2;
    u32 u1;
    u1 = a->u3F0;
    u2 = a->u49C;
    if (!u1 || !u2) return;
    Eff2(lbl_8036651C + 0x68, u1, p);
    Eff2(lbl_8036651C + 0x68, u2, p);
    ChatMsg(a, messageTextResolve(lbl_8036651C + 0x74));
}
static inline Glob* G2(Glob* g) { return (Glob*)((u8*)g + 0x4A0); }
static inline void fn_800D724C_i(Glob* g, Glob* g2, void* p) {
    u32 b2[0x40];
    u32 b1[0x40];
    /*P*/
    const char* s2;
    int n1;
    int j1;
    Item* v;
    u32 u1;
    int n2;
    int j2;
    Item* v2;
    u32 u2;
    const char* s1;
/*E*/

    adjacentAlliesSkillEffectStart(g, p);
    adjacentAlliesSkillEffectStart(g2, p);
    v = skillRecordByName(lbl_804CA6B8);
    W1(g, v, p, b1, lbl_804CD878, n1, j1, u1, s1);
    v2 = skillRecordByName(lbl_804CA6B8);
    W3(g2, v2, p, b2, lbl_804CD878, n2, j2, u2, s2);
    if (!Guard(p)) {
        Sup2(g, p);
        Sup2(g2, p);
    }
    triangleAttackEffectStart(p);
}
void supportEffectStart(void* p) { Glob* g = (Glob*)lbl_803C8E80; Glob* g2 = (Glob*)((u8*)g + 0x4A0); fn_800D724C_i(g, g2, p); }
}
