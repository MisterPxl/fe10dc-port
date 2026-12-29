#include "game/names.h"
/* talkMessageUpdate: exact (round m5). Talk per-frame step. The retry counter is a u16 field of the flag word lbl_804CB878, declared here as a struct and accessed as lbl_804CB878.ctr: that makes the compiler hoist its sda address last. */

/* talk.h declares lbl_804CB878 as u32; here it is the flag word plus the u16 retry counter. */
#define lbl_804CB878 lbl_804CB878_u32
#include "game/rL_80133EB4/talk.h"
#undef lbl_804CB878
#if TARGET_PC
#include "fe10/mods.h"   /* mod menu text switches (port/rvl-extra/gameplay.cpp) */
#endif
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
#if TARGET_PC
struct SB { u8 n : 7; u8 l : 1; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SB { u8 l : 1; u8 n : 7; };
#endif
static inline void F18(Talk* t) { if (t->x18) { rectNodeUnlinkNamed(t->x18); t->x18 = 0; } }
static inline void F14(Talk* t) { if (t->x14) { nodeDestroy(t->x14); t->x14 = 0; } }
extern u8 lbl_80413F10[];
extern void talkFaceUpdateMarker(Talk*);

struct TF { u32 f; u16 ctr; };
extern TF lbl_804CB878;
#if TARGET_PC
#define CUR (*(ptr32<u8>*)&lbl_804181AC.cur)   /* Talk.cur: 32-bit slot */
#else
#define CUR (*(u8**)&lbl_804181AC.cur)
#endif
static inline BOOL IsSjisB(u8 c, const u8* p) {
    if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        c = p[1];
        if ((c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFC)) return 1;
    }
    return 0;
}
extern u8 lbl_80386B70[], lbl_80386B64[];
extern int messageRunControlCode(Talk*, char**);
extern int nodeTableFindByName(void*);
extern int talkLinesFull(void*);
extern void talkTextScrollLine(void*, void*);
extern void talkWindowFadeIn(void*, void*);
extern int escapeCodeLength(u8*);
extern void messageLogPushChar(void*, int);
extern void talkWindowPushChar(void*, int);
extern void messageLogCloseLineAlt(void*);
static inline u8* CurP(Talk* t) {
    u8* r;
    if (t->x1e8) return (u8*)t->x21c[0];
    r = (u8*)t->x240;
    if (r == 0) r = (u8*)t->x21c[0];
    return r;
}

#if TARGET_PC
struct SF { u32 e : 5; u32 d : 1; u32 c : 21; u32 b : 2; u32 a : 3; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SF { u32 a : 3; u32 b : 2; u32 c : 21; u32 d : 1; u32 e : 5; };
#endif
extern u8 lbl_803CAB38[];
extern u8 lbl_80386B30[];
extern u8 lbl_80386C3C[], lbl_80386C4C[], lbl_80386C5C[], lbl_80386C6C[];
extern u32 lbl_804CA738;
extern u32 fn_80331194(void);
extern SF* gameDataSettingsPtr(void*);
extern int fadeOverlayIsRunning(void);
extern int talkAdvanceRequested(void);
extern void messageSkipReadyUpdate(u32*);
extern u8* spriteCreateActive(void*, void*);
extern void soundSfxStart(void*, f32);
extern void faceMouthClose(void*);
extern void faceMouthSetMode(void*, int);
#define U1EC (*(u16*)&t->x1ec)
#define U1EE (*(u16*)&t->x1ee)
#define U1F0 (*(u16*)&t->x1f0)
static inline void Inc() { ((TF*)&lbl_804CB878)->ctr = ((TF*)&lbl_804CB878)->ctr + 1; }
static inline void Inc3(TF* f) { f->ctr = f->ctr + 1; }
static inline int Step(void) {
    int n;
    int i;
retry:
    lbl_804CB878.ctr++;
#if TARGET_PC
    switch (messageRunControlCode(&lbl_804181AC, fe10_slot(&lbl_804181AC.cur)))
#else
    switch (messageRunControlCode(&lbl_804181AC, &lbl_804181AC.cur))
#endif
    {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
        goto retry;
    case 4:
    default:
        break;
    }
    if (nodeTableFindByName(lbl_80386B70) || nodeTableFindByName(lbl_80386B64)) return 2;
    if (talkLinesFull(CurP(&lbl_804181AC))) {
        talkTextScrollLine(CurP(&lbl_804181AC), lbl_804181AC.proc);
        return 2;
    }
    if (!(lbl_804CB700 & 3) && CurP(&lbl_804181AC)[0x80] == 0) {
        talkWindowFadeIn(CurP(&lbl_804181AC), lbl_804181AC.proc);
        return 2;
    }
    talkFaceUpdateMarker(&lbl_804181AC);
    {
        u8 c = *CUR;
        if ((s32)c == 0x23) {
            n = escapeCodeLength(CUR);
            for (i = 0; i < n; i++) {
                messageLogPushChar(lbl_80413F10, (s8)*CUR);
                talkWindowPushChar(CurP(&lbl_804181AC), (s8)*CUR++);
            }
            goto retry;
        } else {
            if (!IsSjisB(c, CUR)) {
                talkWindowPushChar(CurP(&lbl_804181AC), (s8)c);
                messageLogPushChar(lbl_80413F10, (s8)*CUR++);
            } else {
                talkWindowPushChar(CurP(&lbl_804181AC), (s8)c);
                messageLogPushChar(lbl_80413F10, (s8)*CUR++);
                talkWindowPushChar(CurP(&lbl_804181AC), (s8)*CUR);
                messageLogPushChar(lbl_80413F10, (s8)*CUR++);
            }
            *(u16*)&lbl_804181AC.x1ec = *(u16*)&lbl_804181AC.x1f0;
        }
    }
#if TARGET_PC   /* page length for mod menu text.auto */
    fe10_text_char();
#endif
    return 3;
}
static inline u8* CurActor(Talk* t) {
    int c = t->cur200;
    if (c < 0) return 0;
    c = t->x19c[c];
    if (c < 0) return 0;
    return t->actor[c];
}
static inline void Run(int limit) {
    int i;
    for (i = 0; i < limit; i++) {
        int r = Step();
        if (r == 0) {
            nodeUnblock(lbl_804181AC.proc);
            break;
        }
        if (r != 3) break;
    }
}
void talkMessageUpdate(void) {
/*P*/
    int limit;
    Talk* t1;
    Talk* t2;
    Talk* t3;
/*E*/
    messageSkipReadyUpdate(&lbl_804CB878.f);
    if (lbl_804181AC.x1ea) {
        if (fadeOverlayIsRunning()) return;
        lbl_804181AC.x1ea = 0;
    }
    {
        Talk* t = &lbl_804181AC;
        if (t->x1e9 && fadeOverlayIsRunning()) return;
    }
    {
        Talk* t = &lbl_804181AC;
        u32 a = *(volatile u32*)&lbl_804CB878.f;
        u32 f = lbl_804CB878.f;
        t->x1f4--;
        if (a & 0x20000) {
            limit = 0xFFFF;
        } else if (f & 0x40000) {
            limit = 1;
        } else {
            SF* q = gameDataSettingsPtr(lbl_803CAB38);
            limit = 1;
            if (q->b == 3) limit = 0xFFFF;
#if TARGET_PC   /* mod menu text.instant = Message Speed Max */
            if (fe10_text_instant()) limit = 0xFFFF;
#endif
        }
    }
    if ((lbl_804CB878.f & 4) && !(lbl_804CB700 & 3)) {
        u8* r = spriteCreateActive(lbl_80386B30, lbl_804181AC.proc);
#if TARGET_PC
        *(uint32_t*)(r + 0x30) = fe10_c32((const void*)(&lbl_804181AC));
#else
        *(Talk**)(r + 0x30) = &lbl_804181AC;
#endif
        *(int*)(r + 0x34) = 0;
        return;
    }
    if (talkAdvanceRequested()) {
        Talk* t = &lbl_804181AC;
        int z = 0;
        limit = 0xFFFF;
        t->x1f4 = z;
    }
    if (lbl_804CB700 & 3) {
        nodeUnblock(lbl_804181AC.proc);
        return;
    }
    {
        Talk* t = &lbl_804181AC;
        if (t->x1f4 != 0) return;
    }
    {
        int d;
        if (lbl_804CB878.f & 0x40000) {
            d = 6;
        } else {
            switch (gameDataSettingsPtr(lbl_803CAB38)->b) {
            case 0: d = 10; break;
            case 1: d = 4; break;
            case 2: d = 1; break;
            case 3: d = 1; break;
            default: d = 4; break;
            }
#if TARGET_PC
            if (fe10_text_instant()) d = 1;
#endif
        }
        lbl_804181AC.x1f4 = d;
    }
    Run(limit);
    {
#define t (&lbl_804181AC)

        if (U1EC == 0 && !(lbl_804CB878.f & 0x10000) && lbl_804CA738 != fn_80331194() - 1) {
            lbl_804CA738 = fn_80331194();
            if (gameDataSettingsPtr(lbl_803CAB38)->d == 0) {
                switch (t->x1f3) {
                case 0: break;
                case 1: soundSfxStart(lbl_80386C6C, 0.0f); break;
                case 2: soundSfxStart(lbl_80386C5C, 0.0f); break;
                case 3: soundSfxStart(lbl_80386C4C, 0.0f); break;
                case 4: soundSfxStart(lbl_80386C3C, 0.0f); break;
                }
            }
        }
#undef t
    }
    {
        u8* a = CurActor(&lbl_804181AC);
        if (a) {
            Talk* t = &lbl_804181AC;
            u16 c = U1EC;
            if (c != U1EE) {
                switch (c) {
                case 0: faceMouthClose(a); break;
                case 0x20: faceMouthClose(a); faceMouthSetMode(a, 0x20); break;
                case 8: faceMouthClose(a); faceMouthSetMode(a, 8); break;
                }
            }
        }
    }
    {
        Talk* t = &lbl_804181AC;
        U1EE = U1EC;
    }
}
}

