// Pure-logic tests of fe10.events (fe_logic_tests.cpp). Put the logic under test in a header the
// service and this file both include, so it builds without the game.
#include "fe_events_logic.hpp"

#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace {
int failures;
void expect(bool ok, const char* what) {
    if (!ok) {
        fprintf(stderr, "fe_events_tests: %s\n", what);
        ++failures;
    }
}

namespace ev = fe10::fe::events;

/* ---- lot E1: trigger parameters, skippable kinds, the mandatory scan ---- */
// A script image: functions are byte vectors placed at 0x1000 * (index + 1); strings by offset.
struct Image final : ev::CodeView {
    std::map<uint32_t, uint8_t> bytes;
    std::map<uint32_t, std::string> strings;
    std::vector<uint32_t> functions;
    uint32_t add(const std::vector<uint8_t>& code) {
        const uint32_t base = 0x1000 * static_cast<uint32_t>(functions.size() + 1);
        for (size_t i = 0; i < code.size(); ++i) bytes[base + static_cast<uint32_t>(i)] = code[i];
        functions.push_back(base);
        return base;
    }
    int byte(uint32_t a) const override {
        auto it = bytes.find(a);
        return it == bytes.end() ? -1 : it->second;
    }
    bool chapter_flag(uint32_t off) const override {
        auto it = strings.find(off);
        return it == strings.end() || it->second.compare(0, 3, "gf_") == 0;
    }
    uint32_t local_code(unsigned index) const override { return index < functions.size() ? functions[index] : 0; }
};

void e1_tests() {
    int n;
    expect(ev::param_specs(3, &n) && n == 3, "turn has 3 plain parameters");
    expect(ev::param_specs(9, &n) && n == 1 && ev::param_specs(9, &n)[0].slot == 2, "battle_talk: both_ways is slot 2");
    expect(!ev::param_specs(11, &n) && n == 0, "unit_defeat has no plain parameter");
    expect(ev::find_param(4, "army") && ev::find_param(4, "army")->lo == -1, "area army -1..");
    expect(!ev::find_param(4, "flag") && !ev::find_param(3, nullptr) && !ev::find_param(3, "x0"), "unknown names refused");
    expect(ev::find_param(6, "turn_max") && ev::find_param(6, "turn_max")->hi == 9999, "turn_end shares the turn names");
    for (int k : {3, 4, 6, 8, 9, 15}) expect(ev::skippable_kind(k), "skippable kind");
    for (int k : {0, 1, 2, 5, 7, 10, 11, 12, 13, 14, 17, 18, 19, 20}) expect(!ev::skippable_kind(k), "refused kind");

    expect(ev::operand_size(0x01, 0) == 1 && ev::operand_size(0x02, 0) == 2, "ldL B/H");
    expect(ev::operand_size(0x0D, 0) == 1 && ev::operand_size(0x18, 0) == 2, "G forms");
    expect(ev::operand_size(0x37, 0x05) == 1 && ev::operand_size(0x37, 0x81) == 2, "call short/long");
    expect(ev::operand_size(0x38, 0) == 3 && ev::operand_size(0x40, 0) == 4 && ev::operand_size(0x45, 0) == 0, "callname, nop4, ret0");

    {   // pushs "gf_complete" (S1 offset 4) after a forward jump over a ret: found
        Image m;
        m.strings[0] = "ok";
        m.strings[4] = "gf_complete";
        m.add({0x3A, 0x00, 0x03, 0x45, 0x1C, 0x04, 0x45});
        expect(ev::mentions_chapter_flag(m, m.functions[0]), "gf_ string after a jump");
    }
    {   // only a harmless string, both sides of a conditional jump end in returns: not found
        Image m;
        m.strings[0] = "flag";
        m.add({0x19, 0x01, 0x3D, 0x00, 0x04, 0x1C, 0x00, 0x46, 0x45});
        expect(!ev::mentions_chapter_flag(m, m.functions[0]), "no gf_ string");
    }
    {   // the conditional target holds the flag (S2 operand, big-endian offset 0x0102)
        Image m;
        m.strings[0x0102] = "gf_gameover";
        m.add({0x19, 0x01, 0x3B, 0x00, 0x03, 0x45, 0x1D, 0x01, 0x02, 0x45}); // jnz: operand at 3, + 3 = 6
        expect(ev::mentions_chapter_flag(m, m.functions[0]), "gf_ string on the taken side");
    }
    {   // a local call into function 1, which sets the flag; a call loop terminates
        Image m;
        m.strings[8] = "gf_complete";
        m.strings[0] = "x";
        m.add({0x37, 0x01, 0x45});
        m.add({0x37, 0x00, 0x1C, 0x08, 0x45});
        expect(ev::mentions_chapter_flag(m, m.functions[0]), "gf_ string in a called function");
        Image k;
        k.strings[0] = "x";
        k.add({0x37, 0x01, 0x45});
        k.add({0x37, 0x00, 0x1C, 0x00, 0x45});
        expect(!ev::mentions_chapter_flag(k, k.functions[0]), "call loop without gf_");
    }
    {   // unreadable code, a call to a missing function, an unknown string, a backward loop
        Image m;
        m.add({0x19});
        expect(ev::mentions_chapter_flag(m, m.functions[0]), "code running off readable memory");
        Image c;
        c.add({0x37, 0x09, 0x45});
        expect(ev::mentions_chapter_flag(c, c.functions[0]), "call to a missing function");
        Image s;
        s.add({0x1C, 0x10, 0x45});
        expect(ev::mentions_chapter_flag(s, s.functions[0]), "unknown string offset");
        Image l;
        l.add({0x00, 0x3A, 0xFF, 0xFE});
        expect(!ev::mentions_chapter_flag(l, l.functions[0]), "a jump back to the start ends");
        expect(ev::mentions_chapter_flag(l, l.functions[0], 1), "budget exhausted answers true");
    }
}
} // namespace

int e2_cmb_tests(); // lot E2, below

int fe_events_tests() {
    failures = 0;
    e1_tests();
    failures += e2_cmb_tests();
    return failures;
}

/* ---- lot E2: .cmb host builtins (fe_events_cmb_logic.hpp) ---- */
#include "fe_events_cmb_logic.hpp"

int e2_cmb_tests() {
    namespace cmb = fe10::fe::cmb;
    int bad = 0;
    auto check = [&](bool ok, const char* what) {
        if (!ok) {
            fprintf(stderr, "fe_events_tests (E2): %s\n", what);
            ++bad;
        }
    };
    // names
    check(cmb::valid_name("Mod_Add") && cmb::valid_name("Mod_a_1") && cmb::valid_name("Mod__"), "valid names");
    check(!cmb::valid_name(nullptr) && !cmb::valid_name("") && !cmb::valid_name("Mod_"), "empty names");
    check(!cmb::valid_name("UnitGetHP") && !cmb::valid_name("mod_Add") && !cmb::valid_name("MOD_Add"), "prefix");
    check(!cmb::valid_name("Mod_a b") && !cmb::valid_name("Mod_a-b") && !cmb::valid_name("Mod_\xe3\x81\x82"), "characters");
    const std::string longest = "Mod_" + std::string(43, 'x');
    check(cmb::valid_name(longest.c_str()) && !cmb::valid_name((longest + "x").c_str()), "length 47 at most");
    // signatures
    check(cmb::signature_argc("") == 0 && cmb::signature_argc("i") == 1 && cmb::signature_argc("isis") == 4, "signatures");
    check(cmb::signature_argc("iiiiiiii") == 8 && cmb::signature_argc("iiiiiiiii") == -1, "8 arguments at most");
    check(cmb::signature_argc("x") == -1 && cmb::signature_argc("I") == -1 && cmb::signature_argc(nullptr) == -1, "bad signatures");
    // handles
    check(cmb::handle(0) == 0xFE100000u && cmb::handle(63) == 0xFE10003Fu, "handle encoding");
    check(cmb::handle_id(0xFE100000u) == 0 && cmb::handle_id(0xFE10003Fu) == 63, "handle decoding");
    check(cmb::handle_id(0xFE100040u) == -1 && cmb::handle_id(0xFE11FFFFu) == -1, "numbers past the limit");
    check(cmb::handle_id(0x8008DA3Cu) == -1 && cmb::handle_id(0) == -1 && cmb::handle_id(0xFE0F0000u) == -1, "game natives are not handles");
    // the game's name hash: rO fn_80076D48 (h37 bucket, h31 compared)
    check(cmb::hash37("AB") == 'A' * 37u + 'B' && cmb::hash31("AB") == 'A' * 31u + 'B', "hash formulas");
    check(cmb::same_key("Mod_Add", "Mod_Add") && !cmb::same_key("Mod_Add", "Mod_Sub"), "same key");
    // "Aa" and "BB" share the 31-hash (65*31+97 == 66*31+66) but not the 37-hash bucket
    check(cmb::hash31("Aa") == cmb::hash31("BB") && !cmb::same_key("Aa", "BB"), "31-hash collision in another bucket");
    // stack bounds: base 0x80001000, 0x80 words
    check(cmb::args_in_stack(0x80001000u, 0x80, 0x80001000u, 0), "no arguments at the base");
    check(cmb::args_in_stack(0x80001000u, 0x80, 0x80001000u + 0x78 * 4, 8), "8 words ending at the top");
    check(!cmb::args_in_stack(0x80001000u, 0x80, 0x80001000u + 0x79 * 4, 8), "past the top");
    check(!cmb::args_in_stack(0x80001000u, 0x80, 0x80000FFCu, 1), "below the base");
    check(!cmb::args_in_stack(0x80001000u, 0x80, 0x80001002u, 1), "misaligned");
    check(!cmb::args_in_stack(0, 0x80, 0, 0) && !cmb::args_in_stack(0x80001000u, 0, 0x80001000u, 0), "no stack");
    check(!cmb::args_in_stack(0x80001000u, 0x80, 0x80001000u, 9) && !cmb::args_in_stack(0x80001000u, 0x80, 0x80001000u, -1), "argument count");
    // results
    check(cmb::to_result(42) == 42 && cmb::to_result(-7) == -7 && cmb::to_result(2.5) == 3 && cmb::to_result(-2.5) == -2, "rounding");
    check(cmb::to_result(1e12) == INT32_MAX && cmb::to_result(-1e12) == INT32_MIN, "clamping");
    check(cmb::to_result(std::nan("")) == 0, "NaN");
    return bad;
}
