#include "game/names.h"
/* symcheck: r21 review, real but harmless. terrainInfoPanelDraw: (b) 4 blocks: string pool is lbl_8036D57C (243 bytes
   equal); block 74: integer add association of a text x position (`--assoc` clean). See docs/SCHED_REVIEW.md. */
/* r20: `sched` (check_regs.py). Copy of wip/fn_801AC084_r19.cpp. Moved instruction (read with tools/equiv/dd.py -u):
   one `extsh` of the third text width (result of textWidthEscaped) sits before `slwi`/`add` of w1*2 and w1+w0 in ours
   and after them in the original, which reuses r25 for it. The sum of the four widths is also associated differently:
   ours (w3 + w0) + (w1*2 + w1), original (w1*2 + (w1 + w0)) + w3. Same value (integer adds); this is the one block
   the symbolic block check (r20_symcheck.py) reports, every other block compares equal. */
/* r19 wip, self-contained (parent fn_801ACD98.cpp helpers + fragment). terrainInfoPanelDraw is `other` by one scheduling
   line: the original keeps the "0" width in r25, computes w1*2 and w1+w0, and only then sign-extends the third width
   into r25 again; ours colours the third width differently and the extsh comes first. Fixed this round: the tile
   kind switch runs before gfxStateBegin() (value held in a saved register). Decl orders and w1 reuse tried. */
#include "game/rF_8017F400/drawinl.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "--";
    p[1] = "%d";
    p[2] = "??";
    p[3] = "????";
    p[4] = "%s %d";
    p[5] = "MTERR_VIT";
    p[6] = "MP_POW";
    p[7] = "0";
    p[8] = "MTERR_REST";
    p[9] = "%2d";
    p[10] = "IID_LONGARCH";
    p[11] = "IID_IRONARCH";
    p[12] = "IID_KILLERARCH";
    p[13] = "IID_ONAGER";
    p[14] = "MT_\x83""A\x81""[\x83""`\x82""\xEB""";
    p[15] = "MT_\x83""A\x81""[\x83""`\x82""\xA0""";
    p[16] = "MT_\x83""A\x81""[\x83""`\x82""\xAB""";
    p[17] = "MT_\x93""\x8A""\x90""\xCE""\x8A""\xED""";
    p[18] = "\x83""V\x83""\x85""\x81""[\x83""^\x81""[\x96""\xA2""\x94""z\x92""u!";
    p[19] = "#O%s";
    p[20] = "#O%4d";
    p[21] = "";
    p[22] = "MW_\x8E""c\x82""\xE8""";
    p[23] = "window/terrain/terrain";
    p[24] = ".cms";
    p[25] = "GetDieEnemyNumToComplete";
}

typedef struct TerB { s8 a, b, c; u8 pad3; u8 pad4[3]; u8 fl; } TerB;
#if TARGET_PC
typedef struct TerP { u8 pad[8]; FE10_BP32(TerB) b; } TerP;   /* terrain record (lbl_804CB7B0): big-endian file data */
#else
typedef struct TerP { u8 pad[8]; TerB* b; } TerP;
#endif
static inline void Ico(void* tex, int tile, int x, int y, f32 ofs, f32 sc) {
    tplEntryQuadDraw(tex, tile, *(GXColor2*)textColourGet(1), 0x11, 0, (f32)x + ofs, y + 2, (f32)x + ofs + 16.0f * sc, y + 0x12, 0.0f, 0.0f, 16.0f, 16.0f);
}
void terrainInfoStatsRowDraw(void* tex, TerP* p, int x, int y);


#if TARGET_PC
typedef struct LFlags { u32 d : 2; u32 c : 24; u32 b : 1; u32 a : 5; } LFlags;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct LFlags { u32 a : 5; u32 b : 1; u32 c : 24; u32 d : 2; } LFlags;
#endif
#if TARGET_PC
typedef struct PrepD { u8 pad[0x30]; f32 x, y; FE10_P32(void) tex; u8 x3C; u8 a; u8 pad3E[4]; u16 v; } PrepD;
#else
typedef struct PrepD { u8 pad[0x30]; f32 x, y; void* tex; u8 x3C; u8 a; u8 pad3E[4]; u16 v; } PrepD;
#endif
extern u8 lbl_803CAB38[];
extern LFlags* gameDataSettingsPtr(void*);
extern const char* chapterWinTermText(void*, int);
extern void statusOverlayDrawLabel(void*, int, const char*, int, f32, f32);
extern void statusOverlayDrawIcon(void*, int, int, f32, f32);
extern void statusOverlayDrawNumber(void*, int, int, f32, f32);
extern void statusOverlayDrawScoreRows(void);
extern void messageArgSetInt(int, int);
extern void gfxSelectScreenMatrix(void);
extern void gfxResetState(void);
static inline void Cap(const char* s, int a, f32 x, f32 y) {
    gfxStateBegin();
    transformSetTranslateScale(x, y - 7.0f, 104.0f, 1.0f);
    gfxSetAlphaScale((u8)a);
    gfxStateEnd();
    gfxSelectScreenMatrix();
    textDrawFormattedSized(1.0f, 0.0f, 0xC, 0xC, 1, 0, 1, s);
    gfxResetState();
}
extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
typedef struct TUnit { u8 pad[4]; u8 x4; u8 x5; } TUnit;
typedef struct Terr { u8 pad[0xE]; u16 xE; } Terr;
extern void* terrainRecordById(u8);
extern Terr* itemRecordByName(const char*);
extern int mapCellTerrainId(void*, int, int);
extern int terrainTypeGroupBase(int);
extern const char* terrainRecordNameText(void*);
extern TUnit* mapObjFindAt(void*, int, int, int);
extern TUnit* mapObjFindNear(void*, int, int, int);
extern void* sharedItemSlotInit(TUnit*);
extern u32 itemSlotMight(void*);
extern int kind5NodeCodeLookup(int, int);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
#if TARGET_PC
typedef struct TileD { u8 pad[0x44]; u16 id[4]; FE10_P32(const char) nm[4]; } TileD;
#else
typedef struct TileD { u8 pad[0x44]; u16 id[4]; const char* nm[4]; } TileD;
#endif
static inline int TerAt(int cx, int cy) {
    int r = (u8)mapCellTerrainId(lbl_803EC898, cx, cy);
    if (lbl_803EC898[cx + cy * 0x40 + 0x200D] == 0) r = -1;
    return r;
}
extern void terrainInfoPanelDraw(TileD* d, void* tex, int a, f32 x, f32 y);

extern u32 lbl_803CB860[];
extern void textDrawFormattedSimple(s16, s16, int, const char*, ...);
void statusOverlayDrawScoreRows(void);

void statusOverlayDraw(PrepD* d);

}

/* ---- from rF_8017F400/wip/fn_801ACD98.cpp ---- */
extern "C" {
/* terrainInfoPanelDraw: 55 words, register colouring only (the tile switch and terrain lookup probably are inlines). Declarations as in ../fn_801ACD98.cpp. */

void terrainInfoPanelDraw(TileD* d, void* tex, int a, f32 x, f32 y) {
/*P*/
    int cx;
    int cy;
    int t;
    void* ter;
    int nob;
    const char* s;
/*E*/
    char buf[0x100];
    s = 0;
    gfxStateBegin();
    transformSetTranslateScale(x, y, 105.0f, 1.0f);
    gfxSetAlphaScale((u8)a);
    gfxStateEnd();
    { int tt;     switch (lbl_803CAB38[0x92]) {
    case 1: tt = 2; break;
    case 3: tt = 3; break;
    case 2: tt = 4; break;
    case 4: tt = 5; break;
    case 7: tt = 6; break;
    case 8: tt = 7; break;
    case 6: tt = 8; break;
    case 5: tt = 9; break;
    }
 gfxStateBegin();
 gfxStateLoadSheetTexture(tex, tt, 0x11); }
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 48.0f, 40.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    SetScale(-1.0f);
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, 0, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 184.0f, 72.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    SetScale(-1.0f);
    cx = (s8)(int)*(f32*)(lbl_803CAB38 + 0x934);
    cy = (s8)(int)*(f32*)(lbl_803CAB38 + 0x938);
    t = TerAt(cx, cy);
    if (t < 0) {
        s = "????";
        terrainInfoStatsRowDraw(tex, 0, 0x30, 0x23);
    } else {
        ter = terrainRecordById(t);
        nob = 1;
        switch (terrainTypeGroupBase(t)) {
        case 0x71:
        case 0xB1:
        case 0xB6:
            {
            TUnit* q;
            s = terrainRecordNameText(ter);
            q = mapObjFindAt(lbl_803CB770, cx, cy, 4);
            if (q != 0 && q->x4 != 0) {
                nob = 0;
                FontReset();
                fn_80290DDC(buf, "%s %d", messageTextResolve("MTERR_VIT"), q->x4);
                textDrawFormattedSized(0.75f, 0.0f, 0x60 - textWidthEscaped(buf, -1, 0.75f) / 2, 0x23, 6, 0, 0, buf);
            }
            }
            break;
        case 0x99:
        case 0x9A:
            {
            TUnit* w;
            w = mapObjFindNear(lbl_803CB770, cx, cy, 7);
            if (w != 0) {
                s16 w0;
                s16 w1;
                int w12;
                s16 px;
                s16 w2;
                int su;
                nob = 0;
                FontReset();
                w0 = textWidthEscaped(messageTextResolve("MP_POW"), -1, 0.75f);
                w1 = textWidthEscaped("0", -1, 0.75f);
                {
                int r0 = textWidthEscaped(messageTextResolve("MTERR_REST"), -1, 0.75f);
                w12 = w1 * 2;
                su = w1 + w0;
                w2 = r0;
                px = 0x60 - ((s16)(w12 + su + w2 + 0xC) >> 1);
                }
                textDrawFormattedSized(0.75f, 0.0f, px, 0x23, 6, 0, 0, messageTextResolve("MP_POW"));
                px = px + w0 + 2;
                fn_80290DDC(buf, "%2d", (u8)itemSlotMight(sharedItemSlotInit(w)));
                textDrawFormattedSized(0.75f, 0.0f, px, 0x23, 6, 0, 0, buf);
                px = px + w12 + 8;
                textDrawFormattedSized(0.75f, 0.0f, px, 0x23, 6, 0, 0, messageTextResolve("MTERR_REST"));
                px = px + w2 + 2;
                fn_80290DDC(buf, "%d", w->x5);
                textDrawFormattedSized(0.75f, 0.0f, px, 0x23, 6, 0, 0, buf);
                if (d->id[0] == 0) {
                    d->id[0] = itemRecordByName("IID_LONGARCH")->xE;
                    d->id[1] = itemRecordByName("IID_IRONARCH")->xE;
                    d->id[2] = itemRecordByName("IID_KILLERARCH")->xE;
                    d->id[3] = itemRecordByName("IID_ONAGER")->xE;
                    d->nm[0] = messageTextResolve("MT_\x83""A\x81""[\x83""`\x82""\xEB""");
                    d->nm[1] = messageTextResolve("MT_\x83""A\x81""[\x83""`\x82""\xA0""");
                    d->nm[2] = messageTextResolve("MT_\x83""A\x81""[\x83""`\x82""\xAB""");
                    d->nm[3] = messageTextResolve("MT_\x93""\x8A""\x90""\xCE""\x8A""\xED""");
                }
                {
                int i;
                for (i = 0; i < 4; i++) {
                    { u16 idv = d->id[i]; if (idv == w->x4) {
                        s = d->nm[i];
                        break;
                    } }
                }
                }
            } else {
                s = "\x83""V\x83""\x85""\x81""[\x83""^\x81""[\x96""\xA2""\x94""z\x92""u!";
            }
            }
            break;
        default:
            switch (kind5NodeCodeLookup(cx, cy)) {
            case 9:
                s = terrainRecordNameText(terrainRecordById(0x6B));
                break;
            case 0xD:
                s = terrainRecordNameText(terrainRecordById(0x6C));
                break;
            case 0xE:
                s = terrainRecordNameText(terrainRecordById(0x6E));
                break;
            case 0x2A:
                s = terrainRecordNameText(terrainRecordById(0x6D));
                break;
            default:
                s = terrainRecordNameText(ter);
                break;
            }
            {
            TUnit* q2 = mapObjFindAt(lbl_803CB770, cx, cy, 0x10);
            if (q2 != 0) s = terrainRecordNameText(terrainRecordById(q2->x4));
            }
            break;
        }
        if (nob != 0) terrainInfoStatsRowDraw(tex, (TerP*)ter, 0x30, 0x23);
    }
    if (s != 0) {
        FontReset();
        textDrawFormattedSized(0.8f, 0.0f, 0x60 - textWidthEscaped(s, -1, 0.8f) / 2, 0xE, 1, 0, 0, s);
    }
    SetScale(1.0f);
    gfxResetState();
}
}
