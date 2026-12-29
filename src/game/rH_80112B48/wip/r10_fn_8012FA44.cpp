#include "game/names.h"
/* NOT MATCHING, not compiled. cameraSystemInit: 39 words: zero constant and first camera swapped (r28/r29). Needs file statics at lbl_804133B8. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_804CB820;
extern u8 lbl_804CB838;
extern u8 lbl_804CB818;
extern u8 lbl_804CB819;
extern u8 lbl_803CAB38[];
struct View {
    u16 flags;
    u8 pad[0xd2];
    Vec d4; Vec e0; Vec ec; Vec f8;
    f32 v104; f32 v108; f32 v10c;
};
#if TARGET_PC
struct CamBase {
    FE10_P32(View) view;
    Vec a;       /* 0x04 */
    Vec b;       /* 0x10 */
    int mode;    /* 0x1C */
    Vec mn;      /* 0x20 */
    Vec mx;      /* 0x2C */
    Vec cur;     /* 0x38 */
    Vec tgt;     /* 0x44 */
    Vec v50;     /* 0x50 */
    Vec col;     /* 0x5C */
    f32 v68;     /* 0x68 */
};
#else
struct CamBase {
    View* view;
    Vec a;       /* 0x04 */
    Vec b;       /* 0x10 */
    int mode;    /* 0x1C */
    Vec mn;      /* 0x20 */
    Vec mx;      /* 0x2C */
    Vec cur;     /* 0x38 */
    Vec tgt;     /* 0x44 */
    Vec v50;     /* 0x50 */
    Vec col;     /* 0x5C */
    f32 v68;     /* 0x68 */
};
#endif
#if TARGET_PC
class Cam : public CamBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    f32 v4(int a0) { return fe10_vcall_vt<f32>(this, this->fe10_vt, 0x18, a0); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
};
#else
class Cam : public CamBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual f32 v4(int);
    virtual void v5();
};
#endif
extern Cam* lbl_804CB81C;
struct Fl { u8 pad[0x93c]; f32 x; f32 y; u8 pad2[8]; f32 z; };
extern View* gCameraGetActive(void);
struct C1 { u8 b[0x70]; };
struct C2 { u8 b[0x74]; };
#if TARGET_PC
/* host: the Wii file statics themselves (cameras at lbl_804133B8 and lbl_8041349C) */
extern u8 lbl_804133B8[];
extern u8 lbl_8041349C[];
#define s0 (*(C1*)lbl_804133B8)
#define s1 (*(C2*)(lbl_804133B8 + 0x70))
#define s2 (*(C2*)lbl_8041349C)
#else
static C1 s0;
static C2 s1;
static C2 s2;
#endif
static inline void CamI(Cam* c) {
    c->mode = 0;
    c->view = gCameraGetActive();
    c->b.x = 0.0f; c->a.x = 0.0f;
    c->b.y = 40.0f; c->a.y = 40.0f;
    {
    f32 z = c->v4(c->mode);
    c->b.z = z; c->a.z = z;
    }
    lbl_804CB818 = 0;
    lbl_804CB819 = 0;
    {
    f32 k = 0.0f;
    c->v50.x = k; c->cur.x = k; c->tgt.x = k;
    c->v50.y = k; c->cur.y = k; c->tgt.y = k;
    c->v50.z = k; c->cur.z = k; c->tgt.z = k;
    c->mn.x = -1000.0f;
    c->mx.x = -1000.0f;
    c->col.x = k; c->col.y = k; c->col.z = k;
    c->v68 = 1.0f;
    }
}
static inline void CamJ(Cam* c, int z) {
    c->mode = z;
    c->view = gCameraGetActive();
    c->b.x = 0.0f; c->a.x = 0.0f;
    c->b.y = 40.0f; c->a.y = 40.0f;
    {
    f32 z = c->v4(c->mode);
    c->b.z = z; c->a.z = z;
    }
    lbl_804CB818 = z;
    lbl_804CB819 = z;
    {
    f32 k = 0.0f;
    c->v50.x = k; c->cur.x = k; c->tgt.x = k;
    c->v50.y = k; c->cur.y = k; c->tgt.y = k;
    c->v50.z = k; c->cur.z = k; c->tgt.z = k;
    c->mn.x = -1000.0f;
    c->mx.x = -1000.0f;
    c->col.x = k; c->col.y = k; c->col.z = k;
    c->v68 = 1.0f;
    }
}
void cameraSystemInit(void) {
    CamI((Cam*)&s0);
    CamI((Cam*)&s1);
    CamI((Cam*)&s2);
    lbl_804CB820 = 0;
    lbl_804CB81C = (Cam*)&s0;
}
}
