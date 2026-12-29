#include "game/names.h"
// WIP, does not match: 14 lines: name/n and j registers. Frame struct gives the stack; a plain local order may be nicer.
#include "game/rG_800A3D88/types.h"

// Preloads the camera files for one attack.
extern "C" {
#if TARGET_PC
struct Req { u8 p[0xC]; FE10_P32(const char) m0c; FE10_P32(const char) m10; FE10_P32(const char) m14; FE10_P32(const char) m18; FE10_P32(void) m1c; };
#else
struct Req { u8 p[0xC]; const char* m0c; const char* m10; const char* m14; const char* m18; void* m1c; };
#endif
#if TARGET_PC
struct E688 { FE10_P32(const char) name; FE10_BES16 m4[6]; };   /* FE10Battle.cms: native pointers, big-endian numbers */
#else
struct E688 { const char* name; s16 m4[6]; };
#endif
#if TARGET_PC
struct E684 { u8 p[0xB]; u8 n; FE10_P32(u8) idx; u8 p10[4]; };
#else
struct E684 { u8 p[0xB]; u8 n; u8* idx; u8 p10[4]; };
#endif
#if TARGET_PC
struct E680 { u8 p[4]; FE10_P32(const char) name; u8 p8[4]; };
#else
struct E680 { u8 p[4]; const char* name; u8 p8[4]; };
#endif
extern char lbl_803651B0[];
extern u8* lbl_804CB680;
extern u8* lbl_804CB684;
extern u8* lbl_804CB688;
void effectRecordPreload(const char*);
u8 fxKindForMode(Req*, int);
void effectHandPowderPreload();
u32 bufReadBE16(u8**);
int fn_80291188(const char*, const char*);
int fn_80290DDC(char*, const char*, ...);
int fileTableFlagsOfName(const char*);
void filePreloadByName(const char*, int);
void* procBSkyActorFind();
void battleSkyPreloadByKey(void*, void*);
#if TARGET_PC
struct FA6978 { FE10_P32(u8) r0; FE10_P32(u8) r1; FE10_P32(u8) r2; FE10_P32(u8) r3; char buf[0x40]; };
#else
struct FA6978 { u8* r0; u8* r1; u8* r2; u8* r3; char buf[0x40]; };
#endif
static inline u16 Count(u8** r, u8* tbl) {
    *r = tbl;
    u16 n = bufReadBE16(r);
    bufReadBE16(r);
    return n;
}
static inline u8* Data(u8** r, u8* tbl) {
    *r = tbl;
    bufReadBE16(r);
    bufReadBE16(r);
    return *r;
}
static inline E688* Find688(FA6978* f, const char* name) {
/*P*/
const char* nm;
E688* e;
int i;
int n;
/*E*/
    nm = name;
    if (nm == NULL) return NULL;
#if TARGET_PC
    n = Count(fe10_slot(&f->r2), lbl_804CB688);
#else
    n = Count(&f->r2, lbl_804CB688);
#endif
#if TARGET_PC
    e = (E688*)Data(fe10_slot(&f->r3), lbl_804CB688);
#else
    e = (E688*)Data(&f->r3, lbl_804CB688);
#endif
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, nm) == 0) return e;
    }
    return NULL;
}
static inline E684* Get684(FA6978* f, E688* e, int k) {
    if (k < 0) return NULL;
    int j = e->m4[k];
    if (j < 0) return NULL;
#if TARGET_PC
    return (E684*)Data(fe10_slot(&f->r1), lbl_804CB684) + j;
#else
    return (E684*)Data(&f->r1, lbl_804CB684) + j;
#endif
}
static inline E680* Get680(FA6978* f, int j) {
    if (j < 0) return NULL;
#if TARGET_PC
    return (E680*)Data(fe10_slot(&f->r0), lbl_804CB680) + j;
#else
    return (E680*)Data(&f->r0, lbl_804CB680) + j;
#endif
}
static inline const char* Exists(char* buf, const char* s) {
    fn_80290DDC(buf, lbl_803651B0 + 0x1F, s);
    if (fileTableFlagsOfName(buf) == 0x40000) return NULL;
    return buf;
}
#pragma use_lmw_stmw on
void fxActionPreloadForMode(Req* q, int k) {
    FA6978 f;
/*P*/
int i;
int n;
E688* e;
E684* g;
void* p;
/*E*/
    effectRecordPreload(q->m0c);
    effectRecordPreload(q->m10);
    effectRecordPreload(q->m14);
    effectRecordPreload(q->m18);
    if (fxKindForMode(q, -1) == 9) effectHandPowderPreload();
    e = Find688(&f, q->m14);
    if (e != NULL) {
        g = Get684(&f, e, k);
        if (g != NULL) {
            n = g->n;
            for (i = 0; i < n; i++) {
                E680* h = Get680(&f, g->idx[i]);
                if (h != NULL) {
                    if (Exists(f.buf, h->name)) filePreloadByName(f.buf, 0x40);
                }
            }
        }
    }
    p = procBSkyActorFind();
    if (p != NULL) battleSkyPreloadByKey(p, q->m1c);
}
}
