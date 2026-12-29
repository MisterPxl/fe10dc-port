/* battlemodels.cpp: mod "battle models on the map" (prototype, docs/port/BATTLE_MODELS.md).
 *
 * The map draws every unit with its small map model from ymu/<model>/ (pack.cmp with
 * body.gs, skeleton.g, <model>.tpl, wait/move/twait motions, plus loose <motion>_<n>.ga,
 * paths built by rE unitModelFilePathBuild..unitAnimFilePathResolve). The battle scene uses the detailed model
 * from zu/<bmodel>/ (pack.cmp with body.gs + skeleton.g, <bmodel>.tpl, motions in
 * <weapon>.pak as <motion>_<weapon>.ga).
 *
 * With settings.ini map.battle_models_on_map = on (default), DVDInit (dvd_rvl.cpp) asks this file
 * for replacement data: for every mapped map model, each file of ymu/<model>/ that exists
 * on the disc is rebuilt in memory from the battle model (same entry, new data). The map
 * code then loads the battle skeleton, body, texture and motions instead and needs no
 * change; it places, rotates and animates the model as before. Map motion names are mapped
 * to battle motions (wait -> pois, move -> move or pois, atk -> att1, ...).
 *
 * Takes effect at the next start (like the other file mods). Battle models are about half
 * as tall as the big-headed map models: the map unit's world matrix (rE unitFigureMatrixUpdate) is
 * scaled by map.battle_models_scale (default 1.8) for the replaced models. (A scale on the
 * skeleton's root node has no effect: the model instance rebuilds the root.)
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <algorithm>
#include <mutex>
#include <set>
#include <string>
#include <vector>

#include "fe10/endian.h"
#include "fe10/mods.h"

/* dvd_rvl.cpp */
bool fe10_dvd_read_disc(const std::string& path, std::vector<uint8_t>& out);
std::vector<std::string> fe10_dvd_list(const std::string& dir);
void fe10_dvd_replace(const std::string& path, std::vector<uint8_t>&& data);
void fe10_dvd_add_virtual(const std::string& path, std::vector<uint8_t>&& data);

namespace {
typedef std::vector<uint8_t> Bytes;

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
void put32(Bytes& b, size_t o, uint32_t v) {
    b[o] = (uint8_t)(v >> 24); b[o + 1] = (uint8_t)(v >> 16); b[o + 2] = (uint8_t)(v >> 8); b[o + 3] = (uint8_t)v;
}

/* LZ77 type 0x10 (docs/formats/containers.md) */
bool lzDecode(const Bytes& in, Bytes& out) {
    if (in.size() < 4 || in[0] != 0x10) return false;
    size_t n = in[1] | in[2] << 8 | in[3] << 16, p = 4;
    if (!n) { if (in.size() < 8) return false; n = in[4] | in[5] << 8 | in[6] << 16 | (size_t)in[7] << 24; p = 8; }
    out.clear();
    out.reserve(n);
    while (out.size() < n && p < in.size()) {
        uint8_t flags = in[p++];
        for (int i = 0; i < 8 && out.size() < n; i++, flags <<= 1) {
            if (!(flags & 0x80)) {
                if (p >= in.size()) return false;
                out.push_back(in[p++]);
            } else {
                if (p + 1 >= in.size()) return false;
                size_t len = (in[p] >> 4) + 3, disp = ((in[p] & 0xF) << 8 | in[p + 1]) + 1;
                p += 2;
                if (disp > out.size()) return false;
                for (size_t k = 0; k < len && out.size() < n; k++) out.push_back(out[out.size() - disp]);
            }
        }
    }
    return out.size() == n;
}
/* literal-only stream (the game's decoder takes any valid LZ10) */
Bytes lzStore(const Bytes& in) {
    Bytes o;
    o.reserve(in.size() + in.size() / 8 + 16);
    o.push_back(0x10);
    o.push_back((uint8_t)in.size()); o.push_back((uint8_t)(in.size() >> 8)); o.push_back((uint8_t)(in.size() >> 16));
    for (size_t i = 0; i < in.size(); i += 8) {
        o.push_back(0);
        for (size_t k = i; k < i + 8 && k < in.size(); k++) o.push_back(in[k]);
    }
    while (o.size() & 3) o.push_back(0);
    return o;
}

struct PackFile { std::string name; Bytes data; };
bool packRead(const Bytes& raw, std::vector<PackFile>& out) {
    if (raw.size() < 8 || memcmp(raw.data(), "pack", 4)) return false;
    unsigned n = raw[4] << 8 | raw[5];
    if (raw.size() < 8 + 16 * (size_t)n) return false;
    for (unsigned i = 0; i < n; i++) {
        const uint8_t* e = &raw[8 + 16 * i];
        uint32_t no = be32(e + 4), off = be32(e + 8), sz = be32(e + 12);
        if (no >= raw.size() || off + (size_t)sz > raw.size()) return false;
        PackFile f;
        f.name = (const char*)&raw[no];
        f.data.assign(raw.begin() + off, raw.begin() + off + sz);
        out.push_back(std::move(f));
    }
    return true;
}
Bytes packWrite(const std::vector<PackFile>& files) {
    size_t n = files.size(), p = 8 + 16 * n;
    std::vector<size_t> nameOff, dataOff;
    for (const PackFile& f : files) nameOff.push_back(p), p += f.name.size() + 1;
    for (const PackFile& f : files) p = (p + 31) & ~(size_t)31, dataOff.push_back(p), p += f.data.size();
    Bytes o((p + 31) & ~(size_t)31, 0);
    memcpy(o.data(), "pack", 4);
    o[4] = (uint8_t)(n >> 8); o[5] = (uint8_t)n;
    for (size_t i = 0; i < n; i++) {
        put32(o, 8 + 16 * i + 4, (uint32_t)nameOff[i]);
        put32(o, 8 + 16 * i + 8, (uint32_t)dataOff[i]);
        put32(o, 8 + 16 * i + 12, (uint32_t)files[i].data.size());
        memcpy(&o[nameOff[i]], files[i].name.c_str(), files[i].name.size() + 1);
        memcpy(&o[dataOff[i]], files[i].data.data(), files[i].data.size());
    }
    return o;
}

/* one battle model: body/skeleton, texture, motions by battle motion name ("pois", "move") */
struct Battle {
    std::string id, weapon, mapId;
    Bytes body, skeleton, tpl;
    std::map<std::string, std::string> texMap;   /* map tpl name -> battle tpl name (units.txt) */
    std::map<std::string, Bytes> motions;   /* weapon pak first, then no.pak */
};

/* Battle attacks with a projectile (bow, crossbow, thrown axe / lance / knife) have no hit event: in the
   battle scene the arrow reports the hit. The map battle only knows the motion's events (type 5 block,
   docs/formats/graphics.md 5.3): 1 starts the dodge, 0 applies the damage. Without them the hp stayed
   unchanged until the motion ended. Add both after the release (event 0x12), as far from it as in the
   map's own bow attack (ymu/archer1_le/atk_1.ga: 0x12 at frame 38, 1 at 39, 0 at 41). */
void addHitEvent(Bytes& b) {
    auto be16 = [&](size_t o) { return (unsigned)(b[o] << 8 | b[o + 1]); };
    if (b.size() < 0x30 || !b[8]) return;
    size_t node = be32(&b[0]), blk = 0;
    for (int guard = 0; node && node + 12 <= b.size() && guard < 64; guard++) {
        if (be32(&b[node]) == 5) { blk = be32(&b[node + 4]); break; }
        node = be32(&b[node + 8]);
    }
    if (!blk || blk + 8 > b.size()) return;
    struct Set { unsigned frame; Bytes raw; };   /* u16 frame, u8, u8 count, {u16 id, s16 value}[count] */
    std::vector<Set> sets;
    unsigned n = be16(blk), end = be32(&b[0x18]);
    int release = -1;
    for (unsigned i = 0; i < n; i++) {
        if (blk + 8 + 2 * i + 2 > b.size()) return;
        unsigned rel = be16(blk + 8 + 2 * i);
        if (rel == 0xFFFF) continue;
        size_t o = blk + rel;
        if (o + 4 > b.size() || o + 4 + 4 * (size_t)b[o + 3] > b.size()) return;
        for (unsigned k = 0; k < b[o + 3]; k++) {
            unsigned id = be16(o + 4 + 4 * k);
            if (id == 0 || id == 2) return;   /* hit, or spell cast: the map battle can use it as it is */
            if (id == 0x12 && release < 0) release = (int)be16(o);
        }
        sets.push_back(Set{be16(o), Bytes(b.begin() + o, b.begin() + o + 4 + 4 * (size_t)b[o + 3])});
    }
    if (release < 0 || (unsigned)release + 3 > end) return;
    for (unsigned id : {1u, 0u}) {
        unsigned fr = (unsigned)release + (id ? 1 : 3);
        size_t at = 0;
        while (at < sets.size() && sets[at].frame <= fr) at++;
        sets.insert(sets.begin() + at, Set{fr, Bytes{(uint8_t)(fr >> 8), (uint8_t)fr, 0, 1, 0, (uint8_t)id, 0, 0}});
    }
    while (b.size() & 3) b.push_back(0);   /* new block at the end of the file */
    put32(b, node + 4, (uint32_t)b.size());
    size_t rel = (8 + 2 * sets.size() + 3) & ~(size_t)3;
    Bytes t(rel, 0);
    t[0] = (uint8_t)(sets.size() >> 8); t[1] = (uint8_t)sets.size();
    for (size_t i = 0; i < sets.size(); i++) {
        t[8 + 2 * i] = (uint8_t)(t.size() >> 8); t[9 + 2 * i] = (uint8_t)t.size();
        t.insert(t.end(), sets[i].raw.begin(), sets[i].raw.end());
    }
    b.insert(b.end(), t.begin(), t.end());
}

bool loadBattle(Battle& b) {
    std::string dir = "/zu/" + b.id + "/";
    Bytes raw, pk;
    std::vector<PackFile> files;
    if (!fe10_dvd_read_disc(dir + "pack.cmp", raw) || !lzDecode(raw, pk) || !packRead(pk, files)) {
        fprintf(stderr, "fe10: battle models: cannot read %spack.cmp\n", dir.c_str());
        return false;
    }
    for (PackFile& f : files) {
        if (f.name == "body.gs") b.body = std::move(f.data);
        else if (f.name == "skeleton.g") b.skeleton = std::move(f.data);
    }
    if (b.id == "rieus") {   /* Reyson: the boots are painted black (vertex colours) where the robe hides them in battle;
                                he flies over the map feet first: white = the boots' own green everywhere */
        static const uint8_t pal[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0xFF};
        auto it = std::search(b.body.begin(), b.body.end(), pal, pal + 8);
        if (it != b.body.end()) std::fill(it + 4, it + 8, 0xFF);
    }
    /* main texture: <model>.tpl, else the first one units.txt names (figL -> figL1) */
    bool tplOk = fe10_dvd_read_disc(dir + b.id + ".tpl", b.tpl);
    for (auto it = b.texMap.begin(); !tplOk && it != b.texMap.end(); ++it) tplOk = fe10_dvd_read_disc(dir + it->second + ".tpl", b.tpl);
    if (!tplOk) {
        fprintf(stderr, "fe10: battle models: no %s%s.tpl\n", dir.c_str(), b.id.c_str());
        return false;
    }
    for (const std::string& w : {b.weapon, std::string("no")}) {
        Bytes p;
        std::vector<PackFile> m;
        if (w.empty() || !fe10_dvd_read_disc(dir + w + ".pak", p) || !packRead(p, m)) continue;
        std::string suffix = "_" + w + ".ga";
        for (PackFile& f : m) {
            if (f.name.size() <= suffix.size() || f.name.compare(f.name.size() - suffix.size(), suffix.size(), suffix)) continue;
            std::string k = f.name.substr(0, f.name.size() - suffix.size());
            if (b.motions.count(k)) continue;
            if (k == "att1" || k == "att2") addHitEvent(f.data);
            b.motions[k] = std::move(f.data);
        }
    }
    if (b.body.empty() || b.skeleton.empty() || !b.motions.count("pois")) {
        fprintf(stderr, "fe10: battle models: %s incomplete (body %zu, skeleton %zu, pois %d)\n", b.id.c_str(),
                b.body.size(), b.skeleton.size(), (int)b.motions.count("pois"));
        return false;
    }
    return true;
}

/* map motion file name ("wait_1.ga", "atk2d_1.ga") -> battle motion data */
const Bytes* motionFor(const Battle& b, const std::string& file) {
    std::string m = file.substr(0, file.rfind('_'));
    struct { const char* map; const char* battle[3]; } kMap[] = {
        {"wait", {"pois"}}, {"twait", {"tpoi", "pois"}}, {"poise", {"pois"}},
        {"move", {"move", "pois"}}, {"walk", {"move", "pois"}},
        {"atk", {"att1"}}, {"atk2", {"att2", "att1"}}, {"atkd", {"att1"}}, {"atku", {"att1"}},
        {"atk2d", {"att2", "att1"}}, {"atk2u", {"att2", "att1"}}, {"tack", {"att1"}},
        /* recoil after a hit for 0 damage: the game starts it at the hit event (id 0) of the attack and
           waits for its end, so it must not have a hit event itself. An attack motion here hits again and
           starts over forever. */
        {"flip", {"dam1"}}, {"flip2", {"dam1"}}, {"mag", {"att1"}}, {"mag2", {"att2", "att1"}}, {"rod", {"att1"}},
        {"arc5", {"att1"}}, {"avoid", {"dog1"}}, {"damage", {"dam1"}}, {"dead", {"dead"}},
    };
    for (auto& e : kMap) {
        if (m != e.map) continue;
        for (const char* c : e.battle) {
            if (!c) break;
            auto it = b.motions.find(c);
            if (it != b.motions.end()) return &it->second;
        }
    }
    return &b.motions.at("pois");
}

bool endsWith(const std::string& s, const char* t) {
    size_t n = strlen(t);
    return s.size() >= n && !s.compare(s.size() - n, n, t);
}
/* map motions retargeted onto the battle skeleton (tools/mods/battle_retarget.py):
   <dir>/<map model>/<motion>.ga, dir = $FE10_BATTLE_MODELS_MOTIONS or
   <user dir>/mods/battle-models/motions (while that mod is on); used unless
   map.battle_models_motions = battle. Missing files fall back to the battle motions. */
}  // namespace
FILE* fe10_fopen_utf8(const std::string& path);   /* dvd_rvl.cpp */
namespace {
std::string gMotionDir;
bool readHost(const std::string& path, Bytes& out) {
    /* (UTF-8 host names: on Windows Fiona's knight1_sp_ｆ never found its motions) */
    FILE* f = fe10_fopen_utf8(path);
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    out.resize(n > 0 ? (size_t)n : 0);
    bool ok = n > 0 && fread(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    return ok;
}

/* replacement for one file of the map model folder (the same name inside a pack) */
bool replaceData(const Battle& b, const std::string& name, Bytes& out) {
    if (name == "body.gs") out = b.body;
    else if (name == "skeleton.g") out = b.skeleton;
    else if (endsWith(name, ".tpl")) {
        auto it = b.texMap.find(name.substr(0, name.size() - 4));
        if (it == b.texMap.end() || !fe10_dvd_read_disc("/zu/" + b.id + "/" + it->second + ".tpl", out)) out = b.tpl;
    } else if (endsWith(name, ".ga")) {
        if (gMotionDir.empty() || !readHost(gMotionDir + "/" + b.mapId + "/" + name, out)) out = *motionFor(b, name);
    } else return false;
    return true;
}
bool rebuildPack(const Battle& b, const Bytes& in, Bytes& out) {
    std::vector<PackFile> files;
    if (!packRead(in, files)) return false;
    for (PackFile& f : files) {
        Bytes r;
        if (replaceData(b, f.name, r)) f.data = std::move(r);
    }
    out = packWrite(files);
    return true;
}

/* ---- FE10BWeapon (FE10Battle.cms) read here: the game loads that file only for full battle
   scenes, so with map-only battle animations its table stays empty. IS binary container
   (docs/formats/containers.md): u32 size, data size, pointer count, label count, ..., data at
   0x20, pointer offsets, {data offset, name offset} labels, names; pointers are data offsets. */
struct BWeapon { std::string model; uint8_t type; float scale; };
std::map<std::string, BWeapon> gWeapons;   /* IID without "IID_" -> record */
bool gWeaponsRead;
void readWeapons() {
    gWeaponsRead = true;
    Bytes raw, f;
    if (!fe10_dvd_read_disc("/FE10Battle.cms", raw) || !lzDecode(raw, f) || f.size() < 0x20) return;
    uint32_t dsize = be32(&f[4]), np = be32(&f[8]), nl = be32(&f[0xC]);
    const uint8_t* d = &f[0x20];
    size_t lt = 0x20 + dsize + 4 * (size_t)np, names = lt + 8 * (size_t)nl;
    if (names > f.size()) return;
    uint32_t start = 0, end = dsize;
    for (uint32_t i = 0; i < nl; i++) {
        uint32_t off = be32(&f[lt + 8 * i]), no = be32(&f[lt + 8 * i + 4]);
        if (names + no >= f.size()) continue;
        const char* n = (const char*)&f[names + no];
        if (!strcmp(n, "FE10BWeapon")) start = off + 4;
    }
    if (!start) return;
    for (uint32_t i = 0; i < nl; i++) {   /* the table ends at the next label */
        uint32_t off = be32(&f[lt + 8 * i]);
        if (off >= start && off < end) end = off;
    }
    auto str = [&](uint32_t o) -> std::string {
        uint32_t p = be32(d + o);
        return p && p < dsize ? std::string((const char*)d + p) : std::string();
    };
    for (uint32_t o = start; o + 0x24 <= end; o += 0x24) {
        std::string iid = str(o + 4), model = str(o + 8);
        if (iid.empty() || model.empty() || gWeapons.count(iid)) continue;
        gWeapons[iid] = BWeapon{model, d[o + 0x20], (float)((d[o + 0x22] << 8) | d[o + 0x23]) / 256.0f};
    }
    fprintf(stderr, "fe10: battle models: %zu weapon records\n", gWeapons.size());
}

std::map<std::string, float> gScaled;   /* replaced map model -> scale */
std::map<std::string, float> gWScaled;  /* replaced map model -> weapon scale (units.txt ^f) */

/* what to put into one map model folder: battle model, weapon pak (fallback motions), textures */
/* only (key "<model>~"): the folder is shared with units of another battle model (generic
   generals in Tauroneo's folder): units wearing a texture of `tex` get this battle model through
   the virtual folder ymu/<model>~/ (path builders rE unitModelFilePathBuild.. call fe10_bm_path); the
   folder's other units take the plan "<model>" (their own class's battle model) if there is one */
struct Plan { std::string zu, weapon; std::map<std::string, std::string> tex; float scale = 0, wscale = 1; bool only = false; bool built = false;
    std::set<std::string> stances;   /* bat_stand_<w> / bat_move_<w> files of its motion folder (fe10_bm_motion) */ };
std::map<std::string, Plan> gPlans;
std::mutex gPlanMutex;

/* fallback when there is no units.txt: map model -> battle model:weapon pak
   (settings.ini map.battle_models_units overrides) */
const char* kDefaultUnits = "mikaya1=micL:mg,sworder1_e=swoLe:sw,archer1_le=arcLl:bw";

/* units.txt (tools/mods/battle_retarget.py, picked from the battle data like the game does):
   <map model>=<battle model>:<weapon pak>[*<scale>][;<map tpl>=<battle tpl>,...] */
void parsePlans(const std::string& text) {
    size_t p = 0;
    while (p < text.size()) {
        size_t e = text.find_first_of(",\n", p);
        size_t nl = text.find('\n', p);
        std::string line = text.substr(p, (nl == std::string::npos ? text.size() : nl) - p);
        p = nl == std::string::npos ? text.size() : nl + 1;
        (void)e;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();   /* CRLF (Windows) */
        if (line.empty() || line[0] == '#') continue;
        size_t eq = line.find('='), co = line.find(':'), sc = line.find(';');
        if (eq == std::string::npos) continue;
        Plan pl;
        std::string head = line.substr(0, sc);
        pl.zu = head.substr(eq + 1, (co == std::string::npos ? head.size() : co) - eq - 1);
        pl.weapon = co == std::string::npos ? "" : head.substr(co + 1);
        size_t st = pl.weapon.find('*');
        if (st != std::string::npos) {
            pl.scale = (float)atof(pl.weapon.c_str() + st + 1);
            pl.only = pl.weapon.find('!', st) != std::string::npos;
            size_t hat = pl.weapon.find('^', st);   /* ^f: weapon scale of this unit (review fixes) */
            if (hat != std::string::npos) pl.wscale = (float)atof(pl.weapon.c_str() + hat + 1);
            pl.weapon.resize(st);
        }
        if (sc != std::string::npos) {
            std::string t = line.substr(sc + 1);
            size_t q = 0;
            while (q < t.size()) {
                size_t c = t.find(',', q);
                if (c == std::string::npos) c = t.size();
                std::string kv = t.substr(q, c - q);
                q = c + 1;
                size_t k = kv.find('=');
                if (k != std::string::npos) pl.tex[kv.substr(0, k)] = kv.substr(k + 1);
            }
        }
        /* "<dir>~" (or the old "!" mark): the named unit's plan of a shared folder, read from
           the virtual folder ymu/<dir>~/; "<dir>" of the same folder = its generic units */
        std::string key = line.substr(0, eq);
        /* "<dir>~<zu>": a further named unit of the same folder (bea_ca: Lethe, Lyre) */
        if (pl.only && key.find('~') == std::string::npos) key += '~';
        if (key.find('~') != std::string::npos) pl.only = true;
        gPlans[key] = pl;
    }
}

/* rebuild every file of ymu/<mapId>/ from the battle model (gPlanMutex held); key = plan key
   (mapId, or mapId~ for the named unit of a shared folder; also its motion folder) */
void buildPlan(const std::string& key, Plan& pl) {
    pl.built = true;
    std::string mapId = key;
    if (pl.only && mapId.find('~') != std::string::npos) mapId.resize(mapId.find('~'));
    Battle b;
    b.mapId = key;
    b.id = pl.zu;
    b.weapon = pl.weapon;
    b.texMap = pl.tex;
    if (!loadBattle(b)) {
        gScaled.erase(key);
        return;
    }
    std::string dir = "/ymu/" + mapId;
    int n = 0, nm = 0;
    for (const std::string& name : fe10_dvd_list(dir)) {
        Bytes probe;
        if (endsWith(name, ".ga") && !gMotionDir.empty() && readHost(gMotionDir + "/" + key + "/" + name, probe)) nm++;
        std::string path = dir + "/" + name;
        Bytes out;
        if (name == "pack.cmp" || endsWith(name, ".cmp")) {
            Bytes raw, pk, np;
            if (!fe10_dvd_read_disc(path, raw) || !lzDecode(raw, pk) || !rebuildPack(b, pk, np)) continue;
            out = lzStore(np);
        } else if (endsWith(name, ".pak")) {
            Bytes raw;
            if (!fe10_dvd_read_disc(path, raw) || !rebuildPack(b, raw, out)) continue;
        } else if (!replaceData(b, name, out)) {
            continue;
        }
        if (pl.only) fe10_dvd_add_virtual("/ymu/" + key + "/" + name, std::move(out));
        else fe10_dvd_replace(path, std::move(out));
        n++;
    }
    for (const std::string& s : pl.stances) {   /* standing / running like in battle: files the disc does not have */
        Bytes data;
        if (readHost(gMotionDir + "/" + key + "/" + s + ".ga", data)) fe10_dvd_add_virtual("/ymu/" + key + "/" + s + ".ga", std::move(data));
    }
    fprintf(stderr, "fe10: battle models: ymu/%s%s <- zu/%s (%s), %d files (%d retargeted map motions, %zu battle stances)\n",
            key.c_str(), pl.only ? " (named units only)" : "", b.id.c_str(), b.weapon.c_str(), n, nm, pl.stances.size());
}
}  // namespace

/* dvd_rvl.cpp DVDFastOpen: before a file of a planned map model folder is opened (its
   length is read at open), build that folder's replacements */
void fe10_battle_models_touch(const std::string& path) {
    if (gPlans.empty() || path.compare(0, 4, "ymu/")) return;
    size_t sl = path.find('/', 4);
    if (sl == std::string::npos) return;
    std::string id = path.substr(4, sl - 4);   /* "<dir>~" = virtual folder of a named unit */
    std::lock_guard<std::mutex> g(gPlanMutex);
    auto it = gPlans.find(id);
    if (it == gPlans.end() || it->second.built) return;
    buildPlan(it->first, it->second);
}

void fe10_battle_models_apply() {
    const char* env = getenv("FE10_BATTLE_MODELS");
    bool on = env ? atoi(env) != 0 : fe10_setting_bool("map.battle_models_on_map", 1) != 0;
    if (!on) return;
    if (!fe10_session_mods_disabled() && strcmp(fe10_setting("map.battle_models_motions", "map"), "battle") != 0) {
        const char* md = getenv("FE10_BATTLE_MODELS_MOTIONS");
        std::string mods = std::string(fe10_mods_dir()) + "/";
        if (md) gMotionDir = md;
        else if (fe10_mod_enabled(mods.c_str(), "battle-models")) gMotionDir = mods + "battle-models/motions";
    }
    float scale = (float)atof(fe10_setting("map.battle_models_scale", "1.8"));
    if (const char* e = getenv("FE10_BATTLE_MODELS_SCALE")) scale = (float)atof(e);
    /* units: explicit list (settings / env) > units.txt of the motion folder > built-in three */
    std::string list = fe10_setting("map.battle_models_units", "");
    if (const char* u = getenv("FE10_BATTLE_MODELS_UNITS")) list = u;
    Bytes txt;
    if (list.empty() && !gMotionDir.empty() && readHost(gMotionDir + "/units.txt", txt)) {
        parsePlans(std::string(txt.begin(), txt.end()));
    } else {
        if (list.empty()) list = kDefaultUnits;
        for (char& c : list)
            if (c == ',') c = '\n';
        parsePlans(list);
    }
    /* per model size from units.txt (1/hip ratio); map.battle_models_scale scales it (1.8 = as is) */
    for (auto& kv : gPlans) gScaled[kv.first] = kv.second.scale > 0 ? kv.second.scale * scale / 1.8f : scale;
    for (auto& kv : gPlans) gWScaled[kv.first] = kv.second.wscale > 0 ? kv.second.wscale : 1.0f;
    /* battle stances (tools/mods/battle_stances.py), one choice per unit; missing files = map motions */
    if (!gMotionDir.empty() && fe10_setting_bool("map.battle_models_stances", 1))
        for (auto& kv : gPlans)
            for (const char* what : {"bat_stand_", "bat_move_", "bat_att1_", "bat_att2_", "bat_ready_"})
                for (const char* w : {"any", "no", "sw", "sp", "ax", "bw", "ja", "ha", "ms", "kn", "kt", "mg", "rd", "bg", "cr", "br"})
                    if (FILE* f = fe10_fopen_utf8(gMotionDir + "/" + kv.first + "/" + what + w + ".ga")) {
                        fclose(f);
                        kv.second.stances.insert(std::string(what) + w);
                    }
    fprintf(stderr, "fe10: battle models: %zu map models planned, scale %.2f, motions %s\n", gPlans.size(), scale,
            gMotionDir.empty() ? "(battle)" : gMotionDir.c_str());
}

/* rE unitFigureMatrixUpdate (map unit world matrix): size factor for this unit's model. charData =
   unitAnimRecordForUnit(unit): +0x10 big-endian pointer to the record whose first word is the map
   model name ("mikaya1"), as unitModelFilePathBuild..unitAnimFilePathResolve read it. */
/* charData = FE10AnimData record of the unit (unitAnimRecordForUnit): +0xC texture name, +0x10 model
   record (first word = map model folder name). The folder name if this unit is drawn with a
   battle model, else NULL (also for the other units of a shared "only" folder). */
std::string fe10_dvd_host_name(const std::string& sjis);   /* dvd_rvl.cpp */
static const char* mapModelName(const void* charData) {
    if (gScaled.empty() || !charData) return nullptr;
    const uint8_t* rec = (const uint8_t*)fe10_p32(fe10_ld32((const uint8_t*)charData + 0x10));
    if (!rec) return nullptr;
    const char* sname = (const char*)fe10_p32(fe10_ld32(rec));
    if (!sname) return nullptr;
    /* the folder name is Shift-JIS (knight1_sp_\x82\x86 = Fiona's knight1_sp_ｆ), plan keys are
       the host UTF-8 names */
    std::string name = sname;
    for (unsigned char c : name)
        if (c >= 0x80) {
            name = fe10_dvd_host_name(name);
            break;
        }
    /* returns the plan key: "<dir>~" for a unit wearing a texture of the folder's named-unit
       plan, else "<dir>" if the folder (or its generic units) has a plan */
    const char* tex = (const char*)fe10_p32(fe10_ld32((const uint8_t*)charData + 0xC));
    std::string pre = name + "~";
    for (auto it = gPlans.lower_bound(pre); tex && it != gPlans.end() && !it->first.compare(0, pre.size(), pre); ++it)
        if (it->second.tex.count(tex)) return it->first.c_str();
    auto it = gPlans.find(name);
    if (it == gPlans.end() || it->second.only) return nullptr;
    return it->first.c_str();
}

/* rE unitModelFilePathBuild / unitModelBodyPathBuild / unitModelSkeletonPathBuild / unitModelTexturePathBuild / unitAnimFilePathResolve: after a path into
   ymu/<model>/ is built for this unit, units that alone get a battle model out of a shared
   folder read ymu/<model>~/ (virtual files, dvd_rvl.cpp) */
extern "C" void fe10_bm_path(char* path, const void* charData) {
    if (gPlans.empty() || !path || strncmp(path, "ymu/", 4)) return;
    std::lock_guard<std::mutex> g(gPlanMutex);   /* buildPlan erases from gScaled on the loader thread */
    const char* name = mapModelName(charData);
    if (!name || !gPlans[name].only) return;
    size_t n = strchr(name, '~') - name;   /* key "<dir>~" or "<dir>~<zu>" */
    size_t add = strlen(name) - n;
    if (strncmp(path + 4, name, n) || path[4 + n] != '/') return;
    if (strlen(path) + add >= 0x40) return;   /* lbl_803E8F98 is 0x40 bytes */
    memmove(path + 4 + n + add, path + 4 + n, strlen(path + 4 + n) + 1);
    memcpy(path + 4 + n, name + n, add);
}
/* rE unitWeaponAnimKindId looks up the motion set of the weapon in hand right before every unitAnimFilePathResolve (the
   set alone cannot tell a tome from bare hands). kind = weapon type of the item, 0x13 = none */
static int gHandKind = -1;
static bool gHandRanged, gInFight;
extern "C" void fe10_bm_weapon(int kind, int ranged) { gHandKind = kind, gHandRanged = ranged != 0, gInFight = false; }
/* a fight on the map fixes the motion set of both units (rK effectActorSaveAndSetUnitWeaponAnim -> rE unitModelSetWeaponAnimSlot), after that
   nothing looks up the weapon any more: keep what the last lookup said, per unit, until the set is freed */
static std::map<const void*, std::pair<int, bool>> gHeld;
extern "C" void fe10_bm_weapon_hold(const void* m, int on) {
    if (on && gHandKind >= 0) gHeld[m] = {gHandKind, gHandRanged};
    else gHeld.erase(m);
}
extern "C" void fe10_bm_weapon_held(const void* m) {
    auto it = gHeld.find(m);
    if (it != gHeld.end()) gHandKind = it->second.first, gHandRanged = it->second.second, gInFight = true;
    else gHandKind = -1;
}

/* rE unitAnimFilePathResolve, path of a motion file of a unit: standing and running of a unit with battle
   stances -> ymu/<key>/bat_stand_<w>.ga / bat_move_<w>.ga of the weapon in hand */
extern "C" void fe10_bm_motion(char* path, const void* charData) {
    int kind = gHandKind;
    gHandKind = -1;   /* a forced motion set (event scenes) looks up no weapon: the map motion stays */
    if (kind < 0 || gPlans.empty() || !path || strncmp(path, "ymu/", 4)) return;
    const char* file = strrchr(path, '/') + 1;
    const char* what = !strncmp(file, "wait_", 5) ? "bat_stand_" : !strncmp(file, "move_", 5) ? "bat_move_"
        : !strncmp(file, "atk2", 4) || !strncmp(file, "mag2", 4) ? "bat_att2_"
        : !strncmp(file, "atk", 3) || !strncmp(file, "mag", 3) || !strncmp(file, "tack", 4) ? "bat_att1_"
        : gInFight && !strncmp(file, "poise", 5) ? "bat_ready_" : nullptr;
    if (!what) return;
    std::lock_guard<std::mutex> g(gPlanMutex);
    const char* name = mapModelName(charData);
    if (!name || !gScaled.count(name)) return;
    const std::set<std::string>& have = gPlans[name].stances;
    if (have.empty()) return;
    const char *w = "any", *alt = "any";
    switch (kind) {
    case 0: w = gHandRanged ? "ms" : "sw", alt = "sw"; break;
    case 1: w = gHandRanged ? "ja" : "sp", alt = "sp"; break;
    case 2: w = gHandRanged ? "ha" : "ax", alt = "ax"; break;
    case 3: w = alt = "bw"; break;
    case 4: w = gHandRanged ? "kt" : "kn", alt = "kn"; break;
    case 0xB: w = alt = "rd"; break;
    case 0xD: w = alt = "bg"; break;
    case 0x13: w = alt = "no"; break;
    default: if (kind >= 5 && kind <= 0xA) w = alt = "mg";
    }
    if (!strncmp(what, "bat_att", 7) || !strncmp(what, "bat_ready", 9)) alt = w;   /* (a thrown weapon needs its own attack) */
    for (const char* c : {w, alt, kind == 0x13 && what[4] == 's' ? "no" : "any"})   /* (standing unarmed is a choice of its own) */
        if (have.count(std::string(what) + c)) {
            size_t dir = (size_t)(file - path);   /* (the folder stays as the game wrote it: Shift-JIS, "~" of a named unit) */
            if (dir + strlen(what) + strlen(c) + 4 <= 0x40) sprintf(path + dir, "%s%s.ga", what, c);   /* lbl_803E8F98 is 0x40 bytes */
            return;
        }
}
extern "C" float fe10_battle_model_scale(const void* charData) {
    std::lock_guard<std::mutex> g(gPlanMutex);
    const char* name = mapModelName(charData);
    if (!name) return 1.0f;
    auto it = gScaled.find(name);
    return it == gScaled.end() ? 1.0f : it->second;
}

/* size factor of the model a map unit has loaded. A laguz that transforms gets the beast model
   (rE transformEffectModelSwap: flag 4 only while loading) well before it counts as a beast: going by its current
   character data the beast was drawn at the size of the human model until the transformation ended */
static std::map<const void*, float> gUnitScale;
extern "C" void fe10_battle_model_loaded(const void* unit, const void* charData) {
    float s = fe10_battle_model_scale(charData);
    std::lock_guard<std::mutex> g(gPlanMutex);
    gUnitScale[unit] = s;
}
extern "C" float fe10_battle_model_unit_scale(const void* unit, const void* charData) {
    {
        std::lock_guard<std::mutex> g(gPlanMutex);
        auto it = gUnitScale.find(unit);
        if (it != gUnitScale.end()) return it->second;
    }
    return fe10_battle_model_scale(charData);
}

/* plan key (units.txt) of the unit's battle model, "" = map model (bmlineup.cpp log) */
extern "C" const char* fe10_battle_model_key(const void* charData) {
    std::lock_guard<std::mutex> g(gPlanMutex);
    const char* name = mapModelName(charData);
    return name ? name : "";
}

/* weapon scale of one unit's battle model (units.txt ^f, review fixes such as Boyd's axe); 1 = as the battle data says */
extern "C" float fe10_battle_weapon_unit_scale(const void* charData) {
    std::lock_guard<std::mutex> g(gPlanMutex);
    const char* name = mapModelName(charData);
    if (!name) return 1.0f;
    auto it = gWScaled.find(name);
    return it == gWScaled.end() ? 1.0f : it->second;
}

/* rE fe10_bm_weapon_draw (fn_800F7890.cpp): -1 = the unit has no battle model; 0 = take the
   weapon of its equipped item from the battle data; 1 = override from settings.ini
   map.battle_models_weapons = <map model>=<xwp model>@<node>[*scale],... (env
   FE10_BATTLE_MODELS_WEAPONS; an empty model = no weapon) */
extern "C" int fe10_battle_weapon(const void* charData, char* weapon, int wn, char* node, int nn, float* scale) {
    std::lock_guard<std::mutex> g(gPlanMutex);   /* buildPlan erases from gScaled on the loader thread */
    const char* name = mapModelName(charData);
    if (!name || !gScaled.count(name)) return -1;
    static std::string list = [] {   /* read once: called for every unit every frame */
        const char* e = getenv("FE10_BATTLE_MODELS_WEAPONS");
        return std::string(e ? e : fe10_setting("map.battle_models_weapons", ""));
    }();
    if (list.empty()) return 0;
    std::string key = std::string(name);
    if (!key.empty() && key.back() == '~') key.pop_back();
    key += "=";
    size_t p = 0;
    while (p < list.size()) {
        size_t e = list.find(',', p);
        if (e == std::string::npos) e = list.size();
        std::string item = list.substr(p, e - p);
        p = e + 1;
        if (item.compare(0, key.size(), key)) continue;
        std::string v = item.substr(key.size());
        size_t at = v.find('@'), st = v.find('*');
        std::string w = v.substr(0, at), n = at == std::string::npos ? "_r_hand_" : v.substr(at + 1, st == std::string::npos ? std::string::npos : st - at - 1);
        *scale = st == std::string::npos ? 1.0f : (float)atof(v.c_str() + st + 1);
        weapon[0] = 0;
        if (w.empty()) return 1;
        snprintf(weapon, (size_t)wn, "%s", w.c_str());
        snprintf(node, (size_t)nn, "%s", n.c_str());
        return 1;
    }
    return 0;
}

/* rE BMW_FromItem: the weapon model of an item id ("IID_IRONSWORD") as the battle scene
   picks it (FE10BWeapon: +4 id without "IID_", +8 model, +0x20 type, +0x22 scale) */
extern "C" int fe10_battle_weapon_of(const char* iid, char* model, int mn, int* type, float* scale) {
    std::lock_guard<std::mutex> g(gPlanMutex);
    if (!gWeaponsRead) readWeapons();
    if (!iid) return 0;
    if (!strncmp(iid, "IID_", 4)) iid += 4;
    auto it = gWeapons.find(iid);
    if (it == gWeapons.end()) return 0;
    snprintf(model, (size_t)mn, "%s", it->second.model.c_str());
    *type = it->second.type;
    /* Ike's and the Black Knight's map models carry an oversized Ragnell / Alondite (about as long as they are tall): listed weapons
       are scaled up to match, settings.ini map.battle_models_weapon_scale = "ID:factor,..."
       (item id without "IID_", default "RAGNELL:1.4,ALONDITE:1.4"); all others keep their battle size */
    static const std::map<std::string, float> ws = [] {
        std::map<std::string, float> m;
        const char* e = getenv("FE10_BATTLE_MODELS_WEAPON_SCALE");
        std::string v = e ? e : fe10_setting("map.battle_models_weapon_scale", "RAGNELL:1.4,ALONDITE:1.4");
        size_t p = 0;
        while (p < v.size()) {
            size_t c = v.find(',', p);
            if (c == std::string::npos) c = v.size();
            std::string t = v.substr(p, c - p);
            size_t k = t.find(':');
            if (k != std::string::npos) {
                float f = (float)atof(t.c_str() + k + 1);
                std::string id = t.substr(0, k);
                while (!id.empty() && id[0] == ' ') id.erase(0, 1);
                if (!id.compare(0, 4, "IID_")) id.erase(0, 4);
                if (f > 0 && !id.empty()) m[id] = f;
            }
            p = c + 1;
        }
        return m;
    }();
    auto f = ws.find(iid);
    *scale = it->second.scale * (f == ws.end() ? 1.0f : f->second);
    return 1;
}

/* rE unitModelHideListedParts: 1 if this unit is drawn with a battle model */
extern "C" int fe10_battle_model_active(const void* charData) {
    std::lock_guard<std::mutex> g(gPlanMutex);
    return mapModelName(charData) != nullptr;
}
