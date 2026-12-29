/* tabledump PATH (bot command, verify.cpp): the FE10Data runtime tables as the game built them,
   through its own lookups personRecordById (person), jobRecordById (class), itemRecordById (item),
   skillRecordAt (skill). tools/port/verify/tables.py parses FE10Data.cms from the disc on its
   own and compares every field.

   Output, one record per line:
     P|C|I|S INDEX SIZE HEX  [OFF=REF ...]
   HEX is the record in port memory (runtime numbers little-endian, skill records file form).
   Each aligned word that points to something named is listed as OFF=REF, REF one of
   "s:TEXT" (string), "P:PID" "C:JID" "I:IID" "S:SID" (a record of that table) or
   "L:REF,REF,.." for a pointer to a NULL-terminated list of such pointers. The word order
   of the pointer is tried native first, then big-endian (file form). */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "fe10/endian.h"
#include "fe10/host.h"
#include "fe10/names.h"

extern "C" {
extern int lbl_804CB790, lbl_804CB798, lbl_804CB7A0;
extern uint32_t lbl_804CB7A8;
extern uint8_t* lbl_804CB794;
extern uint8_t* lbl_804CB79C;
extern uint8_t* lbl_804CB7A4;
extern uint8_t* lbl_804CB7AC;
void* personRecordById(int id);
void* jobRecordById(int id);
void* itemRecordById(int id);
void* skillRecordAt(int idx);
}

namespace {
struct Tab { char tag; uint32_t lo, n, size; };
Tab gTabs[4];

bool inWin(uint32_t a) { return (a >= 0x80000000u && a < 0x81800000u) || (a >= 0x84000000u && a < 0x88000000u) || (a >= 0x90000000u && a < 0x94000000u); }
std::string str(uint32_t a) {
    if (!inWin(a)) return "";
    const uint8_t* p = (const uint8_t*)FE10_WII(a);
    std::string s;
    size_t n = 0;
    for (int i = 0; i < 64; i++) {
        uint8_t c = p[i];
        if (!c) break;
        if (c < 0x20 || c == '|') return "";
        /* the dump is space-separated: escape spaces (JP laguz class names have one) */
        if (c == ' ') s += "%20";
        else if (c == '%') s += "%25";
        else s += (char)c;
        n++;
    }
    return n >= 2 && strlen((const char*)p) == n ? s : "";
}
uint32_t nat(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }
/* a record of one of the tables: its ID string (first word, native or file form) */
std::string rec(uint32_t a) {
    for (auto& t : gTabs) {
        if (!t.size || a < t.lo || a >= t.lo + t.n * t.size || (a - t.lo) % t.size) continue;
        const uint8_t* r = (const uint8_t*)FE10_WII(a);
        std::string id = str(t.tag == 'S' ? fe10_ld32(r) : nat(r));
        return std::string(1, t.tag) + ":" + id;
    }
    return "";
}
std::string ref(uint32_t a, int depth) {
    if (!inWin(a)) return "";
    std::string r = rec(a);
    if (!r.empty()) return r;
    r = str(a);
    if (!r.empty()) return "s:" + r;
    if (depth) return "";
    /* list of record pointers (native words or big-endian words), NULL-terminated */
    const uint8_t* p = (const uint8_t*)FE10_WII(a);
    for (int order = 0; order < 2; order++) {
        std::string l;
        int k = 0;
        for (; k < 64; k++) {
            uint32_t v = order ? fe10_ld32(p + 4 * k) : nat(p + 4 * k);
            if (!v) break;
            std::string e = rec(v);
            if (e.empty()) { k = -1; break; }
            l += (l.empty() ? "" : ",") + e;
        }
        if (k > 0) return std::string(order ? "LB:" : "L:") + l;
    }
    return "";
}
void row(FILE* f, char tag, int idx, const uint8_t* r, uint32_t size) {
    fprintf(f, "%c %d %x ", tag, idx, size);
    for (uint32_t i = 0; i < size; i++) fprintf(f, "%02x", r[i]);
    for (uint32_t o = 0; o + 4 <= size; o += 4) {
        /* skill records are file form: big-endian words first */
        std::string e = tag == 'S' ? "" : ref(nat(r + o), 0);
        if (e.empty()) {
            std::string b = ref(fe10_ld32(r + o), 0);
            if (!b.empty()) e = "BE:" + b;
        }
        if (e.empty() && tag == 'S') e = ref(nat(r + o), 0);
        if (!e.empty()) fprintf(f, " %x=%s", o, e.c_str());
    }
    fputc('\n', f);
}
}  // namespace

extern "C" int fe10_verify_tabledump(const char* path) {
    FILE* f = fopen(path, "w");
    if (!f) { fprintf(stderr, "fe10-verify: cannot write %s\n", path); return -1; }
    gTabs[0] = {'P', fe10_c32(lbl_804CB794), (uint32_t)lbl_804CB790, 0xFC};
    gTabs[1] = {'C', fe10_c32(lbl_804CB79C), (uint32_t)lbl_804CB798, 0x11C};
    gTabs[2] = {'I', fe10_c32(lbl_804CB7A4), (uint32_t)lbl_804CB7A0, 0x50};
    gTabs[3] = {'S', fe10_c32(lbl_804CB7AC), lbl_804CB7A8, 0x2C};
    fprintf(f, "# counts P %d C %d I %d S %u\n", lbl_804CB790, lbl_804CB798, lbl_804CB7A0, lbl_804CB7A8);
    for (int i = 1; i <= lbl_804CB790; i++) row(f, 'P', i, (const uint8_t*)personRecordById(i), 0xFC);
    for (int i = 1; i <= lbl_804CB798; i++) row(f, 'C', i, (const uint8_t*)jobRecordById(i), 0x11C);
    for (int i = 1; i <= lbl_804CB7A0; i++) row(f, 'I', i, (const uint8_t*)itemRecordById(i), 0x50);
    for (uint32_t i = 0; i < lbl_804CB7A8; i++) row(f, 'S', (int)i, (const uint8_t*)skillRecordAt((int)i), 0x2C);
    fclose(f);
    fprintf(stderr, "fe10-verify: tabledump %s\n", path);
    return 0;
}
