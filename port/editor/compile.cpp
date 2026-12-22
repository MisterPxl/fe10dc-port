// Narrow writers for the preview. Layouts: docs/formats/maps_events.md,
// docs/formats/text.md and tools/formats/{isbin,cmb,dispos}.py.
#include "radiant.hpp"
#include "bytes.hpp"
#include "script.hpp"

#include <algorithm>
#include <array>
#include <cstring>

namespace fe10::editor::rd {
Bytes container(const Bytes& data, const Bytes& pointers, const Bytes& labels, const Bytes& names) {
    Bytes b(32);
    set_be(b, 4, data.size());
    set_be(b, 8, pointers.size() / 4);
    set_be(b, 12, labels.size() / 8);
    for (auto block : {&data, &pointers, &labels, &names})
        b.insert(b.end(), block->begin(), block->end());
    set_be(b, 0, b.size());
    return b;
}

namespace {
Bytes dispos(const Plan& p, const string& rank) {
    Bytes data, pointers, labels, names;
    std::map<size_t, string> refs;
    int serial = rank == "n" ? 4000 : 6000;
    for (bool player : {true, false}) {
        word(labels, data.size());
        word(labels, push(names, p.map + (player ? "_mikata_" : "_teki_") + rank));
        const size_t group = data.size();
        data.insert(data.end(), {0, 7, 1, uint8_t(player ? 1 : 14)});
        for (auto& u : p.units) {
            if ((u.player && !u.guest) != player) continue;
            ++data[group];
            const size_t o = data.size();
            data.resize(o + 104);
            set_be(data, o, (uint32_t(serial++) << 16) | (player ? 0x184c : 0x49));
            refs[o+4] = u.pid;
            refs[o+8] = u.jid;
            data[o+12] = data[o+14] = uint8_t(u.tile.x);
            data[o+13] = data[o+15] = uint8_t(u.tile.y);
            data[o+16] = u.disc ? 0 : 1; // level, 0: the person's own
            data[o+29] = data[o+30] = 1;
            data[o+17] = data[o+19] = player ? 0 : 1;
            for (size_t j = 0; j < u.inventory.size(); ++j) refs[o+36+4*j] = u.inventory[j];
            refs[o+84] = player ? "SEQ_NOATTACK" : "SEQ_ALLUNITATTACK100";
            refs[o+88] = player ? "SEQ_NOMOVE" : "SEQ_NEARESTUNITMOVE";
            refs[o+92] = player ? "SEQ_NOHEAL" : "SEQ_NORMALHEAL";
            refs[o+96] = "MTYPE_NORMAL";
            refs[o+100] = "SEQ_NOMOVE";
        }
    }
    for (auto& entry : refs) {
        word(pointers, entry.first);
        auto off = push(data, entry.second);
        set_be(data, entry.first, off);
    }
    align(data);
    return container(data, pointers, labels, names);
}

// The startup and after-action hooks of the preview. Never project text as a name.
Bytes preview_script(const Plan& p) {
    Script s;
    auto speak = [&](const char* trigger) {
        auto i = p.cues.find(trigger);
        if (i != p.cues.end()) for (auto& label : i->second) s.call("TalkEvent", label);
    };
    const auto& hero = *std::find_if(p.units.begin(), p.units.end(), [](auto& u) { return u.player; });
    s.finish("Startup");
    s.call("BlackOut");
    s.call("MapLoad", p.map);
    s.call("InstantDisposRank", p.map + "_teki");
    s.call("InstantDisposRank", p.map + "_mikata");
    s.call("UnitFocusByPID_Wait", hero.pid);
    s.call("FadeIn", 100);
    s.call("FadeWait");
    speak("start");
    s.call("MapInfoShow");
    s.finish("Opening0");

    // One player. ForceUnitGetByPID returns its live slot, or zero once
    // lost. Check defeat first. The host observes the top-level return
    // after any native dialogue has completed. No retail chapter transition.
    s.value("ForceUnitGetByPID", 0, hero.pid);
    auto alive = s.skip_if_true();
    speak("defeat");
    s.arg(2);
    s.op(0x39);
    s.here(alive);
    if (p.goal) {
        s.value("ForceUnitGetByPID", 0, hero.pid);
        s.value("UnitGetByPos", p.goal->x, p.goal->y);
        s.op(0x30); // different slots
    } else s.value("ForceGetCount", 1);
    auto playing = s.skip_if_true();
    speak("victory");
    s.op(0x46); // return 1
    s.here(playing);
    s.finish("", AfterAction);
    return s.assemble("C0101.cmb");
}

// Edit mode: the opening never ends, so the game never reaches a turn, a menu or the map cursor.
// The map and the units stand still on screen.
Bytes edit_script(const Plan& p) {
    Script s;
    const auto& hero = *std::find_if(p.units.begin(), p.units.end(), [](auto& u) { return u.player; });
    s.finish("Startup");
    s.call("BlackOut");
    s.call("MapLoad", p.map);
    s.call("InstantDisposRank", p.map + "_teki");
    s.call("InstantDisposRank", p.map + "_mikata");
    s.call("UnitFocusByPID_Wait", hero.pid);
    s.call("FadeIn", 100);
    s.call("FadeWait");
    const auto top = s.mark();
    s.op(0x3f); // yield
    s.back(top);
    s.finish("Opening0");
    return s.assemble("C0101.cmb");
}
} // namespace

Files compile(const Plan& plan, bool edit) {
    Files result;
    result["Scripts/C0101.cmb"] = edit ? edit_script(plan) : preview_script(plan);
    for (auto rank : {"n", "h"})
        result["zmap/" + plan.map + "/dispos_" + rank + ".bin"] = dispos(plan, rank);
    return result;
}

bool messages(Bytes& table, const Messages& edits, bool allow_new) {
    // Uncompressed IS container, no relocations. Message text (unlike
    // disposition strings) MUST start on a four-byte boundary.
    if (table.size() < 32 || table.size() > 8*1024*1024 || be(table, 0) != table.size() ||
        be(table, 8) || be(table, 16)) return false;
    const size_t size = be(table, 4), count = be(table, 12);
    const size_t first = 32 + size, pool = first + count * 8;
    if (pool > table.size() || size % 4) return false;
    Bytes data(table.begin()+32, table.begin()+first);
    Bytes labels(table.begin()+first, table.begin()+pool);
    Bytes names(table.begin()+pool, table.end());
    Messages pending = edits;
    for (size_t i = 0; i < count; ++i) {
        size_t text = be(labels, i*8), off = be(labels, i*8+4);
        if (text >= size || text % 4 || off >= names.size() ||
            !std::memchr(data.data()+text, 0, size-text)) return false;
        auto name = reinterpret_cast<const char*>(names.data()+off);
        if (!std::memchr(name, 0, names.size()-off)) return false;
        auto it = pending.find(name);
        if (it == pending.end()) continue;
        set_be(labels, i*8, push(data, it->second));
        align(data);
        pending.erase(it);
    }
    if (!allow_new && !pending.empty()) return false;
    for (auto& edit : pending) {
        word(labels, push(data, edit.second));
        word(labels, push(names, edit.first));
        align(data);
    }
    table = container(data, {}, labels, names);
    return true;
}
} // namespace fe10::editor::rd
