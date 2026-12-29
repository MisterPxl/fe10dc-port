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
namespace {
void e3_tests(); // lot E3 block below
}

int fe_events_tests() {
    failures = 0;
    e1_tests();
    failures += e2_cmb_tests();
    e3_tests();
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
    // the game's name hash: rO residentSymbolAdd (h37 bucket, h31 compared)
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


/* ---- lot E3: message IDs, shop labels, the message-file patcher, the loaded-container test ---- */
#include "fe_events_base_logic.hpp"

namespace {
namespace eb = fe10::fe::events_base;

// A disc-form message file: labels in the given order, texts packed as the disc does (4-byte aligned).
std::vector<uint8_t> message_file(const std::vector<std::pair<std::string, std::string>>& msgs) {
    std::vector<uint8_t> data, labels, names;
    for (const auto& [id, text] : msgs) {
        const uint32_t at = static_cast<uint32_t>(data.size()), name = static_cast<uint32_t>(names.size());
        data.insert(data.end(), text.begin(), text.end());
        data.push_back(0);
        while (data.size() & 3) data.push_back(0);
        uint8_t e[8];
        eb::put_be32(e, at);
        eb::put_be32(e + 4, name);
        labels.insert(labels.end(), e, e + 8);
        names.insert(names.end(), id.begin(), id.end());
        names.push_back(0);
    }
    std::vector<uint8_t> f(0x20, 0);
    f.insert(f.end(), data.begin(), data.end());
    f.insert(f.end(), labels.begin(), labels.end());
    f.insert(f.end(), names.begin(), names.end());
    eb::put_be32(&f[0], static_cast<uint32_t>(f.size()));
    eb::put_be32(&f[4], static_cast<uint32_t>(data.size()));
    eb::put_be32(&f[12], static_cast<uint32_t>(msgs.size()));
    return f;
}
// The text of `id` in a disc-form file, as mess.py reads it ("" when absent).
std::string text_of(const std::vector<uint8_t>& f, const std::string& id) {
    const uint32_t data = eb::be32(&f[4]), n = eb::be32(&f[12]);
    const size_t labels = 0x20 + data, names = labels + 8 * size_t(n);
    for (uint32_t i = 0; i < n; ++i) {
        const char* name = reinterpret_cast<const char*>(&f[names + eb::be32(&f[labels + 8 * i + 4])]);
        if (id == name) return reinterpret_cast<const char*>(&f[0x20 + eb::be32(&f[labels + 8 * i])]);
    }
    return {};
}
// The same file as the game holds it after residentDataLink: header and tables native, +0x1F = 1.
std::vector<uint8_t> loaded(std::vector<uint8_t> f) {
    const uint32_t data = eb::be32(&f[4]), n = eb::be32(&f[12]);
    for (size_t at = 0; at < 0x14; at += 4) {
        const uint32_t v = eb::be32(&f[at]);
        memcpy(&f[at], &v, 4);
    }
    for (size_t at = 0x20 + data; at < 0x20 + data + 8 * size_t(n); at += 4) {
        const uint32_t v = eb::be32(&f[at]);
        memcpy(&f[at], &v, 4);
    }
    f[0x1F] = 1;
    return f;
}

void e3_tests() {
    // hashes: the game's registry functions (h * 37 / h * 31 over the bytes)
    expect(eb::hash37("A") == 65 && eb::hash31("AB") == 65 * 31 + 66, "registry hashes");
    expect(eb::hash37("MMM_LIBRARY") != eb::hash31("MMM_LIBRARY"), "two different hashes");

    expect(eb::valid_id("MMM_LIBRARY") && eb::valid_id("MT_C09_s\x8e\x78"), "message IDs, Shift-JIS bytes too");
    expect(!eb::valid_id("") && !eb::valid_id(nullptr) && !eb::valid_id("A\tB") && !eb::valid_id(std::string(128, 'A').c_str()),
           "empty, control byte, 128 bytes");
    expect(eb::valid_text(std::string(4095, 'x').c_str()) && !eb::valid_text(std::string(4096, 'x').c_str()), "text length");

    expect(eb::shop_label(eb::WeaponShop, "C0105") == "WSHOP_ITEMS_C0105", "weapon label");
    expect(eb::shop_label(eb::ItemShop, "C0105") == "ISHOP_ITEMS_C0105", "item label");
    expect(eb::shop_label(2, "C0105").empty() && eb::shop_label(0, "C01-05").empty() && eb::shop_label(0, "").empty() &&
               eb::shop_label(0, "C0105C0105C0105C") .empty(),
           "bad kind or chapter ID");
    {
        uint8_t slot[8];
        eb::put_entry(slot, 0x80123456u, true, 7);
        uint32_t name;
        memcpy(&name, slot, 4);
        expect(name == 0x80123456u && slot[4] == 1 && slot[5] == 7 && slot[6] == 0, "a one-time entry");
        eb::put_entry(slot, 0x80123456u, false, 7);
        expect(slot[4] == 0 && slot[5] == 0, "a plain entry keeps no flag");
    }

    const auto file = message_file({{"MS_A", "Hello"}, {"MS_B", "World!"}, {"MS_C", ""}});
    {
        std::vector<uint8_t> out;
        std::string missing;
        expect(eb::patch_messages(file, {{"MS_B", "Changed text"}}, out, missing) == eb::PatchOk, "patch ok");
        expect(text_of(out, "MS_A") == "Hello" && text_of(out, "MS_B") == "Changed text" && text_of(out, "MS_C").empty(),
               "patched texts read back");
        expect(eb::be32(&out[0]) == out.size() && (eb::be32(&out[4]) & 3) == 0 && eb::be32(&out[4]) == eb::be32(&file[4]) + 16,
               "sizes: appended text padded to 4 bytes");
        expect(eb::patch_messages(file, {{"MS_X", "x"}}, out, missing) == eb::PatchUnknownId && missing == "MS_X", "unknown ID");
        expect(eb::patch_messages(file, {{"MS_A", std::string(4096, 'x')}}, out, missing) == eb::PatchBadArgument, "text too long");
        expect(eb::patch_messages(file, {{"MS_A", std::string("a\0b", 3)}}, out, missing) == eb::PatchBadArgument, "NUL in text");
        auto bad = file;
        bad.pop_back();
        expect(eb::patch_messages(bad, {{"MS_A", "x"}}, out, missing) == eb::PatchBadFile, "size field mismatch");
        auto odd = file;
        eb::put_be32(&odd[4], eb::be32(&odd[4]) - 1);
        expect(eb::patch_messages(odd, {{"MS_A", "x"}}, out, missing) == eb::PatchBadFile, "data size not a multiple of 4");
        std::map<std::string, std::string> big;
        for (int i = 0; i < 300; ++i) big["MS_A"] = std::string(4000, 'y');
        expect(eb::patch_messages(file, big, out, missing) == eb::PatchOk, "one ID changed many times: last wins");
        // the patched file is still a message container once loaded
        expect(eb::patch_messages(file, {{"MS_B", "Changed text"}}, out, missing) == eb::PatchOk, "patch again");
        const auto mem = loaded(out);
        const uint32_t moved = eb::be32(&out[4]) - 16;
        expect(eb::message_container(mem.data(), mem.size(), moved, "MS_B"), "patched label found in the loaded file");
        expect(!eb::message_container(mem.data(), mem.size(), 8, "MS_B"), "the old text is no longer MS_B");
    }
    {
        const auto mem = loaded(file);
        expect(eb::message_container(mem.data(), mem.size(), 0, "MS_A"), "loaded message file");
        expect(eb::message_container(mem.data(), mem.size(), 8, "MS_B"), "second label");
        expect(!eb::message_container(mem.data(), mem.size(), 0, "MS_B"), "label at another offset");
        expect(!eb::message_container(mem.data(), mem.size(), 0, "MS_"), "prefix of a name");
        expect(!eb::message_container(mem.data(), 0x10, 0, "MS_A"), "too short to read");
        auto unregistered = mem;
        unregistered[0x1F] = 0;
        expect(!eb::message_container(unregistered.data(), unregistered.size(), 0, "MS_A"), "labels not registered");
        auto pointers = mem;
        const uint32_t one = 1;
        memcpy(&pointers[8], &one, 4);
        expect(!eb::message_container(pointers.data(), pointers.size(), 0, "MS_A"), "a file with pointers is no message file");
    }
    {
        struct Fake {
            uint32_t next = 0x10000000u;
            uint32_t operator()(size_t n) { const uint32_t a = next; next += static_cast<uint32_t>((n + 3) & ~size_t(3)); return a; }
        } alloc;
        eb::TextPool<Fake> pool;
        const uint32_t a = pool.get("Archive", alloc), b = pool.get("Archive", alloc), c = pool.get("Other", alloc);
        expect(a && a == b && c != a && pool.owns(a) && !pool.owns(0x10000100u), "one copy per text");
        int got = 2;
        for (int i = 0; i < 400; ++i) got += pool.get(("t" + std::to_string(i)).c_str(), alloc) ? 1 : 0;
        expect(got == static_cast<int>(eb::poolTexts), "at most 256 texts");
        eb::TextPool<Fake> bytes;
        expect(bytes.get(std::string(4000, 'a').c_str(), alloc) != 0, "a long text");
        int n = 1;
        for (int i = 0; i < 40; ++i) n += bytes.get(std::string(4000, 'b' + i % 20).append(std::to_string(i)).c_str(), alloc) ? 1 : 0;
        expect(n * 4006 <= static_cast<int>(eb::poolBytes) + 4006 && n < 41, "at most 64 KiB");
    }
}
} // namespace
