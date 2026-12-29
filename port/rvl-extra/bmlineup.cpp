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
       FE10_LINEUP_POSES=n         1 = only standing, 4 = standing and the three walk phases (default)
       FE10_LINEUP_CLIPS=dir       <dir>/<id>_stand.ga and <dir>/<id>_move.ga replace the unit's
                                   motions (review of other stances; missing files: the game's)
       FE10_LINEUP_FILM=n,step     instead of poses: the unit really walks over the ground, n
                                   captures every `step` game frames, for each direction of
       FE10_LINEUP_FILM_STAND=1    film the standing motion instead (list without a speed: the unit stays in place)
       FE10_LINEUP_FILM_DIRS=deg:dx:dy[:x:y],...   facing, tile direction, middle of the way (default 90:1:0,0:0:1)
                                   -> <id>_w<k>_<nnn>.ppm. Lineup lines may end with
                                   `<tiles per frame> <clip frames per frame>` for the film.
   Tool: tools/port/bmreview/ (lineup list, contact sheets). docs/port/BATTLE_MODELS.md. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <set>

#include "fe10/endian.h"
#include "fe10/names.h"

void fe10_dvd_add_virtual(const std::string& path, std::vector<uint8_t>&& data);   /* dvd_rvl.cpp */
extern "C" bool fe10_mouse_project(float x, float y, float z, float* u, float* v);   /* mouse.cpp */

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
float mapHeightAt(void* map, float x, float y);   /* ground height */
extern uint8_t lbl_803CAB38[];                    /* GameData */
extern uint8_t lbl_803EC898[];                    /* map data */
const char* fe10_battle_model_key(const void* charData);   /* battlemodels.cpp */
void mapUnitsAndFogRefresh(void* map);              /* rebuild the unit layers */
extern void* lbl_804CA4E0;   /* skill: Ike's and Sothe's first outfit */
void skillTableAddByNameIfAbsent(uint8_t* skills, void* id, uint8_t uses, uint8_t flags);   /* add a skill by id */
void skillTableMerge(uint8_t* skills, uint8_t* list);   /* add a class's skills */
void skillTableCompact(uint8_t* skills);
}

namespace {

struct Ver {
    std::string id, pid, jid, iid;
    float speed = 0.0f, rate = 1.0f;   /* film: tiles and clip frames per game frame */
};

std::vector<Ver> gVers;
bool gLoaded;
size_t gV;          /* version */
int gPose;          /* 0 stand, 1..3 walk phases */
int gDir;           /* 0..7 */
bool gCurPin;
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
int gPoses = 4;
std::string gClipDir, gClip[2];     /* own motions of this version: standing, walking ("" = the game's) */
struct FilmDir { float deg, dx, dy, cx, cy; };   /* cx, cy: middle of the way (0: the unit's tile) */
std::vector<FilmDir> gFilmDirs;
int gFilmN, gFilmStep = 2, gFilmK, gFilmF;   /* captures per direction, game frames between them, direction, capture */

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
        float sp = 0.0f, ra = 1.0f;
        if (line[0] == '#' || sscanf(line, "%63s %95s %95s %95s %f %f", a, b, c, d, &sp, &ra) < 4) continue;
        if (!only.empty() && !only.count(a)) continue;
        gVers.push_back({a, b, c, d, sp, ra});
    }
    fclose(f);
    if (const char* e = getenv("FE10_LINEUP_CROP")) sscanf(e, "%d,%d,%d,%d", &gCrop[0], &gCrop[1], &gCrop[2], &gCrop[3]);
    if (const char* e = getenv("FE10_LINEUP_CLEAR")) gClear = (unsigned)strtoul(e, nullptr, 0);
    if (const char* e = getenv("FE10_LINEUP_TILE")) sscanf(e, "%d,%d", &gTile[0], &gTile[1]);
    if (const char* e = getenv("FE10_LINEUP_ANGLE0")) gAngle0 = (float)atof(e);
    if (const char* e = getenv("FE10_LINEUP_STEP")) gStep = (float)atof(e);
    if (const char* e = getenv("FE10_LINEUP_WALK")) sscanf(e, "%f,%f,%f", &gWalk[0], &gWalk[1], &gWalk[2]);
    if (const char* e = getenv("FE10_LINEUP_POSES")) gPoses = atoi(e) < 1 ? 1 : atoi(e) > 4 ? 4 : atoi(e);
    if (const char* e = getenv("FE10_LINEUP_CLIPS")) gClipDir = e;
    if (const char* e = getenv("FE10_LINEUP_FILM")) sscanf(e, "%d,%d", &gFilmN, &gFilmStep);
    if (gFilmN > 0) {
        const char* e = getenv("FE10_LINEUP_FILM_DIRS");
        for (const char* q = e ? e : "90:1:0,0:0:1"; q && *q; q = strchr(q, ',') ? strchr(q, ',') + 1 : nullptr) {
            FilmDir fd{};
            if (sscanf(q, "%f:%f:%f:%f:%f", &fd.deg, &fd.dx, &fd.dy, &fd.cx, &fd.cy) >= 3) gFilmDirs.push_back(fd);
        }
        if (gFilmDirs.empty()) gFilmN = 0;
    }
    if (getenv("FE10_LINEUP_HEIGHTS"))
        for (int y = 0; y < 64; y++) {
            fprintf(stderr, "fe10-height %2d", y);
            for (int x = 0; x < 64; x++) fprintf(stderr, " %.1f", mapHeightAt(lbl_803EC898, x + 0.5f, y + 0.5f));
            fprintf(stderr, "\n");
        }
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

/* a motion file of the review as a virtual disc file; its game path, "" if there is none */
std::string clipFile(const std::string& id, const char* what) {
    if (gClipDir.empty()) return "";
    FILE* f = fopen((gClipDir + "/" + id + "_" + what + ".ga").c_str(), "rb");
    if (!f) return "";
    std::vector<uint8_t> b;
    uint8_t buf[4096];
    for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;) b.insert(b.end(), buf, buf + n);
    fclose(f);
    if (b.empty()) return "";
    std::string p = "ymu/rev~/" + id + "_" + what + ".ga";
    fe10_dvd_add_virtual(p, std::move(b));
    return p;
}

bool loadVersion(const Ver& v) {
    gClip[0] = clipFile(v.id, "stand"), gClip[1] = clipFile(v.id, "move");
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
    if (rec) {
        const char* paths[2];
        std::string mp[2];
        for (int k = 0; k < 2; k++) paths[k] = (const char*)unitAnimFilePathResolve((void*)rec, unitWeaponAnimSlot(u), k ? 1 : 0), mp[k] = paths[k] ? paths[k] : "-";
        fprintf(stderr, "fe10-lineup: %s key %s wait %s move %s\n", v.id.c_str(), fe10_battle_model_key(rec), mp[0].c_str(), mp[1].c_str());
    }
    return true;
}

int gStandLen;   /* frames of the standing clip: a standing film ends where the clip starts again */

/* captures of this version per direction: at most FE10_LINEUP_FILM_WAY tiles (default 8) */
int filmCount() {
    static float way = getenv("FE10_LINEUP_FILM_WAY") ? (float)atof(getenv("FE10_LINEUP_FILM_WAY")) : 8.0f;
    float per = gVers[gV].speed * gFilmStep;
    if (per <= 0 && gStandLen > 0) {
        int best = gFilmN;
        float off = 1e9f;
        for (int k = 1; k * gStandLen <= gFilmN * gFilmStep; k++) {
            int c = (k * gStandLen + gFilmStep / 2) / gFilmStep;
            float d = fabsf((float)(c * gFilmStep - k * gStandLen));
            if (c > 0 && c <= gFilmN && d <= off) off = d, best = c;
        }
        return best;
    }
    int n = per > 0 ? (int)(way / per + 0.01f) : gFilmN;
    return n < 1 ? 1 : n < gFilmN ? n : gFilmN;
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
    const std::string& own = gClip[gPose == 0 ? 0 : 1];
    if (!own.empty()) mot = (void*)own.c_str();
    if (!mot && gPose) { k = 3; mot = unitAnimFilePathResolve(data, unitWeaponAnimSlot(u), k); }
    if (mot) {
        static std::string set;   /* the clip on the unit now; standing is slot 0 from the start, so an own clip needs its own check */
        if ((int8_t)u[0xC7] != k || (!own.empty() && set != own)) {
            set = own;
            if (!own.empty()) fprintf(stderr, "fe10-lineup: clip %s\n", own.c_str());
            gActorBlendDelete(actor);
            gActorClipSwap(actor, mot);
            unitAnimModeSetAndRefresh(u, (uint8_t)k);
        }
    }
    *(float*)((uint8_t*)actor + 0x5C) = 0.0f;   /* GActor playback speed */
    if (const uint8_t* res = (const uint8_t*)gActorOwnerClip(actor)) {
        int32_t st = *(const int32_t*)(res + 0x14), en = *(const int32_t*)(res + 0x18);
        float f = gPose == 0 ? (float)st : st + (en - st) * gWalk[gPose - 1];
        if (gPose == 0) gStandLen = en - st;
        if (gFilmN > 0 && en > st) f = st + fmodf(gFilmF * gFilmStep * (gPose ? gVers[gV].rate : 1.0f), (float)(en - st));
        gAnimSetTime(actor, f);
        if (getenv("FE10_LINEUP_DEBUG") && gState == 2 && gTicks == 3)
            fprintf(stderr, "fe10-lineup: pose %d dir %d: slot %d motion %p frames %d..%d -> %.1f\n", gPose, gDir, k, mot, (int)st, (int)en, f);
        *(float*)((uint8_t*)actor + 0x5C) = 0.0f;
    }
    float deg = gAngle0 + gStep * gDir;
    static float cur[2] = {-1, -1};   /* FE10_LINEUP_CURSOR=x,y: the map cursor (and with it the camera) stays there */
    if (cur[0] == -1) {
        cur[0] = -2;
        if (const char* e = getenv("FE10_LINEUP_CURSOR")) sscanf(e, "%f,%f", &cur[0], &cur[1]);
    }
    gCurPin = cur[0] >= 0;
    if (cur[0] >= 0) *(float*)(lbl_803CAB38 + 0x934) = cur[0], *(float*)(lbl_803CAB38 + 0x938) = cur[1];
    if (gFilmN > 0) {
        const FilmDir& d = gFilmDirs[(size_t)gFilmK];
        float way = gVers[gV].speed * gFilmStep * (gFilmF - (filmCount() - 1) * 0.5f);
        deg = d.deg;
        *(float*)(u + 4) = (d.cx > 0 ? d.cx : (int8_t)u[0x102] + 0.5f) + d.dx * way;
        *(float*)(u + 8) = (d.cy > 0 ? d.cy : (int8_t)u[0x103] + 0.5f) + d.dy * way;
        *(float*)(u + 12) = mapHeightAt(lbl_803EC898, *(float*)(u + 4), *(float*)(u + 8));
    }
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
    float cu, cv;
    if (getenv("FE10_LINEUP_FEET") && fe10_mouse_project(*(float*)(gUnit + 4), *(float*)(gUnit + 8), *(float*)(gUnit + 12), &cu, &cv))
        fprintf(stderr, "fe10-lineup: feet %s %.4f %.4f\n", gShotName.c_str(), cu, cv);   /* the unit's ground point as a fraction of the picture */
    if (gFilmN > 0 && gCrop[2] > 0 && fe10_mouse_project(*(float*)(gUnit + 4), *(float*)(gUnit + 8), *(float*)(gUnit + 12), &cu, &cv)) {
        /* film: x,y of the crop = the picture size; the window follows the unit's feet (centred, 70 % down) */
        int x = (int)lroundf(cu * gCrop[0]) - gCrop[2] / 2, y = (int)lroundf(cv * gCrop[1]) - gCrop[3] * 7 / 10;
        crop[0] = x < 0 ? 0 : x + gCrop[2] > gCrop[0] ? gCrop[0] - gCrop[2] : x;
        crop[1] = y < 0 ? 0 : y + gCrop[3] > gCrop[1] ? gCrop[1] - gCrop[3] : y;
    }
    return gShotName.c_str();
}
void fe10_lineup_shot_written(void) { gShotWritten = true; }
bool fe10_lineup_shot_pending(void) { return !gShotName.empty() && !gShotTaken; }

/* FE10_TRACE_UNITPOS=U: position, motion slot, clip frame and playback speed of unit U while it moves */
void fe10_lineup_trace(uint8_t* unitTable, int frame) {
    static int un = getenv("FE10_TRACE_UNITPOS") ? atoi(getenv("FE10_TRACE_UNITPOS")) : -1;
    static float lx, ly;
    if (un < 0 || !unitTable) return;
    uint8_t* u = unitTable + (size_t)un * 0x3F0;
    float x = *(float*)(u + 4), y = *(float*)(u + 8);
    if (x == lx && y == ly) return;
    const uint8_t* a = u + 0x28;
    fprintf(stderr, "fe10-pos: %d %.4f %.4f d %.4f %.4f slot %d frame %.2f rate %.2f deg %.1f\n", frame, x, y, x - lx, y - ly, (int8_t)u[0xC7],
            *(const float*)(a + 0x58), *(const float*)(a + 0x5C), *(int16_t*)(u + 0xC4) / 64.0f);
    lx = x, ly = y;
}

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
        gPose = gFilmN > 0 && !getenv("FE10_LINEUP_FILM_STAND") ? 1 : 0, gDir = 0, gTicks = 0, gState = 1;
        gFilmK = gFilmF = 0;
        break;
    case 1:   /* the weapon model and textures settle */
        applyPose();
        if (gTicks >= (gV == 0 && gDir == 0 && (gFilmN > 0 || gCurPin) ? 150 : 20)) gState = 2, gTicks = 0;   /* (film: the camera arrives first) */
        break;
    case 2:
        applyPose();
        if (gTicks >= (gFilmN > 0 && gFilmF > 0 ? 2 : 3)) {
            char name[160];
            if (gFilmN > 0) snprintf(name, sizeof name, "%s_w%d_%03d", gVers[gV].id.c_str(), gFilmK, gFilmF);
            else snprintf(name, sizeof name, "%s_%d_%d", gVers[gV].id.c_str(), gPose, gDir);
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
            if (gFilmN > 0) {
                if (++gFilmF == filmCount()) {
                    if (!gPose) fprintf(stderr, "fe10-lineup: %s standing clip %d frames, %d captures\n", gVers[gV].id.c_str(), gStandLen, gFilmF);
                    gFilmF = 0;
                    if (++gFilmK == (int)gFilmDirs.size()) { gFilmK = 0; gV++; gState = 0; }
                }
            } else if (++gDir == 8) {
                gDir = 0;
                if (++gPose == gPoses) { gPose = 0; gV++; gState = 0; }
            }
        }
        break;
    default:
        return true;
    }
    return false;
}

/* ---- attack films (bot commands bmunit / film): a unit version walks to an enemy and attacks it in the
   real game, with the other units out of the way ---- */
static int gAtkMe, gAtkFoe, gAtkOther;
static std::string gFilmName;
static int gFilmTick, gFilmShot, gFilmRun;
static float gFilmFoe[2];   /* the enemy's tile */
static float gFilmEnd = 1;  /* tiles between the two when the attack starts: the picture is centred between them then */

/* bmunit U E KEEP ID PID JID IID SX SY EX EY [1]: unit U becomes that version and stands on SX,SY, fresh; enemy E
   (unarmed, full hp) on EX,EY; every other unit leaves the map, but KEEP stays (hidden) so that the phase goes on */
void fe10_bmunit(uint8_t* table, const char* text) {
    char id[64], pid[96], jid[96], iid[96];
    char sk[8] = "0";
    int u, e, k, sx, sy, ex, ey;
    if (sscanf(text, "%d %d %d %63s %95s %95s %95s %d %d %d %d %7s", &u, &e, &k, id, pid, jid, iid, &sx, &sy, &ex, &ey, sk) < 11) { fprintf(stderr, "fe10-film: bad bmunit %s\n", text); return; }
    gAtkMe = u, gAtkFoe = e, gAtkOther = k;
    auto rec = [&](int i) { return table + (size_t)(i - 1) * 0x3F0; };
    for (int i = 1; i <= 0xFE; i++) {
        uint8_t* v = rec(i);
        if (*(uint32_t*)(v + 0xEC) && i != u && i != e && i != k) *(uint32_t*)(v + 0x10C) |= 8;
    }
    auto place = [&](uint8_t* v, int x, int y) {
        v[0x102] = (uint8_t)x, v[0x103] = (uint8_t)y;
        *(float*)(v + 4) = x + 0.5f, *(float*)(v + 8) = y + 0.5f;
        *(float*)(v + 12) = mapHeightAt(lbl_803EC898, x + 0.5f, y + 0.5f);
        *(uint32_t*)(v + 0x10C) &= ~9u;
        v[0x33] = 0xFF;   /* drawn (hidden by an earlier film) */
    };
    if (*(uint32_t*)(rec(k) + 0xEC)) place(rec(k), 34, 42);
    gUnit = rec(u);
    gTile[0] = -1;
    if (!loadVersion({id, pid, jid, iid})) return;
    place(gUnit, sx, sy);
    gUnit[0x114] = 40;
    gUnit[0xFF] = 0;
    static const int8_t own[8] = {20, 6, 6, 40, 40, 40, 5, 5};
    memcpy(gUnit + 0x119, own, 8);
    memset(gUnit + 0x12C, 0, 0x90);   /* no skills: only the plain attack ... */
    /* Ike and Sothe: the skill of their first outfit, without it (or the second one) they have no portrait and the unit window crashes */
    if (!strcmp(pid, "PID_IKE") || !strcmp(pid, "PID_SOTHE")) skillTableAddByNameIfAbsent(gUnit + 0x12C, lbl_804CA4E0, 0, 0);
    if (strstr("1", sk)) {            /* ... but laguz need theirs to be transformed */
        skillTableMerge(gUnit + 0x12C, (uint8_t*)fe10_p32(*(uint32_t*)(gUnit + 0xF0)) + 0x24);
        skillTableCompact(gUnit + 0x12C);
    }
    gUnit[0x100] = 30;   /* laguz gauge full */
    for (int i = 0; i < 12; i++) *(int16_t*)(gUnit + 0x2D4 + 2 * i) = 331;   /* weapon ranks SS */
    uint8_t* f = rec(e);
    place(f, ex, ey);
    for (int i = 0; i < 7; i++) memset(f + 0x1BC + i * 0x28, 0, 0x28);
    static const int8_t st[8] = {60, 0, 0, 0, 0, 40, 5, 5};    /* sturdy, slow (hit twice: the game has a second motion for that), luck against criticals */
    memcpy(f + 0x119, st, 8);
    if (strstr("1", sk)) gUnit[0x119 + 1] = gUnit[0x119 + 2] = (uint8_t)(strstr(iid, "KING") || strstr(iid, "TIGER") || strstr(iid, "LION") || strstr(iid, "BREATH") ? -12 : 0);   /* transformed laguz hit hard: the enemy has to live */
    f[0x114] = 120;
    if (!*(uint32_t*)(f + 0xEC)) fprintf(stderr, "fe10-film: enemy %d is gone\n", e);
    mapUnitsAndFogRefresh(lbl_803EC898);
    gFilmFoe[0] = ex + 0.5f, gFilmFoe[1] = ey + 0.5f;
}
/* film NAME / film -: captures every FE10_FILM_STEP (2) frames as NAME_<nnn>.ppm */
void fe10_film(const char* name) {
    if (!strcmp(name, "-")) { fprintf(stderr, "fe10-film: %s %d captures\n", gFilmName.c_str(), gFilmShot); gFilmName.clear(); return; }
    if (const char* e = getenv("FE10_LINEUP_CROP")) sscanf(e, "%d,%d,%d,%d", &gCrop[0], &gCrop[1], &gCrop[2], &gCrop[3]);
    gFilmName = name, gFilmTick = gFilmShot = gFilmRun = 0;
}
void fe10_film_tick(uint8_t* table) {   /* every frame: the other units stay hidden */
    if (!gAtkMe) return;
    for (int i = 1; i <= 0xFE; i++) {
        uint8_t* v = table + (size_t)(i - 1) * 0x3F0;
        if (*(uint32_t*)(v + 0xEC) && i != gAtkMe && i != gAtkFoe) v[0x33] = 0, *(float*)(v + 4) = 0.5f, *(float*)(v + 8) = 0.5f;
    }
}
/* gx_aurora.cpp: capture this frame? the name and the crop (follows the unit; at the end of the way both are in the middle, feet 70 % down) */
void fe10_film_gap(float tiles) { gFilmEnd = tiles; }
bool fe10_film_take(char* name, size_t n, int* crop) {
    static const int every = getenv("FE10_FILM_STEP") ? atoi(getenv("FE10_FILM_STEP")) : 2;
    if (gFilmName.empty() || gFilmTick++ % every) return false;
    /* only the action: from the first motion that is not the standing one until it stands again */
    const int slot = (int8_t)gUnit[0xC7];
    if (slot || strstr(gFilmName.c_str(), "_x")) gFilmRun = 1;   /* NAME_x: without a gap */
    else if (gFilmRun && ++gFilmRun > (strstr(gFilmName.c_str(), "_w") ? 2 : 14)) return false;
    if (!gFilmRun) return false;
    snprintf(name, n, "%s_%03d", gFilmName.c_str(), gFilmShot++);
    fprintf(stderr, "fe10-film: %s slot %d frame %.1f at %.2f %.2f foe %d\n", name, (int8_t)gUnit[0xC7], *(float*)(gUnit + 0x28 + 0x58), *(float*)(gUnit + 4), *(float*)(gUnit + 8),
            (int8_t)(gUnit + (gAtkFoe - gAtkMe) * 0x3F0)[0xC7]);
    float gFilmAt[2] = {(int8_t)gUnit[0x102] + 0.5f, gFilmFoe[1]};
    if (const char* e = getenv("FE10_FILM_FOLLOW")) if (atoi(e) && strstr(gFilmName.c_str(), "_w")) gFilmAt[0] = *(float*)(gUnit + 4);
    gFilmAt[0] += (gFilmFoe[0] > gFilmAt[0] ? 0.5f : -0.5f) * gFilmEnd;
    if (strstr(gFilmName.c_str(), "_x")) gFilmAt[0] = (*(float*)(gUnit + 4) + gFilmFoe[0]) / 2;   /* the middle between the two */
    float cu, cv;
    crop[2] = 0;
    if (gCrop[2] > 0 && fe10_mouse_project(gFilmAt[0], gFilmAt[1], mapHeightAt(lbl_803EC898, gFilmAt[0], gFilmAt[1]), &cu, &cv)) {
        int x = (int)lroundf(cu * gCrop[0]) - gCrop[2] / 2, y = (int)lroundf(cv * gCrop[1]) - gCrop[3] * 70 / 100;
        crop[0] = x < 0 ? 0 : x + gCrop[2] > gCrop[0] ? gCrop[0] - gCrop[2] : x;
        crop[1] = y < 0 ? 0 : y + gCrop[3] > gCrop[1] ? gCrop[1] - gCrop[3] : y;
        crop[2] = gCrop[2], crop[3] = gCrop[3];
    }
    return true;
}
}
