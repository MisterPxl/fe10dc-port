#include "game/names.h"
/* WIP (round 19): class `other`, 155 of 160 instructions, complete and believed correct (follows the SDK
   sample). Left: (1) the original materialises WaitUntilPrepare()'s result (`beq; li r0,1; b; li r0,0;
   cmpwi r0,0`) where ours tests msg directly; inline/static/auto-inline/C/deferred forms all fold.
   (2) load order of movieDataOffsets vs WorkBuffer[0] in the initOffset sum.
   Needs --symbol-map moviePlayerStartTransfer.symbols.json for the pooled statics. */
/* moviePlayerStartTransfer: THPPlayerPrepare(frameNum, playFlag, audioTrack) of the DolphinSDK THPPlayer sample:
   picks the start frame, creates and starts the decode/read threads, waits for the first frame and
   installs the post-retrace callback. */
#include "game/rI_801DD7D4/fn_thp.h"
#pragma auto_inline off
extern "C" {
int fn_802F6C90(void*, void*, int, int, int);   /* DVDReadPrio */
void movieVideoThreadStart(int, void*);                    /* CreateVideoDecodeThread */
void movieAudioDecodeThreadStart(int, void*);                    /* CreateAudioDecodeThread */
void movieIoThreadStart(int);                           /* CreateReadThread */
void moviePlayerBuffersInit(void);                          /* InitAllMessageQueue */
void movieVideoThreadResume(void);                          /* VideoDecodeThreadStart */
void movieAudioDecodeThreadResume(void);                          /* AudioDecodeThreadStart */
void movieIoThreadResume(void);                          /* ReadThreadStart */
void moviePlayerRetraceCallback(u32);                           /* PlayControl */
void* fn_8032F774(void*);                        /* VISetPostRetraceCallback */
extern void* lbl_804CBF58;                       /* OldVIPostCallback */
struct PlayerPad { THPPlayer p; u8 pad[0x200 - sizeof(THPPlayer)]; };
#if TARGET_PC   /* the pooled Wii statics (lbl_80420420 / lbl_80420620 / lbl_80420660), shared with the other player files */
extern u8 lbl_80420620[], lbl_80420660[];   /* lbl_80420420: fn_thp.h */
#define sT (*(PlayerPad*)&lbl_80420420)
#define sWork ((s32*)lbl_80420620)
#define sQ lbl_80420660
#else
static PlayerPad sT;                             /* ActivePlayer */
static s32 sWork[0x10];                          /* WorkBuffer */
static u8 sQ[0x20];                              /* PrepareReadyQueue */
#endif
#define P sT.p
#define PI(off) (*(s32*)((u8*)&sT + (off)))
#define PU(off) (*(u32*)((u8*)&sT + (off)))
static inline BOOL WaitUntilPrepare(void) {
    void* msg;
    fn_8031D34C(sQ, &msg, 1);
    if (msg) return TRUE; else return FALSE;
}
#pragma use_lmw_stmw on
BOOL moviePlayerStartTransfer(s32 frameNum, s32 playFlag, s32 audioTrack) {
    s32 offset;
    u8* threadData;
    if (P.a0 && P.a4 == 0) {
        if (frameNum > 0) {
            if (PI(0x60) == 0) return FALSE;
            if (P.a50 > frameNum) {
                offset = PI(0x60) + (frameNum - 1) * 4;
                if (fn_802F6C90(&sT, sWork, 0x20, offset, 2) < 0) return FALSE;
#if TARGET_PC   /* frame offset table: big-endian on disc */
                sWork[0] = __builtin_bswap32(sWork[0]);
                sWork[1] = __builtin_bswap32(sWork[1]);
#endif
                P.b8 = P.a64 + sWork[0];
                P.c0 = frameNum;
                P.bc = sWork[1] - sWork[0];
            } else {
                return FALSE;
            }
        } else {
            P.b8 = P.a64;
            P.bc = PI(0x54);
            P.c0 = frameNum;
        }
        if (P.a7) {
            if (audioTrack < 0 || audioTrack >= PU(0x98)) return FALSE;
            P.ec = audioTrack;
        }
        P.a6 = playFlag & 1;
        P.d8 = 0;
        if (P.b0) {
#if TARGET_PC   /* movieData is a 32-bit address; swap every frame header (big-endian on disc) once */
            {
                u8* md = (u8*)fe10_p32((u32)P.b4);
                u32 fo = 0, fs = PU(0x54), fi;
                if (fn_802F6C90(&sT, md, P.a58, P.a64, 2) < 0) return FALSE;
                for (fi = 0; fi < P.a50 && fo + 8 + P.a6c * 4 <= (u32)P.a58; fi++) {
                    u32* w = (u32*)(md + fo);
                    for (u32 k = 0; k < 2 + P.a6c; k++) w[k] = __builtin_bswap32(w[k]);
                    fo += fs;
                    fs = w[0];
                }
                threadData = md + P.b8 - P.a64;
            }
#else
            if (fn_802F6C90(&sT, (void*)P.b4, P.a58, P.a64, 2) < 0) return FALSE;
            threadData = (u8*)P.b4 + P.b8 - P.a64;
#endif
            movieVideoThreadStart(0x14, threadData);
            if (P.a7) movieAudioDecodeThreadStart(0xc, threadData);
        } else {
            movieVideoThreadStart(0x14, 0);
            if (P.a7) movieAudioDecodeThreadStart(0xc, 0);
            movieIoThreadStart(8);
        }
        P.f0 = -1;
        P.f4 = 0;
        moviePlayerBuffersInit();
        movieVideoThreadResume();
        if (P.a7) movieAudioDecodeThreadResume();
        if (!P.b0) movieIoThreadResume();
        if (!WaitUntilPrepare()) return FALSE;
        P.a4 = 1;
        P.a5 = 0;
        P.fc = 0;
        P.buf = 0;
        lbl_804CBF58 = fn_8032F774(moviePlayerRetraceCallback);
        return TRUE;
    }
    return FALSE;
}
}
