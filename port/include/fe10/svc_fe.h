/* Fire Emblem domain services of the mod platform, read-only (see fe10/svc.h for the
   registry and the contract). Implementation: port/mods/fe_*.cpp (fe_common.hpp).
   Both services are registered by fe10_fe_services_init (the script runtime calls it). */
#ifndef FE10_SVC_FE_H
#define FE10_SVC_FE_H

#include "fe10/svc.h"

#ifdef __cplusplus
extern "C" {
#endif

void fe10_fe_services_init(void);

/* ---- fe10.data 1.0: the game's data tables, read-only ----
   The runtime tables the game builds from FE10Data.cms. They do not exist until the game has
   loaded that file (some frames after start): until then count is 0 and every lookup fails.
   Records are numbered from 1, as the game's own accessors do. Field names are lower_snake_case;
   an array field is one name per element (growth_hp ... growth_res, weapon_ranks_rt_1 ...).
   Names ending in _rt are the game's transformed value (an index, a bit mask, a rank EXP),
   not the file's text. 64-bit attribute flags are two 32-bit numbers (flags_hi, flags_lo).
   Strings are the game's own bytes (Shift-JIS; IDs are ASCII). */
enum { FE10_DATA_PERSON = 0, FE10_DATA_JOB = 1, FE10_DATA_ITEM = 2, FE10_DATA_TABLES };
/* Read-only tables beyond person, job and item (the fe10.data tables of lot A1: skill, terrain,
   supports "reliance", bonds "kizna", weapon triangle "sukumi", biorhythm). They answer through
   the same count/find/fields/string_fields/number/string; `set` refuses them. Records from 1.
   FE10_DATA_RELIANCE_PARTNER is every partner entry of every support record, flattened. */
enum {
    FE10_DATA_SKILL = FE10_DATA_TABLES,
    FE10_DATA_TERRAIN,
    FE10_DATA_RELIANCE,
    FE10_DATA_RELIANCE_PARTNER,
    FE10_DATA_RELIANCE_PARAM,
    FE10_DATA_KIZNA,
    FE10_DATA_TRIANGLE,
    FE10_DATA_BIO,
    FE10_DATA_BIO_PARAM,
    FE10_DATA_TABLES_ALL
};
typedef struct Fe10DataService {
    Fe10ServiceHeader header;
    int (*count)(int table);                /* records; 0 until the tables are loaded */
    int (*find)(int table, const char* id); /* 1-based index of "PID_..." / "JID_..." / "IID_...", 0 = none */
    const char* const* (*fields)(int table);        /* NULL-terminated list of numeric field names */
    const char* const* (*string_fields)(int table); /* NULL-terminated list of string field names */
    /* FE10_NOT_FOUND: no such record or tables not loaded; FE10_INVALID_ARGUMENT: unknown table or field */
    Fe10Result (*number)(int table, int index, const char* field, double* out);
    /* FE10_NOT_FOUND also when the record has no string in that field (the game's slot is null).
       The text is valid while the tables are loaded. */
    Fe10Result (*string)(int table, int index, const char* field, const char** out);
    /* since 1.1: writes one plain numeric field of the runtime table (not the file: it lasts
       until the game reloads the tables). Only person base_* growth_* level con authority;
       job base_* cap_* growth_* promo_gain_* move con skill_capacity; item might hit crit weight
       uses wexp range_min range_max price_per_use stat_bonus_* growth_bonus_*. FE10_INVALID_ARGUMENT
       for any other field, an unknown table, or a value that is not an integer in the field's
       own width and sign; FE10_NOT_FOUND for no such record. */
    Fe10Result (*set)(int table, int index, const char* field, double value);
    /* since 1.3 (lot A2): flag, reference and text writes of person/job/item records. Like `set`
       they change the runtime table only; docs/port/SERVICES.md "fe10.data writes (lot A2)".
       flag_mask: the bits of a flag field a script may change (item flags_hi, flags_lo,
       effective_vs_rt; job class_types_rt), FE10_INVALID_ARGUMENT for any other field. */
    Fe10Result (*flag_mask)(int table, const char* field, uint32_t* out);
    /* new = (old & ~clear) | set. FE10_INVALID_ARGUMENT when a bit of `set` or `clear` is outside
       the mask or in both; FE10_NOT_FOUND for no such record. */
    Fe10Result (*set_flags)(int table, int index, const char* field, uint32_t set, uint32_t clear);
    /* Job prev_job / next_job / alt_job (id "JID_..."), person or job skill_1..skill_18 (id
       "SID_..."): stores the game's own pointer to that existing record. id NULL clears the field.
       FE10_INVALID_ARGUMENT: other field, unknown id, a prev/next chain that would loop, a skill
       already in another slot of the record. FE10_NOT_FOUND: no such record. */
    Fe10Result (*set_ref)(int table, int index, const char* field, const char* id);
    /* name_msg / help_msg of a person, job or item: points the field at a copy of `text` (1 to 63
       printable ASCII bytes, no space) at a stable Wii address. FE10_ERROR when the pool of new
       texts is full (256 texts, 16 KiB). */
    Fe10Result (*set_text)(int table, int index, const char* field, const char* text);
} Fe10DataService;
#define FE10_DATA_SERVICE "fe10.data"

/* ---- fe10.game 1.0: where the game is ---- */
typedef struct Fe10GameState {
    int tablesLoaded;
    int chapter; /* GameData chapter id */
    int phase;   /* 0 player, 1 enemy, 2 allied, 3 other */
    int turn;
} Fe10GameState;
typedef struct Fe10GameService {
    Fe10ServiceHeader header;
    void (*state)(Fe10GameState* out);
} Fe10GameService;
#define FE10_GAME_SERVICE "fe10.game"

/* ---- fe10.units 1.0: the units of the current map, read-only ----
   Unit numbers 1..254 (the game's own numbering, slot + 1). An empty slot is FE10_NOT_FOUND.
   Numbers: side (army id, -1 without one), level, exp, hp, x, y, flags_hi, flags_lo (the
   unit's 64-bit flags, high word first), gain_hp .. gain_res. Strings: pid, jid.
   The inventory has 7 slots. */
typedef struct Fe10UnitItem {
    const char* iid; /* valid while the tables are loaded */
    int uses;
    int flags;
} Fe10UnitItem;
typedef struct Fe10UnitsService {
    Fe10ServiceHeader header;
    int (*count)(void); /* number of unit slots (254) */
    const char* const* (*fields)(void);
    const char* const* (*string_fields)(void);
    Fe10Result (*number)(int unit, const char* field, double* out);
    Fe10Result (*string)(int unit, const char* field, const char** out);
    Fe10Result (*item)(int unit, int slot /* 1..7 */, Fe10UnitItem* out); /* NOT_FOUND: empty slot */
    int (*at)(int x, int y); /* unit number on a tile, 0 = none or outside the map */
    /* since 1.1: the only writes: "hp" (integer 0..127) and "exp" (integer 0..99) of an occupied
       slot. FE10_INVALID_ARGUMENT for an empty slot, another field, or a value that is not an
       integer in range. */
    Fe10Result (*set)(int unit, const char* field, double value);
    /* since 1.2: set also takes gain_hp .. gain_res (integer -128..127).
       set_item_uses: inventory slot 1..7 as stored (not compacted) that holds an item, uses 0..255 */
    Fe10Result (*set_item_uses)(int unit, int slot, double uses);
    /* since 1.3: the unit's current stats as the game computes them for its status screen and
       battles (rH fn_801237EC .. fn_8012408C: person and job bases, gains, job caps, the
       laguz doubling, equipped and carried item bonuses, auras, biorhythm, difficulty bonus).
       Pure reads, game thread only. Order: FE10_UNIT_STAT_* below. FE10_NOT_FOUND for an empty
       slot or a unit whose person or job is not a record of the tables. */
    Fe10Result (*stats)(int unit, int out[10]);
} Fe10UnitsService;
enum {
    FE10_UNIT_STAT_HP_MAX, FE10_UNIT_STAT_STR, FE10_UNIT_STAT_MAG, FE10_UNIT_STAT_SKL,
    FE10_UNIT_STAT_SPD, FE10_UNIT_STAT_LCK, FE10_UNIT_STAT_DEF, FE10_UNIT_STAT_RES,
    FE10_UNIT_STAT_MOV, FE10_UNIT_STAT_CON, FE10_UNIT_STAT_COUNT
};
#define FE10_UNITS_SERVICE "fe10.units"

/* ---- fe10.map 1.0: the battle map ----
   Tiles are x (0..w-1), y (0..h-1). Before a map is loaded the size is 0 x 0. */
typedef struct Fe10MapService {
    Fe10ServiceHeader header;
    void (*size)(int* w, int* h);
    int (*terrain)(int x, int y); /* terrain id, -1 outside the map */
    int (*unit)(int x, int y);    /* unit number, 0 = none */
} Fe10MapService;
#define FE10_MAP_SERVICE "fe10.map"

/* ---- fe10.rng 1.0: the game's random number generator, read-only ----
   The state only; no draw function, a script cannot advance the game's stream. */
typedef struct Fe10RngState { int a, b, c; } Fe10RngState; /* the three u16 words */
typedef struct Fe10RngService {
    Fe10ServiceHeader header;
    void (*state)(Fe10RngState* out);
} Fe10RngService;
#define FE10_RNG_SERVICE "fe10.rng"

/* ---- battle stats of a combatant (fn_800282A0's BU), for the fe10.battle forecast hook ----
   Not a service: accessors the script runtime calls with the BU pointers the game hands to
   fe10_scripts_forecast. Nine s16 fields of the BU at +0x448..+0x458, named as the game's code
   uses them (see docs/port/SCRIPTING.md): attack, defense, speed, hit, avoid, hit_rate,
   crit, crit_avoid, crit_rate. */
enum { FE10_FORECAST_FIELDS = 9 };
const char* fe10_fe_forecast_name(int field);                /* NULL outside 0..8 */
int fe10_fe_forecast_unit(const void* bu);                    /* unit number 1..254, 0 = none or not a Battle BU */
int fe10_fe_forecast_get(const void* bu, int field, int* out); /* 1 = ok */
int fe10_fe_forecast_set(void* bu, int field, double value);   /* 1 = written; integer in -32768..32767 only */
int fe10_fe_bu_hp(const void* bu, int* out);                   /* current HP byte of a Battle BU (+0x114); 1 = ok */

/* ---- event scripts (.cmb function headers in the game window, docs/formats/maps_events.md 4.1) ---- */
typedef struct Fe10EventInfo {
    int kind;        /* trigger kind, header +0x0C (0 = plain function) */
    int index;       /* index in its script's function table, header +0x10 */
    char script[21]; /* the owning script's own file name (char[20] at +0x04), "" when unreadable */
} Fe10EventInfo;
int fe10_fe_event_info(const void* header, Fe10EventInfo* out); /* 1 = ok: a header inside MEM1/MEM2 */

#ifdef __cplusplus
}
#endif

#endif
