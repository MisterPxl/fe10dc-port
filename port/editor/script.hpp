// Assembler for an event script (CMB). Headers and offset tables are little endian, VM operands are
// big endian. Names come from our own code, never from a project. Independent reader: tools/formats/cmb.py.
#pragma once

#include "bytes.hpp"

#include <cstring>
#include <utility>

namespace fe10::editor::rd {

enum EventKind : uint8_t { Plain = 0, FlagSet = 1, Turn = 3, Area = 4, Location = 5, AfterAction = 7, Talk = 8, BattleTalk = 9, UnitDefeat = 11 };

// Commands of a Location event: maps_events.md 4.2.
enum Command : uint16_t { Visit = 9, Door = 11, Chest = 12, Seize = 13, Escape = 14, Destroy = 38, Arrive = 42, Break = 58 };

class Script {
    Bytes strings, code;
    struct Function { std::string name; uint8_t kind; std::vector<uint16_t> params; Bytes body; };
    std::vector<Function> functions;
    bool fits = true;

    void operand(uint8_t opcode, size_t number) {
        if (number > 0x7fff) fits = false; // the VM extends the sign
        code.insert(code.end(), {opcode, uint8_t(number >> 8), uint8_t(number)});
    }
    size_t jump(uint8_t opcode) {
        operand(opcode, 0);
        return code.size() - 2;
    }
public:
    size_t text(const std::string& s) { return push(strings, s); }
    void op(uint8_t opcode) { code.push_back(opcode); }
    void arg(const std::string& s) { operand(0x1d, text(s)); }
    void arg(int n) {
        if (n < 0) { // as the disc's scripts do
            arg(-n);
            return op(0x27);
        }
        if (n <= 0x7fff) return operand(0x1a, size_t(n));
        op(0x1b);
        word(code, uint32_t(n));
    }
    template<class... Args> void value(const char* name, Args... args) {
        (arg(args), ...);
        invoke(name, sizeof...(args));
    }
    void invoke(const char* name, uint8_t count) { // with arguments already on the stack
        operand(0x38, text(name));
        op(count);
    }
    template<class... Args> void call(const char* name, Args... args) {
        value(name, args...);
        op(0x20);
    }
    // Each returns the place to give to here(), where the script goes on.
    size_t skip_if_true() { return jump(0x3b); }
    size_t skip_if_false() { return jump(0x3d); }
    void here(size_t pc) {
        const auto delta = code.size() - pc;
        if (delta > 0x7fff) fits = false;
        code[pc] = uint8_t(delta >> 8);
        code[pc+1] = uint8_t(delta);
    }
    // A place to jump back to, then the jump. The offset counts from the operand, signed.
    size_t mark() const { return code.size(); }
    void back(size_t to) {
        const auto delta = code.size() + 1 - to;
        if (delta > 0x8000) fits = false;
        const auto offset = uint16_t(-int(delta));
        code.insert(code.end(), {uint8_t(0x3a), uint8_t(offset >> 8), uint8_t(offset)});
    }
    void finish(std::string name, uint8_t kind = Plain, std::vector<uint16_t> params = {}) {
        op(0x45); // return 0
        functions.push_back({std::move(name), kind, std::move(params), {}});
        code.swap(functions.back().body);
    }
    // Empty when a text or a jump is out of reach.
    Bytes assemble(const std::string& file) {
        if (!fits || file.size() > 19) return {};
        align(strings);
        Bytes b(44);
        std::memcpy(b.data(), "cmb", 4);
        std::memcpy(b.data() + 4, file.c_str(), file.size() + 1);
        set_le(b, 24, 0x20061024);
        set_le(b, 36, b.size());
        b.insert(b.end(), strings.begin(), strings.end());
        const auto start = b.size();
        set_le(b, 40, uint32_t(start));
        b.resize(start + 4 * (functions.size()+1));
        for (size_t i = 0; i < functions.size(); ++i) {
            auto& f = functions[i];
            const auto h = b.size();
            set_le(b, start + 4*i, uint32_t(h));
            b.resize(h + 20);
            for (auto p : f.params) b.insert(b.end(), {uint8_t(p), uint8_t(p >> 8)});
            align(b);
            if (!f.name.empty()) {
                set_le(b, h, uint32_t(b.size()));
                push(b, f.name);
                align(b);
            }
            set_le(b, h + 4, uint32_t(b.size()));
            b[h+12] = f.kind;
            b[h+14] = uint8_t(f.params.size());
            b[h+16] = uint8_t(i);
            b[h+17] = uint8_t(i >> 8);
            b.insert(b.end(), f.body.begin(), f.body.end());
            align(b);
        }
        return b;
    }
};
} // namespace fe10::editor::rd
