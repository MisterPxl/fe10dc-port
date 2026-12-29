#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

#if TARGET_PC   /* lbl_804CB7C4 / EIDTable / SND_SFX_MAYA_DATA: big-endian file data */
#define FE10_LD(...) fe10_ld32(&(__VA_ARGS__))
#define FE10_PNAME(t) ((char*)fe10_p32(fe10_ld32(&(t)->name)))
typedef struct Pair { u32 name; int v; } Pair;
#else
#define FE10_LD(...) __VA_ARGS__
#define FE10_PNAME(t) t->name
typedef struct Pair { char* name; int v; } Pair;
#endif
typedef struct IdEnt { u32 id; u32 v; } IdEnt;
typedef struct IdTbl { s32 n; IdEnt e[1]; } IdTbl;
typedef struct Grp { u8 pad[3]; u8 n; u16 ids[1]; } Grp;

extern u8 lbl_803674B4[];
extern void* lbl_804CB7C4;
extern u32 bufReadBE16(void**);
extern int fn_80291188(char*, char*);
extern IdTbl* residentSymbolFind(char*);
extern IdTbl* residentDataFindByName(char*);
extern void* gActorOwnerClip(void*);
extern int gAnimEventEntriesCopy(void*, Grp**);
extern u32 effectNameById(u32);
#if TARGET_PC
extern FE10_PROTO void effectRecordPreload(char *);
#else
extern void effectRecordPreload(u32);
#endif
extern int gActorHasEventId(void*, int);
extern int gActorEventSlotValue(void*, int);
extern void lightChangeStart(int, int, int, int, int, void*);

static inline int Spec(char* s) {
    char* base = (char*)lbl_803674B4;
    int r;
    if (fn_80291188(base + 0x4A0, s) == 0) return -1;
    r = fn_80291188(base + 0x4A5, s) == 0;
    return -r;
}
int weaponAnimSetIndexByName(char* s) {
    void* b = lbl_804CB7C4;
    int n = (u16)bufReadBE16(&b);
    Pair* t;
    int i;
    bufReadBE16(&b);
#if TARGET_PC
    t = (Pair *)b;
#else
    t = b;
#endif
    for (i = 0; i < n; i++, t++) {
        if (fn_80291188(FE10_PNAME(t), s) == 0) return i;
    }
    return Spec(s);
}

u32 animEventTagResolve(u32 id) {
    IdTbl* t;
    u32 r;
    if (id == 0xFFFF) return 0;
    if (id < 1000) return 0;
    r = 0;
    t = residentSymbolFind((char*)lbl_803674B4 + 0x580);
    if (t == 0) return 0;
    {
        int n = FE10_LD(t->n);
        IdEnt* e = t->e;
        int lo = 0;
        int hi = n - 1;
        while (lo <= hi) {
            int mid = lo + ((hi - lo) >> 1);
            IdEnt* m = &e[mid];
            if (FE10_LD(m->id) < id) {
                lo = mid + 1;
            } else if (FE10_LD(m->id) > id) {
                hi = mid - 1;
            } else {
                return FE10_LD(m->v);
            }
        }
        {
            int i;
            for (i = 0; i < n; i++, e++) {
                if (FE10_LD(e->id) == id) {
                    r = FE10_LD(e->v);
                    break;
                }
            }
        }
    }
    return r;
}

u32 effectNameById(u32 id) {
    IdTbl* t;
    if (id == 0xFFFF) return 0;
    if (id < 300 || id >= 1000) return 0;
    t = residentDataFindByName((char*)lbl_803674B4 + 0x595);
    {
        int lo = 0;
        int n = FE10_LD(t->n);
        IdEnt* e = t->e;
        int hi = n - 1;
        while (lo <= hi) {
            int mid = lo + ((hi - lo) >> 1);
            s32 k = FE10_LD(e[mid].id);
            if (k < (s32)id) {
                lo = mid + 1;
            } else if (k > (s32)id) {
                hi = mid - 1;
            } else {
                return FE10_LD(e[mid].v);
            }
        }
        {
            int i;
            u32 r = 0;
            for (i = 0; i < n; i++, e++) {
                if (FE10_LD(e->id) == id) {
                    r = FE10_LD(e->v);
                    break;
                }
            }
            return r;
        }
    }
}

#pragma use_lmw_stmw on
int animEventEffectsPreload(void* m) {
    u32 out[64];
    Grp* grp[64];
    u32* r;
    int ng;
    Grp** gp;
    u16* ip;
    u32* q;
    int cnt;
    int i;
    Grp* g;
    int j;
    int j2;
    if (m == 0) return 0;
    {
        void* o = gActorOwnerClip(m);
        if (o == 0) return 0;
        q = out;
        cnt = 0;
        ng = gAnimEventEntriesCopy(o, grp);
    }
    gp = grp;
    for (i = 0; i < ng; gp++, i++) {
        g = *gp;
        ip = (u16*)g;
        for (j = 0; j < g->n; ip += 2, j++) {
            u32 v = effectNameById(ip[2]);
            if (v) {
                *q++ = v;
                cnt++;
            }
        }
    }
    r = out;
    for (j2 = 0; j2 < cnt; r++, j2++) {
#if TARGET_PC
        effectRecordPreload((char*)fe10_p32(*r));
#else
        effectRecordPreload(*r);
#endif
    }
    return cnt;
}
#pragma use_lmw_stmw off

static inline void Set4(int i, int a, int b, void* p) { lightChangeStart(i, a, a, b, 0, p); }
