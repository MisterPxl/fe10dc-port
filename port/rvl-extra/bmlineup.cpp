/* Battle-model review lineup (debug test scene, bot command `lineup`).

   Takes one map unit and shows it, one after another, as every version listed in a lineup
   file: person, class and equipped item are swapped in the unit record, the map model is
   rebuilt by the game's own loader (rE unitModelStart), and the unit is posed (standing = first
   frame of `wait`, walking = fixed frames of `move`, playback speed 0) and turned to eight
   directions. Each pose is captured through the normal readback (gx_aurora.cpp shots()),
   optionally cropped, as <FE10_SHOT_DIR>/<id>_<pose>_<dir>.ppm. Every other unit is hidden.
   With FE10_BATTLE_MODELS=0 the same run gives the original map models for comparison.

   Lineup file (FE10_LINEUP or the bot argument), one version per line:
       <id> <PID> <JID> <IID or ->
   Settings (env):
       FE10_LINEUP_CROP=x,y,w,h    crop of the captured frame (default: whole frame)
       FE10_LINEUP_ANGLE0=deg      facing of the first column ("front"; default 0)
       FE10_LINEUP_STEP=deg        turn between columns (default 45)
       FE10_LINEUP_WALK=a,b,c      walk phases as fractions of the move clip (default 0,0.33,0.67)
       FE10_LINEUP_ONLY=id,id      only these versions
       FE10_LINEUP_TILE=x,y        put the unit on that tile first
   Tool: tools/port/bmreview/ (lineup list, contact sheets). docs/port/BATTLE_MODELS.md. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <set>

#include "fe10/endian.h"
#include "fe10/names.h"

extern "C" {
extern int lbl_804CB790, lbl_804CB798, lbl_804CB7A0;
extern uint8_t* lbl_804CB7C0;   /* map motion name table (rE animModeIndexByName) */
void* personRecordById(int id);   /* person */
void* jobRecordById(int id);   /* class */
void* itemRecordById(int id);   /* item */
void unitModelStop(void* m, int reinit);   /* release the map model */
void unitModelStart(void* m, uint32_t fl);   /* build the map model */
void* unitAnimRecordForUnit(void* m);              /* FE10AnimData record of the unit */
int unitWeaponAnimSlot(void* m);                /* motion set (weapon type) */
void* unitAnimFilePathResolve(void* data, int w, int k);   /* motion file of a slot */
int animModeIndexByName(const char* name);       /* motion slot by name */
void gActorBlendDelete(void* actor);
void gActorClipSwap(void* actor, void* motion);
void gActorSetAlpha(void* actor, uint8_t alpha);   /* GActor_SetAlpha: alpha != 0xFF also sets flag 0x100 (translucent pass) */
void gAnimSetTime(void* actor, float frame);
void* gActorOwnerClip(void* actor);          /* current motion resource */
void unitAnimModeSetAndRefresh(void* m, uint8_t k);
}

namespace {

struct Ver {
    std::string id, pid, jid, iid;
};

std::vector<Ver> gVers;
bool gLoaded;
size_t gV;          /* version */
int gPose;          /* 0 stand, 1..3 walk phases */
int gDir;           /* 0..7 */
int gState;         /* 0 load, 1 settle, 2 pose, 3 wait for the shot, 4 done */
int gTicks;
std::string gShotName;   /* requested capture */
bool gShotTaken, gShotWritten;
int gCrop[4];
int gTile[2] = {-1, -1};
unsigned gClear = 0x140;
float gAngle0, gStep = 45.0f;
float gWalk[3] = {0.0f, 0.33f, 0.67f};
uint8_t* gUnit;

uint8_t* P(uint32_t v) { return (uint8_t*)fe10_p32(v); }
const char* S(const void* rec) { return rec ? (const char*)fe10_p32(*(const uint32_t*)rec) : ""; }

void* findTab(void* (*get)(int), int n, const std::string& name) {
    for (int i = 1; i <= n; i++) {
        void* r = get(i);
        if (r && name == S(r)) return r;
    }
    return nullptr;
}

void loadList(const char* path) {
    gLoaded = true;
    FILE* f = fopen(path, "r");
    if (!f) { fprintf(stderr, "fe10-lineup: cannot open %s\n", path); return; }
    std::set<std::string> only;
    if (const char* o = getenv("FE10_LINEUP_ONLY")) {
        std::string s = o;
        size_t p = 0;
        while (p <= s.size()) { size_t q = s.find(',', p); if (q == std::string::npos) q = s.size(); if (q > p) only.insert(s.substr(p, q - p)); p = q + 1; }
    }
    char line[512];
    while (fgets(line, sizeof line, f)) {
        char a[64], b[96], c[96], d[96];
        if (line[0] == '#' || sscanf(line, "%63s %95s %95s %95s", a, b, c, d) != 4) continue;
        if (!only.empty() && !only.count(a)) continue;
        gVers.push_back({a, b, c, d});
    }
    fclose(f);
    if (const char* e = getenv("FE10_LINEUP_CROP")) sscanf(e, "%d,%d,%d,%d", &gCrop[0], &gCrop[1], &gCrop[2], &gCrop[3]);
    if (const char* e = getenv("FE10_LINEUP_CLEAR")) gClear = (unsigned)strtoul(e, nullptr, 0);
    if (const char* e = getenv("FE10_LINEUP_TILE")) sscanf(e, "%d,%d", &gTile[0], &gTile[1]);
    if (const char* e = getenv("FE10_LINEUP_ANGLE0")) gAngle0 = (float)atof(e);
    if (const char* e = getenv("FE10_LINEUP_STEP")) gStep = (float)atof(e);
    if (const char* e = getenv("FE10_LINEUP_WALK")) sscanf(e, "%f,%f,%f", &gWalk[0], &gWalk[1], &gWalk[2]);
    fprintf(stderr, "fe10-lineup: %zu versions from %s\n", gVers.size(), path);
    if (getenv("FE10_LINEUP_DEBUG")) {
        const uint8_t* rd = lbl_804CB7C0;
        int cnt = rd ? (rd[0] << 8 | rd[1]) : 0;
        for (int i = 0; i < cnt && i < 80; i++) {
            const char* nm = (const char*)fe10_p32(fe10_ld32(rd + 4 + i * 12));
            fprintf(stderr, "fe10-lineup: slot %d name ", i);
            for (const char* c = nm; c && *c; c++) fprintf(stderr, (unsigned char)*c < 0x80 ? "%c" : "\\x%02x", (unsigned char)*c);
            fprintf(stderr, "\n");
        }
    }
}

/* every other unit: model hidden (MapUnit +0x33 = 0 makes unitFigureIsShown skip the draw) and its
   drawing position moved to the map corner (the tile in +0x102 stays) */
void hideOthers(uint8_t* table) {
    for (int i = 0; i < 0xFE; i++) {
        uint8_t* u = table + (size_t)i * 0x3F0;
        if (u == gUnit || !*(uint32_t*)(u + 0xEC)) continue;
        u[0x33] = 0;
        *(float*)(u + 4) = 0.5f, *(float*)(u + 8) = 0.5f;   /* markers drawn at the unit (leader crystal) go along */
    }
}

bool loadVersion(const Ver& v) {
    void* per = findTab(personRecordById, lbl_804CB790, v.pid);
    void* job = findTab(jobRecordById, lbl_804CB798, v.jid);
    void* itm = v.iid == "-" ? nullptr : findTab(itemRecordById, lbl_804CB7A0, "IID_" + v.iid);
    if (!per || !job || (v.iid != "-" && !itm)) {
        fprintf(stderr, "fe10-lineup: %s: unknown %s%s%s\n", v.id.c_str(), per ? "" : v.pid.c_str(), job ? "" : v.jid.c_str(), (v.iid == "-" || itm) ? "" : v.iid.c_str());
        return false;
    }
    uint8_t* u = gUnit;
    if (gTile[0] >= 0) {   /* FE10_LINEUP_TILE: stand on that tile */
        u[0x102] = (uint8_t)gTile[0], u[0x103] = (uint8_t)gTile[1];
        *(float*)(u + 4) = gTile[0] + 0.5f, *(float*)(u + 8) = gTile[1] + 0.5f;
    }
    unitModelStop(u, 0);
    *(uint32_t*)(u + 0xEC) = fe10_c32(per);
    *(uint32_t*)(u + 0xF0) = fe10_c32(job);
    *(int16_t*)(u + 0xDA) = -1;   /* no forced animation set */
    *(int8_t*)(u + 0xD8) = -1;    /* motion set from the equipped item */
    for (int k = 0; k < 7; k++) memset(u + 0x1BC + k * 0x28, 0, 0x28);
    if (itm) {
        uint8_t* s = u + 0x1BC;
        *(uint32_t*)s = fe10_c32(itm);
        s[4] = 40;      /* uses */
        s[5] = 0x80;    /* equipped (Wii bit order: top bit) */
    }
    unitModelStart(u, 0);
    /* +0x33 is the alpha of the model actor at +0x28 (unitFigureIsShown draws it when non-zero); the rebuild
       sets it to 0 through GActor_SetAlpha, which also marks the actor translucent (flag 0x100: every
       list drawn without depth writes, so the face covered the hair). Restore both. */
    gActorSetAlpha(u + 0x28, 0xFF);
    fprintf(stderr, "fe10-lineup: unit at %d,%d pos %.2f %.2f %.2f\n", (int8_t)u[0x102], (int8_t)u[0x103], *(float*)(u + 4), *(float*)(u + 8), *(float*)(u + 12));
    const uint8_t* rec = (const uint8_t*)unitAnimRecordForUnit(u);
    fprintf(stderr, "fe10-lineup: %s %s %s %s -> %s\n", v.id.c_str(), v.pid.c_str(), v.jid.c_str(), v.iid.c_str(), rec ? (const char*)fe10_p32(fe10_ld32(rec)) : "?");   /* file data: big-endian */
    return true;
}

/* motion + frozen frame + facing */
void applyPose() {
    uint8_t* u = gUnit;
    if (!(*(uint16_t*)u & 2)) return;   /* no model */
    *(uint16_t*)u &= (uint16_t)~gClear;   /* FE10_LINEUP_CLEAR: 0x100 hp bar (unitHpBarDraw), 0x40 status icons (unitStatusIconCycleDraw) */
    void* actor = u + 0x28;
    /* slots of the name table (rE animModeIndexByName, Shift-JIS): 0 taiki (wait), 1 idou (move), 3 aruki (walk) */
    int k = gPose == 0 ? 0 : 1;
    void* data = unitAnimRecordForUnit(u);
    void* mot = unitAnimFilePathResolve(data, unitWeaponAnimSlot(u), k);
    if (!mot && gPose) { k = 3; mot = unitAnimFilePathResolve(data, unitWeaponAnimSlot(u), k); }
    if (mot) {
        if ((int8_t)u[0xC7] != k) {
            gActorBlendDelete(actor);
            gActorClipSwap(actor, mot);
            unitAnimModeSetAndRefresh(u, (uint8_t)k);
        }
    }
    *(float*)((uint8_t*)actor + 0x5C) = 0.0f;   /* GActor playback speed */
    if (const uint8_t* res = (const uint8_t*)gActorOwnerClip(actor)) {
        int32_t st = *(const int32_t*)(res + 0x14), en = *(const int32_t*)(res + 0x18);
        float f = gPose == 0 ? (float)st : st + (en - st) * gWalk[gPose - 1];
        gAnimSetTime(actor, f);
        if (getenv("FE10_LINEUP_DEBUG") && gState == 2 && gTicks == 3)
            fprintf(stderr, "fe10-lineup: pose %d dir %d: slot %d motion %p frames %d..%d -> %.1f\n", gPose, gDir, k, mot, (int)st, (int)en, f);
        *(float*)((uint8_t*)actor + 0x5C) = 0.0f;
    }
    float deg = gAngle0 + gStep * gDir;
    while (deg < 0) deg += 360.0f;
    while (deg >= 360.0f) deg -= 360.0f;
    *(int16_t*)(u + 0xC4) = (int16_t)(int)(deg * 64.0f);
}

}  // namespace

extern "C" {
/* gx_aurora.cpp shots(): name of the capture to take this frame (nullptr: none) and its crop */
const char* fe10_lineup_shot_take(int* crop) {
    if (gShotName.empty() || gShotTaken) return nullptr;
    gShotTaken = true;
    memcpy(crop, gCrop, sizeof gCrop);
    return gShotName.c_str();
}
void fe10_lineup_shot_written(void) { gShotWritten = true; }
bool fe10_lineup_shot_pending(void) { return !gShotName.empty() && !gShotTaken; }

/* bot step (bot.cpp `lineup UNIT FILE`): true when every version is captured */
bool fe10_lineup_step(uint8_t* unitTable, uint8_t* unit, const char* path) {
    if (!gLoaded) loadList(path);
    if (!unit || gVers.empty()) return true;
    gUnit = unit;
    hideOthers(unitTable);
    gTicks++;
    switch (gState) {
    case 0:
        if (gV >= gVers.size()) { gState = 4; return true; }
        if (!loadVersion(gVers[gV])) { gV++; return false; }
        gPose = 0, gDir = 0, gTicks = 0, gState = 1;
        break;
    case 1:   /* the weapon model and textures settle */
        applyPose();
        if (gTicks >= 20) gState = 2, gTicks = 0;
        break;
    case 2:
        applyPose();
        if (gTicks >= 3) {
            char name[160];
            snprintf(name, sizeof name, "%s_%d_%d", gVers[gV].id.c_str(), gPose, gDir);
            gShotName = name;
            gShotTaken = gShotWritten = false;
            gState = 3, gTicks = 0;
        }
        break;
    case 3:
        applyPose();
        if (gShotWritten || gTicks > 600) {
            if (!gShotWritten) fprintf(stderr, "fe10-lineup: %s: no capture\n", gShotName.c_str());
            gShotName.clear();
            gTicks = 0, gState = 2;
            if (++gDir == 8) {
                gDir = 0;
                if (++gPose == 4) { gPose = 0; gV++; gState = 0; }
            }
        }
        break;
    default:
        return true;
    }
    return false;
}
}
