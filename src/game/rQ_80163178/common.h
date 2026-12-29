#include "game/names.h"
#include "game/rQ_80163178/types.h"
#pragma use_lmw_stmw on
#pragma auto_inline off

#if TARGET_PC
class Filter {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int at(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1, a2); }
};
#else
class Filter {
public:
    virtual int check(Unit*);
    virtual int at(int, int, int);
};
#endif
struct ListHdr { int n; };
#if TARGET_PC
struct Side { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct Side { Unit* head; Unit* tail; int n; };
#endif
#if TARGET_PC
struct SkillAct { FE10_P32(char) name; FE10_P32(u8) item; FE10_P32(int(Unit*, int, int, int)) func; };
#else
struct SkillAct { char* name; u8* item; int (*func)(Unit*, int, int, int); };
#endif
struct Filt {
    void* vt;
    Unit* u;
};
struct F3 {
    void* vt;
    void* a;
    void* b;
    F3(void* v, void* x, void* y) {
        b = y;
        a = x;
        vt = v;
    }
};
struct FF {
    void* vt;
    Unit* u;
    Filter* f;
    s8 x;
    s8 y;
};

extern "C" Unit* lbl_804CB810;
extern "C" int armyRelation(void*, void*);
static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
static inline BOOL MapOutU(Map* m, Unit* v) {
    s8 x = v->x;
    s8 y = v->y;
    BOOL r = 0;
    if (x < m->x0 || m->x1 - 1 < x || y < m->y0 || m->y1 - 1 < y) {
        r = 1;
    }
    return r;
}
