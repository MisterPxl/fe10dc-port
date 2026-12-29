/* fe10data_dump: run the game's own table start-up natively and print tables as JSON lines.
 *
 *   fe10data_dump <disc>/files --table persons|jobs|items
 *
 * Start-up done here (what the game's boot does before gameDatabaseLoad, reduced to M1):
 *   fe10_host_init()       window, OS arena, lock objects        (port/rvl-extra)
 *   heapSystemInit()          game heap system init                  (game code)
 *   heapCreate(name, n)   create heap 0 in the arena             (game code)
 *   residentSymbolTableInit()          name table + its unit heap             (game code)
 *   gameDatabaseLoad(...)       table start-up: FE10Data/Anim/Effect/Growth  (game code)
 *
 * Output reads the runtime structs the game built (PersonData 0xFC, JobData 0x11C,
 * ItemData 0x50 bytes per record, Wii layout kept on the host, pointer slots are 32-bit
 * window offsets). Field names follow tools/formats/fe10data.py; where the game keeps a
 * transformed value (index, bitmask, rank EXP) the runtime value is printed under a
 * field name ending in "_rt" and tools/port/m1_compare.py applies the same transform
 * to the reader's value before comparing.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#include "fe10/host.h"
#include "fe10/names.h"

extern "C" {
void heapSystemInit(void);
int heapCreate(const char* name, uint32_t size);
void residentSymbolTableInit(void);
void gameDatabaseLoad(const char* a, const char* b, const char* c, const char* d);
extern int lbl_804CB790;      /* person count */
extern uint8_t* lbl_804CB794; /* persons */
extern int lbl_804CB798;      /* job count */
extern uint8_t* lbl_804CB79C; /* jobs */
extern int lbl_804CB7A0;      /* item count */
extern uint8_t* lbl_804CB7A4; /* items */
/* Script hook in the game's RNG (port/mods): no script runtime in this tool. */
void fe10_scripts_rng_draw(int, int, int) {}
}

static uint8_t u8at(const uint8_t* p, int o) { return p[o]; }
static int s8at(const uint8_t* p, int o) { return (int8_t)p[o]; }
static uint16_t u16at(const uint8_t* p, int o) { uint16_t v; memcpy(&v, p + o, 2); return v; }
static uint32_t u32at(const uint8_t* p, int o) { uint32_t v; memcpy(&v, p + o, 4); return v; }
/* 64-bit fields keep the Wii word order, high word first (fe10/endian.h fe10_wii_u64) */
static uint64_t u64at(const uint8_t* p, int o) { return (uint64_t)u32at(p, o) << 32 | u32at(p, o + 4); }
static const uint8_t* ptrat(const uint8_t* p, int o) {
    uint32_t v = u32at(p, o);
    return v ? (const uint8_t*)(fe10_win + v) : nullptr;
}
/* big-endian pointer field inside file data */
static const uint8_t* bptrat(const uint8_t* p, int o) {
    uint32_t v = (uint32_t)p[o] << 24 | (uint32_t)p[o + 1] << 16 | (uint32_t)p[o + 2] << 8 | p[o + 3];
    return v ? (const uint8_t*)(fe10_win + v) : nullptr;
}

/* JSON string. Bytes >= 0x80 (Shift-JIS) are written as \u00XX escapes of the raw byte;
   m1_compare.py turns them back into bytes and decodes Shift-JIS like the reader. */
static std::string js(const uint8_t* s) {
    if (!s) return "null";
    std::string o = "\"";
    for (; *s; s++) {
        unsigned c = *s;
        if (c == '"' || c == '\\') { o += '\\'; o += (char)c; }
        else if (c >= 0x20 && c < 0x7F) o += (char)c;
        else { char b[16]; snprintf(b, sizeof b, "\\u%04x", c); o += b; }
    }
    return o + "\"";
}
static const char* STATS8[8] = {"hp", "str", "mag", "skl", "spd", "lck", "def", "res"};
static std::string stats(const uint8_t* p, int o, bool sgn) {
    std::string r = "{";
    for (int i = 0; i < 8; i++) {
        char b[32];
        snprintf(b, sizeof b, "%s\"%s\": %d", i ? ", " : "", STATS8[i], sgn ? s8at(p, o + i) : u8at(p, o + i));
        r += b;
    }
    return r + "}";
}
static std::string u16list(const uint8_t* p, int o, int n) {
    std::string r = "[";
    for (int i = 0; i < n; i++) { char b[16]; snprintf(b, sizeof b, "%s%u", i ? ", " : "", u16at(p, o + 2 * i)); r += b; }
    return r + "]";
}
static std::string s8list(const uint8_t* p, int o, int n) {
    std::string r = "[";
    for (int i = 0; i < n; i++) { char b[16]; snprintf(b, sizeof b, "%s%d", i ? ", " : "", s8at(p, o + i)); r += b; }
    return r + "]";
}
/* 18-slot skill list {u32 item; u8 uses; u8 flags; pad} -> SIDs of the skill records */
static std::string slots(const uint8_t* p, int o) {
    std::string r = "[";
    int k = 0;
    for (int i = 0; i < 18; i++) {
        const uint8_t* rec = ptrat(p, o + 8 * i);
        if (!rec) continue;
        r += (k++ ? ", " : "") + js(bptrat(rec, 0));
    }
    return r + "]";
}
static std::string str(const uint8_t* p, int o) { return js(ptrat(p, o)); }

static void persons() {
    for (int i = 0; i < lbl_804CB790; i++) {
        const uint8_t* j = lbl_804CB794 + i * 0xFC;
        printf("{\"index\": %u, \"pid\": %s, \"name_msg\": %s, \"help_msg\": %s, \"face\": %s, \"job\": %s, "
               "\"affinity_rt\": %d, \"weapon_ranks_rt\": %s, \"level\": %u, \"skills_rt\": %s, "
               "\"anims\": [%s, %s, %s, %s], \"biorhythm\": %u, \"unk_b1\": %u, \"unk_b2\": %u, \"unk_b3\": %u, "
               "\"authority\": %u, \"laguz_gauge\": {\"turn_gain\": %d, \"battle_gain\": %d, \"turn_loss\": %d, "
               "\"battle_loss\": %d}, \"bases\": %s, \"con\": %d, \"unk_b18\": %d, \"growths\": %s}\n",
               u16at(j, 0x1C), str(j, 0).c_str(), str(j, 4).c_str(), str(j, 8).c_str(), str(j, 0x10).c_str(),
               str(j, 0x14).c_str(), s8at(j, 0xE1), u16list(j, 0x32, 12).c_str(), u8at(j, 0x1E),
               slots(j, 0x4C).c_str(), str(j, 0xEC).c_str(), str(j, 0xF0).c_str(), str(j, 0xF4).c_str(),
               str(j, 0xF8).c_str(), u8at(j, 0xE4), u8at(j, 0xE5), u8at(j, 0xE3), u8at(j, 0xE0), u8at(j, 0x21),
               s8at(j, 0xE8), s8at(j, 0xE9), s8at(j, 0xEA), s8at(j, 0xEB), stats(j, 0x22, true).c_str(),
               s8at(j, 0x1F), s8at(j, 0x20), stats(j, 0x2A, false).c_str());
    }
}

/* prev/next/alt were resolved by jobRecordResolvePointers to job structs: print their JID */
static std::string jobref(const uint8_t* j, int o) {
    const uint8_t* t = ptrat(j, o);
    return t ? str(t, 0) : "null";
}

static void jobs() {
    for (int i = 0; i < lbl_804CB798; i++) {
        const uint8_t* j = lbl_804CB79C + i * 0x11C;
        printf("{\"index\": %u, \"jid\": %s, \"name_msg\": %s, \"name_jp\": %s, \"help_msg\": %s, \"prev_job\": %s, "
               "\"next_job\": %s, \"alt_job\": %s, \"natural_weapon\": %s, \"anim\": %s, \"base_ranks_str\": %s, "
               "\"base_ranks_rt\": %s, \"max_ranks_rt\": %s, \"con\": %u, \"unk_b1\": %u, \"unk_b2\": %d, "
               "\"unk_b3\": %u, \"unk_b4\": %d, \"unk_b7\": %u, \"unk_b8\": %u, \"move\": %u, \"skill_capacity\": %u, "
               "\"unk_b11\": %u, \"unk_b12\": %u, \"skills_rt\": %s, \"extra_skill\": %s, \"class_types_rt\": %u, "
               "\"max_level_rt\": %u, \"caps\": %s, \"bases\": %s, \"growths\": %s, \"promo_gains\": %s}\n",
               u16at(j, 0xEC), str(j, 0).c_str(), str(j, 4).c_str(), str(j, 8).c_str(), str(j, 0xC).c_str(),
               jobref(j, 0x10).c_str(), jobref(j, 0x14).c_str(), jobref(j, 0x18).c_str(), str(j, 0x1C).c_str(),
               str(j, 0x20).c_str(), str(j, 0xE8).c_str(), u16list(j, 0xB8, 12).c_str(), u16list(j, 0xD0, 12).c_str(),
               u8at(j, 0xF0), u8at(j, 0xF1), s8at(j, 0xF2), u8at(j, 0xF3), s8at(j, 0xF4), u8at(j, 0xFA),
               u8at(j, 0xF9), u8at(j, 0xF5), u8at(j, 0xF7), u8at(j, 0xF8), u8at(j, 0xF6), slots(j, 0x24).c_str(),
               str(j, 0xB4).c_str(), u16at(j, 0xEE), u8at(j, 0xFB), stats(j, 0x104, false).c_str(),
               stats(j, 0xFC, true).c_str(), stats(j, 0x10C, false).c_str(), stats(j, 0x114, true).c_str());
    }
}

static void items() {
    for (int i = 0; i < lbl_804CB7A0; i++) {
        const uint8_t* j = lbl_804CB7A4 + i * 0x50;
        printf("{\"index\": %u, \"iid\": %s, \"name_msg\": %s, \"help_msg\": %s, \"type_rt\": %u, \"type2_rt\": %u, "
               "\"rank_rt\": %u, \"effect1\": %s, \"effect2\": %s, \"effect3\": %s, \"icon\": %u, \"price_per_use\": %u, "
               "\"might\": %u, \"hit\": %u, \"crit\": %u, \"weight\": %u, \"uses\": %u, \"wexp\": %u, "
               "\"range_min\": %u, \"range_max\": %u, \"unk_b12\": %u, \"unk_x0\": %u, \"attributes_rt\": %llu, "
               "\"effective_vs_rt\": %u, \"stat_bonus_rt\": %s, \"growth_bonus_rt\": %s, \"category_rt\": %u}\n",
               u16at(j, 0xE), str(j, 0).c_str(), str(j, 4).c_str(), str(j, 8).c_str(), u8at(j, 0x12), u8at(j, 0x13),
               u16at(j, 0x18), str(j, 0x40).c_str(), str(j, 0x44).c_str(), str(j, 0x48).c_str(), u16at(j, 0x16),
               u16at(j, 0x10), u8at(j, 0x1C), u8at(j, 0x1D), u8at(j, 0x1F), u8at(j, 0x1E), u8at(j, 0x1B),
               u8at(j, 0x1A), u8at(j, 0x20), u8at(j, 0x21), u8at(j, 0x15), u8at(j, 0x2C),
               (unsigned long long)u64at(j, 0x38), u16at(j, 0xC), s8list(j, 0x22, 10).c_str(),
               s8list(j, 0x2D, 8).c_str(), u8at(j, 0x14));
    }
}

int main(int argc, char** argv) {
    const char* root = nullptr;
    const char* table = "persons";
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--table") && i + 1 < argc) table = argv[++i];
        else root = argv[i];
    }
    if (!root) {
        fprintf(stderr, "usage: fe10data_dump <disc>/files [--table persons|jobs|items]\n");
        return 1;
    }
    fe10_host_init();
    fe10_data_from_disc(root);
    fe10_set_files_root(root);
    heapSystemInit();
    heapCreate("fe10host", 64u << 20);
    residentSymbolTableInit();
    gameDatabaseLoad("FE10Data.cms", "FE10Anim.cms", "FE10Effect.cms", "FE10Growth.cms");
    if (!strcmp(table, "persons")) persons();
    else if (!strcmp(table, "jobs")) jobs();
    else if (!strcmp(table, "items")) items();
    else { fprintf(stderr, "unknown table %s\n", table); return 1; }
    return 0;
}
