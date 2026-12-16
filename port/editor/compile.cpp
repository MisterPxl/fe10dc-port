// Narrow writers for the preview. Layouts: docs/formats/maps_events.md,
// docs/formats/text.md and tools/formats/{isbin,cmb,dispos}.py.
#include "radiant.hpp"

#include <algorithm>
#include <array>
#include <cstring>

namespace fe10::editor::rd {
namespace {
uint32_t be(const Bytes& b, size_t i) {
    return uint32_t(b[i]) << 24 | uint32_t(b[i+1]) << 16 | uint32_t(b[i+2]) << 8 | b[i+3];
}
void set_be(Bytes& b, size_t i, uint32_t n) {
    for (int j = 0; j < 4; ++j) b[i+j] = uint8_t(n >> (24 - 8*j));
}
void set_le(Bytes& b, size_t i, uint32_t n) {
    for (int j = 0; j < 4; ++j) b[i+j] = uint8_t(n >> (8*j));
}
size_t push(Bytes& b, const string& s) {
    size_t i = b.size();
    b.insert(b.end(), s.begin(), s.end());
    b.push_back(0);
    return i;
}
void align(Bytes& b) { while (b.size() % 4) b.push_back(0); }
void word(Bytes& b, uint32_t n) {
    auto i = b.size();
    b.resize(i + 4);
    set_be(b, i, n);
}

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
            if (u.player != player) continue;
            ++data[group];
            const size_t o = data.size();
            data.resize(o + 104);
            set_be(data, o, (uint32_t(serial++) << 16) | (player ? 0x184c : 0x49));
            refs[o+4] = u.pid;
            refs[o+8] = u.jid;
            data[o+12] = data[o+14] = uint8_t(u.tile.x);
            data[o+13] = data[o+15] = uint8_t(u.tile.y);
            data[o+16] = data[o+29] = data[o+30] = 1;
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

// CMB headers and offset tables are little endian. VM operands are big endian.
// The instruction set below covers just the startup and after-action hooks.
// Labels and function names come from this compiler, never from project text.
class Script {
    Bytes strings, code;
    struct Function { string name; uint8_t kind; Bytes body; };
    std::vector<Function> functions;

    void operand(uint8_t opcode, size_t number) {
        code.insert(code.end(), {opcode, uint8_t(number >> 8), uint8_t(number)});
    }
    void arg(const string& s) { operand(0x1d, push(strings, s)); }
    void arg(int n) { operand(0x1a, n); }
    template<class... Args> void value(const char* name, Args... args) {
        (arg(args), ...);
        operand(0x38, push(strings, name));
        code.push_back(sizeof...(args));
    }
    template<class... Args> void call(const char* name, Args... args) {
        value(name, args...);
        code.push_back(0x20);
    }
    void speak(const Plan& p, const char* trigger) {
        auto i = p.cues.find(trigger);
        if (i != p.cues.end()) for (auto& label : i->second) call("TalkEvent", label);
    }
    void finish(string name, uint8_t kind = 0) {
        code.push_back(0x45); // return 0
        functions.push_back({std::move(name), kind, {}});
        code.swap(functions.back().body);
    }
    size_t skip_if_true() {
        auto pc = code.size() + 1;
        operand(0x3b, 0);
        return pc;
    }
    void here(size_t pc) {
        auto delta = code.size() - pc;
        code[pc] = uint8_t(delta >> 8);
        code[pc+1] = uint8_t(delta);
    }
    Bytes assemble() {
        align(strings);
        Bytes b(44);
        std::memcpy(b.data(), "cmb\0C0101.cmb", 13);
        set_le(b, 24, 0x20061024);
        set_le(b, 36, b.size());
        b.insert(b.end(), strings.begin(), strings.end());
        const auto start = b.size();
        set_le(b, 40, start);
        b.resize(start + 4 * (functions.size()+1));
        for (size_t i = 0; i < functions.size(); ++i) {
            auto& f = functions[i];
            auto h = b.size();
            set_le(b, start+4*i, h);
            b.resize(h+20);
            if (!f.name.empty()) {
                set_le(b, h, h+20);
                push(b, f.name);
                align(b);
            }
            set_le(b, h+4, b.size());
            b[h+12] = f.kind;
            b[h+16] = uint8_t(i);
            b.insert(b.end(), f.body.begin(), f.body.end());
            align(b);
        }
        return b;
    }
public:
    Bytes build(const Plan& p) {
        const auto& hero = *std::find_if(p.units.begin(), p.units.end(),
                                        [](auto& u) { return u.player; });
        finish("Startup");
        call("BlackOut");
        call("MapLoad", p.map);
        call("InstantDisposRank", p.map + "_teki");
        call("InstantDisposRank", p.map + "_mikata");
        call("UnitFocusByPID_Wait", hero.pid);
        call("FadeIn", 100);
        call("FadeWait");
        speak(p, "start");
        call("MapInfoShow");
        finish("Opening0");

        // One player. ForceUnitGetByPID returns its live slot, or zero once
        // lost. Check defeat first. The host observes the top-level return
        // after any native dialogue has completed. No retail chapter transition.
        value("ForceUnitGetByPID", 0, hero.pid);
        auto alive = skip_if_true();
        speak(p, "defeat");
        arg(2);
        code.push_back(0x39);
        here(alive);
        if (p.goal) {
            value("ForceUnitGetByPID", 0, hero.pid);
            value("UnitGetByPos", p.goal->x, p.goal->y);
            code.push_back(0x30); // different slots
        } else value("ForceGetCount", 1);
        auto playing = skip_if_true();
        speak(p, "victory");
        code.push_back(0x46); // return 1
        here(playing);
        finish("", 7); // after_action
        return assemble();
    }
};
} // namespace

Files compile(const Plan& plan) {
    Files result;
    result["Scripts/C0101.cmb"] = Script{}.build(plan);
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
