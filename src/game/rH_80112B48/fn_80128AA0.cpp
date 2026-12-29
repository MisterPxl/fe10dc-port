#include "game/names.h"
/* unitRankedClassWeaponId (0x2D0): exact (round 21; check_func.py --strict-references MATCH).
 * Looks up the weapon-rank variant of a unit's job: takes the job's id string (job->s1C), drops its last
 * character and appends "3", "2" or "1" by unitWeaponRankFor(u, 5) (>= 0x14b, >= 0xfb, else), then returns
 * itemRecordByName(name). MSL std::string throughout:
 *   std::string s(job->s1C); s = s.substr(0, s.size() - 1); s += "3"/"2"/"1"; return itemRecordByName(s.c_str());
 * Shares the string pool lbl_80369170 with stringSubstr (substr constructor, wip/r19b_fn_80128FFC.cpp).
 * Codegen notes: the string is a struct with only a destructor (construction through the strCtor inline keeps
 * the Empty temporaries in the original's slots; a real constructor moves them); the result of itemRecordByName is
 * returned straight from the call so that the destructor temp gets r31. The "3"/"2"/"1" literals are the
 * first six bytes of the pool lbl_80369170 (pool_strings on); stringSubstr's "basic_string: out_of_range"
 * follows there.
 */
#include "game/rH_80112B48/types.h"
#pragma pool_strings on
struct Empty {
    Empty() {}
    char c;
};
struct MslString {
    union {
#if TARGET_PC   /* MSL string header, Wii byte layout (fe10/msl_str.h) */
        struct { union { fe10_msl_lng isLong; fe10_msl_cap pad; }; u32 size; FE10_P32(char) data; } l;
#else
        struct { u32 isLong : 1; u32 pad : 31; u32 size; char* data; } l;
#endif
#if TARGET_PC   /* MSL string header, Wii byte layout (fe10/msl_str.h) */
        struct { union { fe10_msl_slng isLong; fe10_msl_slen size; }; char data[11]; } s;
#else
        struct { u8 isLong : 1; u8 size : 7; char data[11]; } s;
#endif
    };
};
#if TARGET_PC
struct JobS { u8 pad0[0x1c]; FE10_P32(const char) s1C; };
#else
struct JobS { u8 pad0[0x1c]; const char* s1C; };
#endif
#if TARGET_PC
struct UnitS { u8 pad0[0xf0]; FE10_P32(JobS) job; };
#else
struct UnitS { u8 pad0[0xf0]; JobS* job; };
#endif
extern "C" {
u32 strlen(const char*);
void stringReserveGrow(MslString*, u32);
void stringReplaceRange(MslString*, u32, u32, const char*, const char*, Empty);
void fn_80079210(void*);
void* itemRecordByName(const char*);
int unitWeaponRankFor(UnitS*, int);
void stringSubstr(MslString* out, MslString* str, u32 pos, u32 n);
void* unitRankedClassWeaponId(UnitS* u);
}
static inline u32 strSize(const MslString* s) { return s->l.isLong == 0 ? s->s.size : s->l.size; }
static inline const char* strData(const MslString* s) { return s->l.isLong == 0 ? s->s.data : s->l.data; }
static inline void strCtor(MslString* s, const char* p) {
    u32 n;
    *(u32*)s = 0;
    s->l.size = 0;
    s->l.data = 0;
    n = strlen(p);
    stringReserveGrow(s, n);
    stringReplaceRange(s, 0, 0, p, p + n, Empty());
}
static inline void strDtor(MslString* s) {
    if (s->l.isLong) {
        fn_80079210(s->l.data);
    }
}
static inline void strAssign(MslString* s, const MslString* o) {
    if (s->l.isLong == 0 && o->l.isLong == 0) {
        *s = *o;
    } else {
        u32 n = s->l.isLong ? s->l.size : s->s.size;
        const char* p;
        u32 m;
        if (o->l.isLong == 0) {
            p = o->s.data;
            m = o->s.size;
        } else {
            p = o->l.data;
            m = o->l.size;
        }
        stringReplaceRange(s, 0, n, p, p + m, Empty());
    }
}
static inline void strAppend(MslString* s, const char* p) {
    u32 n = strSize(s);
    stringReplaceRange(s, n, 0, p, p + strlen(p), Empty());
}
struct Str : MslString {
    ~Str() { strDtor(this); }
};
extern "C" void* unitRankedClassWeaponId(UnitS* u) {
    const char* name = u->job->s1C;
    int lv;
    if (name == 0) {
        return 0;
    }
    Str s;
    strCtor(&s, name);
    lv = unitWeaponRankFor(u, 5);
    {
        Str t;
        stringSubstr(&t, &s, 0, strSize(&s) - 1);
        strAssign(&s, &t);
    }
    if ((s16)lv >= 0x14b) {
        strAppend(&s, "3");
    } else if ((s16)lv >= 0xfb) {
        strAppend(&s, "2");
    } else {
        strAppend(&s, "1");
    }
    return itemRecordByName(strData(&s));
}
