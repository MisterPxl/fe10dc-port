#include "game/names.h"
/* Talk/event text system: script tokenizer and the state at lbl_804181AC. */
#include "game/rL_80133EB4/map3d.h"
#if TARGET_PC
#include "fe10/mods.h"   /* mod menu text switches (port/rvl-extra/gameplay.cpp) */
#endif
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

#if TARGET_PC
struct Talk {
    FE10_P32(void) proc;        /* 0x000 */
    FE10_BE32 str0;          /* 0x004 */
    u32 str1;          FE10_P32(char) strp;        FE10_P32(char) cur;         FE10_P32(void) x14;         FE10_P32(void) x18;         /* 0x018 */
    u8 slots[0x19C - 0x1C]; /* 0x01C: 16 of 0x18 bytes */
    s8 x19c[0x28];
    FE10_P32(void) x1c4[8];     FE10_P32(void) x1e4;        /* 0x1E4 */
    u8 x1e8;           /* 0x1E8 */
    u8 x1e9;           /* 0x1E9 */
    u8 x1ea;
    u8 x1eb;
    s16 x1ec;
    s16 x1ee;
    s16 x1f0;
    u8 x1f2;           /* 0x1F2 */
    u8 x1f3;
    u32 x1f4;
    u32 x1f8;
    u32 x1fc;
    s8 cur200;         /* 0x200 */
    s8 x201;
    s8 x202;
    s8 x203;
    s16 x204;
    s16 x206;
    FE10_P32(u8) actor[5];      FE10_P32(void) x21c[9];     FE10_P32(void) x240;        /* 0x240 */
};
#else
struct Talk {
    void* proc;        /* 0x000 */
    u32 str0;          /* 0x004 */
    u32 str1;          /* 0x008 */
    char* strp;        /* 0x00C */
    char* cur;         /* 0x010 */
    void* x14;         /* 0x014 */
    void* x18;         /* 0x018 */
    u8 slots[0x19C - 0x1C]; /* 0x01C: 16 of 0x18 bytes */
    s8 x19c[0x28];
    void* x1c4[8];     /* 0x1C4 */
    void* x1e4;        /* 0x1E4 */
    u8 x1e8;           /* 0x1E8 */
    u8 x1e9;           /* 0x1E9 */
    u8 x1ea;
    u8 x1eb;
    s16 x1ec;
    s16 x1ee;
    s16 x1f0;
    u8 x1f2;           /* 0x1F2 */
    u8 x1f3;
    u32 x1f4;
    u32 x1f8;
    u32 x1fc;
    s8 cur200;         /* 0x200 */
    s8 x201;
    s8 x202;
    s8 x203;
    s16 x204;
    s16 x206;
    u8* actor[5];      /* 0x208 */
    void* x21c[9];     /* 0x21C */
    void* x240;        /* 0x240 */
};
#endif

extern Talk lbl_804181AC;
extern u32 lbl_804CB878;
extern u32 lbl_804CB700;
extern u8 lbl_80418160[];
extern u8 lbl_80386A98[];
extern u8 lbl_80386C30[];
extern char lbl_804CA788[8];
extern char lbl_804CA790[8];

extern void* procFindByScript(void*);
extern void nodeUnblock(void*);
extern void procScriptGotoState(void*, int);
extern void nodeHoldParent(void*);
extern void nodeDestroy(void*);
extern void* stringConcatShared(const char*, const char*, const char*);
extern void* menuObjectSpawn(void*, void*);
extern void rectFadeProcSpawnIn(void*, int);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(void*);
#else
extern int residentSymbolFind(void*);
#endif
extern void talkStateFlagsClearBits130(u32*);
extern void messageSkipReadyUpdate(u32*);
extern u8* scriptVmGetCurrent(void);
extern void talkMessageScriptRun(void*);
extern u8 rectPortraitBrightness(void*);
extern void faceFadeOut(void*, void*);
extern void talkWindowFadeOut(void*, void*);
extern void faceNameClose(void);
extern void* rectNodeFindByName(void*);
extern void* procChildSpawnByPriority(void*, void*);
extern void rectFadeOut(void*, int);
extern void forceFadeStart(int, int);
extern u32 fadeOverlayGetStateBits(void);
extern void fadeOverlayStartMapped(int, int);
extern int mapVisualizeIsUnheld(void);
extern void mapVisualizeHoldCountInc(void);
extern void talkWindowDraw(void*);
extern void faceFadeOutAndRelease(void*, void*);
extern void faceRelease(void*);
extern int faceNameShowsPortrait(void*);

u32 talkAdvanceRequested(void) {
    u32 f = lbl_804CB878;
    lbl_804CB878 = f & ~0x400;
    if (f & 0x2000) return 0;
    if (!(lbl_804CB5B8->v48() & 0x400)) {
        if (!(lbl_804CB5B8->v34() & 0x400004) || !(lbl_804CB5B8->v34() & 0x400)) {
            if (lbl_804CB878 & 8) {
                if (!(lbl_804CB5B8->v48() & 0x800)) return 0;
            } else {
                return (lbl_804CB700 & 3) != 0;
            }
        } else {
            lbl_804CB878 |= 0x400;
        }
    }
    lbl_804CB878 |= 0x200;
    return 1;
}

static inline BOOL IsSjisLead(const u8* p) {
    u8 c = p[0];
    if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        c = p[1];
        if ((c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFC)) return 1;
    }
    return 0;
}

u8* messageReadToken(u8** s) {
    u8* d;
    int n;
    {
        s8* q = (s8*)*s;
        if (q == 0) return 0;
        if (*q == 0) return 0;
        if (*q == '|') {
            *s = (u8*)q + 1;
            return 0;
        }
    }
    n = 0;
    d = lbl_80418160;
    while (**s != '|' && n < 0x40) {
        if (IsSjisLead(*s)) {
            n += 2;
            *d = *(*s)++;
            d[1] = *(*s)++;
            d += 2;
        } else {
            n++;
            *d++ = *(*s)++;
        }
    }
    *d = 0;
    (*s)++;
    return lbl_80418160;
}

int messageParseNumber(char** s) {
    BOOL neg;
    int v;
    {
        char* q = *s;
        char c;
        if (q == 0) return 0x40BBDEF8;
        c = *q;
        if (c == 0) return 0x40BBDEF8;
        if (c == 0) {
            *s = q + 1;
            return 0x40BBDEF8;
        }
    }
    neg = 0;
    v = 0;
    while (**s != '|') {
        char c = **s;
        v *= 10;
        if (c >= '0' && c <= '9') {
            v += c - '0';
        } else if (c >= 'A' && c <= 'F') {
            v += c - 'A' + 10;
        } else if (c == '-') {
            neg = 1;
        }
        (*s)++;
    }
    if (neg) v = -v;
    (*s)++;
    return v;
}

static inline int Hex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

int messageHexDigitValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

static inline u8* CurActor(Talk* t) {
    int i;
    if (t->cur200 < 0) return 0;
    i = t->x19c[t->cur200];
    if (i < 0) return 0;
    return t->actor[i];
}

void* talkSelectedSlotObject(Talk* t) {
    u8* a;
    if (t->x1e8) return t->x21c[0];
    a = CurActor(t);
    if (a == 0) return 0;
    return t->x21c[(s8)a[0x43]];
}

int messageCmdShowPicture(Talk* t, u8** s) {
    menuObjectSpawn(stringConcatShared(lbl_804CA790, (char*)messageReadToken(s), 0), t->proc);
    if (t->x1e9 && !(lbl_804CB700 & 3)) {
        procScriptGotoState(t->proc, 1);
        return 2;
    }
    if (t->x18) rectFadeProcSpawnIn(menuObjectSpawn(t->x18, t->proc), 8);
    return 1;
}

void messageCmdSetBackgroundByName(Talk* t, u8** s) {
    void* p;
    if (t->x14) {
        nodeDestroy(t->x14);
        t->x14 = 0;
    }
    p = stringConcatShared(lbl_804CA788, (char*)messageReadToken(s), 0);
    if (residentSymbolFind(p) == 0) p = lbl_80386C30;
    t->x14 = menuObjectSpawn(p, t->proc);
}

void messageParseWindowSpec(void* a, char* s, int* n, int* d) {
    *n = Hex(s[0]);
    switch (s[1]) {
    case 'L':
        *d = -1;
        break;
    case 'R':
        *d = 1;
        break;
    case 'D':
        *d = 0;
        break;
    }
}

void talkFadeModeStep(void) {
    if (fadeOverlayGetStateBits() & 4) {
        lbl_804181AC.x1f2 = 2;
    } else if (fadeOverlayGetStateBits() & 8) {
        lbl_804181AC.x1f2 = 5;
    } else if (mapVisualizeIsUnheld() == 0) {
        fadeOverlayStartMapped(1, 0);
        lbl_804181AC.x1f2 = 2;
    } else {
        lbl_804181AC.x1f2 = 2;
        fadeOverlayStartMapped(3, lbl_804181AC.x204);
    }
}

void talkMessageHoldMapStart(void) {
    if (mapVisualizeIsUnheld()) {
        mapVisualizeHoldCountInc();
        lbl_804CB878 |= 0x80;
    }
    if (lbl_804181AC.x18) menuObjectSpawn(lbl_804181AC.x18, lbl_804181AC.proc);
}

void talkWindowAdvanceReset(void) {
    talkStateFlagsClearBits130(&lbl_804CB878);
    lbl_804CB878 &= ~0x30;
    lbl_804181AC.cur += 2;
    procScriptGotoState(lbl_804181AC.proc, 0);
}

int talkBackgroundDimAmount(void) {
    Talk* t = &lbl_804181AC;
    if (t->x14 && rectPortraitBrightness(t->x14) && rectPortraitBrightness(t->x14) != 0xFF) return 0xFF - rectPortraitBrightness(t->x14);
    return 0;
}

#if TARGET_PC
struct PT { u8 pad0[0x30]; FE10_P32(Talk) t; };
#else
struct PT { u8 pad0[0x30]; Talk* t; };
#endif

struct Empty { Empty() {} char c; };
extern const char* messageTextResolve(const void*);
extern u32 strlen(const char*);
#if TARGET_PC   /* str0 is be32 (fe10/msl_str.h) */
extern void stringReplaceRange(void*, int, u32, const char*, const char*, Empty);
#else
extern void stringReplaceRange(u32*, int, u32, const char*, const char*, Empty);
#endif
extern void talkLinesFree(void*);
extern void tplRelease(void*);
extern void rectNodeUnlinkNamed(void*);
extern void faceNameRemoveNow(void);
extern void mapVisualizeHoldDrop(void);
extern void talkStateWordClear(u32*);
#if TARGET_PC
extern FE10_PROTO void scriptEffectDelete(ptr32<const void>);
#else
extern void scriptEffectDelete(void*);
#endif
extern void* lbl_804CB880;

void talkTextSetById(const void* a) {
    const char* s = messageTextResolve(a);
    Talk* t = &lbl_804181AC;
    u32 n;
    int i;
    for (i = 0; i < 16; i++) t->x19c[i] = -1;
    n = (t->str0 >> 31) == 0 ? (*(u8*)&t->str0 & 0x7F) : t->str1;
    stringReplaceRange(&lbl_804181AC.str0, 0, n, s, s + strlen(s), Empty());
#if TARGET_PC
    fe10_talk_begin(s);   /* read set, auto skip */
#endif
#if TARGET_PC
    lbl_804181AC.cur = (lbl_804181AC.str0 >> 31) == 0 ? (char*)&lbl_804181AC.str0 + 1 : (char*)lbl_804181AC.strp;
#else
    lbl_804181AC.cur = (lbl_804181AC.str0 >> 31) == 0 ? (char*)&lbl_804181AC.str0 + 1 : lbl_804181AC.strp;
#endif
    lbl_804CB878 &= ~0x30;
    procScriptGotoState(lbl_804181AC.proc, 0);
}

extern void talkStateFlagsReset(u32*);
extern void messageLogResetAndCloseLine(void*);
extern u8 lbl_80413F10[];

void talkOpenByName(const char* text, void* parent) {
    u32 n;
    int i;
    talkStateFlagsReset(&lbl_804CB878);
    lbl_804181AC.proc = procChildSpawnByPriority(lbl_80386A98, parent);
    {
        for (i = 0; i < 5; i++) lbl_804181AC.actor[i] = 0;
        for (i = 0; i < 9; i++) lbl_804181AC.x21c[i] = 0;
        for (i = 0; i < 16; i++) {
            lbl_804181AC.slots[i * 0x18] = 0;
            lbl_804181AC.x19c[i] = -1;
        }
        for (i = 0; i < 8; i++) lbl_804181AC.x1c4[i] = 0;
        lbl_804181AC.x1e4 = lbl_804181AC.x1c4;
        lbl_804181AC.x201 = -1;
        lbl_804181AC.cur200 = -1;
        lbl_804181AC.x203 = -1;
        lbl_804181AC.x202 = -1;
        lbl_804181AC.x1f4 = 1;
        n = (lbl_804181AC.str0 >> 31) == 0 ? (*(u8*)&lbl_804181AC.str0 & 0x7F) : lbl_804181AC.str1;
    }
    stringReplaceRange(&lbl_804181AC.str0, 0, n, text, text + strlen(text), Empty());
#if TARGET_PC
    fe10_talk_begin(text);   /* read set, auto skip */
#endif
#if TARGET_PC
    lbl_804181AC.cur = (lbl_804181AC.str0 >> 31) == 0 ? (char*)&lbl_804181AC.str0 + 1 : (char*)lbl_804181AC.strp;
#else
    lbl_804181AC.cur = (lbl_804181AC.str0 >> 31) == 0 ? (char*)&lbl_804181AC.str0 + 1 : lbl_804181AC.strp;
#endif
    {
        Talk* t = &lbl_804181AC;
        t->x18 = 0;
        t->x14 = 0;
        t->x1ec = 8;
        t->x1ee = 8;
        t->x1f0 = 0;
        t->x1f8 = 0x808;
        t->x1fc = 0x808;
        t->x1f3 = 1;
        t->x204 = 800;
        t->x1ea = 0;
        t->x1eb = 0;
        t->x206 = 0;
        t->x1e9 = 0;
        ((u8*)t)[0x1AC] = 0;
    }
    messageLogResetAndCloseLine(lbl_80413F10);
    messageSkipReadyUpdate(&lbl_804CB878);
    if (lbl_804CB700 & 1) {
        talkMessageScriptRun(lbl_804181AC.proc);
    } else {
        scriptVmGetCurrent()[0x1C] = 1;
    }
}

} /* extern "C" */
