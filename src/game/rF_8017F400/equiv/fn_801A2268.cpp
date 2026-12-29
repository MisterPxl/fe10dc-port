#include "game/names.h"
/* r19: copied from wip/fn_801A2268.cpp; `sched` level (same instructions per basic block, order differs). */
/* wip: helpWindowSplitLines (help text line splitter), 68/71 words. Only the placement of the
 * `addi r29, r3, 4` line pointer init differs (scheduled before the two mr's in the original). */
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* help window (lbl_8041EB20, 0x124 bytes used) */
#if TARGET_PC
typedef struct HelpWin {
    u32 flags;          /* 0x0 */
    char line[3][0x40]; FE10_P32(void) res;          /* 0xc4 */
    u8 padc8[4];
    int xcc;            /* 0xcc */
    int nlines;         /* 0xd0 */
    int maxw;           /* 0xd4 */
    s16 xd8;            /* 0xd8 */
    u8 padda[2];
    f32 xdc;
    f32 xe0;
    u8 pade4[0xF4 - 0xE4];
    f32 xf4;
    f32 xf8;
    f32 xfc;
    f32 x100;
    f32 x104;
    f32 x108;
    f32 x10c;
    f32 x110;
    f32 x114;
    f32 x118;
    f32 x11c;
    f32 x120;
    u8 pad124[4];
} HelpWin;
#else
typedef struct HelpWin {
    u32 flags;          /* 0x0 */
    char line[3][0x40]; /* 0x4 */
    void* res;          /* 0xc4 */
    u8 padc8[4];
    int xcc;            /* 0xcc */
    int nlines;         /* 0xd0 */
    int maxw;           /* 0xd4 */
    s16 xd8;            /* 0xd8 */
    u8 padda[2];
    f32 xdc;
    f32 xe0;
    u8 pade4[0xF4 - 0xE4];
    f32 xf4;
    f32 xf8;
    f32 xfc;
    f32 x100;
    f32 x104;
    f32 x108;
    f32 x10c;
    f32 x110;
    f32 x114;
    f32 x118;
    f32 x11c;
    f32 x120;
    u8 pad124[4];
} HelpWin;
#endif

/* help window process (class lbl_80388A70) */
typedef struct HelpProc {
    u8 pad[0x2E];
    u8 busy; /* 0x2e */
} HelpProc;

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 getTrigger() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 getRepeat() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }  void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 getHeld() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }    /* vtable +0x48 */
};
#else
class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 getTrigger(); /* vtable +0x34 */
    virtual void v38();
    virtual u32 getRepeat();  /* vtable +0x3c */
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};
#endif

extern Pad* lbl_804CB5B8;
extern HelpWin lbl_8041EB20;
extern u8 lbl_80388A70[0x20];
extern u8 lbl_80388A90[0x10];
extern const char lbl_8036CA00[0xC0];
extern void tplRelease(void* handle); /* release resource handle */
extern void tplLoadAndBind(void* handle, const char* path);
extern void* memset(void* p, int c, u32 n);
extern void* procFindByScript(void* cls);
extern void* procCreate(void* cls, void* parent);
extern void* spriteCreateActive(void* cls, void* parent);
extern void nodeUnblock(void* proc);
extern void soundSfxStart(f32 vol, const char* name); /* play SFX */
extern int textWidthEscaped(const char* s, int n, f32 scale);
extern char* messageTextResolve(const char* id);
extern void pathBuildLanguage(const char* a, const char* b, char* out);
extern void helpWindowShowText(HelpWin* h, char* msg, f32 x, f32 y);
extern void fn_803080DC(int x0, int y0, int x1, int y1);

void helpWindowSplitLines(HelpWin* h, const char* s)
{
    int col;
    int n;
    int maxw;
    h->line[0][0] = 0;
    h->line[1][0] = 0;
    h->line[2][0] = 0;
    maxw = 0;
    col = 0;
    n = 0;
    for (;;) {
        if ((s[0] == 2 && s[1] == 'm' && s[2] == 'c') || (s[0] == 2 && s[1] == 'm' && s[2] == 'd')) {
            s += 3;
            continue;
        }
        if (*s == 0 || *s == '\n') {
            int w;
            h->line[n][col] = 0;
            w = textWidthEscaped(h->line[n], -1, 1.0f);
            n++;
            if (w > maxw) {
                maxw = w;
            }
            if (*s == 0) {
                break;
            }
            col = 0;
            s++;
            continue;
        }
        h->line[n][col++] = *s;
        s++;
    }
    h->nlines = n;
    h->maxw = maxw;
}

}
