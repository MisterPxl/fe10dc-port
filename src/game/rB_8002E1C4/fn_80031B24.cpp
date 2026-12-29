#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma use_lmw_stmw on
extern const char lbl_80361390[0x200];
extern void* lbl_804CA4DC;
typedef struct SysInfo { u8 pad[0x1bc8]; u8 lang; } SysInfo;
struct SkD { u8 pad[0x1f]; u8 x1f; };
#if TARGET_PC
struct Sk { FE10_P32(SkD) d; };
#else
struct Sk { SkD* d; };
#endif
struct BU { u8 pad[0x12c]; u8 x12c[4]; };
extern "C" {
SysInfo* saveSystemBlockAddress(void);
const char* skillGetName(SkD*);
#if TARGET_PC
FE10_PROTO const char* skillGetNameArticle(Sk*, p32arg);
#else
const char* skillGetNameArticle(Sk*, int);
#endif
int fn_80290D04(char* buf, int n, const char* fmt, ...);
void messageArgSetString(int idx, const char* s);
int skillTableHasName(void* skills, void* sid);
const char* messageTextResolveFormatted(const char* key, int a);
#if TARGET_PC
FE10_PROTO void procReportSpawn(const char* msg, ptr32<const void>, void* a, int b);
#else
void procReportSpawn(const char* msg, const char* sfx, void* a, int b);
#endif
static inline int Ix(SkD* d) { return d->x1f ? d->x1f - 1 : 0; }
#pragma inline_max_size(4000)
static inline void body(Sk* s, void* a, BU* u, const char*& nm) {
    /*P*/
    int ix;
    const char* pool;
    const char* key;
    /*E*/
    char buf[0x80];
        pool = lbl_80361390;
    key = pool + 0x8c;
    switch (saveSystemBlockAddress()->lang) {
    case 1:
        ix = Ix(s->d);
        nm = skillGetName(s->d);
        fn_80290D04(buf, 0x80, pool + 0x98, skillGetNameArticle(s, 0), nm, ix);
        break;
    default:
        {
        const char* n2 = skillGetName(s->d);
        fn_80290D04(buf, 0x80, pool + 0xa7, Ix(s->d), n2);
        }
        break;
    }
    messageArgSetString(0, buf);
    procReportSpawn(messageTextResolveFormatted(key, skillTableHasName(u->x12c, lbl_804CA4DC)), pool, a, 0);
}
void getSkillNotice(Sk* s, void* a, BU* u) { const char* nm; body(s, a, u, nm); }
}
