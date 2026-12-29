#include "game/names.h"
/* Sound-player glue, sitting right after the game's
 * sound code. The classes use NW4R's snd headers (LinkList.h, SoundArchivePlayer.h
 * assert strings) but are compiled with the game's compiler. */
#include "game/rN_8025EEF0/types.h"

extern "C" {

void fn_802BC2C4(void* p, int del);
void fn_80079210(void* p);
void fn_802AF300(void* p, int del);
int fn_802AA470(void* p, int v);
int fn_802AA410(void* p, s16* out);
void fn_8029C20C(const char* file, int line, const char* msg, ...);
int fn_802AD3B0(void* p, int a);
int fn_802B00B0(void* p, int a, int b, int c, int d);
void* fn_8031447C(void* p);
void fn_8031F324(void* q);

extern u8 lbl_80391888[];
extern u8 lbl_80393CD8[];
extern char lbl_803918F4[];
extern char lbl_803918C4[];
extern const f64 lbl_804D0050;

struct Vt { virtual void v8(); virtual void vC(); virtual void v10(); };

void* fn_8025EEF0(u8* self, int del) {
    if (self != 0) {
        void* m = self + 0xC;
        if (m != 0) {
            fn_802BC2C4(m, 0);
        }
        if (del > 0) {
            fn_80079210(self);
        }
    }
    return self;
}

void* soundNodeFreeDtor(void* self, int del) {
    if (self != 0) {
        if (del > 0) {
            fn_80079210(self);
        }
    }
    return self;
}

struct Cls1 { void* vt; Vt* obj; };
void* lockGuardDtor(Cls1* self, int del) {
    if (self != 0) {
        self->vt = lbl_80391888;
        self->obj->v10();
        if (del > 0) {
            fn_80079210(self);
        }
    }
    return self;
}

void soundObjClearCueRecord(u8* p) { *(int*)(p + 0xC) = 0; }

u64 soundObjGetStartTime(u8* p) { return *(u64*)(p + 0x50); }

void soundArchivePlayerSetLevel0(u8* p, f32 v) { *(f32*)(p + 0xE0) = v; }
void soundArchivePlayerSetLevel1(u8* p, f32 v) { *(f32*)(p + 0xE4) = v; }
void soundArchivePlayerSetLevel2(u8* p, f32 v) { *(f32*)(p + 0xE8) = v; }
int soundObjSlotReturnZeroA(void) { return 0; }
int soundObjSlotReturnZeroB(void) { return 0; }
int soundObjSlotReturnZeroC(void) { return 0; }
int soundObjSlotReturnZeroD(void) { return 0; }
int soundObjGetPauseCount(u8* p) { return *(s8*)(p + 0x49); }
int soundObjGetStartDelay(u8* p) { return *(int*)(p + 0x58); }
f32 soundObjGetVolumeAdjust(u8* p) { return *(f32*)(p + 0x44); }
f32 soundObjGetPitchScaleAdjust(u8* p) { return *(f32*)(p + 0x40); }
f32 soundObjGetSendAuxAdjust(u8* p) { return *(f32*)(p + 0x3C); }
f32 soundObjGetSendMainAdjust(u8* p) { return *(f32*)(p + 0x38); }
f32 soundObjGetFloat34(u8* p) { return *(f32*)(p + 0x34); }
f32 soundObjGetFilterAdjust(u8* p) { return *(f32*)(p + 0x30); }
f32 soundObjGetSurroundPanAdjust(u8* p) { return *(f32*)(p + 0x2C); }
f32 soundObjGetPanAdjust(u8* p) { return *(f32*)(p + 0x28); }
f32 soundObjGetPitchAdjust(u8* p) { return *(f32*)(p + 0x24); }
f32 soundObjGetFadeLevel(u8* p) { return *(f32*)(p + 0x18); }

void soundObjSetVolumeAdjust(u8* p, f32 v) { *(f32*)(p + 0x44) = v; }
void soundObjSetPitchScaleAdjust(u8* p, f32 v) { *(f32*)(p + 0x40) = v; }
void soundObjSetSendAuxAdjust(u8* p, f32 v) { *(f32*)(p + 0x3C) = v; }
void soundObjSetSendMainAdjust(u8* p, f32 v) { *(f32*)(p + 0x38) = v; }
void soundObjSetFloat34(u8* p, f32 v) { *(f32*)(p + 0x34) = v; }
void soundObjSetFilterAdjust(u8* p, f32 v) { *(f32*)(p + 0x30) = v; }
void soundObjSetSurroundPanAdjust(u8* p, f32 v) { *(f32*)(p + 0x2C) = v; }
void soundObjSetPanAdjust(u8* p, f32 v) { *(f32*)(p + 0x28) = v; }
void soundObjSetPitchAdjust(u8* p, f32 v) { *(f32*)(p + 0x24) = v; }
f32 soundArchivePlayerGetLevel0(u8* p) { return *(f32*)(p + 0xE0); }
f32 soundArchivePlayerGetLevel1(u8* p) { return *(f32*)(p + 0xE4); }
f32 soundArchivePlayerGetLevel2(u8* p) { return *(f32*)(p + 0xE8); }

void* soundObjActorAddressNone(void) { char buf[0x18]; return buf; }

#pragma push
#pragma auto_inline off
void* soundArchivePlayerDeletingDtor(void* self, int del) {
    if (self != 0) {
        fn_802AF300(self, 0);
        if (del > 0) {
            fn_80079210(self);
        }
    }
    return self;
}

#pragma pop
int soundSeqWriteGlobalVarThunk(void* p, s16 v) { return fn_802AA470(p, v); }
int soundSeqReadGlobalVarThunk(void* p, s16* out) { return fn_802AA410(p, out); }


/* inlined NW4R_ASSERT(mSoundArchive) from SoundArchivePlayer.h */
#define ASSERT_ARCHIVE(p, line) do { if ((p) == 0) fn_8029C20C(lbl_803918F4, line, lbl_803918C4); } while (0)

#if TARGET_PC
struct SndHolder { u8 pad[0x10]; FE10_P32(void) archive; };
#else
struct SndHolder { u8 pad[0x10]; void* archive; };
#endif

#pragma push
#pragma auto_inline off
int soundArchivePlayerNotifyData(SndHolder* self, int a) {
    ASSERT_ARCHIVE(self->archive, 0xB4);
    return fn_802AD3B0(self->archive, a);
}

#pragma pop
class VDtor {
public:
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
};
struct VtPtr { u8* vt; };

void* fn_8025F2A0(VDtor* self, int del) {
    if (self != 0) {
        ((VtPtr*)self)->vt = lbl_80393CD8;
        self->v10();
        self->v20();
        if (del > 0) {
            fn_80079210(self);
        }
    }
    return self;
}

extern u8 lbl_80393CB0[];
void* fn_8025F31C(VDtor* self, int del) {
    if (self != 0) {
        ((VtPtr*)self)->vt = lbl_80393CB0;
        self->v10();
        self->v20();
        if (del > 0) {
            fn_80079210(self);
        }
    }
    return self;
}

struct Fx5 { int a; int b; f32 x; f32 y; f32 z; };
void soundFxParamsInit(Fx5* p) {
    p->a = 0;
    p->b = 0;
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.0f;
}

int soundArchivePlayerNotifyDataThunk(u8* p, int a) { return soundArchivePlayerNotifyData((SndHolder*)(p - 0xC), a); }
int soundArchivePlayerInitThunk(u8* p, int a, int b, int c, int d) { return fn_802B00B0(p - 0xC, a, b, c, d); }
void* soundArchivePlayerDtorThunk(u8* p, int del) { return soundArchivePlayerDeletingDtor(p - 0xC, del); }

}
