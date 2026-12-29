#include "game/names.h"
#include "game/rI_801DD7D4/fn_thp.h"
#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#endif
#pragma auto_inline off
extern "C" {
extern u8 lbl_804203A8[], lbl_804203C8[];
extern u8 lbl_804209C0[], lbl_804209E0[], lbl_80420A98[];
extern u8 lbl_80420680[], lbl_804206A0[], lbl_804206C0[];
int fn_8032D5A8(void);
void* fn_802BCD60(void*);
void thpAudioDmaCallback(void);
void DCFlushRange(void*, u32);
void DCInvalidateRange(void*, u32);
void fn_802BCDA4(void*, u32);
void fn_802BCE20(void);
extern int lbl_804CBF50, lbl_804CBF5C, lbl_804CBF64, lbl_804CBF68, lbl_804CBF6C;
extern void* lbl_804CBF60;
extern void (*lbl_804CBF58)(void);
int fn_802F6C90(void*, void*, int, int, int);
#if TARGET_PC
FE10_PROTO void movieStartResultSend(p32arg);
#else
void movieStartResultSend(int);
#endif
u32 fn_8032D644(void*, u32, int);
int movieFrameDueCheck(void);
int moviePopDecodedPictureSet(int);
int fn_8033119C(void);
void movieScreenGxStateSet(void);
void movieRestoreTextureState(void);
struct C4 { u8 r,g,b,a; };
void fn_80235FF4x(void*, void*, void*, int, int, int, C4, int, int, int, int);
void movieFrameQuadDraw(void*, void*, void*, s16, s16, s16, C4, s16, s16, s16, s16);
void gfxSetDepthModeCached(int, int, int);
void gfxSetColourUpdateThunk(int);
void fn_80304EE4(void*, int);
void fn_80303CB4(void);
u32 fn_80331194(void);
void fn_803310B0(void*);
void fn_8033111C(int);
void fn_80330F9C(void);
void fn_80330018(void);
extern u32 lbl_804CB5F0;
extern volatile u32 lbl_804CB5F4;
extern u8 lbl_804CAA90;
extern void* lbl_804CBF30, *lbl_804CBF34, *lbl_804CBF38;
}
#define T lbl_80420420
#if TARGET_PC
struct RB { FE10_P32(void) ptr; int frame; };
#else
struct RB { void* ptr; int frame; };
#endif
#if TARGET_PC
struct AB { FE10_P32(void) a0; FE10_P32(void) a4; u32 a8; };
#else
struct AB { void* a0; void* a4; u32 a8; };
#endif
extern "C" {
#pragma push
#pragma use_lmw_stmw on
#if TARGET_PC   /* the Wii file statics of this unit (shared with the m2c files): views into the Wii objects */
extern u8 lbl_804209E0[];
extern u8 lbl_80420A00[];
extern u8 lbl_80420A98[];
#define sFree lbl_804209C0
#define sRead lbl_804209E0
#define sRead2 lbl_80420A00
#define mFree ((u32*)(lbl_80420A00 + 0x20))
#define mRead ((u32*)(lbl_80420A00 + 0x48))
#define mRead2 ((u32*)(lbl_80420A00 + 0x70))
#define sThread lbl_80420A98
#else
static u8 sFree[0x20];
static u8 sRead[0x20];
static u8 sRead2[0x20];
static u32 mFree[10];
static u32 mRead[10];
static u32 mRead2[10];
static u8 sThread[0x318];
#endif
static inline int* popFree(void) { int* m; fn_8031D34C(sFree, &m, 1); return m; }
#if TARGET_PC
/* Damaged-frame recovery (host only). s1.thp in the RFEE01 Rev 1 dump has ~74 KB of garbage
   (0x5f5c00..0x608000: AES-decrypted blank sectors) over frames 322-325; on the Wii and in
   Dolphin the game reads a garbage frame length there and stops with a DVD error ~10.8 s in.
   Here a damaged frame is replaced by the last good frame (picture held, audio silenced) and
   the reader resyncs on the next intact frame chain, one substitute per lost frame, so the
   frame count and the end of the movie stay as in the file. */
static u8* sGood;          /* copy of the last good frame (header host-endian) */
static u32 sGoodCap;       /* its size: the largest frame (T.a44) differs between movies */
static u32 sGoodN;
static int sSubs;          /* substitute frames still to emit */
static u32 sResOff, sResN; /* where reading resumes after them */
static inline u32 thpBe32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
/* size of the frame whose (big-endian) header is at p, 0 when the header is implausible:
   the frame is the header plus its components, padded to 32 bytes (holds for every frame of
   the 22 movies on the disc) */
static u32 thpSizeAt(const u8* p) {
    u32 nc = T.a6c, mx = (u32)T.a44, hdr = 8 + nc * 4;
    u32 nx = thpBe32(p), pv = thpBe32(p + 4);
    if (nx > mx || nx < hdr || (nx & 31) || pv > mx || pv < hdr || (pv & 31)) return 0;
    u32 sum = hdr;
    for (u32 w = 0; w < nc; w++) { sum += thpBe32(p + 8 + w * 4); if (sum > mx) return 0; }
    return (sum + 31) & ~31u;
}
/* first offset >= from where three linked frames (next/prev sizes agreeing) start */
static bool thpResync(u32 from, u32* outOff, u32* outSize) {
    u32 end = (u32)T.a64 + (u32)T.a58;   /* movieDataOffsets + movieDataSize */
    if (from >= end) return false;
    u32 len = end - from;
    if (len > 0x40000) len = 0x40000;
    u8* buf = (u8*)malloc(len);
    if (!buf || fn_802F6C90(&T, buf, (int)len, (int)from, 2) != (int)len) { free(buf); return false; }
    u32 hdr = 8 + T.a6c * 4;
    bool found = false;
    for (u32 x = 0; !found && x + hdr <= len; x += 32) {
        u32 s = thpSizeAt(buf + x);
        if (!s) continue;
        u32 a = x, sa = s; int links = 0;
        while (links < 3) {
            u32 b = a + sa;
            if (from + b == end) { links = 3; break; }   /* the final frame */
            if (b + hdr > len) break;
            u32 sb = thpSizeAt(buf + b);
            if (!sb || thpBe32(buf + a) != sb || thpBe32(buf + b + 4) != sa) break;
            a = b; sa = sb; links++;
        }
        if (links == 3) { *outOff = from + x; *outSize = s; found = true; }
    }
    free(buf);
    return found;
}
/* the last good frame in fb, audio components silenced (coefficients, history and ADPCM
   data zero decode to 0); fb[0] (next size) is set by the caller */
static void thpSubstitute(u32* fb) {
    memcpy(fb, sGood, sGoodN);
    u32 o = 8 + T.a6c * 4;
    for (u32 w = 0; w < (u32)T.a6c; w++) {
        if (T.a70[w] == 1 && fb[2 + w] > 8) memset((u8*)fb + o + 8, 0, fb[2 + w] - 8);
        o += fb[2 + w];
    }
}
#endif
void movieIoThreadMain(void) {
    int off; int n; int i; i = 0;
#if TARGET_PC
    sSubs = 0; sGoodN = 0;
#endif
    off = T.b8;
    n = T.bc;
    for (;;) {
        int* msg = popFree();
        int r;
#if TARGET_PC   /* msg[0] is a 32-bit buffer address; the frame header (next/prev size, component sizes) is big-endian on disc */
        u32* fb = (u32*)fe10_p32((u32)msg[0]);
        u32 nextOff = 0, nextN = 0;
        bool jump = false;
        if (sSubs > 0) {
            /* a frame lost in a damaged stretch: repeat the last good one, read nothing */
            thpSubstitute(fb);
            r = n;
            if (--sSubs == 0) { nextOff = sResOff; nextN = sResN; jump = true; }
            fb[0] = jump ? sResN : sGoodN;
        } else {
            r = fn_802F6C90(&T, fb, n, off, 2);
            if (r == n) for (u32 w = 0; w < 2 + T.a6c; w++) fb[w] = __builtin_bswap32(fb[w]);
        }
        if (r == n && !jump && sSubs == 0) {
            /* damaged frame: component sizes beyond the frame, an audio channel larger than its
               component, or a next-frame size that cannot be a frame */
            u32 sum = 8 + T.a6c * 4;
            bool bad = false;
            for (u32 w = 0; w < (u32)T.a6c; w++) {
                if (T.a70[w] == 1 && sum + 8 <= (u32)n && __builtin_bswap32(*(u32*)((u8*)fb + sum)) > fb[2 + w]) bad = true;
                sum += fb[2 + w];
            }
            if (sum > (u32)n) bad = true;
            u32 nx = fb[0];
            bool badNext = nx > (u32)T.a44 || nx < 8 + T.a6c * 4;
            if (!bad && !badNext) {
                if (sGoodCap < (u32)T.a44) {
                    free(sGood);
                    sGood = (u8*)malloc((u32)T.a44);
                    sGoodCap = sGood ? (u32)T.a44 : 0;
                }
                if (sGood) { memcpy(sGood, fb, (u32)n); sGoodN = (u32)n; }
            } else if (sGoodN == 0) {
                /* nothing to hold yet: report a read error, the player stops (state 5) */
                T.a8 = -1;
                if (i == 0) movieStartResultSend(0);
                fn_80320548(sThread);
            } else {
                u32 at = off + n, x = 0, sx = 0;
                if (badNext) {
                    if (!thpResync(at, &x, &sx)) {
                        T.a8 = -1;
                        fn_80320548(sThread);
                    }
                    /* lost frames between this one and x, estimated from this frame's size */
                    u32 lost = ((x - at) + (u32)n / 2) / (u32)n;
                    if (getenv("FE10_TRACE_THP"))
                        fprintf(stderr, "fe10: THP: damaged frame %d at %#x, resync at %#x (+%u frames)\n", i, off, x, lost);
                    if (lost) { sSubs = (int)lost; sResOff = x; sResN = sx; nx = sGoodN; }
                    else { nextOff = x; nextN = sx; jump = true; nx = sx; }
                } else if (getenv("FE10_TRACE_THP")) {
                    fprintf(stderr, "fe10: THP: damaged frame %d at %#x, held\n", i, off);
                }
                if (bad) thpSubstitute(fb);
                fb[0] = nx;
            }
        }
#else
        r = fn_802F6C90(&T, (void*)msg[0], n, off, 2);
#endif
        if (r != n) {
            if (r == -1) T.a8 = -1;
            if (i == 0) movieStartResultSend(0);
            fn_80320548(sThread);
        }
        msg[1] = i;
        fn_8031D284(sRead, msg, 1);
#if TARGET_PC
        if (jump) { off = (int)nextOff; n = (int)nextN; }
        else if (sSubs > 0) n = (int)sGoodN;   /* not read; off stays */
        else { off += n; n = *(int*)fb; }
        if ((u32)n > T.a44 || (u32)n < 8 + T.a6c * 4) {
            /* broken frame chain (a damaged dump): report a read error, the player stops (state 5)
               instead of reading a garbage length into the buffers */
            T.a8 = -1;
            fn_80320548(sThread);
        }
#else
        off += n;
        n = *(int*)msg[0];
#endif
        u32 k = (i + T.c0) % T.a50;
        if (k == T.a50 - 1) {
            if (T.a6 & 1) off = T.a64;
            else fn_80320548(sThread);
        }
        i++;
    }
}
#pragma pop
}
