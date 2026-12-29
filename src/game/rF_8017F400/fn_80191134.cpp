#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* C++ object whose vptr sits at +0x28 (after its data members) */
#if TARGET_PC
class Obj28 {
public:
    u8 data[0x28];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void release(int flag) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, flag); } /* vtable +0x14 */
};
#else
class Obj28 {
public:
    u8 data[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void release(int flag); /* vtable +0x14 */
};
#endif

#if TARGET_PC
typedef struct Struct80191134 {
    u8 pad[0x30];
    FE10_P32(void) res;     /* 0x30 */
    u8 flags34;    /* 0x34 */
    u8 pad35[0x60 - 0x35];
    FE10_P32(Obj28) obj;    /* 0x60 */
    u8 pad64[0x76 - 0x64];
    u8 closed;     /* 0x76 */
    u8 pad77;
    FE10_P32(void) proc;    /* 0x78 */
} Struct80191134;
#else
typedef struct Struct80191134 {
    u8 pad[0x30];
    void* res;     /* 0x30 */
    u8 flags34;    /* 0x34 */
    u8 pad35[0x60 - 0x35];
    Obj28* obj;    /* 0x60 */
    u8 pad64[0x76 - 0x64];
    u8 closed;     /* 0x76 */
    u8 pad77;
    void* proc;    /* 0x78 */
} Struct80191134;
#endif

typedef struct CursorProc {
    u8 pad[0x58];
    int x;        /* 0x58 */
    int y;        /* 0x5C */
    u8 pad60[0xA];
    s8 dir;       /* 0x6A */
} CursorProc;

extern u8 lbl_803884A0[]; /* process class */
extern void optionsApplyFromConfig(Struct80191134* p);
extern void nodeDestroy(void* proc);
extern void tplRelease(void* handle);
extern void* spriteCreateActive(void* cls, void* parent);
extern void* procFindByScript(void* cls);

void configMenuApplyAndClose(Struct80191134* p)
{
    if (!p->closed) {
        if (p->obj != NULL) {
            p->obj->release(1);
        }
        optionsApplyFromConfig(p);
        nodeDestroy(p->proc);
        if (p->res != NULL) {
            tplRelease(&p->res);
        }
        p->closed = 1;
    }
}

void procConfigModeHideDraw(Struct80191134* p)
{
    p->flags34 |= 1;
}

void procConfigModeShowDraw(Struct80191134* p)
{
    p->flags34 &= ~1;
}

void procConfigModeSpawn(void* parent)
{
    CursorProc* c = (CursorProc*)spriteCreateActive(lbl_803884A0, parent);
    c->y = -1;
    c->x = -1;
}

static inline BOOL Cursor_Exists(void)
{
    return procFindByScript(lbl_803884A0) != NULL;
}

BOOL procConfigActiveCheck(void)
{
    return Cursor_Exists();
}

BOOL procConfigCursorPairGet(s16* x, s16* y, int* dir)
{
    *x = -1;
    *y = -1;
    if (!Cursor_Exists()) {
        return FALSE;
    }
    CursorProc* c = (CursorProc*)procFindByScript(lbl_803884A0);
    *x = c->x;
    *y = c->y;
    *dir = c->dir;
    return TRUE;
}

}
