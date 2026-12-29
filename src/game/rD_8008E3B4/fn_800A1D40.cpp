#include "game/names.h"
/* Event system helpers: 0x800A1D40..0x800A2918. */
#include "game/rD_8008E3B4/evflags.h"

#define VSLOT(n) virtual void v##n();
#if TARGET_PC
class PadObj3 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }                          
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    u32 v2C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x2C); }                           
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 getTrig() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }                       
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); }
    void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); }
    void v84(u32 mask) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84, mask); }                  
};
#else
class PadObj3 {
public:
    VSLOT(08) VSLOT(0C)
    virtual void v10();                /* 0x10 */
    VSLOT(14) VSLOT(18) VSLOT(1C) VSLOT(20) VSLOT(24) VSLOT(28)
    virtual u32 v2C();                 /* 0x2C */
    VSLOT(30) VSLOT(34) VSLOT(38) VSLOT(3C) VSLOT(40) VSLOT(44)
    virtual u32 getTrig();             /* 0x48 */
    VSLOT(4C) VSLOT(50) VSLOT(54) VSLOT(58) VSLOT(5C) VSLOT(60) VSLOT(64) VSLOT(68)
    VSLOT(6C) VSLOT(70) VSLOT(74) VSLOT(78) VSLOT(7C) VSLOT(80)
    virtual void v84(u32 mask);        /* 0x84 */
};
#endif

extern "C" {

typedef struct EvFilter {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    s16 d2;
    u8 e;    /* 0xA */
} EvFilter;
extern EvFilter lbl_803E50B0;

extern PadObj3* lbl_804CB5B8;
extern u32 lbl_804CB700;
extern char lbl_80364B30[];
extern char lbl_80364C1C[];
extern u8 lbl_803EC898[];
extern u8 lbl_80381BF0[];
extern u8 lbl_80381C1C[];
extern u8 lbl_80381DB0[];
extern u8 lbl_80381EC8[];
extern void* lbl_804CB628;

u8* scriptNodeNext(void* p);
void mapMainGoto(int k);
void nodeTableDestroyByName(const char* name);
int eventNodeCriteriaMatch(u8* p);
int forceFadeGetState(void);
int fadeOverlayGetStateBits(void);
void* nodeTableFindByName(const char* name);
#if TARGET_PC
FE10_PROTO void* procCreate(void* cls, p32arg);
#else
void* procCreate(void* cls, int k);
#endif
void* spriteCreateActive(void* cls, void* parent);
void soundBgmSlotUnmute(int k, f32 v);
void* procFindByScript(void* cls);
void nodeUnblock(void* p);
void procScriptGotoState(void* p, int k);
void scriptDeleteNoticeFrame(void);
void moveLimitViewStop(void);
void noticePopupKillAll(void);
void unitsStopModelsAllArmies(void);
void nodeTreeVisit(void* p, void* f);
void tutorialFocusNodeSet(s8* p);

#if TARGET_PC
int fe10_rewind_gameover(void);
int fe10_rewind_pending(void);
void fe10_rewind_trace_call(int flagSet, int idx);   /* port/rvl-extra/rewind.cpp: Game Over caught by Rewind */
#endif
int gameEndFlagsDispatch(void)
{
    /*P*/
    FlagTable* q3;
    int i;
    FlagTable* q2;
    FlagTable* q;
    BOOL r;
    u32 h2;
    int i2;
    const char* name2;
    const char* name;
    BOOL r2;
    u32 h3;
    int i3;
    const char* name3;
    u32 h;
    BOOL r3;
    char* s;
/*E*/
#if TARGET_PC
    {   /* Rewind: a lord fell with rewinds left; clear the flag, the port goes back to the newest step */
        const char* go = lbl_80364B30 + 0x23;   /* "gf_gameover" */
        fe10_rewind_trace_call(flagGet(&lbl_803CAB38, go), flagFind(&lbl_803CAB38, go));
        if (flagGet(&lbl_803CAB38, go) ? fe10_rewind_gameover() : fe10_rewind_pending()) {
            /* a win in the meantime does not count: the original's Game Over goes first as well */
            const char* won = lbl_80364B30 + 0x3d;   /* "gf_complete" */
            if (flagGet(&lbl_803CAB38, go)) flagClrBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, go));
            if (flagGet(&lbl_803CAB38, won)) flagClrBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, won));
            u8* side = (u8*)&lbl_803CAB38 + 0x11;
            if (*side != 0) {
                /* Enemy or other phase (this runs in the after-battle process): stop the phase at
                   once, as the original's Game Over does (E_CP_PhaseMain), and hand the map loop
                   to the player phase (label 4 starts the phase of the current side, without the
                   turn-start work of label 0). The rewind then goes back at its free cursor;
                   without this the AI phase played on (a boss could die and win the map). */
                nodeTableDestroyByName(lbl_80364B30 + 0x54);
                *side = 0;
                mapMainGoto(4);
            }   /* player phase: unitMarkActed does not end it while the rewind is pending */
            return 0;
        }
    }
#endif
    if (flagGet(&lbl_803CAB38, lbl_80364B30 + 0x23)) {
        mapMainGoto(3);
    } else {
        name = lbl_80364B30 + 0x3d;
        FLAG_GET_R(r, q, name, h, i);
        if (r) {
            mapMainGoto(1);
        }
    }
    name2 = lbl_80364B30 + 0x23;
    FLAG_GET_R(r2, q2, name2, h2, i2);
    if (r2) {
        goto ok;
    }
    name3 = lbl_80364B30 + 0x3d;
    FLAG_GET_R(r3, q3, name3, h3, i3);
    if (r3) {
    ok:
        s = lbl_80364B30;
        nodeTableDestroyByName(s + 0x49);
        nodeTableDestroyByName(s + 0x54);
        return 1;
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw on
void mapKind5TilesMark(void)
{
    /*P*/
    int one;
    int zero;
    int m1;
    u8* p;
/*E*/
    p = scriptNodeNext(NULL);
    m1 = -1;
    zero = 0;
    one = 1;
    while (p != NULL) {
        if ((int)p[0xc] == 5) {
            EvFilter s = lbl_803E50B0;
            lbl_803E50B0.b = m1;
            lbl_803E50B0.a = m1;
            lbl_803E50B0.c = zero;
            if (eventNodeCriteriaMatch(p)) {
                s8 x = *(s16*)(p + 0x14);
                s8 y = *(s16*)(p + 0x16);
                lbl_803EC898[x + y * 0x40 + 0x400d] = one;
            }
            lbl_803E50B0.a = s.a;
            lbl_803E50B0.b = s.b;
            lbl_803E50B0.c = s.c;
            lbl_803E50B0.d = s.d;
            lbl_803E50B0.d2 = s.d2;
            lbl_803E50B0.e = s.e;
        }
        p = scriptNodeNext(p);
    }
}
#pragma pop

static inline void set7B(u8* p)
{
    p[0x2b] = 0x7b;
}

void tutEventProcDraw(void)
{
    if (lbl_804CB5B8->v2C() & 0x4000) {
        int a = forceFadeGetState();
        int b = fadeOverlayGetStateBits();
        if (!((u16)(b | a) & 0xd)) {
            u32 f0 = *(volatile u32*)&lbl_804CB700;
            u32 f = *(volatile u32*)&lbl_804CB700;
            if ((f0 & 0x10) && !(f & 0x400000) && !(f & 4) && nodeTableFindByName(lbl_80364C1C) == NULL) {
                set7B((u8*)procCreate(lbl_80381EC8, 2));
            }
        }
    }
}

void tutEventProcEnd(void)
{
    soundBgmSlotUnmute(1, 300.0f);
    soundBgmSlotUnmute(2, 300.0f);
}

int scriptQueryLesson(const char* name)
{
    u8* q = (u8*)procFindByScript(lbl_80381BF0);
    if (q == NULL) {
        return 0;
    }
    return fn_80291188(name, (char*)q + 0x30) == 0;
}

int scriptSeqini(void)
{
    void* p;
    char* s;
    lbl_804CB700 = (lbl_804CB700 | 0x890) & 0xFFBFFFDF;
    p = nodeTableFindByName(lbl_80364C1C + 0x46);
    if (p != NULL) {
        procScriptGotoState(p, 4);
    }
    s = lbl_80364C1C;
    nodeTableDestroyByName(s + 0x14);
    nodeTableDestroyByName(s + 0x1b);
    nodeTableDestroyByName(s + 0x22);
    nodeTableDestroyByName(s + 0x2d);
    nodeTableDestroyByName(s + 0x5);
    nodeTableDestroyByName(s + 0x38);
    scriptDeleteNoticeFrame();
    moveLimitViewStop();
    noticePopupKillAll();
    unitsStopModelsAllArmies();
    return 1;
}

static inline void* evParent(void)
{
    void* p;
    char* s = lbl_80364C1C;
    lbl_804CB628 = NULL;
    if ((p = nodeTableFindByName(s + 0x2d)) == NULL && (p = nodeTableFindByName(s + 0x5)) == NULL &&
        (p = nodeTableFindByName(s + 0x46)) == NULL) {
        p = nodeTableFindByName(s + 0x51);
    }
    nodeTreeVisit(p, tutorialFocusNodeSet);
    return lbl_804CB628 ? lbl_804CB628 : p;
}

int scriptGameBind(void)
{
    spriteCreateActive(lbl_80381C1C, evParent());
    return 1;
}

#if TARGET_PC
typedef struct PadSeq {
    u8 pad0[0x30];
    FE10_P32(char) seq;  /* 0x30 */
    int s34;    /* 0x34 */
    u8 wait;    /* 0x38 */
    u8 left;    /* 0x39 */
} PadSeq;
#else
typedef struct PadSeq {
    u8 pad0[0x30];
    char* seq;  /* 0x30 */
    int s34;    /* 0x34 */
    u8 wait;    /* 0x38 */
    u8 left;    /* 0x39 */
} PadSeq;
#endif

void buttonActUpdate(PadSeq* p)
{
    u32 mask;
    lbl_804CB700 |= 0x20;
    lbl_804CB700 &= ~0x80;
    p->left--;
    lbl_804CB5B8->v10();
    if ((int)p->left != 0) {
        return;
    }
    mask = 0;
loop:
    switch (*p->seq++) {
    case 0x31: mask = 0x500005; break;
    case 0x32: mask = 0x400004; break;
    case 0x33: mask = 0x600006; break;
    case 0x34: mask = 0x100001; break;
    case 0x36: mask = 0x200002; break;
    case 0x37: mask = 0x900009; break;
    case 0x38: mask = 0x800008; break;
    case 0x39: mask = 0xA0000A; break;
    case 0x41: mask = 0x400; break;
    case 0x42: mask = 0x800; break;
    case 0x58: mask = 0x1000; break;
    case 0x59: mask = 0x2000; break;
    case 0x5a: mask = 0x10; break;
    case 0x4c: mask = 0x40; break;
    case 0x52: mask = 0x100; break;
    case 0x53: mask = 0x4000; break;
    case 0x3e: p->wait = p->wait << 1; goto loop;
    case 0x3c: p->wait = (s32)p->wait >> 1; goto loop;
    case 0: mask = 0xFFFF; break;
    case 0x5f: break;
    }
    p->left = p->wait;
    lbl_804CB5B8->v84(mask);
    if (*p->seq == 0) {
        nodeUnblock(p);
    }
}

void buttonActDtor(void)
{
    lbl_804CB700 &= ~0x20;
    lbl_804CB700 |= 0x80;
    lbl_804CB5B8->v10();
}

int scriptPa(char* s)
{
    PadSeq* p = (PadSeq*)procCreate(lbl_80381DB0, 2);
    p->seq = s;
    p->s34 = 0;
    p->wait = 0x10;
    p->left = 1;
    lbl_804CB5B8->v10();
    return 1;
}

void* eventParentFind(void)
{
    return evParent();
}

}
