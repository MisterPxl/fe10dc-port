/* fn_8014EAC4: exact (round m2, agent m2-a). From equiv/fn_8014EAC4.cpp: the loop walks a Fog* that steps by sizeof(Layer) and reads l->l[0] (the original's strength-reduced pointer starts as a copy of p, offsets 0x30..), which puts the counter's li before the copy and fixes the r29/r30 swap. */
/* Fog layer process and message-log text ring, 8014EABC..8014FC6C. */
#include "game/rM_8014C9F8/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif

struct Color {
    u8 r, g, b, a;
};

struct Layer {
    s16 x;   /* +0 */
    s16 y;   /* +2 */
    s16 vx;  /* +4 */
    s16 vy;  /* +6 */
    u8 a0;   /* +8 */
    u8 a1;   /* +9 */
};

struct Fog : Proc {
    Layer l[2];     /* 0x30 */
    u8 pad44[0];
    f32 z;          /* 0x44 */
};

#if TARGET_PC
struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     FE10_P32(void) obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};
#else
struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     /* 0x4242 */
    void* obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};
#endif

extern "C" {

#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
};
#else
class Pad5B8 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual u32 v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 v48();
    virtual void v4C(); virtual void v50();
    virtual int v54();
};
#endif
extern Pad5B8* lbl_804CB5B8;
#if TARGET_PC
class Del {
public:
    u8 pad[0x28];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    /* slot 0x14: destructor */
};
#else
class Del {
public:
    u8 pad[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual ~Del();
};
#endif
extern Msg lbl_80413F10;
extern u8 lbl_80386DB8[];
extern char lbl_804CA798[8];
extern void fn_803080DC(int, int, int, int);
extern void* fn_80078CCC(int, char*, int);
extern void* fn_80179660(void*);
extern void fn_8017980C(void*, int, int, int);
extern void fn_80179854(void*, f32);
extern void fn_8017985C(void*, int);
extern void fn_80179864(void*, int);
extern void fn_8014F288(Msg*, void*);
extern void fn_8007E7DC(u8);
extern void fn_8007E174(void*, int);
extern void fn_800803F0(f32, f32, f32, f32);
extern void fn_800804D4(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void fn_8007E74C(ptr32<const void>, ptr32<const void>);
#else
extern void fn_8007E74C(void (*)(void), void*);
#endif
extern void fn_80080330(f32, f32);
extern Color* fn_800CD204(int);
extern void fn_80080508(Color);
extern char* fn_80291314(const char*, int);
extern int fn_80290DDC(char*, const char*, ...);
extern void fn_80080C24(const char*);
extern void fn_8007E7B4(void);
extern void fn_80179A7C(void*, int);
extern void fn_80179888(void*, int);
extern void fn_80179A84(void*);
extern char* fn_80148728(u8**);
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern void fn_8006074C(void*);
#if TARGET_PC
extern FE10_PROTO char * fn_8009283C(void*);
#else
extern int fn_8009283C(void*);
#endif
extern u8 lbl_803CAB38[];
extern void fn_8014FF44(Msg*);
extern u32 lbl_804CB700;
extern u8* lbl_804CB888;
extern char lbl_80369C30[];
extern u8 lbl_80386D20[];
extern Color lbl_804CE218;
extern Color lbl_804CE21C;
extern Color lbl_804CE220;
extern Color lbl_804CE224;
extern char lbl_80369FE8[];

extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void fn_8007E374(u8*, p32arg, int);
#else
extern void fn_8007E374(u8*, int, int);
#endif
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800803C8(f32, f32, f32, f32);
extern void fn_80080308(void);
extern void fn_80080578(int);
extern void fn_80080940(Color, Color, Color, Color);
extern void fn_800068A0(void*, char*);
extern void fn_80006A2C(void*);
extern int fn_80291188(const char*, const char*);
extern char* fn_802910CC(char*, const char*, u32);
extern char* fn_800C4058(const char*);

static inline Color WithA(u8 a) {
    Color c = {0xFF, 0xFF, 0xFF, a};
    return c;
}

static inline int Min(int a, int b) { return a < b ? a : b; }
void fn_8014EABC(void);

void fn_8014ECD4(f32 z, void* parent);

void fn_8014ED80(f32 z, void* parent);


#define LINE(m, n) ((m)->lines[((n) + 0x100) & 0xFF])

static inline void MsgPutc(Msg* m, u8 c) {
    if (!(lbl_804CB700 & 0x800)) {
        m->fresh = 0;
        if (m->col <= 0x3E) {
            LINE(m, m->line)[m->col] = c;
            m->col++;
            LINE(m, m->line)[m->col] = 0;
        }
    }
}

static inline void MsgEol(Msg* m) {
    if (m->fresh == 0) {
        LINE(m, m->line)[m->col] = 0;
        m->col = 0;
        m->line++;
        LINE(m, m->line)[0] = 0;
        m->fresh = 1;
        m->cnt++;
    }
}

static inline void MsgPuts(Msg* m, const char* s) {
    if (!(lbl_804CB700 & 0x800)) {
        while (*s != 0) {
            MsgPutc(m, *s++);
        }
    }
}
void fn_8014EE28(Msg* m, char c);

void fn_8014EE88(Msg* m);

void fn_8014EEEC(Msg* m);

void fn_8014EF58(Msg* m);

void fn_8014EFBC(Msg* m, const char* s);



#pragma push
#pragma use_lmw_stmw on

int fn_8014FA18(Msg* m, u8** pp);

#pragma pop

void fn_8014FC58(void);
void fn_8014FC6C(Msg* m);

void fn_8014FC58(void);

void fn_801503AC(Msg* m);

void fn_8015055C(Msg* m);

void fn_80150668(void);

void fn_80150684(Proc* p);

void fn_80150710(void);

void fn_8015071C(void);

void fn_80150790(void* parent);

void fn_801507A0(void* a, void* parent);

void fn_80150990(void);


}

#pragma use_lmw_stmw off
#define WHITE(al) ((Color){0xFF, 0xFF, 0xFF, (al)})
/* ---- from build/tmp/r20small/rM/frag_fn_8014EAC4.cpp ---- */
extern "C" {
/* from fn_8014EABC.cpp */
void fn_8014EAC4(Fog* p) {
    int i;
    Fog* l;
    for (i = 0, l = p; i < 2; i++, l = (Fog*)((u8*)l + sizeof(Layer))) {
#if TARGET_PC
        l->l[0].x += l->l[0].vx * fe10_calm_tick();
        l->l[0].y += l->l[0].vy * fe10_calm_tick();
#else
        l->l[0].x += l->l[0].vx;
        l->l[0].y += l->l[0].vy;
#endif
        f32 z = p->z - (f32)i;
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, z, 1.0f);
        fn_8007E374(lbl_804CB888, 5, 0x11);
        fn_8007E164();
        fn_800800D4(3);
        fn_80080388(0.0f, 0.0f, 608.0f, 448.0f);
        fn_800803C8(l->l[0].x / 8, l->l[0].y / 8, 304.0f, 224.0f);
        fn_80080940(WHITE(l->l[0].a0), WHITE(l->l[0].a0), WHITE(l->l[0].a1), WHITE(l->l[0].a1));
        fn_80080578(0);
        fn_80080308();
    }
}
}
