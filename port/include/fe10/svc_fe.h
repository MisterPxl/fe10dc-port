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
typedef struct Fe10UnitSkill {
    const char* sid; /* valid while the tables are loaded */
    int kind;        /* slot byte +4 (2 for skills added by scrolls, events and the base menu) */
    int flags;       /* slot byte +5 (1: skill +0x20 is 0; 2: costs no capacity) */
    int capacity;    /* skill +0x1E */
    int visible;     /* skill +0x1F (counted in the limit of 6) */
} Fe10UnitSkill;
typedef struct Fe10UnitSupport {
    const char* pid; /* the partner's person ID */
    int points;      /* Unit +0x300 + index - 1 */
    int level;       /* unitSupportRankAt: 0 none, 1 C, 2 B, 3 A */
} Fe10UnitSupport;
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
       battles (rH unitEffectiveMaxHp .. unitEffectiveMovement: person and job bases, gains, job caps, the
       laguz doubling, equipped and carried item bonuses, auras, biorhythm, difficulty bonus).
       Pure reads, game thread only. Order: FE10_UNIT_STAT_* below. FE10_NOT_FOUND for an empty
       slot or a unit whose person or job is not a record of the tables. */
    Fe10Result (*stats)(int unit, int out[10]);
    /* since 1.4 (items, skills, supports; docs/port/SCRIPTING.md "fe10.units"). The writes that
       call game code need the free player-phase map cursor (no battle, menu, move range or
       conversation): FE10_UNAVAILABLE otherwise. Game thread only.
       give_item: the game's add path (itemSlotInitByName + unitAddItemAndEquip, auto-equip when nothing is
       equipped); uses -1 = the item's maximum, else 0..255. *slot = the stored slot 1..7.
       FE10_ERROR when the inventory is full, FE10_INVALID_ARGUMENT for an unknown IID. */
    Fe10Result (*give_item)(int unit, const char* iid, int uses, int* slot);
    /* take_item: unitRemoveItemSlot (clears the slot, compacts the inventory). */
    Fe10Result (*take_item)(int unit, int slot);
    /* equip: unitEquipItem (weapon or staff: unitEquipWeapon, accessory: unitEquipStaff) after the game's
       own usability check unitCanUseItem. FE10_ERROR when the unit cannot equip it (nothing changed).
       *now = the item's slot afterwards: the game moves an equipped weapon to slot 1 (unitMoveItemToFront). */
    Fe10Result (*equip)(int unit, int slot, int* now);
    /* skill: list slot 1..18 as stored (Unit +0x12C). FE10_NOT_FOUND: empty slot. */
    Fe10Result (*skill)(int unit, int slot, Fe10UnitSkill* out);
    /* capacity unitSkillCapacityMax (job +0xF7, laguz gauge bonus), used skillTableCapacityUsed */
    Fe10Result (*skill_capacity)(int unit, int* capacity, int* used);
    /* add_skill: skillTableAddRecord(list, skill, 2, 0) then skillTableCompact, as the skill scroll does, after
       the checks of FE10_ADD_SKILL_*; FE10_ERROR with *reason set when one refuses. */
    Fe10Result (*add_skill)(int unit, const char* sid, int* reason);
    /* remove_skill: skillTableRemoveKey then skillTableCompact, as the base skill menu does. FE10_NOT_FOUND
       when the unit does not have it. */
    Fe10Result (*remove_skill)(int unit, const char* sid);
    /* support partners of the unit's person (RelianceData), -1 for an empty unit slot */
    int (*support_count)(int unit);
    /* support: partner index 1..support_count. FE10_NOT_FOUND past the end. */
    Fe10Result (*support)(int unit, int index, Fe10UnitSupport* out);
    /* set_support_points: the point byte Unit +0x300 + index - 1, integer 0..255 */
    Fe10Result (*set_support_points)(int unit, int index, double points);
    /* since 1.5 (move, spawn, remove; docs/port/SCRIPTING.md "fe10.units", evidence in
       docs/port/SERVICES.md). Same state rule as 1.4: the free player-phase map cursor, else
       FE10_UNAVAILABLE; a battle map must be loaded. Game thread only. Each call ends with the
       game's own refresh: mapUnitsAndFogRefresh (unit, fog and danger layers), unitsRefreshMapPositionsActiveArmies (map objects
       placed), fogBufferRebuild (fog texture).
       move: a unit of sides 0..3 to a tile of the map, as the event builtin UnitSetPos
       (scriptUnitSetPos: unitSetTilePosition + the refresh). FE10_ERROR with *reason (FE10_MOVE_*) for a tile
       outside the playable rectangle (Map +8..+0xB, mapGridBuildFromScenery), the unit's own tile, a tile another unit stands on (unitFindAtTile, hidden units included) or a
       tile the unit's job cannot enter (mapMoveCostGridBuildForUnit cost table). */
    Fe10Result (*move)(int unit, int x, int y, int* reason);
    /* spawn: a new unit of person PID (job JID, NULL or "" = the person's own) on side 0..3 at a
       free tile, through the reinforcement path of the dispos loader (disposSpawnFromObject / Spawn:
       free-pool unit lbl_804CB814[4], unitMoveToStateList, unitInitFromSpawnRecord from a dispos record built in
       host memory, unitSetAiFromSpawnRecord, the model unitModelStart). level 0 = the person's own. No items;
       default AI per side (SCRIPTING.md). Side 0: FE10_ERROR when the person already has a unit
       (the loader moves it instead). *unit = the new unit number. FE10_ERROR with *reason as
       move for the tile, reason 0 when no free unit is left. */
    Fe10Result (*spawn)(const char* pid, const char* jid, int side, int x, int y, int level, int* unit,
                        int* reason);
    /* remove: the event builtin UnitEscape (scriptUnitEscape: unitLeaveField + refresh). A player unit
       leaves the map for side 5 (escaped, still in the army); any other unit goes back to the free
       pool. A rescued partner is dropped on the tile first (unitLeaveField). */
    Fe10Result (*remove)(int unit);
} Fe10UnitsService;
enum { /* move / spawn reasons */
    FE10_MOVE_OK, FE10_MOVE_SAME_TILE, FE10_MOVE_OCCUPIED, FE10_MOVE_IMPASSABLE, FE10_MOVE_OUTSIDE
};
enum { /* add_skill reasons */
    FE10_ADD_SKILL_OK, FE10_ADD_SKILL_ALREADY, FE10_ADD_SKILL_NO_SLOT, FE10_ADD_SKILL_CAPACITY,
    FE10_ADD_SKILL_VISIBLE
};
enum {
    FE10_UNIT_STAT_HP_MAX, FE10_UNIT_STAT_STR, FE10_UNIT_STAT_MAG, FE10_UNIT_STAT_SKL,
    FE10_UNIT_STAT_SPD, FE10_UNIT_STAT_LCK, FE10_UNIT_STAT_DEF, FE10_UNIT_STAT_RES,
    FE10_UNIT_STAT_MOV, FE10_UNIT_STAT_CON, FE10_UNIT_STAT_COUNT
};
#define FE10_UNITS_SERVICE "fe10.units"

/* ---- fe10.map 1.1: the battle map (1.0 read-only; 1.1 adds writes and state) ----
   Tiles are x (0..w-1), y (0..h-1). Before a map is loaded the size is 0 x 0. */
/* map object list entry (lbl_803CB770): 8 bytes {s8 x, s8 y, u8 type, s8 ext, u8 data[4]} */
typedef struct Fe10MapObject { int x, y, type, ext; int data[4]; } Fe10MapObject;
/* one unit record of a dispos group (docs/formats/maps_events.md, tools/formats/dispos.py) */
typedef struct Fe10DisposUnit {
    int serial, flags, x, y, x_end, y_end, level, army;
    const char* pid;
    const char* jid;
    const char* items[7]; /* NULL = empty slot */
} Fe10DisposUnit;
typedef struct Fe10MapService {
    Fe10ServiceHeader header;
    void (*size)(int* w, int* h);
    int (*terrain)(int x, int y); /* terrain id, -1 outside the map */
    int (*unit)(int x, int y);    /* unit number, 0 = none */
    /* ---- 1.1 (lot C of docs/port/DOMAIN_SERVICES_PLAN.md): writes and state, docs/port/SCRIPTING.md fe10.map.
       Game thread only, on a loaded battle map; FE10_UNAVAILABLE without one. Grids are 64 x 64
       bytes, x + y * 64, as the game's own layers. */
    /* Terrain override of a tile through the game's own list (SetTerrData, trap type 0x11), then
       the game rebuilds the tactical grid (sceneryRefreshTerrainAfterChange). id 0..198, or -1 to remove the override.
       No visual change. */
    Fe10Result (*set_terrain)(int x, int y, int id);
    /* The game's move and attack range of a unit (unitMoveRangeComputeWithExtras, the range display), the map's
       state restored after: bit 0 = the unit can move there, bit 1 = it can attack there. */
    Fe10Result (*range)(int unit, uint8_t out[4096]);
    /* range of every unit of army `side` (0..3) that stands on the map, ORed. */
    Fe10Result (*danger)(int side, uint8_t out[4096]);
    int (*fog)(void);             /* fog-of-war mode 0..3 (lbl_804CB830), -1 without a map */
    int (*visible)(int x, int y); /* 1 visible, 0 hidden by fog, -1 outside the map */
    Fe10Result (*set_fog)(int mode); /* the game's SetSight (scriptSetSight), mode 0..3 */
    int (*object_count)(void);    /* entries of the map object list (lbl_803CB770) */
    Fe10Result (*object)(int index, Fe10MapObject* out); /* entry 0..count-1 */
    int (*door)(int x, int y);    /* -1 no door object on the tile, 0 closed, 1 open (type 0x21) */
    Fe10Result (*set_door)(int x, int y, int open); /* InstantDoorOpen / InstantDoorClose */
    int (*chest)(int x, int y);   /* -1 no chest object, 0 closed, 1 opened (type 0x23) */
    Fe10Result (*set_chest)(int x, int y, int open); /* TBoxOpen; closing as the rewind does */
    /* Unit `index` (0-based) of a loaded placement group ("bmap0101_teki_h"): returns the group's
       unit count and fills `out` when index is in range; -1 when no such group is loaded. Strings
       point into game memory and are valid during the call only. */
    int (*dispos)(const char* group, int index, Fe10DisposUnit* out);
} Fe10MapService;
#define FE10_MAP_SERVICE "fe10.map"

/* ---- fe10.map on_deploy (port/mods/fe_deploy.cpp) ----
   A unit's deployment record in memory form, as the game reads it from a dispos group (end of
   rP spawnRecordRead). Items and skills are ID strings, with the disc's options ("IID_HERB/D": the
   unit drops it). */
typedef struct Fe10DeployUnit {
    int serial, flags;               /* read only */
    int army, level, x, y, x_end, y_end, gauge;
    int stat_mod[8];                 /* HP Str Mag Skl Spd Lck Def Res, added to the unit's own */
    const char* pid;
    const char* jid;                 /* NULL: the person's own class */
    const char* items[7];            /* NULL = empty slot */
    const char* skills[5];
} Fe10DeployUnit;
enum {
    FE10_DEPLOY_PID = 1, FE10_DEPLOY_JID = 2, FE10_DEPLOY_ARMY = 4, FE10_DEPLOY_LEVEL = 8, FE10_DEPLOY_X = 16,
    FE10_DEPLOY_Y = 32, FE10_DEPLOY_X_END = 64, FE10_DEPLOY_Y_END = 128, FE10_DEPLOY_GAUGE = 256,
    FE10_DEPLOY_STAT_MOD = 512, FE10_DEPLOY_ITEMS = 1024, FE10_DEPLOY_SKILLS = 2048
};
/* 1 = read; 0 for a record without a person. Strings are valid until the record is reused. */
int fe10_fe_deploy_get(const void* rec, Fe10DeployUnit* out);
/* Writes the fields named in `fields`, all or none: NULL on success, else the refused field. IDs
   must be records of the tables, army 0..3, level 0..40, tiles 0..63, gauge 0..30. */
const char* fe10_fe_deploy_set(void* rec, const Fe10DeployUnit* in, unsigned fields);
/* The person ID of an occupied unit slot 1..254, or NULL. */
const char* fe10_fe_unit_pid(int unit);

/* ---- fe10.rng 1.0: the game's random number generator, read-only ----
   The state only; no draw function, a script cannot advance the game's stream. */
typedef struct Fe10RngState { int a, b, c; } Fe10RngState; /* the three u16 words */
typedef struct Fe10RngService {
    Fe10ServiceHeader header;
    void (*state)(Fe10RngState* out);
    /* ---- 1.1 (lot F, docs/port/SCRIPTING.md "fe10.rng"). Game thread only. ----
       The mod stream: SplitMix64, one per mod, never the game's words. Its 8-byte state lives in
       the mod's fe10.save data under the name "fe10.rng", so it follows the save slots.
       attach: from now on the mod's stream is kept in rewind snapshots (call once at start).
       seed: sets the stream. next: its next 64-bit output (seeds from host entropy first when
       the mod has no stream). FE10_UNAVAILABLE for a stopped mod or one without save data,
       FE10_ERROR when the save data is full.
       advance: one draw on the game's own stream, the game's scriptGetRnd(n) (n 1..32767),
       result 0..n-1 in *out. Changes what the game draws next: a session that calls it no
       longer matches Dolphin (oracle.py). The first call of each mod logs that warning. */
    void (*attach)(Fe10Mod* mod);
    Fe10Result (*seed)(Fe10Mod* mod, uint64_t seed);
    Fe10Result (*next)(Fe10Mod* mod, uint64_t* out);
    Fe10Result (*advance)(Fe10Mod* mod, int n, int* out);
} Fe10RngService;
#define FE10_RNG_SERVICE "fe10.rng"

/* ---- battle stats of a combatant (battleStatsPrepare's BU), for the fe10.battle forecast hook ----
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

/* ---- lot D1: fe10.battle strikes, weapon triangle, affinity, biorhythm (fe_battle.cpp) ---- */
int fe10_fe_bu_triangle(const void* bu, int* damage, int* hit);  /* Battle BU +0x474 / +0x476 (s16); 1 = ok */
int fe10_fe_bu_set_triangle(void* bu, int damage, int hit);      /* 1 = written; each -127..127 */
int fe10_fe_roll_slot(void);                                     /* the battle's next roll slot (lbl_803C8DA0 +0xA0) */
int fe10_fe_unit_number(const void* unit);                       /* a Battle BU or a unit-table record: 1..254, else 0 */
/* ---- lot D2: fe10.battle resolution side (port/mods/fe_battle_resolve.cpp) ----
   Not services: helpers the script runtime calls with the Battle and BU pointers that game code
   hands to fe10_scripts_strike / _counter / _staff_exp (docs/port/SERVICES.md). */
enum { FE10_STRIKE_LOG_MAX = 32 };
/* Codes of the open group of the battle log of `battle` (Battle +0xDE0, entries from its mark to
   its count), at most `max`; returns how many, -1 when `battle` is not the game's Battle or the
   counts are not those of an open group. */
int fe10_fe_battle_log_group(const void* battle, int* codes, int max);
/* The skill ID ("SID_...") that a battle log code stands for (rF battleEventSkillRecordForCode), or NULL. */
const char* fe10_fe_battle_skill(int code);
/* The other side of a two-sided Battle (BU a or b), or NULL. */
const void* fe10_fe_battle_other(const void* battle, const void* bu);
/* The item ID of a Battle BU's second item slot (+0x41C, the staff battleStaffExpAward reads), or NULL. */
const char* fe10_fe_bu_item2(const void* bu);
/* The item ID of what a Battle BU strikes with (battleUnitUsableWeaponSlotOrDefault: a ballista, not the bow of its archer), or NULL. */
const char* fe10_fe_bu_weapon(const void* bu);
/* ---- lot E1: fe10.events skip, trigger parameters, chapter transitions (docs/port/SERVICES.md) ---- */
/* 1 when a script mod may not skip the event: its kind is not skippable (fe_events_logic.hpp) or
   its code, local calls included, pushes a "gf_" flag name; also 1 for an unreadable header. */
int fe10_fe_event_mandatory(const void* header);
/* 1 when the event's script is suspended (magic "cmbS", scriptCmSleepScript): eventCallerStep does not run
   its events, so the skip hook ignores them. Also 1 for an unreadable header. */
int fe10_fe_event_suspended(const void* header);
/* The header of function `index` of the loaded script whose file name is `script` ("C0101.cmb"
   or "C0101"), or NULL. Walks the game's script list (lbl_804CB6A0) with bounds checks. */
const void* fe10_fe_event_find(const char* script, int index);
/* The plain-value trigger parameters of an event: up to `max` names (static strings) and values
   (header +0x14 + 2 * slot, read as s16). Returns how many; 0 for a kind without any. */
int fe10_fe_event_params(const void* header, const char** names, int* values, int max);
/* Writes one plain-value trigger parameter: FE10_OK, or FE10_INVALID_ARGUMENT for another name,
   a value that is not a whole number in the parameter's range, or a bad header. The game reads
   it at its next trigger scan; nothing else is refreshed, and a reload of the script restores it. */
Fe10Result fe10_fe_event_set_param(const void* header, const char* name, double value);
/* The game's story flag `name` (GameData flag table): 1 set, 0 clear, -1 not registered. */
int fe10_fe_flag(const char* name);
/* ---- lot E2: .cmb host builtins (port/mods/fe_events_cmb.cpp, docs/port/SERVICES.md) ----
   Game thread only. The pure rules (names, signatures, handles) are in fe_events_cmb_logic.hpp. */
/* 1 when the game's builtin table exists (scriptPoolsCreate ran, in scriptSystemInit at boot). */
int fe10_fe_cmb_table_ready(void);
/* Registers a mod builtin in the game's table with the game's registrar (scriptRegisterCommand): `name` (a
   valid "Mod_" name, copied into window memory), `argc` (0..8) and the sentinel `handle` as its
   function word. FE10_UNAVAILABLE before the table exists, FE10_INVALID_ARGUMENT for a bad name,
   count or handle, FE10_ERROR for a full table or a name the game's name hash already resolves. */
Fe10Result fe10_fe_cmb_insert(const char* name, int argc, uint32_t handle);
/* 1 when `argc` words at `args` lie inside the stack of the game VM `vm` (VM +0 base, +4 words). */
int fe10_fe_cmb_args(const void* vm, const int* args, int argc);
/* The text at a 32-bit address pushed by a .cmb (MEM1/MEM2, NUL within 256 bytes), or NULL. */
const char* fe10_fe_cmb_string(int32_t address);

/* ---- lot E3: messages and base shop stock (port/mods/fe_events_base.cpp, docs/port/SERVICES.md) ----
   Game thread only. The game finds both by name in its registry (rO residentSymbolFind): the last node of
   the name's bucket whose hash matches; these helpers use that node and nothing else. */
/* The current text of message `id` (as messageTextResolve looks it up, without following a leading '@'):
   only for a label of a loaded message file (a Mess/<name>.m file) or a text set by fe10_fe_set_message; NULL
   otherwise. Valid until the next change of that message or file. */
const char* fe10_fe_message(const char* id);
/* Points the registry node of message `id` at a host copy of `text` (at most 4095 bytes; one copy
   per distinct text, at most 256 texts and 64 KiB per session, never freed). FE10_NOT_FOUND when
   `id` is not a message of a loaded file, FE10_ERROR when the pool is full. A reload of the file
   brings the disc text back. */
Fe10Result fe10_fe_set_message(const char* id, const char* text);
/* The current chapter's ID ("C0105", chapter record +0) into `out` (at least 16 bytes); 1 = ok. */
int fe10_fe_chapter_cid(char* out, int size);
/* One entry of a shop's stock list: the item ID (valid during the call), whether it is a one-time
   entry, and the GameData +0x104 bit that marks it bought (0..63 when limited). */
typedef struct Fe10ShopEntry { const char* item; int limited; int flag; } Fe10ShopEntry;
/* The stock list of shop `kind` (0 weapons, 1 items) of chapter `cid` (NULL: the current one), as
   the shop reads it when it opens (WSHOP_ITEMS_<cid> / ISHOP_ITEMS_<cid> of the loaded
   Shop/shopitem_*.bin). Returns the entry count (at most 64; `out` gets the first `max`), -1 when
   the list is not loaded (outside the base) or unreadable. */
int fe10_fe_shop_stock(int kind, const char* cid, Fe10ShopEntry* out, int max);
/* Replaces that list: `count` 0..64 entries, each an item of the FE10Data item table. The list
   lives in host memory (one block per label, reused); the registry node points at it until the
   shop file is unloaded (leaving the base). FE10_NOT_FOUND when the list is not loaded. A shop
   already open keeps the list it read. */
Fe10Result fe10_fe_set_shop_stock(int kind, const char* cid, const Fe10ShopEntry* in, int count);

#ifdef __cplusplus
}
#endif

#endif
