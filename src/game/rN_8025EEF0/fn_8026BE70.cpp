#include "game/names.h"
/* Base-menu loaders, the bonus-exp reader, misc procs. */
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

int effectRecordIsLoaded(const char* s);
void effectRecordPreload(const char* s);
extern char lbl_803921F0[], lbl_803921E4[], lbl_803921D8[], lbl_803921C4[], lbl_803921B0[], lbl_8039219C[], lbl_8039218C[];
extern char lbl_80392160[], lbl_80392154[], lbl_80392148[], lbl_80392134[], lbl_80392120[], lbl_8039210C[], lbl_803920FC[];
extern const char* lbl_80391FA0[][2];
extern char lbl_8039216C[], lbl_803920DC[];

void titleScreenLoadWait(void* p) {
    if (effectRecordIsLoaded(lbl_803921F0) == 0) return;
    if (effectRecordIsLoaded(lbl_803921E4) == 0) return;
    if (effectRecordIsLoaded(lbl_803921D8) == 0) return;
    if (effectRecordIsLoaded(lbl_803921C4) == 0) return;
    if (effectRecordIsLoaded(lbl_803921B0) == 0) return;
    if (effectRecordIsLoaded(lbl_8039219C) == 0) return;
    if (effectRecordIsLoaded(lbl_8039218C) == 0) return;
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    if (fileTableIsReady(lbl_80391FA0[lang][widescreenFlagGet()]) == 0) return;
    if (fileTableIsReady(lbl_8039216C) == 0) return;
    nodeUnblock(p);
}

void titleScreenRequestFiles(void) {
    effectRecordPreload(lbl_80392160);
    effectRecordPreload(lbl_80392154);
    effectRecordPreload(lbl_80392148);
    effectRecordPreload(lbl_80392134);
    effectRecordPreload(lbl_80392120);
    effectRecordPreload(lbl_8039210C);
    effectRecordPreload(lbl_803920FC);
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    filePreloadByName(lbl_80391FA0[lang][widescreenFlagGet()], 0);
    filePreloadByName(lbl_803920DC, 0x2080);
}

int gameControllerWord60(void);
void soundBgmStopByName(const char* s, f32 v);
void soundBgmVolumeRamp(int a, f32 b, f32 c);
extern char lbl_803922D8[];
extern u8 lbl_804CAB08;

void procTitleDtor(u8* p) {
    switch (gameControllerWord60()) {
    case 7:
    case 0x30:
        break;
    default:
        soundBgmStopByName(lbl_803922D8, 250.0f);
        soundBgmVolumeRamp(6, 1.0f, 250.0f);
        break;
    }
    if (*(int*)(p + 0x4C) != 0) {
        tplRelease(p + 0x4C);
    }
    lbl_804CAB08 = 0;
}

int movieProcIsActive(void);
void procTitleMovieUpdate(void* p) {
    if (lbl_804CB5B8->v48() & 0x4400) {
        nodeUnblock(p);
    } else if (movieProcIsActive() == 0) {
        procScriptGotoState(p, 0);
    }
}

void moviePlayWithCaptions(const char* s, int a, int b);
extern char lbl_803920B8[], lbl_803920CC[];
void titleScreenPlayOpeningMovie(void) {
    if (*(u32*)(saveSystemBlockAddress() + 0x20) & 0x20) {
        moviePlayWithCaptions(lbl_803920CC, 0, 1);
    } else {
        moviePlayWithCaptions(lbl_803920B8, 0, 1);
    }
    gameControllerSetWord60(5);
}

extern u8 lbl_80391FD8[];
struct Proc54 { u8 pad[0x4C]; int m4C; int m50; u8 m54; };
void titleScreenSpawn(void* parent) {
    Proc54* p = (Proc54*)spriteCreateActive(lbl_80391FD8, parent);
    p->m4C = 0;
    p->m50 = 0;
    p->m54 = 0;
}

/* Byte stream over a file, with an owned buffer. Stack object. */
#if TARGET_PC
/* host: the MemStream layout (rD fn_80089AA8.cpp): 8-byte pointers, owned +0x18, vtable +0x20 */
struct Reader { u8* buf; u8* cur; int size; int sizeHi; u8 own; void* vt; };
#else
struct Reader { u8* buf; u8* cur; int size; u8 own; void* vt; };
#endif
extern u8 lbl_80380940[];
void streamInitRead(Reader* r, void* a);
u32 streamReadU32Be(Reader* r);

static inline void readerDtor(Reader* r) {
    r->vt = lbl_80380940;
    if (r->own) {
        gameHeapFree(r->buf);
        r->buf = 0;
        r->own = 0;
    }
}

BOOL fe8DataHeaderCheck(void*, void* a) {
    Reader r;
    streamInitRead(&r, a);
    r.cur += 0x40;
    if (streamReadU32Be(&r) != 0x4645384A) {
        readerDtor(&r);
        return 0;
    }
    r.cur += 8;
    if (streamReadU32Be(&r) != 0x4000) {
        readerDtor(&r);
        return 0;
    }
    streamReadU32Be(&r);
    r.cur += 0x1C;
    readerDtor(&r);
    return 1;
}

extern u8* lbl_804CC044;
extern u8* lbl_804CC040;
void* rectNodeFindByName(void* p);
#if TARGET_PC
FE10_PROTO int soundCueIdFromName(p32arg);
#else
int soundCueIdFromName(int a);
#endif
int saveSystemTestUnlockBit(void* a, int b);
#if TARGET_PC
FE10_PROTO int scriptGetRnd(ptr32<const void>);
#else
int scriptGetRnd(void* a);
#endif

#if TARGET_PC
/* host: lbl_804CC044 is the Wii-layout list object (ListSt, fn_8026D470.cpp); +0x18, +0x30 and
   +0x34 are 32-bit slots (lwz) */
#define L44(off) fe10_p32(*(u32*)(lbl_804CC044 + (off)))
#endif
void soundRoomShuffleListBuild(void) {
#if TARGET_PC
    int i;
    int ofs;
    int n;
    u8* save;
    int a;
    save = saveSystemBlockAddress();
    if (*(int*)(lbl_804CC044 + 0x30) != 0) {
        *(int*)(lbl_804CC044 + 0x2C) = 0;
        n = 0;
        i = 0;
        ofs = 0;
        for (; i < *(int*)(lbl_804CC044 + 0x10); ofs += 8, i++) {
            int id = (s16)soundCueIdFromName(*(int*)((u8*)L44(0x18) + ofs));
            if (saveSystemTestUnlockBit(save, id) != 0) {
                ((u8*)L44(0x34))[n] = i;
                n++;
            }
        }
        for (i = 0; i < 1000; i++) {
            a = scriptGetRnd(L44(0x30));
            int b = scriptGetRnd(L44(0x30));
            u8* t = (u8*)L44(0x34);
            u8 tmp = t[a];
            t[a] = t[b];
            ((u8*)L44(0x34))[b] = tmp;
        }
    }
#else
    int i;
    int ofs;
    int n;
    u8* save;
    int a;
    save = saveSystemBlockAddress();
    if (*(int*)(lbl_804CC044 + 0x30) != 0) {
        *(int*)(lbl_804CC044 + 0x2C) = 0;
        n = 0;
        i = 0;
        ofs = 0;
        for (; i < *(int*)(lbl_804CC044 + 0x10); ofs += 8, i++) {
            int id = (s16)soundCueIdFromName(*(int*)(*(u8**)(lbl_804CC044 + 0x18) + ofs));
            if (saveSystemTestUnlockBit(save, id) != 0) {
                (*(u8**)(lbl_804CC044 + 0x34))[n] = i;
                n++;
            }
        }
        for (i = 0; i < 1000; i++) {
            a = scriptGetRnd(*(void**)(lbl_804CC044 + 0x30));
            int b = scriptGetRnd(*(void**)(lbl_804CC044 + 0x30));
            u8* t = *(u8**)(lbl_804CC044 + 0x34);
            u8 tmp = t[a];
            t[a] = t[b];
            (*(u8**)(lbl_804CC044 + 0x34))[b] = tmp;
        }
    }
#endif
}

struct Pad28 { u8 pad[0x28]; };
class DtorObj : public Pad28 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void dtor(int del);
};

#if TARGET_PC
/* host: +0x34/+0x38/+0x3C/+0x44/+0x08 of the list object and +0x30 of lbl_804CC040 are 32-bit
   slots; the object at +0x44 is a Wii-layout MWCC object (vptr at +0x28, dtor at slot 0x14) */
#endif
void procSoundRoomDtor(void) {
#if TARGET_PC
    if (*(u32*)(lbl_804CC044 + 0x34) != 0) {
        gameHeapFree(L44(0x34));
        *(u32*)(lbl_804CC044 + 0x34) = 0;
        *(u32*)(lbl_804CC044 + 0x34) = 0;
    }
    if (*(u32*)(lbl_804CC044 + 0x3C) != 0 && rectNodeFindByName(L44(0x3C)) != 0) {
        nodeDestroy(rectNodeFindByName(L44(0x3C)));
    }
    nodeDestroy(rectNodeFindByName(L44(0x38)));
    u8* o = (u8*)L44(0x44);
    if (o != 0) {
        fe10_vcall_vt<void>(o, *(u32*)(o + 0x28), 0x14, 1);
    }
    tplRelease(lbl_804CC044);
    residentFileReleaseRef(L44(8));
    gameHeapFree(fe10_p32(*(u32*)(lbl_804CC040 + 0x30)));
    *(u32*)(lbl_804CC040 + 0x30) = 0;
#else
    if (*(void**)(lbl_804CC044 + 0x34) != 0) {
        gameHeapFree(*(void**)(lbl_804CC044 + 0x34));
        *(void**)(lbl_804CC044 + 0x34) = 0;
        *(void**)(lbl_804CC044 + 0x34) = 0;
    }
    if (*(void**)(lbl_804CC044 + 0x3C) != 0 && rectNodeFindByName(*(void**)(lbl_804CC044 + 0x3C)) != 0) {
        nodeDestroy(rectNodeFindByName(*(void**)(lbl_804CC044 + 0x3C)));
    }
    nodeDestroy(rectNodeFindByName(*(void**)(lbl_804CC044 + 0x38)));
    DtorObj* o = *(DtorObj**)(lbl_804CC044 + 0x44);
    if (o != 0) {
        o->dtor(1);
    }
    tplRelease(lbl_804CC044);
    residentFileReleaseRef(*(void**)(lbl_804CC044 + 8));
    gameHeapFree(*(void**)(lbl_804CC040 + 0x30));
    *(void**)(lbl_804CC040 + 0x30) = 0;
#endif
}
#if TARGET_PC
#undef L44
#endif


/* Attack-preview unit proc: fades with easeValue */
void battleSceneSpawnActors(void* scene);
#if TARGET_PC
FE10_PROTO void* battleUnitRecordByName(p32arg);
FE10_PROTO p32ret battleWeaponByName(p32arg);
FE10_PROTO int battleWeaponIndexOf(p32arg);
#else
void* battleUnitRecordByName(int a);
int battleWeaponByName(int a);
int battleWeaponIndexOf(int a);
#endif
void battleMapActorSetSceneryKind(void* a, int b);
void battleMapActorSetByte4E(void* a, int b);
#if TARGET_PC
FE10_PROTO void battleMapActorLoadModel(void* a, p32arg, int c);
FE10_PROTO void battleSkyLoadByKey(void* a, p32arg);
#else
void battleMapActorLoadModel(void* a, int b, int c);
void battleSkyLoadByKey(void* a, int b);
#endif
void fxEntityLoad(void* a);
void fxEntityPaletteApplyByIndex(void* a, int b);
void handEffectsRebuild(void* a, int b, int c);
void fxEntityChildModelLoad(void* a, int b);
void fxEntityHideWithWeapons(void* a);
void battleSceneStageSetup(void* a);
void fxSeqSetOwner(void* a, void* b);
#if TARGET_PC
FE10_PROTO void* battleCamFileByName(p32arg);
#else
void* battleCamFileByName(int a);
#endif
void bcamSetMove(void* a, void* b, int c);
void fxSeqActorSetFlag8(void* a, int b);
void talkOpenByName(const char* s, void* b);
#if TARGET_PC
FE10_PROTO void* jobRecordByName(p32arg);
#else
void* jobRecordByName(int a);
#endif

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct IntroScene {
    u8 pad[0x30];
    FE10_P32(void) m30;
    FE10_P32(void) m34;
    u8 pad38[4];
    FE10_P32(void) m3C;
    FE10_P32(u8) m40;
    FE10_P32(u8) m44;
    u8 pad48[4];
    u8 m4C;
    u8 pad4D[9];
    u8 m56;
    u8 pad57[9];
    s16 m60, m62;
    u8 pad64[2];
    s16 m66;
    FE10_P32(void) m68;
    u8 pad6C[8];
    FE10_P32(int) m74;
    u8 pad78[4];
    FE10_P32(void) m7C;
};
#else
struct IntroScene {
    u8 pad[0x30];
    void* m30;
    void* m34;
    u8 pad38[4];
    void* m3C;
    u8* m40;
    u8* m44;
    u8 pad48[4];
    u8 m4C;
    u8 pad4D[9];
    u8 m56;
    u8 pad57[9];
    s16 m60, m62;
    u8 pad64[2];
    s16 m66;
    void* m68;
    u8 pad6C[8];
    int* m74;
    u8 pad78[4];
    void* m7C;
};
#endif

#if TARGET_PC   /* m74: an entry of the intro table (introJapaneseMaterialTextureBind), file data: big-endian words */
#define M74(i) ((int)fe10_ld32((const u8*)(int*)p->m74 + 4 * (i)))
#else
#define M74(i) p->m74[i]
#endif
void introEntryStart(IntroScene* p) {
    int z;
    int v;
    void* u;
    battleSceneSpawnActors(p);
    u = battleUnitRecordByName(M74(1));
    if (u == 0) {
        procScriptGotoState(p, 2);
        return;
    }
    {
        int b = battleWeaponByName(M74(9));
        v = -1;
        if (b != 0) {
            v = battleWeaponIndexOf(b);
        }
    }
    z = 0;
    p->m4C = z;
    battleMapActorSetSceneryKind(p->m30, 3);
    battleMapActorSetByte4E(p->m30, 1);
    battleMapActorLoadModel(p->m30, M74(3), p->m56);
    battleSkyLoadByKey(p->m34, M74(4));
#if TARGET_PC
    *(u32*)(p->m40 + 0x78) = fe10_c32(u);   /* battle model +0x78: 32-bit slot (FE10_P32 m78 in rG) */
#else
    *(void**)(p->m40 + 0x78) = u;
#endif
    *(u32*)(p->m40 + 0x50) |= 0x4000000;
    fxEntityLoad(p->m40);
    fxEntityPaletteApplyByIndex(p->m40, 0);
    p->m40[0x57] = p->m56;
    handEffectsRebuild(p->m40, v, 0);
    fxEntityChildModelLoad(p->m40, -1);
    *(int*)(p->m40 + 0x80) = z;
    fxEntityHideWithWeapons(p->m3C);
    battleSceneStageSetup(p);
    p->m44[0x76] = p->m56;
    p->m44[0x75] = z;
    fxSeqSetOwner(p->m44, p->m40);
    bcamSetMove(p->m44, battleCamFileByName(M74(8)), -1);
    fxSeqActorSetFlag8(p->m44, 1);
#if TARGET_PC
    talkOpenByName(messageTextResolve((const char*)fe10_p32((u32)M74(7))), p->m7C);   /* m74[7]: Wii address of a message id */
#else
    talkOpenByName(messageTextResolve((const char*)M74(7)), p->m7C);
#endif
    lbl_804CB878 |= 0x2000;
    p->m66 = z;
    p->m60 = z;
    p->m62 = M74(10);
    p->m68 = jobRecordByName(M74(2));
}
#undef M74

class VDel { public: virtual void dtor(int del); };

#if TARGET_PC
/* host: p is a Wii-layout proc; +0x30/+0x34/+0x38 and the object slots +0x48.. are 32-bit (lwz),
   the objects are MWCC objects (vptr at +0, dtor at slot 0x08) */
#endif
void procEpilogueDtor(u8* p) {
#if TARGET_PC
    if (p != 0) {
        if (*(u32*)(p + 0x30) != 0) {
            residentFileReleaseRef(fe10_p32(*(u32*)(p + 0x30)));
            *(u32*)(p + 0x30) = 0;
        }
        if (*(u32*)(p + 0x34) != 0) {
            residentFileReleaseRef(fe10_p32(*(u32*)(p + 0x34)));
            *(u32*)(p + 0x34) = 0;
        }
        if (*(u32*)(p + 0x38) != 0) {
            tplRelease(p + 0x38);
        }
        int i;
        int z;
        i = 0;
        z = 0;
        do {
            u8* o;
#define DELW(off) o = (u8*)fe10_p32(*(u32*)(p + off)); if (o != 0) { fe10_vcall_vt<void>(o, *(u32*)o, 0x08, 1); }
            DELW(0x48)
            DELW(0x50)
            DELW(0x58)
            DELW(0x60)
            DELW(0x68)
#undef DELW
            i++;
            *(int*)(p + 0x48) = z;
            *(int*)(p + 0x50) = z;
            *(int*)(p + 0x58) = z;
            *(int*)(p + 0x60) = z;
            *(int*)(p + 0x68) = z;
            p += 4;
        } while (i < 2);
    }
#else
    if (p != 0) {
        if (*(void**)(p + 0x30) != 0) {
            residentFileReleaseRef(*(void**)(p + 0x30));
            *(void**)(p + 0x30) = 0;
        }
        if (*(void**)(p + 0x34) != 0) {
            residentFileReleaseRef(*(void**)(p + 0x34));
            *(void**)(p + 0x34) = 0;
        }
        if (*(void**)(p + 0x38) != 0) {
            tplRelease(p + 0x38);
        }
        int i;
        int z;
        i = 0;
        z = 0;
        do {
            VDel* o;
#define DEL(off) o = *(VDel**)(p + off); if (o != 0) { if (o != 0) o->dtor(1); }
            DEL(0x48)
            DEL(0x50)
            DEL(0x58)
            DEL(0x60)
            DEL(0x68)
            i++;
            *(int*)(p + 0x48) = z;
            *(int*)(p + 0x50) = z;
            *(int*)(p + 0x58) = z;
            *(int*)(p + 0x60) = z;
            *(int*)(p + 0x68) = z;
            p += 4;
        } while (i < 2);
    }
#endif
}

}
