#include "game/names.h"
/* faceNameRemoveNow: stop the banner process, keeping the talk-state word and flags (names guessed). */
/* Title-card banner process, event message display flags, 8014C9F8..8014D370. */
#include "game/rM_8014C9F8/types.h"
#pragma auto_inline off

struct Banner : Proc {
    char str[0x20];  /* 0x30 */
    u32 id;          /* 0x50 */
    s16 x;           /* 0x54 */
    s16 y;           /* 0x56 */
    u8 fadeFrom;     /* 0x58 */
    u8 fadeTo;       /* 0x59 */
    u8 fadeCur;      /* 0x5A */
    u8 fadeLen;      /* 0x5B */
    u8 alpha;        /* 0x5C */
    u8 width;        /* 0x5D */
};

struct Fade : Proc {
    u8* target;      /* 0x30 */
    u8 from;         /* 0x34 */
    u8 to;           /* 0x35 */
    u8 cur;          /* 0x36 */
    u8 len;          /* 0x37 */
};

struct Saved {
    u32 w;
    u16 h;
};

extern "C" {

extern u32 lbl_804CB700;
extern Saved lbl_804CB878;
extern u8 lbl_80386C80[];
extern u8 lbl_80386CBC[];
extern char lbl_80369C20[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB888;
#else
extern u8 lbl_804CB888[];
#endif
extern char lbl_80369C30[];
#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad5B8 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 v48();
};
#endif
extern Pad5B8* lbl_804CB5B8;

extern void fn_80079210(void*);
extern void heapFreeMainTwin(void*);
extern void tplLoadAndBind(void*, char*);
extern void tplRelease(void*);
extern f32 easeValue(int, f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO char* portraitNameForKey(p32arg);
#else
extern char* portraitNameForKey(u32);
#endif
extern int textWidthEscaped(char*, int, f32);
extern char* strcpy(char*, const char*);
#if TARGET_PC
extern FE10_PROTO int fn_80291188(p32arg, p32arg);
#else
extern int fn_80291188(u32, u32);
#endif

#if TARGET_PC
struct Blk {
    u32 a;
    u32 b : 31;
    u32 owned : 1;
    u32 c;
    FE10_P32(void) d;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Blk {
    u32 a;
    u32 owned : 1;
    u32 b : 31;
    u32 c;
    void* d;
};
#endif

















#pragma use_lmw_stmw off
static inline u16 gh() { return lbl_804CB878.h; }
void faceNameRemoveNow(void) {
    u32 w = lbl_804CB878.w;
    u16 h = gh();
    Proc* p;
    lbl_804CB700 |= 2;
    if (!(lbl_804CB878.w & 0x40)) {
        p = procFindByScript(lbl_80386C80);
        if (p != NULL) {
            if (lbl_804CB700 & 3) {
                nodeDestroy(p);
            } else {
                nodeUnblock(p);
            }
        }
    }
    lbl_804CB878.w = w;
    lbl_804CB878.h = h;
}

}
