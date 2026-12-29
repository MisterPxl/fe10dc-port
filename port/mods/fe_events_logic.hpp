// fe10.events pure logic (lot E1): which trigger parameters are plain values, which events a
// mod may skip, and the bytecode scan that marks an event as mandatory. No game globals: the
// game side (fe_events.cpp) and the tests (tests/fe_events_tests.cpp) both include it.
// Evidence and limits: docs/port/SERVICES.md "fe10.events skip, trigger parameters, chapter
// transitions (lot E1)" and docs/formats/maps_events.md 4.2 / 4.3.
#pragma once
#include <cstdint>
#include <cstring>
#include <set>
#include <vector>

namespace fe10::fe::events {

// A plain-value trigger parameter: the u16 slot `slot` of header +0x14, read by the game as s16.
struct ParamSpec {
    const char* name;
    int slot;
    int lo, hi;
};

// The plain-value parameters of a trigger kind (the others are string-table offsets). Ranges:
// turn 0..9999 (phaseAdvance caps the turn counter at 9999; 0 = any), phase -1..3 (-1 = any;
// GameData +0x11 cycles 0, 3, 1, 2), map tiles 0..63 (a map is at most 64 tiles; x1/y1 <= 0
// count from the far edge, eventNodeMatchActionArea), army -1..3 (-1 = any), command 0..255, both_ways 0..1.
inline const ParamSpec* param_specs(int kind, int* count) {
    static const ParamSpec turn[] = {{"turn_min", 0, 0, 9999}, {"turn_max", 1, 0, 9999}, {"phase", 2, -1, 3}};
    static const ParamSpec area[] = {{"x0", 0, 0, 63}, {"y0", 1, 0, 63}, {"x1", 2, -63, 63}, {"y1", 3, -63, 63},
                                     {"army", 4, -1, 3}};
    static const ParamSpec location[] = {{"x", 0, 0, 63}, {"y", 1, 0, 63}, {"command", 2, 0, 255}};
    static const ParamSpec talk[] = {{"both_ways", 2, 0, 1}};
    switch (kind) {
    case 3:
    case 6: *count = 3; return turn;
    case 4: *count = 5; return area;
    case 5: *count = 3; return location;
    case 8:
    case 9: *count = 1; return talk;
    }
    *count = 0;
    return nullptr;
}

inline const ParamSpec* find_param(int kind, const char* name) {
    int n;
    const ParamSpec* specs = param_specs(kind, &n);
    for (int i = 0; name && i < n; ++i)
        if (strcmp(specs[i].name, name) == 0) return &specs[i];
    return nullptr;
}

// Kinds run by eventCallerStep that a mod may skip: turn (3), area (4), turn_end (6), talk (8),
// battle_talk (9), unit_action (15). Refused: flag_set (1, 2: gf_complete ends the chapter),
// after_action (7: win and loss checks), unit_retreat / unit_defeat (10, 11: game over and
// death quotes), and kinds 17 and 18 (meaning unknown). The other kinds never reach the hook.
inline bool skippable_kind(int kind) {
    return kind == 3 || kind == 4 || kind == 6 || kind == 8 || kind == 9 || kind == 15;
}

// Operand bytes after opcode `op` (docs/formats/maps_events.md 4.3); `next` is the first operand
// byte, needed by `call` (one byte, or two when its high bit is set).
inline int operand_size(uint8_t op, uint8_t next) {
    if (op >= 0x01 && op <= 0x18) return (op - 1) % 2 == 0 ? 1 : 2; // B and H forms of ld/lea
    switch (op) {
    case 0x19: case 0x1C: case 0x41: return 1;
    case 0x1A: case 0x1D: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: return 2;
    case 0x1B: case 0x1E: case 0x40: return 4;
    case 0x37: return next & 0x80 ? 2 : 1;
    case 0x38: return 3;
    }
    return 0;
}

// Memory seen by the scan. `byte(a)` is the code byte at address a, or -1 outside readable
// memory; `chapter_flag(off)` says whether string-table offset `off` of the scanned script is a
// text starting with "gf_"; `local_code(i)` is the code address of function i of the same
// script, or 0.
struct CodeView {
    virtual ~CodeView() = default;
    virtual int byte(uint32_t a) const = 0;
    virtual bool chapter_flag(uint32_t off) const = 0;
    virtual uint32_t local_code(unsigned index) const = 0;
};

// True when the code reachable from `code` (following jumps, both sides of conditional jumps
// and `call` into functions of the same script, not `callname`) pushes a string starting with
// "gf_" (gf_complete, gf_gameover: the chapter's end and loss flags). Unreadable code also
// answers true, so that an event that cannot be checked is never skipped. At most `budget`
// instructions are decoded; running out also answers true.
inline bool mentions_chapter_flag(const CodeView& m, uint32_t code, unsigned budget = 1u << 16) {
    std::vector<uint32_t> work{code};
    std::set<uint32_t> seen, functions{code};
    while (!work.empty()) {
        uint32_t pc = work.back();
        work.pop_back();
        while (seen.insert(pc).second) {
            if (budget-- == 0) return true;
            const int op = m.byte(pc);
            if (op < 0) return true;
            const int first = m.byte(pc + 1);
            const int size = operand_size(static_cast<uint8_t>(op), static_cast<uint8_t>(first < 0 ? 0 : first));
            uint32_t v = 0;
            for (int i = 0; i < size; ++i) {
                const int b = m.byte(pc + 1 + i);
                if (b < 0) return true;
                v = v << 8 | static_cast<uint32_t>(b);
            }
            const uint32_t operand = pc + 1;
            if (op >= 0x1C && op <= 0x1E && m.chapter_flag(v)) return true;
            if (op == 0x37) {
                const unsigned index = size == 2 ? ((v >> 8) & 0x7F) << 8 | (v & 0xFF) : v;
                const uint32_t target = m.local_code(index);
                if (!target) return true;
                if (functions.insert(target).second) work.push_back(target);
            }
            if (op == 0x39 || op == 0x45 || op == 0x46) break; // returns
            if (op >= 0x3A && op <= 0x3E) {
                const uint32_t target = operand + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v)));
                if (op == 0x3A) {
                    pc = target;
                    continue;
                }
                work.push_back(target);
            }
            pc = operand + static_cast<uint32_t>(size);
        }
    }
    return false;
}

} // namespace fe10::fe::events
