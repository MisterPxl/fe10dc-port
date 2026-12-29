/* Gameplay rules of the mod menu (settings.ini [rules], docs/port/MODS.md "Level-ups").

   levelups = original | fixed | max | half | none
     original  the game's own roll (statGrowthRollCount: one 0..99 roll per stat below its growth,
               Blossom rolls twice; growths of 100+ give whole points first)
     fixed     no randomness: each stat gains what its growth adds up to over the levels, as if a
               counter started at 50 and grew by the growth every level-up, one point per 100
               (a 40 % stat rises at levels 2, 4/5, 7, ...; the same unit always gets the same
               stats). Blossom counts as its doubled chance.
     max       every roll succeeds: each stat with a growth above 0 rises (the maximum the
               original roll can give).
     half      the original roll with half of every growth.
     none      nothing rises, not even the one stat that a level-up always gives, nor with bonus EXP.
   The game's own rules stay in place around it: caps (levelUpGainsRoll limits each gain to the
   room left), the "at least one stat" fallback and the BEXP three-stat rule (levelUpGainsApply).

   unlock_hard = on | off   (default on)
     Hard, the third choice of the new-game difficulty window, normally needs a game cleared
     on Normal (system data +0x20 bit 2, set by saveEntryAddRecord). On: it can be picked anyway.

   The rules below change what the player's army can do; the game asks them where src/game/rules.h
   is included. All of them can be switched at any time and leave nothing in the save.

   casual = off | on                  a fallen unit leaves the map healed and is back for the next chapter,
                                      as the game does for SID_LIVE_PARTY. Who ends the game still does.
   exp, weapon_exp = 1 | 2 | 3 | 5 | 10   factor for the EXP of fights and staves, and for weapon ranks
   weapon_uses = original | unlimited     weapons do not wear out; staves and items do
   bow_range = original | half | none     hit that bows lose for each tile away from range 2 (30), both sides
   enemy_level = 0..20                levels on top for enemies who level up by themselves (most of those without a name)
   enemy_hp, enemy_power, enemy_speed, enemy_defence = -100..100   added to their growth rates, in percent:
                                      HP; strength and magic; skill, speed and luck; defence and resistance
   boss_hp = 0..40, boss_stats = 0..20    added to the stats of bosses, who do not level up
                                      Enemies already on a map stay as they are.
   ironman = off | on                 for games started while it is on: ironman.cpp
   hard_triangle, hard_affinity, hard_ranges = off | on
                                      what Hard takes away: the weapon triangle, the bonus of the chapter's
                                      affinity, and the ranges of enemies on the map */
#include "fe10/mods.h"
#include "fe10/scripts.h"

#include <cstring>
#include "fe10/names.h"

extern "C" int statGrowthRollCount(short growth, int blossom);

extern "C" int fe10_levelup_mode(void) {
    const char* v = fe10_setting("rules.levelups", "original");
    if (strcmp(v, "fixed") == 0) return FE10_LEVELUP_FIXED;
    if (strcmp(v, "max") == 0) return FE10_LEVELUP_MAX;
    if (strcmp(v, "half") == 0) return FE10_LEVELUP_HALF;
    if (strcmp(v, "none") == 0) return FE10_LEVELUP_NONE;
    return FE10_LEVELUP_ORIGINAL;
}

/* rules.unlock_hard (default on): Hard can be picked in the new-game difficulty window
   (procRankSeleWinUpdate input, fileMenuDrawRankPrompt draw) without a game cleared on Normal. The original locks
   it until system flags bit 2 is set; the save is not changed. */
extern "C" int fe10_unlock_hard(void) { return fe10_setting_bool("rules.unlock_hard", 1); }

static int levelup_gain_rule(int growth, int blossom, int level) {
    int mode = fe10_levelup_mode();
    if (mode == FE10_LEVELUP_ORIGINAL) return statGrowthRollCount((short)growth, blossom);
    if (mode == FE10_LEVELUP_HALF) return statGrowthRollCount((short)(growth / 2), blossom);
    if (growth <= 0 || mode == FE10_LEVELUP_NONE) return 0;
    int whole = 0, rest = growth;
    while (rest >= 100 && whole < 2) {   /* as the original: at most two whole points */
        rest -= 100;
        whole++;
    }
    if (mode == FE10_LEVELUP_MAX) return whole + (rest > 0 ? 1 : 0);
    if (blossom) rest = rest + rest * (100 - (rest > 100 ? 100 : rest)) / 100;   /* 1-(1-p)^2 */
    if (rest > 100) rest = 100;
    if (level < 1) level = 1;
    int now = (rest * level + 50) / 100, before = (rest * (level - 1) + 50) / 100;
    return whole + (now - before);
}

extern "C" int fe10_levelup_none(void) { return fe10_levelup_mode() == FE10_LEVELUP_NONE; }

/* the rule above, then the script mods' on_levelup_gain handlers (fe10/scripts.h) */
extern "C" int fe10_levelup_gain(int growth, int blossom, int level, int stat) {
    return fe10_scripts_levelup_gain(growth, blossom, level, stat, levelup_gain_rule(growth, blossom, level));
}

/* ===== Tempo, text and skips (mod menu "Speed" and "Mods", docs/port/MODS.md "Tempo and text")

   settings.ini                         default    effect
   [speed] map = original | fast        original   unit movement on the map as the game's Game
                                                   Speed "Fast" (the 13 readers in rE call
                                                   fe10_gamespeed through FE10_GAMESPEED)
           enemy = 1 | 2 | 3 | 5        1          clock factor for another army's whole phase
                                                   (its battles and EXP windows included)
           battle = 1 | 1.5 | 2 | 3     1          clock factor while a full battle animation
                                                   runs (proc E_BMainSeq2)
           windows = 1 | 2 | 3          1          clock factor for EXP bar / level-up windows
                                                   At 3x and more only every 3rd/5th
                                                   frame is drawn.
   [battle] anims = game | map | off    game       Attack Animations, overriding the game option
                                                   (unitSideFromFlags through FE10_ANIMOPT)
   [text] instant = on | off            off        whole pages at once, no [W] pauses (as the
                                                   game's Message Speed "Max")
          auto = off | slow | normal | fast  off   a page waiting for a button turns itself
                                                   after a delay that grows with its length
          skip_read = on | off          off        a conversation whose text was already read
                                                   once is skipped as if Wii 1 was pressed
   The clock factors only apply while no conversation is on screen; the turbo key wins over
   them. The read set lives in $FE10_USER_DIR/read_text.bin (64-bit FNV-1a of each text). */

#include "fe10/endian.h"
#include "fe10/calm.h"
#include "fe10/input.h"
#include <atomic>
#include <chrono>
#include <cstring>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <string>
#include <unordered_set>
#include <vector>

extern "C" uintptr_t fe10_win;

namespace {
struct Cfg {
    int hidden = 0, sure = 0, mapFast = 0, anims = 0, instant = 0, autoMode = 0, skipRead = 0, danger = 0;
    unsigned dangerRgb = 0;   /* 0 = the game's orange; else 0xRRGGBB for the global danger zone */
    float enemy = 1.f, battle = 1.f, windows = 1.f;
    int casual = 0, exp = 1, weaponExp = 1, unbreakable = 0, bowPercent = 100;
    int enemyLevel = 0, enemyGrowth[4] = {}, bossHp = 0, bossStats = 0;
    int hard[3] = {};   /* FE10_HELP_* of src/game/rules.h */
};
Cfg gCfg;
std::atomic<int> gCfgGen{0};

float factor(const char* key, float max = 4.f) {
    float f = (float)atof(fe10_setting(key, "1"));
    if (!(f >= 1.f)) f = 1.f;
    if (f > max) f = max;
    return f;
}
void refresh() {
    Cfg c;
    c.mapFast = strcmp(fe10_setting("speed.map", "original"), "fast") == 0;
    const char* a = fe10_setting("battle.anims", "game");
    c.anims = strcmp(a, "map") == 0 ? 1 : strcmp(a, "off") == 0 ? 2 : 0;
    c.instant = fe10_setting_bool("text.instant", 0);
    const char* m = fe10_setting("text.auto", "off");
    c.autoMode = strcmp(m, "slow") == 0 ? 1 : strcmp(m, "normal") == 0 ? 2 : strcmp(m, "fast") == 0 ? 3 : 0;
    c.skipRead = fe10_setting_bool("text.skip_read", 0);
    c.danger = fe10_setting_bool("map.danger_zone", 0);
    {   /* optional own colour for the global danger zone (default: the game's orange): it draws marked areas and the attack
           tiles of a selected enemy in nearly the same orange */
        const char* dc = fe10_setting("map.danger_color", "original");
        c.dangerRgb = strcmp(dc, "yellow") == 0 ? 0xFFE000u : strcmp(dc, "green") == 0 ? 0x30FF50u
                    : strcmp(dc, "pink") == 0 ? 0xFF40D0u : strcmp(dc, "white") == 0 ? 0xFFFFFFu : 0u;
    }
    c.hidden = fe10_setting_bool("map.hidden_items", 0);
    c.sure = fe10_setting_bool("map.treasure_sure", 0);
    c.enemy = factor("speed.enemy", 5.f);
    c.battle = factor("speed.battle");
    c.windows = factor("speed.windows");
    c.casual = fe10_setting_bool("rules.casual", 0);
    c.exp = (int)factor("rules.exp", 10.f);
    c.weaponExp = (int)factor("rules.weapon_exp", 10.f);
    c.unbreakable = strcmp(fe10_setting("rules.weapon_uses", "original"), "unlimited") == 0;
    const char* bow = fe10_setting("rules.bow_range", "original");
    c.bowPercent = strcmp(bow, "half") == 0 ? 50 : strcmp(bow, "none") == 0 ? 0 : 100;
    const auto whole = [](const char* key, int low, int high) {
        const int v = fe10_setting_int(key, 0);
        return v < low ? low : v > high ? high : v;
    };
    c.enemyLevel = whole("rules.enemy_level", 0, 20);
    c.enemyGrowth[0] = whole("rules.enemy_hp", -100, 100);
    c.enemyGrowth[1] = whole("rules.enemy_power", -100, 100);
    c.enemyGrowth[2] = whole("rules.enemy_speed", -100, 100);
    c.enemyGrowth[3] = whole("rules.enemy_defence", -100, 100);
    c.bossHp = whole("rules.boss_hp", 0, 40);
    c.bossStats = whole("rules.boss_stats", 0, 20);
    c.hard[0] = fe10_setting_bool("rules.hard_triangle", 0);
    c.hard[1] = fe10_setting_bool("rules.hard_affinity", 0);
    c.hard[2] = fe10_setting_bool("rules.hard_ranges", 0);
    gCfg = c;
    gCfgGen.fetch_add(1, std::memory_order_release);
}
const Cfg& cfg() {
    if (gCfgGen.load(std::memory_order_acquire) == 0) refresh();
    return gCfg;
}

/* the rJ process pool (lbl_803D9A58: 0x100 entries of 0xB0 bytes, script address at +0) */
extern "C" uint8_t lbl_803D9A58[];
extern "C" uint8_t lbl_803CAB38[];
extern "C" uint8_t lbl_804181AC[];
extern "C" uint8_t lbl_803EC898[];   /* the map grids */
extern "C" uint32_t lbl_804CB700;    /* map/talk flags; 0x400 = a unit's move range is shown */
extern "C" void mapUnitsAndFogRefresh(void* map);   /* rebuild the unit layers and the marked danger area */   /* Talk state; +0 its proc (32-bit slot, 0 = no conversation) */   /* +0x11: side of the army in its phase (0 = player) */
bool procRunning(const uint32_t* scripts, int n) {
    const uint8_t* pool = lbl_803D9A58;
    for (int i = 0; i < 0x100; i++) {
        uint32_t s = *(const uint32_t*)(pool + i * 0xB0);
        if (!s) continue;
        for (int k = 0; k < n; k++)
            if (s == scripts[k]) return true;
    }
    return false;
}

/* ---- read conversations ---- */
std::mutex gReadMu;
std::unordered_set<uint64_t> gRead;
bool gReadLoaded;
uint64_t gTalkHash;      /* text of the conversation on screen (0 = none) */
bool gTalkWasRead;       /* ... was in the read set when it started */
int gPageChars;          /* characters printed since the last button wait */

std::string readPath() { return std::string(fe10_user_dir()) + "/read_text.bin"; }
void loadRead() {
    if (gReadLoaded) return;
    gReadLoaded = true;
    FILE* f = fopen(readPath().c_str(), "rb");
    if (!f) return;
    uint64_t h;
    while (fread(&h, 8, 1, f) == 1) gRead.insert(h);
    fclose(f);
}
void addRead(uint64_t h) {
    if (!gRead.insert(h).second) return;
    FILE* f = fopen(readPath().c_str(), "ab");   /* append: one record per new text */
    if (!f) return;
    fwrite(&h, 8, 1, f);
    fclose(f);
}
uint64_t fnv(const char* s) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 0x100000001b3ull;
    return h ? h : 1;
}
} // namespace

/* ---- enemy phase speed, danger zone badge ---- */
extern "C" void fe10_gfx_set_scene_render_every(int n);    /* gx_aurora.cpp */
namespace {
bool gEnemyPhase;                    /* another army's phase on the map, this frame */
std::atomic<long long> gDangerBadgeUntilMs{0};   /* danger zone toggled from the map (Y) */
long long nowMs() {
    return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
} // namespace

/* ---- standing map units keep their normal tempo while the game is sped up ----
   Turbo and the scene tempos run the console clock faster, so the game computes more frames per
   second and every animation speeds up with it. The idle motions of the map units (original map
   models and battle models alike: both are stepped by rE unitModelAnimAdvance) are advanced by real time
   instead: gIdleStep is the part of a normal 1/59.94 s frame that passed on the host since the
   last game frame. Measured, not 1 / factor, so it also fits "Max" and a computer that does not
   reach the chosen factor. Exactly 1 at normal speed and in FE10_FAST runs. */
extern "C" uint8_t* animModeRecordAt(int kind);   /* map motion record: +0 name, +4 file name (big-endian file data) */
extern "C" long long OSGetTime(void);
extern "C" int gameTimeCounterGet(void);            /* frame counter */
extern "C" float animTimeScaleGet(void);          /* frame step of all model animations */
extern "C" void animTimeScaleSet(float);
extern "C" void gAnimClockAdvance(void* actor);
namespace {
/* the same for decoration (fe10/calm.h): cursor, treasure veils, menu hand, pulses, map props */
long long gCalmLag;      /* OSGetTime ticks the decoration's clock is behind */
int gCalmLagFrames;      /* the same in frames */
int gCalmTick = 1;       /* frames the decoration moves on in this game frame: 0 or 1 */
bool gBattleScene;       /* 3D battle scene running: its effects stay at the scene's tempo */
void calmFrame(double hostSec, float step, bool fast) {
    static long long sLastTicks;
    static float sPart;
    long long t = OSGetTime();
    if (fast) {
        long long ahead = t - sLastTicks - (long long)(hostSec * 60750000.);
        if (ahead > 0) gCalmLag += ahead;
        sPart += step;
        gCalmTick = sPart >= 1.f ? 1 : 0;
        sPart -= gCalmTick;
        gCalmLagFrames += 1 - gCalmTick;
    } else {
        gCalmTick = 1;
        sPart = 0.f;
    }
    sLastTicks = t;
}
float gIdleStep = 1.f;
bool gIdleTrace = getenv("FE10_TRACE_IDLE") != nullptr;
void idleFrame() {
    using clk = std::chrono::steady_clock;
    static clk::time_point sLast;
    static bool sWas;
    static double sOwed;   /* frames of real time not played yet: evens out frames that come in bursts */
    clk::time_point now = clk::now();
    double sec = std::chrono::duration<double>(now - sLast).count();
    double dt = sec * 60000. / 1001.;
    sLast = now;
    bool fast = fe10_input_sped_up() != 0;
    if (!fast || !sWas) {
        gIdleStep = 1.f;
        sOwed = 0.;
    } else {
        sOwed += dt;
        if (sOwed > 2.) sOwed = 2.;   /* a loading pause is not caught up */
        gIdleStep = (float)(sOwed < 1. ? sOwed : 1.);   /* never faster than the original's one frame */
        sOwed -= gIdleStep;
    }
    calmFrame(sec, gIdleStep, fast && sWas);
    sWas = fast;
    if (gIdleTrace) {
        static clk::time_point sT0 = now;
        static int sN;
        static double sSum;
        sN++, sSum += gIdleStep;
        double t = std::chrono::duration<double>(now - sT0).count();
        if (t >= 1.) {
            fprintf(stderr, "fe10: idle %.1f game frames/s, idle motions %.1f frames/s\n", sN / t, sSum / t);
            sT0 = now, sN = 0, sSum = 0.;
        }
    }
}
/* standing: wait_N (kind 0) or twait_N (kind 2, the wounded stance of unitAnimLowHpModeCheck) */
bool idleKind(int kind) {
    static signed char sIdle[0x30];   /* 0 = not looked up yet, 1 = idle, -1 = other */
    if (kind < 0 || kind >= 0x30) return false;
    if (!sIdle[kind]) {
        const uint8_t* e = animModeRecordAt(kind);
        const char* ga = e ? (const char*)fe10_p32(fe10_ld32(e + 4)) : nullptr;
        bool idle = kind == 0 || kind == 2 || (ga && (strncmp(ga, "wait", 4) == 0 || strncmp(ga, "twait", 5) == 0));
        sIdle[kind] = idle ? 1 : -1;
        if (gIdleTrace) fprintf(stderr, "fe10: map motion %d \"%s\": %s\n", kind, ga ? ga : "", idle ? "idle" : "other");
    }
    return sIdle[kind] > 0;
}
} // namespace
extern "C" float fe10_map_idle_step(int kind) {
    if (gIdleTrace) idleKind(kind);
    return gIdleStep != 1.f && idleKind(kind) ? gIdleStep : 1.f;
}
extern "C" long long fe10_calm_time(void) { return OSGetTime() - gCalmLag; }
extern "C" int fe10_calm_frames(void) { return gameTimeCounterGet() - gCalmLagFrames; }
extern "C" int fe10_calm_tick(void) { return gCalmTick; }
static float gCalmRate = 1.f;
extern "C" float fe10_calm_rate(void) { return gCalmRate; }
extern "C" void fe10_calm_step(void* actor) {
    if (gIdleStep == 1.f || gBattleScene) {
        gAnimClockAdvance(actor);
        return;
    }
    float dt = animTimeScaleGet();
    animTimeScaleSet(dt * gIdleStep);
    gCalmRate = gIdleStep;
    gAnimClockAdvance(actor);
    gCalmRate = 1.f;
    animTimeScaleSet(dt);
}

extern "C" {
/* mods.cpp badge: Y on the map just switched the danger zone; 0 = none */
int fe10_danger_badge(char* buf, int n) {
    if (nowMs() - gDangerBadgeUntilMs.load() >= 0) return 0;
    snprintf(buf, n, "Danger zone %s", fe10_setting_bool("map.danger_zone", 0) ? "on" : "off");
    return 1;
}
void fe10_talk_end(void);
/* THP player (rI fn_thp.h): opened, state 2 = playing; play flag bit 0 = endless background */
extern uint8_t lbl_80420420[];
static bool movieRuns(void) {
    int open;
    memcpy(&open, lbl_80420420 + 0xA0, 4);
    return open && lbl_80420420[0xA4] == 2 && !(lbl_80420420[0xA6] & 1);
}
/* gx/mods frame (game thread): settings into the cache, clock factor for the current scene */
float fe10_gameplay_frame(void) {
    fe10_input_set_movie(movieRuns());   /* movies play at normal speed */
    idleFrame();
    int dangerBefore = gCfg.danger;
    bool first = gCfgGen.load() == 0;
    refresh();
    const Cfg& c = gCfg;
    /* danger zone switched: redraw the marked area as the game does after marking a unit
       (inputDispatchForNode), but only on the free map cursor of the player phase (the rebuild reuses
       the range layers of a selected unit) */
    static bool sDangerDirty;
    if (!first && c.danger != dangerBefore) sDangerDirty = true;
    if (sDangerDirty) {
        static const uint32_t kMain[] = {0x80379FA8}, kBusy[] = {0x8037AF80, 0x8037A1E8};  /* E_BMapMain; E_BattleSeq, E_BMapMenuSeq */
        if (!procRunning(kMain, 1)) sDangerDirty = false;   /* no map: the next map builds it anyway */
        else if (lbl_803CAB38[0x11] == 0 && !(lbl_804CB700 & 0x400) && !gTalkHash && !procRunning(kBusy, 2)) {
            mapUnitsAndFogRefresh(lbl_803EC898);
            sDangerDirty = false;
        }
    }
    if (gTalkHash && *(const uint32_t*)lbl_804181AC == 0) fe10_talk_end();   /* Talk.proc gone */
    static const uint32_t kBattle[] = {0x8038224C};                 /* E_BMainSeq2 */
    static const uint32_t kWindows[] = {0x8038862C, 0x803886A0};    /* E_ExpWindow, E_GrowSeq */
    static const uint32_t kMap[] = {0x80379FA8};                    /* E_BMapMain */
    gEnemyPhase = lbl_803CAB38[0x11] != 0 && procRunning(kMap, 1);
    bool battle = procRunning(kBattle, 1), windows = procRunning(kWindows, 2);
    gBattleScene = battle;
    float f = 1.f;
    int every = 1;
    if (!gTalkHash) {   /* text on screen: never faster */
        if (battle) f = c.battle;
        else if (windows) f = c.windows;
        if (gEnemyPhase && c.enemy > f) {
            f = c.enemy;
            /* draw about 60 frames a second (not during battle scenes: their screen effects copy
               the picture of earlier frames) */
            if (f >= 3.f && !battle) every = (int)(f + 0.5f);
        }
    }
    fe10_gfx_set_scene_render_every(fe10_input_turbo() ? 1 : every);
    return f;
}

/* the game's Unit, or a fighter, which starts with a copy of one: army at +0xF4 (32-bit slot), its number at +8 */
static bool playersUnit(const void* unit) {
    const uint32_t army = unit ? *(const uint32_t*)((const char*)unit + 0xF4) : 0;
    return army && *((const uint8_t*)fe10_p32(army) + 8) == 0;
}
int fe10_ironman_active(void);   /* ironman.cpp */
int fe10_rule_casual(void) { return cfg().casual && !fe10_ironman_active(); }
int fe10_rule_exp(const void* unit, int exp) {
    const int e = playersUnit(unit) ? exp * cfg().exp : exp;
    return e > 100 ? 100 : e;
}
int fe10_rule_weapon_exp(const void* unit, int gain) { return playersUnit(unit) ? gain * cfg().weaponExp : gain; }
int fe10_rule_unbreakable(const void* unit) { return cfg().unbreakable && playersUnit(unit); }
int fe10_rule_bow_penalty(int penalty) { return penalty * cfg().bowPercent / 100; }
int fe10_rule_enemy_level(void) { return cfg().enemyLevel; }
int fe10_rule_enemy_growth(int stat, int growth) {
    static const int kind[8] = {0, 1, 1, 2, 2, 2, 3, 3};   /* HP | Str Mag | Skl Spd Lck | Def Res */
    if (stat < 0 || stat > 7 || growth <= 0) return growth;   /* what a class never learns stays so */
    const int g = growth + cfg().enemyGrowth[kind[stat]];
    return g < 0 ? 0 : g > 255 ? 255 : g;
}
int fe10_rule_boss_stats(signed char stats[8]) {
    for (int i = 0; i < 8; i++) stats[i] = (signed char)(i ? cfg().bossStats : cfg().bossHp);
    return cfg().bossHp || cfg().bossStats;
}
int fe10_hard_help(int which) { return which >= 0 && which < 3 && cfg().hard[which]; }
int fe10_gamespeed(int mode) { return cfg().mapFast ? 2 : mode; }
int fe10_animopt(int mode) {
    int a = cfg().anims;
    return a ? a : mode;
}
int fe10_text_instant(void) { return cfg().instant; }
int fe10_danger_zone(void) { return cfg().danger; }
/* rL mapTerrainOverlayDrawSetup / mapTerrainOverlayDraw: colour register 4 of the marked-area pass (game: 0xFF6000) */
int fe10_danger_rgb(unsigned char* rgb) {
    const Cfg& c = cfg();
    if (!c.danger || !c.dangerRgb) return 0;
    rgb[0] = c.dangerRgb >> 16; rgb[1] = c.dangerRgb >> 8; rgb[2] = c.dangerRgb;
    return 1;
}
/* free map cursor, Wii B (Y) tapped alone (rC2 inputDispatchForNode): switch the global danger zone like
   the mod menu does (saved; fe10_gameplay_frame redraws the marked area next frame) */
int fe10_map_danger_toggle(void) {
    int on = !fe10_setting_bool("map.danger_zone", 0);
    fe10_setting_set("map.danger_zone", on ? "on" : "off");
    fe10_settings_save();   /* the next fe10_gameplay_frame sees the change and redraws */
    gDangerBadgeUntilMs = nowMs() + 1500;
    fprintf(stderr, "fe10: danger zone %s (Y)\n", on ? "on" : "off");
    return on;
}
int fe10_treasure_sure(void) {
    int r = cfg().sure;
    if (r && getenv("FE10_TRACE_HIDDEN")) fprintf(stderr, "fe10: hidden: sure dig\n");
    return r;
}

/* a conversation starts (talkOpenByName / talkOpenById) or continues with a new text (talkTextSetById) */
void fe10_talk_begin(const char* text) {
    {
    std::lock_guard lk{gReadMu};
    loadRead();
    if (gTalkHash) addRead(gTalkHash);   /* the previous text of the same conversation was shown */
    gTalkHash = text && *text ? fnv(text) : 0;
    gTalkWasRead = gTalkHash && gRead.count(gTalkHash);
    gPageChars = 0;
    if (getenv("FE10_TRACE_TALK"))
        fprintf(stderr, "fe10: talk %016llx %s (%zu read)\n", (unsigned long long)gTalkHash,
                gTalkWasRead ? "read" : "new", gRead.size());
    }
    fe10_scripts_talk(text);   /* observers only, outside the lock */
}
/* the conversation ends (TalkEnd, procTalkDtor) */
void fe10_talk_end(void) {
    std::lock_guard lk{gReadMu};
    loadRead();
    if (gTalkHash) addRead(gTalkHash);
    gTalkHash = 0;
    gTalkWasRead = false;
}
/* messageSkipReadyUpdate: skip the conversation as if the skip button was pressed */
int fe10_talk_autoskip(void) { return cfg().skipRead && gTalkWasRead; }

void fe10_text_char(void) { gPageChars++; }
/* messageCmdKeyWaitFade ([A] button wait): the wait proc's timeout (0 = wait for the button) */
int fe10_text_auto_wait(int timeout) {
    int n = gPageChars;
    gPageChars = 0;
    int m = cfg().autoMode;
    if (timeout || !m) return timeout;
    static const int kBase[] = {0, 75, 45, 20}, kPer[] = {0, 5, 4, 2};   /* frames, frames per char */
    int w = kBase[m] + kPer[m] * n + 1;
    if (getenv("FE10_TRACE_TALK")) fprintf(stderr, "fe10: talk page %d chars, auto %d frames\n", n, w - 1);
    return w;
}
}

/* ===== Hidden items (settings.ini map.hidden_items, docs/port/MODS.md "Hidden items")
   Buried treasures are script events: kind 4 (area x0,y0,x1,y1,army,flag) whose flag name starts
   with the Shift-JIS text "埋宝" (e.g. 埋宝１); the body calls GetRndTreasure(item, flag), which
   sets the flag. An event fires only while its flag is not set, so the tiles of every such event
   whose flag is unset are the ones still holding a treasure. mapTerrainOverlayDraw (marked tiles)
   asks per tile through fe10_hidden_tile(). */
extern "C" void* scriptNodeNext(void*);
extern "C" const char* scriptNodeStringAt(void*, int);
extern "C" uint32_t stringHash(const char*);
extern "C" uint8_t* lbl_804CB6A0;
extern "C" int scriptSet(const char* name);   /* script command "set" */   /* first loaded script (CmbFile, +0x1c next as 32-bit) */
namespace {
bool flagSet(const char* name) {
    uint32_t h = stringHash(name);
    const uint8_t* t = lbl_803CAB38;
    for (int i = 0; i < 0x80; i++) {
        if (*(const uint32_t*)(t + 0x344 + i * 4) != h) continue;
        const char* n = (const char*)fe10_p32(*(const uint32_t*)(t + 0x144 + i * 4));
        if (strcmp(n, name) == 0) return (t[0x544 + (i >> 3)] >> (i & 7)) & 1;
    }
    return false;
}
}
extern "C" {
int fe10_hidden_begin(uint8_t mask[64 * 64]) {
    if (!cfg().hidden) return 0;
    memset(mask, 0, 64 * 64);
    static int sCnt;
    sCnt++;
    bool sTrace = getenv("FE10_TRACE_HIDDEN") && sCnt % 600 == 1;
    /* test: FE10_HID_TEST_SET=N sets the flag 埋宝２ through the script command "set" (scriptSet,
       what GetRndTreasure calls on a successful dig) at the N-th marked-tile draw */
    static const char* sTest = getenv("FE10_HID_TEST_SET");
    if (sTest && sCnt == atoi(sTest)) {
        scriptSet("\x96\x84\x95\xf3\x82\x51");
        fprintf(stderr, "fe10: hidden: test set 埋宝２ at draw %d\n", sCnt);
    }
    if (sTrace) {
        for (const uint8_t* f = lbl_804CB6A0; f; f = (const uint8_t*)fe10_p32(*(const uint32_t*)(f + 0x1c)))
            fprintf(stderr, "fe10: hidden: script %.4s %.24s\n", (const char*)f, (const char*)f + 4);
    }
    int n = 0, w = *(int*)lbl_803EC898, h = *(int*)(lbl_803EC898 + 4);
    for (uint8_t* e = (uint8_t*)scriptNodeNext(NULL); e; e = (uint8_t*)scriptNodeNext(e)) {
        if (e[0xC] != 4) continue;
        const char* name = scriptNodeStringAt(e, *(uint16_t*)(e + 0x1e));
        if (!name || memcmp(name, "\x96\x84\x95\xf3", 4) != 0) continue;
        if (sTrace) fprintf(stderr, "fe10: hidden ev %d,%d-%d,%d army %d set %d\n", *(int16_t*)(e + 0x14), *(int16_t*)(e + 0x16), *(int16_t*)(e + 0x18), *(int16_t*)(e + 0x1a), *(int16_t*)(e + 0x1c), flagSet(name));
        if (flagSet(name)) continue;
        int x1 = *(int16_t*)(e + 0x14), y1 = *(int16_t*)(e + 0x16), x2 = *(int16_t*)(e + 0x18), y2 = *(int16_t*)(e + 0x1a);
        if (x2 <= 0) x2 = w - 1 - x2;
        if (y2 <= 0) y2 = h - 1 - y2;
        for (int y = y1; y <= y2; y++)
            for (int x = x1; x <= x2; x++)
                if (x >= 0 && y >= 0 && x < 64 && y < 64) { mask[y * 64 + x] = 1; n++; }
    }
    static int sLast = -1;
    if (n != sLast && getenv("FE10_TRACE_HIDDEN")) fprintf(stderr, "fe10: hidden items: %d tiles\n", n);
    sLast = n;
    return n;
}
}

/* ---- mod option ui.prep_portraits (default on, 2026-11-25): the unit panel of the base
   Items / Skills screens (rI unitInfoPanelDraw) shows the unit's portrait instead of the turning 3D
   map model. Called inside the panel's draw (widget transform set, after its texts); the
   portrait is clipped to the left part of the panel (the diamond), head and shoulders.
   Returns 1 when it drew (the caller then skips the model). ---- */
#include "fe10/host.h"
extern "C" {
const char* unitPortraitNameByPerson(void* unit);                     /* face name of a unit */
void* portraitCardCreate(const char* name, unsigned flags);     /* face object (one of 8 slots) */
void faceDrawWithMouthAndEyes(int x, int y, int alpha, void* face);   /* draw it, (x, y) = bottom centre */
void faceReleaseAlt(void* face);                            /* release the slot */
uint32_t* uiNodeMapPoint(void* widget, int16_t* in, int16_t* out);   /* widget -> screen point */
void uiWindowApplyScissor(void* p, void* rect);                   /* clip callback: rect = 2 screen points */
void gfxSetStateCallback(int fn, int arg);
void gfxClearStateCallback(void);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(float);
int fe10_prep_portrait(void* unit, void* widget, int w, int h) {
    if (!fe10_setting_bool("ui.prep_portraits", 1) || !unit) return 0;
    const char* name = unitPortraitNameByPerson(unit);
    if (!name) return 0;
    void* f = portraitCardCreate(name, 0);
    if (!f) return 0;
    static const int cw = getenv("FE10_PP_W") ? atoi(getenv("FE10_PP_W")) : 0x78;   /* clip width */
    static const int dy = getenv("FE10_PP_Y") ? atoi(getenv("FE10_PP_Y")) : 0x4C;   /* bottom below the panel (plus the face offset) */
    (void)w;
    /* clip rect in game memory: the 2D queue reads it when the frame is drawn */
    static int16_t* rect = (int16_t*)fe10_alloc(16, 16);
    rect[0] = 4; rect[1] = 2; rect[2] = (int16_t)cw; rect[3] = (int16_t)(h - 2);
    uiNodeMapPoint(widget, &rect[0], &rect[0]);
    uiNodeMapPoint(widget, &rect[2], &rect[2]);
    gfxStateBegin();
    gfxSetStateCallback((int)fe10_c32((const void*)uiWindowApplyScissor), (int)fe10_c32(rect));
    gfxDepthAdd(-0.5f);
    gfxStateEnd();
    /* per-face vertical offset of the face record (+0x26, big-endian file data), as the
       game's own list panel uses it (rI baseUnitSkillListDraw) */
    const uint8_t* fr = (const uint8_t*)fe10_p32(*(const uint32_t*)((const uint8_t*)f + 0x34));
    int16_t off = fr ? (int16_t)((fr[0x26] << 8) | fr[0x27]) : 0;
    if (getenv("FE10_PP_TRACE")) fprintf(stderr, "fe10: portrait %s off %d (native %d)\n", name, off, fr ? *(const int16_t*)(fr + 0x26) : 0);
    faceDrawWithMouthAndEyes(cw / 2, h + dy + off, 0xFF, f);
    gfxStateBegin();
    gfxDepthAdd(0.5f);
    gfxClearStateCallback();
    gfxStateEnd();
    faceReleaseAlt(f);
    return 1;
}
}
