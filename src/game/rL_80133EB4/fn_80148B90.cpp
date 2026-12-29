#include "game/names.h"

#include "game/rL_80133EB4/talk.h"
#if TARGET_PC
#include "fe10/mods.h"   /* mod menu text switches (port/rvl-extra/gameplay.cpp) */
#endif
#pragma use_lmw_stmw on
extern "C" {
#if TARGET_PC
struct SB { u8 n : 7; u8 l : 1; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SB { u8 l : 1; u8 n : 7; };
#endif
static inline void F18(Talk* t){ if (t->x18) { rectNodeUnlinkNamed(t->x18); t->x18 = 0; }}
static inline void F14(Talk* t){ if (t->x14) { nodeDestroy(t->x14); t->x14 = 0; }}
static inline void F1C4(Talk* t) {
    int i;
    for (i = 0; i < 8; i++, t = (Talk*)((u8*)t + 4)) {
        if (t->x1c4[0]) scriptEffectDelete(t->x1c4[0]);
    }
}
static inline void TalkEnd() {
    if (lbl_804181AC.proc) {
        {
            int i;
            Talk* t = &lbl_804181AC;
            for (i = 0; i < 9; i++, t = (Talk*)((u8*)t + 4)) {
                if (t->x21c[0]) talkLinesFree(t->x21c[0]);
                t->x21c[0] = 0;
            }
        }
        {
            Talk* t = &lbl_804181AC;
            int i;
            for (i = 0; i < 5; i++, t = (Talk*)((u8*)t + 4)) {
                if (t->actor[0]) faceRelease(t->actor[0]);
                t->actor[0] = 0;
            }
        }
        if (lbl_804CB880) tplRelease(&lbl_804CB880);
        F18(&lbl_804181AC);
        F14(&lbl_804181AC);
        {
            Talk* t = &lbl_804181AC;
            if ((t->str0 >> 31) == 0) {
                ((u8*)&t->str0)[1] = 0;
                ((SB*)&t->str0)->n = 0;
            } else {
                *t->strp = 0;
                t->str1 = 0;
            }
        }
        lbl_804181AC.proc = 0;
        lbl_804181AC.cur = 0;
        faceNameRemoveNow();
        if (lbl_804CB878 & 0x80) {
            mapVisualizeHoldDrop();
            lbl_804CB878 &= ~0x80;
        }
        lbl_804CB700 &= ~0x8002;
        talkStateWordClear(&lbl_804CB878);
        {
            Talk* t = &lbl_804181AC;
            int i;
            for (i = 0; i < 8; i++, t = (Talk*)((u8*)t + 4)) {
                if (t->x1c4[0]) scriptEffectDelete(t->x1c4[0]);
            }
        }
    }
}
#pragma auto_inline off
void procTalkDtor(void) { TalkEnd(); }
} /* extern "C" */
extern "C" {
extern u8 lbl_80413F10[];
extern void talkScriptPushVoiceByName(const char*);
extern void messageLogSetSpeaker(void*, void*);
#if TARGET_PC
extern FE10_PROTO void faceNameShow(ptr32<const void>, s16, s16, void*);
#else
extern void faceNameShow(void*, s16, s16, void*);
#endif
extern void briFadeTo(void*, u8);
extern const char* fn_800D0864_1(void);

void talkOpenById(const char* a, void* parent) {
    const char* text = ((const char*(*)(const char*))messageTextResolve)(a);
    Empty e;
    u32 n;
    int i;
    if (text == a) return;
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
    stringReplaceRange(&lbl_804181AC.str0, 0, n, text, text + strlen(text), e);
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
    talkScriptPushVoiceByName(a);
}

static inline u8 FadeA(Talk* t) {
    if (t->x14 && rectPortraitBrightness(t->x14) && rectPortraitBrightness(t->x14) != 0xFF) return rectPortraitBrightness(t->x14);
    return 0xFF;
}
void talkFaceUpdateMarker(Talk* t) {
    int k;
    if (t->x201 == t->cur200 && t->x203 == t->x202) return;
    t->x201 = t->cur200;
    t->x203 = t->x202;
    k = t->x19c[t->cur200];
    if (k >= 0) {
        messageLogSetSpeaker(lbl_80413F10, &t->slots[t->cur200 * 0x18]);
        {
            f32 y = *(f32*)(t->actor[k] + 0x3C);
            f32 x = *(f32*)(t->actor[k] + 0x38);
            faceNameShow(&t->slots[t->cur200 * 0x18], x, y, t->proc);
        }
        {
            int i;
            for (i = 0; i < 5; i++) {
                if (t->actor[i]) {
                    if (i == k) {
                        u8 c = FadeA(t);
                        briFadeTo(t->actor[i], c);
                    } else {
                        u8 c;
                        if (lbl_804CB878 & 1) {
                            c = FadeA(t);
                        } else {
                            c = FadeA(t) - 0x4D;
                        }
                        briFadeTo(t->actor[i], c);
                    }
                }
            }
        }
    }
}

void procTalkDraw(void) {
    int i;
    Talk* t = &lbl_804181AC;
    for (i = 0; i < 9; i++, t = (Talk*)((u8*)t + 4)) {
        if (t->x21c[0]) talkWindowDraw(t->x21c[0]);
    }
}


extern void* procTalkWindowSpawn(void*);
extern void* talkWindowLinesAlloc(void*);
extern void talkWindowSetKeyMarker(void*, void*, int, int);
struct TColor;
extern void talkWindowSetPos(void*, int, int);
extern void talkWindowSetKeyMarkerPos(void*, int, int);
extern void talkWindowSetTextWidth(void*, int);
extern void talkWindowSetLineHeight(void*, u8);
extern void talkWindowSetLineCount(void*, u8);
extern void talkWindowSetScrollFrames(void*, u8);
extern void talkWindowSetTextEffect(void*, u8);
extern int widescreenFlagGet(void);
struct TColor { u8 r, g, b, a; };
#if TARGET_PC
struct TalkCfg {
    u8 pad0[8];
    FE10_BP32(void) x08;   /* window file data: big-endian, relocated (rK Layout parts) */
    FE10_BP32(void) x0c;
    TColor x10;
    FE10_BES16 x14, x16, x18, x1a, x1c, x1e, x20, x22, x24;
    u8 x26, x27, x28, x29, x2a, x2b, x2c;
};
#else
struct TalkCfg {
    u8 pad0[8];
    void* x08;
    void* x0c;
    TColor x10;
    s16 x14, x16, x18, x1a, x1c, x1e, x20, x22, x24;
    u8 x26, x27, x28, x29, x2a, x2b, x2c;
};
#endif
#if TARGET_PC
extern FE10_PROTO void talkWindowSetColour(void*, const void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80150B20(a0, a1) talkWindowSetColour(a0, FE10_ADDR(a1))  /* FE10_PROTO */
#else
extern void talkWindowSetColour(void*, TColor);
#endif
struct Port { u8 pad0[0x68]; s16 x68,x6a,x6c,x6e; u8 pad70[0x12]; u8 x82,x83; };
void talkWindowOpen(TalkCfg* c, int b) {
    Port* p = 0;
    {
        Talk* q = &lbl_804181AC;
        int i;
        for (i = 0; i < 9; q = (Talk*)((u8*)q + 4), i++) {
            if (q->x21c[0] == 0) {
                Talk* t = &lbl_804181AC;
                t->x240 = t->x21c[i] = procTalkWindowSpawn(t->proc);
                p = (Port*)talkWindowLinesAlloc(t->x21c[i]);
                break;
            }
        }
    }
    talkWindowSetKeyMarker(p, c->x0c, c->x18, c->x1a);
    talkWindowSetColour(p, c->x10);
    talkWindowSetPos(p, c->x14, c->x16);
    talkWindowSetKeyMarkerPos(p, c->x18, c->x1a);
    talkWindowSetTextWidth(p, c->x1c);
    p->x68 = c->x1e;
    p->x6a = c->x20;
    p->x6c = (c->x22 - c->x1e + 0x2F) / 0x30;
    p->x6e = c->x24;
    talkWindowSetLineHeight(p, c->x26);
    talkWindowSetLineCount(p, c->x27);
    talkWindowSetScrollFrames(p, c->x28);
    p->x82 = c->x29;
    lbl_804181AC.x1e9 = c->x2a != 0;
    p->x83 = c->x2b;
    talkWindowSetTextEffect(p, c->x2c);
    lbl_804181AC.x1e8 = 0;
    if (b && widescreenFlagGet()) lbl_804CB878 |= 0x200000;
    {
        void* x = c->x08;
        if (x) {
            lbl_804181AC.x18 = x;
            lbl_804181AC.x1e8 = 1;
        }
    }
}
int talkFindSlotByHandle(Talk* t, u8* a) {
    int i;
    for (i = 0; i < 5; i++) {
        if (a == t->actor[i]) return i;
    }
    return -1;
}


void procTalkAwayStep(void) {
    u32 f = lbl_804CB878;
    lbl_804CB878 = f & ~4;
    lbl_804CB700 |= 2;
    if (f & 0x8000) lbl_804CB700 |= 0x8000;
}


extern char lbl_804CA780[8],lbl_804CA778[8],lbl_804CA770[8],lbl_804CA768[8],lbl_804CA760[8],lbl_804CA758[8],lbl_804CA750[8],lbl_804CA748[8],lbl_804CA740[8];
extern char lbl_80386C24[],lbl_80386C18[],lbl_80386C0C[],lbl_80386C00[],lbl_80386BF4[],lbl_80386BE8[],lbl_80386BDC[],lbl_80386BCC[],lbl_80386BC0[],lbl_80386BB4[],lbl_80386BA8[],lbl_80386B98[],lbl_80386B8C[],lbl_80386B80[];
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern int fn_80291188(const char*, const char*);
extern void* unitFindByPersonName(const char*);
extern char* unitGetFaceId(void*);
extern char* unitPortraitNameByPerson(void*);
extern char* fn_802910CC(void*, const char*, int);
extern u8 lbl_803CA870[0x200];
extern u8* messageReadToken(u8**);
#define T1(a,b) if (fn_80291188(d, a) == 0) { void* v = unitFindByPersonName(b); if (v) d = unitGetFaceId(v); }
#define T2(a,b) if (fn_80291188(d, a) == 0) { void* v = unitFindByPersonName(b); if (v) d = unitPortraitNameByPerson(v); }
void talkFaceIdFromPerson(Talk* t, u8** s) {
    char buf[0x40];
    u8* q;
    int i;
    u8* w;
    char* d;
    q = t->slots;
    for (i = 0; i < 16; i++, q += 0x18) {
        w = messageReadToken(s);
        if (w == 0) return;
        d = buf;
        strcpy(d, lbl_804CA780);
        fn_80291110(d, (char*)w);
        T1(lbl_804CA778,lbl_804CA770);
        T1(lbl_80386C24,lbl_80386C18);
        T1(lbl_80386C0C,lbl_80386C00);
        T1(lbl_80386BF4,lbl_80386BE8);
        T1(lbl_804CA768,lbl_804CA760);
        T2(lbl_80386BDC,lbl_804CA758);
        T2(lbl_80386BCC,lbl_80386BC0);
        T2(lbl_80386BB4,lbl_80386BA8);
        T2(lbl_80386B98,lbl_80386B8C);
        T2(lbl_80386B80,lbl_804CA750);
#if TARGET_PC
        if (fn_80291188(d, lbl_804CA748) == 0) { void* v = ((void*)fe10_p32(*(u32*)(lbl_803CA870))); if (v) d = unitGetFaceId(v); }
#else
        if (fn_80291188(d, lbl_804CA748) == 0) { void* v = *(void**)lbl_803CA870; if (v) d = unitGetFaceId(v); }
#endif
#if TARGET_PC
        if (fn_80291188(d, lbl_804CA740) == 0) { void* v = ((void*)fe10_p32(*(u32*)(lbl_803CA870))); if (v) d = unitPortraitNameByPerson(v); }
#else
        if (fn_80291188(d, lbl_804CA740) == 0) { void* v = *(void**)lbl_803CA870; if (v) d = unitPortraitNameByPerson(v); }
#endif
        fn_802910CC(q, d, 0x18);
    }
}
extern int faceNameShowsPortrait(void*);
void messageCmdRemoveSlot(Talk* t, int* n) {
    int k;
    (*n)++;
    k = t->x19c[t->cur200];
    if (t->x1e8 == 0) talkWindowFadeOut(t->x21c[(s8)t->actor[k][0x43]], t->proc);
    if (lbl_804CB700 & 3) {
        faceRelease(t->actor[k]);
    } else {
        faceFadeOutAndRelease(t->actor[k], t->proc);
    }
    t->actor[k] = 0;
    if (faceNameShowsPortrait(&t->slots[t->cur200 * 0x18])) faceNameClose();
    t->x19c[t->cur200] = -1;
    t->x201 = -1;
    t->cur200 = -1;
    t->x203 = -1;
    t->x202 = -1;
}
}
