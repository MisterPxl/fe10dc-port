#include "game/names.h"
#include "game/rE_800E5DE4/evproc.h"

void namePlateDrawThunk(void* p) {
    namePlateDraw(p);
}

void namePlatesEnd(FadeProc* q) {
    int i;
    /* walking pointer: the original's induction variable lives in r30 */
    FadeProc* r = q;
    for (i = 0; i < 2; i++) {
        if (r->child[0]) {
            nodeDestroy(r->child[0]);
        }
        r = (FadeProc*)((u8*)r + 4);
    }
    sheetHandleRelease(q->font);
    q->font = NULL;
}

void namePlatesFadeInUpdate(FadeProc* q) {
    s32 a;
    if (++q->timer == 8) {
        q->timer = 8;
        nodeUnblock(q);
    }
    a = lerpFloat(0.0f, 255.0f, 8.0f, q->timer);
    if (q->child[0]) {
        q->child[0]->alpha = a;
    }
    if (q->child[1]) {
        q->child[1]->alpha = a;
    }
}

void namePlatesFadeOutUpdate(FadeProc* q) {
    s32 a;
    if (++q->timer == 0x10) {
        q->timer = 0x10;
        nodeUnblock(q);
    }
    a = lerpFloat(255.0f, 0.0f, 16.0f, q->timer);
    if (q->child[0]) {
        q->child[0]->alpha = a;
    }
    if (q->child[1]) {
        q->child[1]->alpha = a;
    }
}

/* Opens the HP gauge window for one or two units. */
void namePlatesSpawn(Handle* a, Handle* b, void* parent, int mode) {
#if TARGET_PC && defined(__cplusplus)   /* compiled as C++ on the host */
    namePlatesInit((FadeProc*)procCreate(lbl_80384EE8, parent), a, b, mode);
#else
    namePlatesInit(procCreate(lbl_80384EE8, parent), a, b, mode);
#endif
}

void namePlatesFadeOut(void) {
    FadeProc* q = procFindByScript(lbl_80384EE8);
    if (q) {
        procScriptGotoState(q, 0);
    }
}

BOOL namePlatesActive(void) {
    return procFindByScript(lbl_80384EE8) != NULL;
}

void namePlatesShakeForUnit(Handle* h) {
    FadeProc* q = procFindByScript(lbl_80384EE8);
    if (q) {
        FadeChild* c = FadeProc_Find(q, h);
        if (c) {
            c->unk43 = 2;
            c->unk42 = 0xF;
            c->unk41 = 0;
            c->unk44 = 0;
        }
    }
}

void namePlatesShakeNumbersForUnit(Handle* h) {
    FadeProc* q = procFindByScript(lbl_80384EE8);
    if (q) {
        FadeChild* c = FadeProc_Find(q, h);
        if (c) {
            c->unk43 = 2;
            c->unk42 = 0xF;
            c->unk41 = 0;
            c->unk44 = 1;
        }
    }
}

void barEaseEnd(GaugeProc* g) {
    g->h->unk6 = g->value;
    effectActorSetUnitHp(g->h);
}

int onBtVaryNodeFreeForTarget(GaugeProc* g, Handle* key) {
    if (g->h == key) {
        nodeDestroy(g);
    }
    return 0;
}

BOOL onBtVaryNodeExists(void) {
    return procFindByScript(lbl_80384F18) != NULL;
}

void onBtVaryFilesPreload(void) {
    filePreloadByName(lbl_80367458, 0);
}

/* Weapon-type index -> short type code string ("sw", "sp", ...). */
char* weaponAnimCodeOf(u32 type) {
    switch (type) {
    case 1:
        return (char*)lbl_803674B4 + 0x4CB;
    case 2:
        return (char*)lbl_803674B4 + 0x4CE;
    case 3:
        return (char*)lbl_803674B4 + 0x4D1;
    case 4:
        return (char*)lbl_803674B4 + 0x4D4;
    case 5:
        return (char*)lbl_803674B4 + 0x4D7;
    case 6:
        return (char*)lbl_803674B4 + 0x4DA;
    case 7:
        return (char*)lbl_803674B4 + 0x4DD;
    case 8:
        return (char*)lbl_803674B4 + 0x4E0;
    case 0:
        return (char*)lbl_803674B4 + 0x4E3;
    }
    return NULL;
}

/* Looks a name up in the (data-file) name table; returns index or -1. */
int animModeIndexByName(char* name) {
    u16 n;
    NameEntry* e;
    int i;
    u8* rd = lbl_804CB7C0;
    n = bufReadBE16(&rd);
    bufReadBE16(&rd);
    e = (NameEntry*)rd;
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int animModeAlternateOf(int k) {
    switch (k) {
    case 4:
        return 5;
    case 6:
        return 7;
    case 9:
        return 10;
    case 11:
        return 12;
    case 14:
        return 15;
    case 16:
        return 17;
    case 19:
        return 20;
    case 20:
        return 21;
    case 21:
        return 22;
    case 22:
        return 23;
    }
    return -1;
}

NameEntry* animModeRecordAt(int i) {
    u8* rd = lbl_804CB7C0;
    bufReadBE16(&rd);
    bufReadBE16(&rd);
    return (NameEntry*)rd + i;
}

u8* animRecordAt(int i) {
    return lbl_804CB7BC + i * 0x14;
}

void
#if TARGET_PC
*
#endif
residentRecordFindByName(void* p) {
#if TARGET_PC
    return residentSymbolFind(p);
#else
    residentSymbolFind(p);
#endif
}

#if TARGET_PC   /* varargs need the pointer, not the 32-bit slot object */
#define FE10_VA_PNAME(c) ((char*)c->pid->name)
#define FE10_VA_E8(rd, k) ((char*)((Entry8*)rd)[k].name)
#define FE10_VA_UNKC(c) ((char*)c->unkC)
#else
#define FE10_VA_PNAME(c) c->pid->name
#define FE10_VA_E8(rd, k) ((Entry8*)rd)[k].name
#define FE10_VA_UNKC(c) c->unkC
#endif
#if TARGET_PC   /* mod: battle models on the map (port/rvl-extra/battlemodels.cpp) */
void fe10_bm_path(char* path, const void* charData);
#define FE10_BM_PATH(c) fe10_bm_path(lbl_803E8F98, (const void*)(c))
#else
#define FE10_BM_PATH(c)
#endif
/* Builds model/animation file paths into the static buffer lbl_803E8F98. */
char* unitModelFilePathBuild(CharData* c, int k) {
    if (k < 0) {
        fn_80290DDC(lbl_803E8F98, (char*)lbl_803674B4 + 0x51C, (char*)lbl_803674B4 + 0x52A, FE10_VA_PNAME(c));
    } else {
        u8* rd = lbl_804CB7C4;
        bufReadBE16(&rd);
        bufReadBE16(&rd);
        fn_80290DDC(lbl_803E8F98, (char*)lbl_803674B4 + 0x52F, (char*)lbl_803674B4 + 0x52A, FE10_VA_PNAME(c),
                    FE10_VA_E8(rd, k));
    }
    FE10_BM_PATH(c);
    return lbl_803E8F98;
}

char* unitModelBodyPathBuild(CharData* c) {
    fn_80290DDC(lbl_803E8F98, (char*)lbl_803674B4 + 0x53B, (char*)lbl_803674B4 + 0x52A, FE10_VA_PNAME(c));
    FE10_BM_PATH(c);
    return lbl_803E8F98;
}

char* unitModelSkeletonPathBuild(CharData* c) {
    fn_80290DDC(lbl_803E8F98, (char*)lbl_803674B4 + 0x548, (char*)lbl_803674B4 + 0x52A, FE10_VA_PNAME(c));
    FE10_BM_PATH(c);
    return lbl_803E8F98;
}

char* unitModelTexturePathBuild(CharData* c) {
    fn_80290DDC(lbl_803E8F98, (char*)lbl_803674B4 + 0x558, (char*)lbl_803674B4 + 0x52A, FE10_VA_PNAME(c), FE10_VA_UNKC(c));
    FE10_BM_PATH(c);
    return lbl_803E8F98;
}

u8 unitAnimSlotByte(Tbl30* t, int i, int j) {
    return (t->rows + i * 0x30)[j + 0x18];
}

int unitAnimInfoHasFlag1(Flags16* f) {
    return f->flags & 1;
}

void animEventSoundPlayVec(void* a, Vec* v) {
    animEventSoundPlay(a, v->x, v->y, v->z);
}

EvCmd* animEventCueEffectSpawn(FxSpec* s, void* parent) {
    FxSlot* e;
    int i;
    char* name;
    EvCmd* c;
    if (!s) {
        return NULL;
    }
    e = s->slot;
    for (i = 0; i < 4; i++, e++) {
#if TARGET_PC && defined(__cplusplus)   /* FE10_PROTO: the name as a Wii address */
        name = (char*)fe10_p32(effectNameById(e->id));
#else
        name = effectNameById(e->id);
#endif
        if (name) {
            c = effectNodeCreateByName(name, parent);
            if (c) {
                effectSetSlot(c, 0, e->arg);
            }
            return c;
        }
    }
    return NULL;
}

