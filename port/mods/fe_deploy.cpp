// fe10.map on_deploy and fe10.units on_side helpers (fe10/svc_fe.h, docs/port/SCRIPTING.md): a
// unit's deployment record between its reading and its use, and the person of a unit that changes
// lists. Pure rules: fe_deploy_logic.hpp.
#include "fe_common.hpp"
#include "fe_deploy_logic.hpp"
#include "fe_events_base_logic.hpp"

#include "fe10/host.h"

extern "C" void* fe10_alloc(size_t size, size_t align);

namespace {
using namespace fe10::fe;
namespace dl = fe10::fe::deploy;

// One copy per distinct text, never freed: the loader keeps the slots until the unit exists, and
// the game reads them again from its own records. The IDs a mod can name are bounded (296 items
// with 4 options, 142 skills, 461 persons, 171 jobs), so the pool is too.
constexpr size_t poolTexts = 2048, poolBytes = 64 * 1024;
std::map<std::string, uint32_t> gTexts;
char* gPool;
size_t gUsed;

uint32_t text_slot(const char* text) {
    auto it = gTexts.find(text);
    if (it != gTexts.end()) return it->second;
    const size_t n = strlen(text) + 1;
    if (!gPool) gPool = static_cast<char*>(fe10_alloc(poolBytes, 8));
    if (!gPool || gTexts.size() >= poolTexts || gUsed + n > poolBytes) return 0;
    char* p = gPool + gUsed;
    memcpy(p, text, n);
    gUsed += n;
    const uint32_t at = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p) - fe10_win);
    gTexts.emplace(text, at);
    return at;
}

// A text of the record: the disc's (game memory) or one of the pool.
const char* slot_text(const uint8_t* slot) {
    const uint32_t wii = u32at(slot);
    if (!wii) return nullptr;
    const uintptr_t a = reinterpret_cast<uintptr_t>(gPool) - fe10_win;
    if (gPool && wii >= a && wii < a + gUsed) return reinterpret_cast<const char*>(fe10_win + wii);
    return text_at(wii);
}

bool known(int table, const char* id) { return gData.find(table, id) > 0; }
} // namespace

extern "C" {
int fe10_fe_deploy_get(const void* rec, Fe10DeployUnit* out) {
    if (!rec || !out) return 0;
    const uint8_t* r = static_cast<const uint8_t*>(rec);
    uint16_t v[2];
    memcpy(v, r, 4);
    const auto s8 = [&](int off) { return static_cast<int>(static_cast<int8_t>(r[off])); };
    out->serial = v[0];
    out->flags = v[1];
    out->pid = slot_text(r + dl::oPid);
    out->jid = slot_text(r + dl::oJid);
    out->army = r[dl::oArmy];
    out->level = r[dl::oLevel];
    out->x = s8(dl::oX);
    out->y = s8(dl::oY);
    out->x_end = s8(dl::oXEnd);
    out->y_end = s8(dl::oYEnd);
    out->gauge = r[dl::oGauge];
    for (int i = 0; i < dl::stats; ++i) out->stat_mod[i] = s8(dl::oStats + i);
    for (int i = 0; i < dl::items; ++i) out->items[i] = slot_text(r + dl::oItems + 4 * i);
    for (int i = 0; i < dl::skills; ++i) out->skills[i] = slot_text(r + dl::oSkills + 4 * i);
    return out->pid != nullptr;
}

const char* fe10_fe_deploy_set(void* rec, const Fe10DeployUnit* in, unsigned fields) {
    if (!rec || !in) return "record";
    uint8_t* r = static_cast<uint8_t*>(rec);
    uint8_t n[dl::recSize]; // written back only when every field is accepted
    memcpy(n, r, sizeof n);
    const auto put_text = [&](int off, const char* text) {
        const uint32_t slot = text ? text_slot(text) : 0;
        memcpy(n + off, &slot, 4);
        return !text || slot != 0;
    };
    const auto put_byte = [&](int off, int v, int lo, int hi) {
        if (!dl::in_range(v, lo, hi)) return false;
        n[off] = static_cast<uint8_t>(v);
        return true;
    };
    char id[dl::idMax + 1];
    if (fields & FE10_DEPLOY_PID && (!in->pid || !known(FE10_DATA_PERSON, in->pid) || !put_text(dl::oPid, in->pid))) return "pid";
    if (fields & FE10_DEPLOY_JID && (!in->jid || !known(FE10_DATA_JOB, in->jid) || !put_text(dl::oJid, in->jid))) return "jid";
    if (fields & FE10_DEPLOY_ARMY && !put_byte(dl::oArmy, in->army, 0, dl::armyMax)) return "army";
    if (fields & FE10_DEPLOY_LEVEL && !put_byte(dl::oLevel, in->level, 0, dl::levelMax)) return "level";
    if (fields & FE10_DEPLOY_X && !put_byte(dl::oX, in->x, 0, dl::tileMax)) return "x";
    if (fields & FE10_DEPLOY_Y && !put_byte(dl::oY, in->y, 0, dl::tileMax)) return "y";
    if (fields & FE10_DEPLOY_X_END && !put_byte(dl::oXEnd, in->x_end, 0, dl::tileMax)) return "x_end";
    if (fields & FE10_DEPLOY_Y_END && !put_byte(dl::oYEnd, in->y_end, 0, dl::tileMax)) return "y_end";
    if (fields & FE10_DEPLOY_GAUGE && !put_byte(dl::oGauge, in->gauge, 0, dl::gaugeMax)) return "gauge";
    if (fields & FE10_DEPLOY_STAT_MOD)
        for (int i = 0; i < dl::stats; ++i)
            if (!put_byte(dl::oStats + i, in->stat_mod[i], -128, 127)) return "stat_mod";
    if (fields & FE10_DEPLOY_ITEMS)
        for (int i = 0; i < dl::items; ++i) {
            const char* t = in->items[i];
            if (t && (!dl::split_options(t, dl::itemOptions, id) || !known(FE10_DATA_ITEM, id))) return "items";
            if (!put_text(dl::oItems + 4 * i, t)) return "items";
        }
    if (fields & FE10_DEPLOY_SKILLS)
        for (int i = 0; i < dl::skills; ++i) {
            const char* t = in->skills[i];
            if (t && (!dl::split_options(t, dl::skillOptions, id) || !known(FE10_DATA_SKILL, id))) return "skills";
            if (!put_text(dl::oSkills + 4 * i, t)) return "skills";
        }
    memcpy(r, n, sizeof n);
    return nullptr;
}

const char* fe10_fe_unit_pid(int unit) {
    const uint8_t* u = unit_rec(unit);
    return u ? id_of(FE10_DATA_PERSON, u32at(u + 0xEC)) : nullptr;
}
}
