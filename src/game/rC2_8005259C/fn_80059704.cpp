#include "game/names.h"
#include "game/rC2_8005259C/base.h"
#if TARGET_PC
class Snd { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
};
#else
class Snd { public:
    virtual void v08(); virtual void v0C(); virtual int v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(int);
};
#endif
#if TARGET_PC
struct MU { u8 pad[0xe8]; FE10_P32(MU) next; u8 p[0x1c]; fe10_wii_u64 flags; };
#else
struct MU { u8 pad[0xe8]; MU* next; u8 p[0x1c]; u64 flags; };
#endif
#if TARGET_PC
struct UL { FE10_P32(MU) head; u8 p[8]; FE10_P32(MU) h2; };
#else
struct UL { MU* head; u8 p[8]; MU* h2; };
#endif
#if TARGET_PC
struct BgObj { u8 pad[0x44]; FE10_P32(void) a44; FE10_P32(void) a48; };
#else
struct BgObj { u8 pad[0x44]; void* a44; void* a48; };
#endif
struct GD { u8 pad[0x9e]; u8 b9e; };
extern "C" {
extern UL* lbl_804CB814;
extern int lbl_803E7320[];
extern const s16 lbl_804CA350;
extern GD lbl_803CAB38;
extern u8 lbl_803EC898[];
extern u8 lbl_804CB818;
extern u32 lbl_804CB700;
extern char lbl_80361F9C[316];
void armyListMoveFlaggedLast(void);
void unitMoveToStateList(MU*, int);
int unitLinkChainLength(UL*);
void infoPanelsHide(void);
void mapUnitsAndFogRefresh(void*);
void baseCardSheetsRelease(void);
void residentFileReleaseRef(void*);
void cameraUnlock(void);
void uiWindowTaskDestroy(void*, int);
void soundBgmStopByName(const char*, f32);
Snd* soundBgmSlotGet(int);
void cameraLockCountRestore(void);
}
static inline const s16& maxS(const s16& a, const s16& b) { return a < b ? b : a; }

#if TARGET_PC
extern "C" void fe10_scripts_screen(int screen, int open, const char* label); /* port/mods (lot E3) */
#endif
extern "C" void prepProcDtor(BgObj* o) {
    MU* u;
#if TARGET_PC
    fe10_scripts_screen(1, 0, 0); /* the preparations process ends */
#endif
    {
        MU* n;
        MU* v = lbl_804CB814->h2;
        while (v) {
            n = v->next;
            v->flags &= ~0x800ULL;
            v = n;
        }
    }
    armyListMoveFlaggedLast();
    u = lbl_804CB814->head;
    while (u) {
        MU* n = u->next;
        if (u->flags & 0x10000dcULL) {
            u->flags &= ~0x10000dcULL;
            unitMoveToStateList(u, 5);
        }
        u = n;
    }
    {
        int t = lbl_803E7320[0];
        s16 c = t - unitLinkChainLength(lbl_804CB814);
        lbl_803CAB38.b9e = maxS(c, lbl_804CA350);
    }
    infoPanelsHide();
    mapUnitsAndFogRefresh(lbl_803EC898);
    baseCardSheetsRelease();
    residentFileReleaseRef(o->a44);
    residentFileReleaseRef(o->a48);
    while (lbl_804CB818) {
        cameraUnlock();
    }
    if (o) {
        uiWindowTaskDestroy(o, 0);
    }
    if (!(lbl_804CB700 & 0x10)) {
        Snd* v;
        soundBgmStopByName(lbl_80361F9C + 0x70, 0.0f);
        v = soundBgmSlotGet(0);
        if (v && v->v10()) {
            v->v24(0x1f4);
            v->v0C();
        }
    }
    lbl_804CB700 &= ~0x10000;
    cameraLockCountRestore();
}
