#include "game/names.h"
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
    gfxStateBegin();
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
                s16 w2;
                s16 px;
                nob = 0;
                FontReset();
                w0 = textWidthEscaped(messageTextResolve("MP_POW"), -1, 0.75f);
                w1 = textWidthEscaped("0", -1, 0.75f);
                {
                int r0 = textWidthEscaped(messageTextResolve("MTERR_REST"), -1, 0.75f);
                int su;
                w12 = w1 * 2;
                su = w12 + (w1 + w0);
                w2 = r0;
                px = 0x60 - ((s16)(su + w2 + 0xC) >> 1);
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

