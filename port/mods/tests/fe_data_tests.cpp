// Pure-logic tests of fe10.data (fe_logic_tests.cpp): the extra tables of fe_data_tables.hpp.
#include "fe_data_tables.hpp"

#include <cstdio>
#include <string>
#include <vector>

namespace {
using namespace fe10::fe::tbl;
int failures;
void check(bool ok, const char* what) {
    if (!ok) {
        fprintf(stderr, "fe_data_tests: FAIL %s\n", what);
        failures++;
    }
}
void put32(std::vector<uint8_t>& v, size_t at, uint32_t x) {
    v[at] = x >> 24; v[at + 1] = x >> 16; v[at + 2] = x >> 8; v[at + 3] = x;
}
} // namespace

int fe_data_tests() {
    failures = 0;
    // a fake window: Wii addresses 0x80000000.. are bytes of `mem`
    std::vector<uint8_t> mem(0x1000, 0);
    const uintptr_t win = reinterpret_cast<uintptr_t>(mem.data()) - 0x80000000u;
    const Space sp{win, 0x80000000u, 0x80001000u, 0x90000000u, 0x90000000u};
    check(sp.room(0x80000000u) == 0x1000 && sp.room(0x80000FFFu) == 1 && sp.room(0x80001000u) == 0, "room");
    check(sp.at(0x80000FF0u, 16) && !sp.at(0x80000FF0u, 17) && !sp.at(0x7FFFFFFFu, 1), "at bounds");
    check(sp.wii_of(mem.data() + 8) == 0x80000008u && sp.wii_of(reinterpret_cast<void*>(win - 1)) == 0 && sp.wii_of(reinterpret_cast<void*>(win + 0x100000000ull)) == 0, "wii_of");
    check(sp.host(mem.data() + 0xFFF, 1) && !sp.host(mem.data() + 0xFFF, 2) && !sp.host(nullptr, 1), "host");

    const uint8_t be[8] = {0x3F, 0x80, 0, 0, 0xFF, 0xFE, 0x12, 0x34};
    check(be32(be) == 0x3F800000u && bef32(be) == 1.0f && be16(be + 4) == 0xFFFE && s8(be[4]) == -1, "readers");

    // text: ends within 256 bytes, or null
    memcpy(&mem[0x10], "PID_IKE", 8);
    check(sp.text(0x80000010u) && !strcmp(sp.text(0x80000010u), "PID_IKE"), "text");
    memset(&mem[0x200], 'x', 0x300);
    check(!sp.text(0x80000200u), "unterminated text");
    memset(&mem[0x200], 0, 0x300);

    // supports: records of k = 2, 0, 3 partners at 0x100
    size_t at = 0x100;
    const uint32_t ks[3] = {2, 0, 3};
    for (int i = 0; i < 3; i++) {
        put32(mem, at, 0x80000010u);
        put32(mem, at + 4, ks[i]);
        for (uint32_t j = 0; j < ks[i]; j++) put32(mem, at + 8 + 8 * j, 0x80000800u + j);
        at += 8 + 8 * ks[i];
    }
    const uint8_t* data = &mem[0x100];
    Sup s{};
    check(sup_total(sp, data, 3) == 5, "sup_total");
    check(sup_record(sp, data, 3, 3, &s) && s.count == 3 && s.first == 2 && s.pid == 0x80000010u, "sup_record 3");
    check(sup_record(sp, data, 3, 2, &s) && s.count == 0 && s.first == 2, "sup_record empty");
    check(!sup_record(sp, data, 3, 0, &s) && !sup_record(sp, data, 3, 4, &s), "sup_record range");
    uint32_t owner = 0, j = 0;
    check(sup_partner(sp, data, 3, 3, &owner, &j, &s) && owner == 3 && j == 0, "partner 3 is the first of record 3");
    check(sup_partner(sp, data, 3, 2, &owner, &j, &s) && owner == 1 && j == 1, "partner 2");
    check(sup_partner(sp, data, 3, 5, &owner, &j, &s) && owner == 3 && j == 2 && s.first == 2, "partner 5");
    check(!sup_partner(sp, data, 3, 6, &owner, &j, &s) && !sup_partner(sp, data, 3, 0, &owner, &j, &s), "partner range");
    // a count that runs out of the window is refused, not read
    put32(mem, 0x104, 0x7FFFFFFFu);
    check(sup_total(sp, data, 3) == -1 && !sup_record(sp, data, 3, 3, &s), "huge partner count");
    put32(mem, 0x104, 2);
    put32(mem, 0x11C, 4000); // record 2 now claims 4000 partners: leaves the window
    check(sup_total(sp, data, 3) == -1, "partner count past the window");

    // bonds: header 3 at 0x300, records at 0x304, the second has a null first pointer
    put32(mem, 0x300, 3);
    put32(mem, 0x304, 1);
    put32(mem, 0x304 + 12, 0);
    check(kizna_count(sp, &mem[0x304]) == 3, "kizna keeps a record with a null pointer");
    put32(mem, 0x304 + 12, 5);
    put32(mem, 0x304 + 24, 5);
    check(kizna_count(sp, &mem[0x304]) == 3, "kizna count");
    put32(mem, 0x300, 0x200);
    check(kizna_count(sp, &mem[0x304]) == 0, "kizna records past the window");
    put32(mem, 0x300, 3);
    put32(mem, 0x300, 100000);
    check(kizna_count(sp, &mem[0x304]) == 0, "kizna huge count");

    check(table_by_name("skill") == FE10_DATA_SKILL && table_by_name("sukumi") == FE10_DATA_TRIANGLE &&
              table_by_name("triangle") == FE10_DATA_TRIANGLE && table_by_name("bio_param") == FE10_DATA_BIO_PARAM,
          "names");
    check(table_by_name("person") == -1 && table_by_name("") == -1 && table_by_name(nullptr) == -1, "unknown names");
    check(FE10_DATA_SKILL == FE10_DATA_TABLES && FE10_DATA_TABLES_ALL == FE10_DATA_TABLES + 9, "ids");
    check(valid_find_id("SID_HERO") && !valid_find_id("") && !valid_find_id("\xE3\x83") && !valid_find_id(nullptr) &&
              !valid_find_id(std::string(65, 'a').c_str()),
          "find id");
    if (!failures) printf("fe_data_tests: ok\n");
    return failures;
}
