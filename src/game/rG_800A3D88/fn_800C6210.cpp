#include "game/names.h"
#include "game/rG_800A3D88/types.h"
extern "C" {
#if TARGET_PC   /* face data record: big-endian file data */
struct FR { u8 p[0x20]; FE10_BE16 m20; u8 p22[2]; u8 m24; u8 m25; };
#else
struct FR { u8 p[0x20]; u16 m20; u8 p22[2]; u8 m24; u8 m25; };
#endif
#if TARGET_PC
struct FaceD { FE10_P32(void*) m0; };
#else
struct FaceD { void** m0; };
#endif
#if TARGET_PC
struct Fc {
    u8 p[0x30];
    FE10_P32(void) m30;
    FE10_P32(FR) m34;
    f32 m38, m3c;
    u8 m40; u8 m41; u8 m42; s8 m43;
    u8 p44[4];
    u32 m48;
    FE10_P32(void) m4c;
    FE10_P32(void) m50;
};
#else
struct Fc {
    u8 p[0x30];
    void* m30;
    FR* m34;
    f32 m38, m3c;
    u8 m40; u8 m41; u8 m42; s8 m43;
    u8 p44[4];
    u32 m48;
    void* m4c;
    void* m50;
};
#endif
struct Ey { s16 a, b; };
#if TARGET_PC
struct Fp { u8 p[0x30]; FE10_P32(Fc) m30; u8 p34[8]; Ey e[2]; };
#else
struct Fp { u8 p[0x30]; Fc* m30; u8 p34[8]; Ey e[2]; };
#endif
extern const f32 lbl_804CD588, lbl_804CD564;
void faceEyeDraw(f32, Fc*, int, int, int, int, int, int);
void portraitEyeStep(Fp* f, int w, int k) {
    Ey* e = w == 0 ? &f->e[0] : &f->e[1];
    switch (k) {
    case 0: e->b--; break;
    case 1:
        if (e->b < 2) e->b++;
        else if (e->b > 2) e->b--;
        break;
    case 2: e->b++; break;
    }
    if (e->b < 0) e->b = 0;
    if (e->b > 5) e->b = 5;
    switch (e->b) {
    case 0: e->a = 0; break;
    case 1: case 2: e->a = 1; break;
    case 3: case 4: case 5: e->a = 2; break;
    }
    Fc* c = f->m30;
    u32 fl = c->m48;
    f32 v = (f32)c->m34->m25 / lbl_804CD588;
    if (fl & 0x80) v += (f32)c->m40;
    if (fl & 0x20000) v -= lbl_804CD564;
    if (fl & 0x40000) v += lbl_804CD564;
    Ey* e2 = w == 0 ? &f->e[0] : &f->e[1];
    faceEyeDraw(v, c, (int)c->m38, (int)c->m3c, c->m42, w, e2->a, 1);
}
extern Fc* lbl_803E50D0[8];
extern u8 lbl_803827A8[];
extern char lbl_80365E0C[];
#if TARGET_PC
FE10_PROTO Fc* procCreate(void*, p32arg);
#else
Fc* procCreate(void*, int);
#endif
FR* residentSymbolFind(const char*);
#if TARGET_PC
FE10_PROTO char * fn_80291480(const char*, const char*);
#else
int fn_80291480(const char*, const char*);
#endif
void* sheetCacheAcquire(void*);
static inline FR* FontGet(const char* name) {
    FR* r = residentSymbolFind(name);
    if (r != NULL) return r;
    return residentSymbolFind(lbl_80365E0C + 0x3A);
}
#pragma use_lmw_stmw on
Fc* portraitCardCreate(const char* name, u32 fl) {
    char* base;
    int off;
    int s;
    int i;
    FR* r;
    Fc* f;

    for (i = 0; i < 8; i++) {
        if (lbl_803E50D0[i] == NULL) { s = i; break; }
    }
    if (i == 8) return NULL;
    base = (char*)lbl_803E50D0;
    off = s * 4;
#if TARGET_PC
    if (((Fc**)base)[s] != NULL) return NULL;   /* host: the slot table is void*[8] in every other file */
#else
    if (*(Fc**)(base + off) != NULL) return NULL;
#endif
    f = procCreate(lbl_803827A8, 3);
    r = FontGet(name);
    f->m34 = r;
    f->m40 = s;
    f->m41 = -1;
    f->m42 = 0;
    f->m48 = (fl | 0x400) & ~0xC00;
    if (r->m24 == 0) f->m48 |= 0x800;
    f->m43 = -1;
    if (fn_80291480(name, lbl_80365E0C + 0x44)) f->m48 |= 0x1000;
#if TARGET_PC
    ((Fc**)base)[s] = f;
#else
    *(Fc**)(base + off) = f;
#endif
#if TARGET_PC   /* face record +0: big-endian relocated pointer */
    f->m30 = sheetCacheAcquire(fe10_p32(fe10_ld32((void*)f->m34)));
#else
    f->m30 = sheetCacheAcquire(*(void**)f->m34);
#endif
    return f;
}
extern u8 lbl_803827C0[], lbl_803827F8[], lbl_80382814[];
void* fn_80081050b(void*, void*);
#pragma use_lmw_stmw off
#pragma use_lmw_stmw on
#if TARGET_PC
struct Fx4 { u8 p[0x30]; FE10_P32(void) m30; };
#else
struct Fx4 { u8 p[0x30]; void* m30; };
#endif

}
