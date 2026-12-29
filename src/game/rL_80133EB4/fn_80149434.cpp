#include "game/names.h"
/* Talk script control-code interpreter (one script token per call). */
#include "game/rL_80133EB4/types.h"
#pragma use_lmw_stmw off
#pragma auto_inline off

struct Portrait {
    u8 pad0[0x70];
    int x70;
    u8 pad74[0x7B - 0x74];
    u8 x7b;
};
#if TARGET_PC
struct TalkI {
    int x0;
    u8 pad4[0x18 - 4];
    FE10_P32(void) x18;
    u8 pad1c[0x19C - 0x1C];
    s8 x19c[0x10];
    u8 x1ac[0x1E4 - 0x1AC];
    FE10_P32(void*) x1e4;
    u8 pad1e8;
    u8 x1e9;
    u8 x1ea;
    u8 pad1eb;
    u16 x1ec;
    u16 pad1ee;
    u16 x1f0;
    u8 x1f2;
    u8 x1f3;
    u8 pad1f4[4];
    u32 x1f8;
    u8 pad1fc[4];
    s8 x200;
    u8 pad201;
    s8 x202;
    u8 pad203;
    s16 x204;
    s16 x206;
    u8 pad208[0x21C - 0x208];
    FE10_P32(Portrait) x21c[9];
};
#else
struct TalkI {
    int x0;
    u8 pad4[0x18 - 4];
    void* x18;
    u8 pad1c[0x19C - 0x1C];
    s8 x19c[0x10];
    u8 x1ac[0x1E4 - 0x1AC];
    void** x1e4;
    u8 pad1e8;
    u8 x1e9;
    u8 x1ea;
    u8 pad1eb;
    u16 x1ec;
    u16 pad1ee;
    u16 x1f0;
    u8 x1f2;
    u8 x1f3;
    u8 pad1f4[4];
    u32 x1f8;
    u8 pad1fc[4];
    s8 x200;
    u8 pad201;
    s8 x202;
    u8 pad203;
    s16 x204;
    s16 x206;
    u8 pad208[0x21C - 0x208];
    Portrait* x21c[9];
};
#endif
#if TARGET_PC
class Snd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v7(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
};
#else
class Snd {
public:
    virtual void v0();
    virtual void v1();
    virtual int v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int);
};
#endif
#if TARGET_PC
class Inp {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v16() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Inp {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual u32 v16();
};
#endif

extern "C" {
extern u32 lbl_804CB878;
extern u32 lbl_804CB700;
extern Inp* lbl_804CB5B8;
extern u8 lbl_80413F10[];

extern int flagWordTest(u32*, u32);
extern void flagWordSet(u32*, u32);
extern void flagWordClear(u32*, u32);
extern void flagWordToggle(u32*, u32);
extern void portraitFlagsClear(void*, u32);
extern void portraitFlagsSet(void*, u32);
#if TARGET_PC
extern FE10_PROTO void rectNodeReleaseParentThunk(p32arg);
#else
extern void rectNodeReleaseParentThunk(int);
#endif
extern void rectNodeSetAlphaByte(void*, int);
extern void rectNodeVisibleOn(void*);
extern void rectNodeVisibleOff(void*);
extern f32 frameLengthMs(void);
extern void faceNameClose(void);
#if TARGET_PC
extern FE10_PROTO ptr32<void> talkCurrentSlotObject(TalkI*);
#else
extern void* talkCurrentSlotObject(TalkI*);
#endif
extern Portrait* talkSelectedSlotObject(TalkI*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> talkActiveSlotObjectOrDefault(TalkI*);
#else
extern void* talkActiveSlotObjectOrDefault(TalkI*);
#endif
extern int messageCmdShowPicture(TalkI*, u8**);
extern void messageCmdSetBackgroundByName(TalkI*, u8**);
extern void messageCmdSelectWindow(TalkI*, u8**);
extern void messageParseWindowSpec(TalkI*, u8*, int*, int*);
extern void messageCmdSelectSlot(TalkI*, int);
extern void* talkSlotRecordAddress(TalkI*);
extern void talkFaceIdFromPerson(TalkI*, u8**);
extern void messageCmdRemoveSlot(TalkI*, u8**);
extern u8 talkFindSlotByHandle(TalkI*, void*);
extern char* messageReadToken(u8**);
extern int messageParseNumber(u8**);
extern int messageHexDigitValue(s8);
extern void messageLogCloseLine(void*);
#if TARGET_PC
extern FE10_PROTO void messageCmdClearLines(void*, p32arg);
extern FE10_PROTO void talkTextDissolveStart(void*, p32arg);
extern FE10_PROTO void procMessWaitSpawn(void*, p32arg, int);
extern FE10_PROTO void messageCmdTimedWait(void*, p32arg, int);
extern FE10_PROTO void messageCmdScrollLines(void*, p32arg);
#else
extern void messageCmdClearLines(void*, int);
extern void talkTextDissolveStart(void*, int);
extern void procMessWaitSpawn(void*, int, int);
extern void messageCmdTimedWait(void*, int, int);
extern void messageCmdScrollLines(void*, int);
#endif
extern void talkWindowCursorLineAdvance(void*);
#if TARGET_PC
extern FE10_PROTO void messageCmdKeyWaitFade(void*, p32arg, int);
#else
extern void messageCmdKeyWaitFade(void*, int, int);
#endif
extern void portraitSetBlinkParam(void*, int, int);
extern int scriptFadeIsBlackHolding(void);
extern void* rectNodeFindByName(void*);
extern void rectFadeProcSpawnOut(void*, int);
extern void rectFadeProcSpawnIn(void*, int);
extern void fadeOverlayStartMapped(int, int);
extern Snd* soundVoiceSlotGet(int);
#if TARGET_PC
extern FE10_PROTO int soundVoiceCountPlaying(p32arg);
#else
extern int soundVoiceCountPlaying(int);
#endif
extern void soundVoiceStartInSlot(int, char*, f32);
extern void soundSfxStart(char*, f32);
#if TARGET_PC
extern FE10_PROTO void* menuObjectSpawn(char*, p32arg);
#else
extern void* menuObjectSpawn(char*, int);
#endif
extern void rectNodeUnlinkNamed(char*);
extern void scriptRectSetCurve(char*, int, int, int, int, int);
#if TARGET_PC
extern FE10_PROTO ptr32<void> scriptEffectPlay(char*);
extern FE10_PROTO void scriptEffectSpeed(ptr32<const void>, int);
#else
extern void* scriptEffectPlay(char*);
extern void scriptEffectSpeed(void*, int);
#endif
extern int fn_80291188(void*, void*);
extern void fn_802910CC(void*, void*, int);
extern void* faceSlotFindById(int);

int messageRunControlCode(TalkI* t, u8** cur) {
    u8* p = *cur;
    switch ((s8)*p) {
    case 0:
        flagWordSet(&lbl_804CB878, 0x20);
        return 0;
    case 1: {
        *cur = p + 2;
        void* u = talkCurrentSlotObject(t);
        switch ((s8)(*cur)[-1]) {
        case 's':
            if (u) {
                portraitFlagsClear(u, 0x800);
                portraitFlagsSet(u, 0);
            } else {
                t->x1f8 &= ~0x800;
            }
            return 1;
        case 'a':
            if (u) {
                portraitFlagsClear(u, 0x800);
                portraitFlagsSet(u, 0x800);
            } else {
                t->x1f8 = (t->x1f8 & ~0x800) | 0x800;
            }
            return 1;
        case '*':
            if (flagWordTest(&lbl_804CB878, 2)) return 1;
            flagWordSet(&lbl_804CB878, 0x100);
        case '@':
            if (flagWordTest(&lbl_804CB878, 2)) return 1;
            rectNodeReleaseParentThunk(t->x0);
            return 1;
        case 'H':
            if (flagWordTest(&lbl_804CB878, 2)) return 1;
            *cur -= 2;
            t->x1ec = 8;
            flagWordSet(&lbl_804CB878, 0x30);
            return 2;
        case 'g': {
            flagWordSet(&lbl_804CB878, 0x30000);
            Portrait* q = talkSelectedSlotObject(t);
            if (!q) q = t->x21c[0];
            q->x7b = 0;
            return 1;
        }
        case 'I':
            flagWordSet(&lbl_804CB878, 0x30000);
            return 1;
        case 'c':
            flagWordSet(&lbl_804CB878, 0xD0000);
            return 1;
        case 'S':
            flagWordSet(&lbl_804CB878, 0x10000);
            return 1;
        case 'P':
            messageLogCloseLine(lbl_80413F10);
            messageCmdClearLines(talkActiveSlotObjectOrDefault(t), t->x0);
            return 2;
        case 'G':
            talkTextDissolveStart(talkActiveSlotObjectOrDefault(t), t->x0);
            return 2;
        case 'J':
            flagWordSet(&lbl_804CB878, 1);
            return 1;
        default:
            return 4;
        }
    }
    case 2: {
        u8* q = p + 3;
        *cur = q;
        switch ((s8)p[1]) {
        case 'w':
            t->x1ec = 8;
            if (flagWordTest(&lbl_804CB878, 0x200)) return 1;
            procMessWaitSpawn(talkActiveSlotObjectOrDefault(t), t->x0, 1 << ((s8)(*cur)[-1] - '0'));
            return 2;
        case 'b':
            switch ((s8)q[-1]) {
            case 'f':
                portraitSetBlinkParam(talkCurrentSlotObject(t), 2, -1);
                return 1;
            case 's':
                portraitSetBlinkParam(talkCurrentSlotObject(t), 3, -1);
                return 1;
            case 'n':
                portraitSetBlinkParam(talkCurrentSlotObject(t), 1, -1);
                return 1;
            default:
                return 4;
            }
        case 'e': {
            void* u = talkCurrentSlotObject(t);
            switch ((s8)(*cur)[-1]) {
            case 'O':
                if (u) {
                    portraitSetBlinkParam(u, 1, 5);
                } else {
                    t->x1f8 = (t->x1f8 & ~6) | 6;
                }
                return 1;
            case 'o':
                if (u) {
                    portraitSetBlinkParam(u, 1, 1);
                } else {
                    t->x1f8 = (t->x1f8 & ~6);
                }
                return 1;
            case 'c':
                if (u) {
                    portraitSetBlinkParam(u, -1, 3);
                } else {
                    t->x1f8 = (t->x1f8 & ~6) | 2;
                }
                return 1;
            case 'h':
                if (u) {
                    portraitSetBlinkParam(u, 1, 4);
                } else {
                    t->x1f8 = (t->x1f8 & ~6) | 4;
                }
                return 1;
            default:
                return 4;
            }
        }
        case 'f':
            switch ((s8)q[-1]) {
            case '-':
                if (flagWordTest(&lbl_804CB700, 3)) return 1;
                if (t->x18) {
                    if (scriptFadeIsBlackHolding()) {
                        rectNodeSetAlphaByte(rectNodeFindByName(t->x18), 0);
                        return 1;
                    }
                    rectFadeProcSpawnOut(rectNodeFindByName(t->x18), 8);
                    return 2;
                }
                return 1;
            case '+':
                if (flagWordTest(&lbl_804CB700, 3)) return 1;
                if (t->x18) {
                    if (scriptFadeIsBlackHolding()) {
                        rectNodeSetAlphaByte(rectNodeFindByName(t->x18), 0xFF);
                        return 1;
                    }
                    rectFadeProcSpawnIn(rectNodeFindByName(t->x18), 8);
                    return 2;
                }
                return 1;
            default:
                return 4;
            }
        case 'm':
            switch ((s8)q[-1]) {
            case 'o':
                t->x1f0 = 0x20;
                break;
            case 'c':
                t->x1f0 = 8;
                break;
            case 'd':
                t->x1f0 = 0;
                break;
            default:
                return 4;
            }
            return 1;
        case 's':
            switch ((s8)q[-1]) {
            case 'e':
                flagWordClear(&lbl_804CB878, 8);
                return 1;
            case 'd':
                flagWordSet(&lbl_804CB878, 8);
                return 1;
            default:
                return 4;
            }
        case 'F': {
            int k = t->x204;
            int n;
            if (flagWordTest(&lbl_804CB700, 2)) k = 0;
            switch ((s8)(*cur)[-1]) {
            case '0':
                n = 2;
                break;
            case '1':
                n = 3;
                break;
            case '2':
                n = 5;
                break;
            case '3':
                n = 6;
                break;
            default:
                return 4;
            }
            fadeOverlayStartMapped(n, k);
            t->x1ea = 1;
            return 2;
        }
        case 'n':
            if (q[-1] == 'c') {
                flagWordToggle(&lbl_804CB878, 0x40);
                return 1;
            }
        case 'v': {
            Snd* s = soundVoiceSlotGet((s8)messageHexDigitValue(q[-1]));
            if (s && s->v2()) {
                s->v7(0xFA);
                s->v1();
            }
            return 1;
        }
        case 'W':
            switch ((s8)q[-1]) {
            case 'O':
                flagWordSet(&lbl_804CB878, 0x1000);
                break;
            case 'X':
                flagWordClear(&lbl_804CB878, 0x1000);
                break;
            }
            return 1;
        case 'O':
            t->x1f3 = messageHexDigitValue(q[-1]);
            return 1;
        case 'V':
            if (q[-1] == 'W') {
                t->x1ec = 8;
                if (lbl_804CB5B8->v16() & 0x400) return 1;
                if (soundVoiceCountPlaying(0)) {
                    *cur -= 3;
                    return 2;
                }
            }
            return 1;
        case 'B':
            switch ((s8)q[-1]) {
            case 'O':
                if (flagWordTest(&lbl_804CB700, 0x10) == 0) flagWordSet(&lbl_804CB878, 0x8000);
            }
            return 1;
        case 'K':
            if (q[-1] == 'H') {
                for (int i = 0; i < 9; i++) {
                    Portrait* q = t->x21c[i];
                    if (q) q->x70 = 0;
                }
                return 1;
            }
            return 4;
        case 'P': {
            void* u = talkCurrentSlotObject(t);
            switch ((s8)(*cur)[-1]) {
            case 'H':
                if (u) {
                    portraitFlagsClear(u, 0x60000);
                    portraitFlagsSet(u, 0x20000);
                } else {
                    t->x1f8 |= 0x20000;
                }
                return 1;
            case 'L':
                if (u) {
                    portraitFlagsClear(u, 0x60000);
                    portraitFlagsSet(u, 0x40000);
                } else {
                    t->x1f8 |= 0x40000;
                }
                return 1;
            }
        }
        default:
            return 4;
        }
    }
    case 3:
        *cur = p + 4;
        if (p[1] == 'D' && (*cur)[-2] == 'F' && (*cur)[-1] == 'C') {
            t->x1e9 = 0;
            flagWordSet(&lbl_804CB878, 8);
            return 1;
        }
        return 4;
    case 4:
        *cur += 1;
        switch ((s8)**cur) {
        case 'R':
            *cur += 1;
            return messageCmdShowPicture(t, cur);
        case 'B':
            *cur += 1;
            messageCmdSetBackgroundByName(t, cur);
            fadeOverlayStartMapped(t->x1f2, t->x204);
            return 1;
        case 'b':
            *cur += 1;
            messageCmdSetBackgroundByName(t, cur);
            return 1;
        case 'V': {
            int k = messageHexDigitValue((*cur)[1]);
            *cur += 2;
            char* s = messageReadToken(cur);
            if (flagWordTest(&lbl_804CB700, 3) == 0) soundVoiceStartInSlot((s8)k, s, 0.0f);
            return 1;
        }
        case 'S':
            *cur += 1;
            if (flagWordTest(&lbl_804CB700, 3) == 0) soundSfxStart(messageReadToken(cur), 0.0f);
            return 1;
        case 'N':
            *cur += 1;
            switch ((s8)**cur) {
            case 'F':
            {
                Portrait* q = t->x21c[messageHexDigitValue((*cur)[1])];
                if (q) rectNodeVisibleOn(q);
                t->x1f8 = 0x300;
                messageCmdSelectWindow(t, cur);
                messageReadToken(cur);
                return 1;
            }
            default:
                return 4;
            }
        case 'F':
            *cur += 1;
            switch ((s8)**cur) {
            case 'T':
                *cur += 1;
                t->x204 = messageParseNumber(cur);
                return 1;
            default:
                return 4;
            }
        case 'W': {
            *cur += 1;
            int n = messageParseNumber(cur);
            t->x1ec = 8;
            n = (f32)n / frameLengthMs();
            messageCmdTimedWait(talkActiveSlotObjectOrDefault(t), t->x0, n);
            return 2;
        }
        case 's': {
            *cur += 1;
            f32 k = frameLengthMs();
            t->x206 = (f32)messageParseNumber(cur) / k;
            return 1;
        }
        case 'r':
            *cur += 1;
            switch ((s8)**cur) {
            case 'b':
                *cur += 1;
                menuObjectSpawn(messageReadToken(cur), 0);
                return 1;
            case 'k':
                *cur += 1;
                rectNodeUnlinkNamed(messageReadToken(cur));
                return 1;
            }
        default:
            return 4;
        }
    case 5: {
        *cur = p + 1;
        char* s = messageReadToken(cur);
        char c = *s;
        if (c == 'F' && s[1] == 'L') {
            talkFaceIdFromPerson(t, cur);
            return 1;
        }
        if (c == 'r' && s[1] == 'c') {
            char* a = messageReadToken(cur);
            int b = messageParseNumber(cur);
            int d = messageParseNumber(cur);
            int e = messageParseNumber(cur);
            int f = messageParseNumber(cur);
            int g = messageParseNumber(cur);
            messageReadToken(cur);
            scriptRectSetCurve(a, b, d, e, f, g);
            return 1;
        }
        if (c == 'F' && s[1] == 'X') {
            char* a = messageReadToken(cur);
            int b = messageParseNumber(cur);
            messageReadToken(cur);
            void* o = scriptEffectPlay(a);
            scriptEffectSpeed(o, b);
            *t->x1e4++ = o;
            return 1;
        }
        return 4;
    }
    case 12: {
#if TARGET_PC
        int old; /* host: C++ forbids the jump to case 7 over an initialisation */
        old = t->x200;
#else
        int old = t->x200;
#endif
        t->x200 = messageHexDigitValue(p[1]);
        t->x202 = messageHexDigitValue((*cur)[2]);
L:
        if (old != t->x200) messageCmdSelectSlot(t, t->x202);
        *cur += 3;
        return 1;
    case 7:
        old = t->x200;
        t->x200 = messageHexDigitValue(p[1]);
        t->x202 = messageHexDigitValue((*cur)[2]);
        if (fn_80291188(t->x1ac, talkSlotRecordAddress(t)) == 0) goto L;
        if (old != t->x200) {
            faceNameClose();
            messageCmdSelectSlot(t, t->x202);
            messageCmdScrollLines(talkActiveSlotObjectOrDefault(t), t->x0);
        }
        *cur += 3;
        fn_802910CC(t->x1ac, talkSlotRecordAddress(t), 0x18);
        return 1;
    }
    case 8:
        messageHexDigitValue(p[1]);
        rectNodeVisibleOff(talkActiveSlotObjectOrDefault(t));
        messageCmdSelectWindow(t, cur);
        return 2;
    case 9:
        messageCmdRemoveSlot(t, cur);
        return 2;
    case 14:
        messageHexDigitValue(p[1]);
        rectNodeVisibleOff(talkActiveSlotObjectOrDefault(t));
        messageCmdSelectWindow(t, cur);
        return 1;
    case 15:
        messageCmdRemoveSlot(t, cur);
        return 1;
    case 11:
        *cur = p + 3;
        return 1;
    case 13: {
        int a;
        int b;
        *cur += 3;
        messageParseWindowSpec(t, *cur - 2, &a, &b);
        void* o = faceSlotFindById((s8)a);
        if (o) t->x19c[t->x200] = talkFindSlotByHandle(t, o);
        return 1;
    }
    case 10:
        t->x1f3 = 1;
        *cur += 1;
        messageLogCloseLine(lbl_80413F10);
        talkWindowCursorLineAdvance(talkActiveSlotObjectOrDefault(t));
        return 1;
    case 16:
        t->x1f3 = 1;
        *cur += 1;
        messageLogCloseLine(lbl_80413F10);
        messageCmdScrollLines(talkActiveSlotObjectOrDefault(t), t->x0);
        return 2;
    case 17:
        *cur = p + 1;
        if (t->x1ec != 0x20) t->x1ec = 8;
        messageCmdKeyWaitFade(talkActiveSlotObjectOrDefault(t), t->x0, t->x206);
        return 2;
    case 18:
        *cur = p + 1;
        return 2;
    default:
        return 3;
    }
}
}
