#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
struct Empty { Empty() {} char c; };
#if TARGET_PC   /* MSL string header, Wii byte layout (fe10/msl_str.h) */
struct MslString { union { struct { union { fe10_msl_lng isLong; fe10_msl_cap pad; }; u32 size; FE10_P32(char) data; } l; struct { union { fe10_msl_slng isLong; fe10_msl_slen size; }; char data[11]; } s; }; };
#else
struct MslString { union { struct { u32 isLong : 1; u32 pad : 31; u32 size; char* data; } l; struct { u8 isLong : 1; u8 size : 7; char data[11]; } s; }; };
#endif
u32 strlen(const char*);
void stringReserveGrow(MslString*, u32);
MslString* stringReplaceRange(MslString*, u32, u32, const char*, const char*, Empty);
void fn_80079210(void*);
void gSceneDeferredCallAdd(void*, void*);
void gActorDestroy(void* p);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void* p);
#endif
void* gActorCreate(void);
void* fileLoadByName(const char*, int);
void gActorSkeletonReplace(void*, const char*);
void gActorMaterialsReplace(void*, const char*);
void gActorSheetReplaceWithPalette(void*, const char*);
void gActorBuffersAllocate(void*);
void cc0TextureRecord(void*, void*);
extern char lbl_80371974[];
#if TARGET_PC
struct St { u8 p[0x64]; FE10_P32(u32) a64; FE10_P32(void) a68; };
#else
struct St { u8 p[0x64]; u32* a64; void* a68; };
#endif
static inline u32 strSize(MslString* s) { return s->l.isLong == 0 ? s->s.size : s->l.size; }
static inline char* strData(MslString* s) { return s->l.isLong == 0 ? s->s.data : s->l.data; }
static inline void strZero(MslString* s) { *(u32*)s = 0; ((u32*)s)[1] = 0; ((u32*)s)[2] = 0; }
static inline void strFree(MslString* s) { if (s->l.isLong != 0) fn_80079210(s->l.data); }
static inline void app(MslString* s, const char* p, u32 n, Empty e) { stringReplaceRange(s, n, 0, p, p + strlen(p), e); }
static inline MslString* rp(MslString* s,u32 o,const char* a,const char* b,Empty e){return stringReplaceRange(s,o,0,a,b,e);}
static inline MslString* rq(MslString* s,u32 o,const char* a,const char* b){Empty e; return stringReplaceRange(s,o,0,a,b,e);}
static inline MslString* rq2(MslString* s,u32 o,const char* a,const char* b){return rp(s,o,a,b,Empty());}
static inline MslString* rq3(MslString* s,u32 o,const char* a,const char* b){return rq(s,o,a,b);}
static inline MslString* d1(MslString* s,u32 o,const char* a,const char* b){return rp(s,o,a,b,Empty());}
static inline MslString* d2(MslString* s,u32 o,const char* a,const char* b){return d1(s,o,a,b);}
static inline MslString* d3(MslString* s,u32 o,const char* a,const char* b){return d2(s,o,a,b);}
static inline void ap1(MslString* s,u32 o,const char* a){ d1(s,o,a,a+strlen(a)); }
static inline void ap2(MslString* s,u32 o,const char* a){ d2(s,o,a,a+strlen(a)); }
static inline void ap3(MslString* s,u32 o,const char* a){ d3(s,o,a,a+strlen(a)); }
static inline void ap0(MslString* s,u32 o,const char* a,Empty e){ stringReplaceRange(s,o,0,a,a+strlen(a),e); }
static inline void w1(MslString* s,u32 o,const char* a){ ap0(s,o,a,Empty()); }
static inline void w2(MslString* s,u32 o,const char* a){ w1(s,o,a); }
static inline void w3(MslString* s,u32 o,const char* a){ w2(s,o,a); }
static inline void v1(MslString* s,u32 o,const char* a,Empty e){ ap0(s,o,a,e); }
static inline void v2(MslString* s,u32 o,const char* a,Empty e){ v1(s,o,a,e); }
void stringConstructConcatCString(MslString* r, MslString* a, const char* b) {
/*P*/
    u32 n;
    u32 m;
    const char* d;
    const char* q;
/*E*/
    strZero(r);
    m = strlen(q = b);
    if (a->l.isLong == 0) { d = a->s.data; n = a->s.size; } else { d = a->l.data; n = a->l.size; }
    stringReserveGrow(r, n + m);
    { Empty e; r = stringReplaceRange(r, 0, 0, d, d + n, e); }
    rp(r,n,q,q+m,Empty());
}
void shopListWindowPreviewBuild(St* o, u8*** w) {
    MslString st;
/*P*/
    const char* p;
    const char* p2;
    u32 n;
    const char* p3;
    u32 n3;
    u32 n2;
    const char* b;
/*E*/
    if (o->a64 != NULL) gSceneDeferredCallAdd(gActorDestroy, o->a64);
    if (o->a68 != NULL) gSceneDeferredCallAdd(fileTableReleaseByHandle, o->a68);
#if TARGET_PC   /* w: item (It) whose first word is a 32-bit pointer to the item record */
    if (w != NULL && *(u32*)w != 0) {
#else
    if (w != NULL && *w != NULL) {
#endif
    o->a64 = (u32*)gActorCreate();
    b = lbl_80371974;
    strZero(&st);
    p = b + 0xf;
    n = strlen(p);
    stringReserveGrow(&st, n);
    {Empty e; stringReplaceRange(&st, 0, 0, p, p + n, e);}
    p2 = b + 0x14;
    if (st.l.isLong == 0) n2 = st.s.size; else n2 = st.l.size;
    ap0(&st,n2,p2,Empty());
#if TARGET_PC   /* record's first word: 32-bit pointer to the id ("IID_...") */
    p3 = (const char*)fe10_p32(*(u32*)fe10_p32(*(u32*)w)) + 4;
#else
    p3 = (const char*)(**w + 4);
#endif
    if (st.l.isLong == 0) n3 = st.s.size; else n3 = st.l.size;
    w1(&st,n3,p3);
    {
        MslString t;
        stringConstructConcatCString(&t, &st, lbl_80371974 + 0x1b);
        o->a68 = fileLoadByName(strData(&t), 0);
        strFree(&t);
    }
    {
        MslString t;
        stringConstructConcatCString(&t, &st, lbl_80371974 + 0x22);
        gActorSkeletonReplace(o->a64, strData(&t));
        strFree(&t);
    }
    {
        MslString t;
        stringConstructConcatCString(&t, &st, lbl_80371974 + 0x27);
        gActorMaterialsReplace(o->a64, strData(&t));
        strFree(&t);
    }
    {
        MslString t;
        stringConstructConcatCString(&t, &st, lbl_80371974 + 0x2d);
        gActorSheetReplaceWithPalette(o->a64, strData(&t));
        strFree(&t);
    }
    *o->a64 |= 0xF0210000;
    gActorBuffersAllocate(o->a64);
    cc0TextureRecord(o->a64, w);
    strFree(&st);
    }
}
}
