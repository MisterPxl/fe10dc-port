/* P4: `.gs` models (docs/formats/graphics.md section 4) converted to host order on load.

   The game's 3D code (rA_800068A0) reads the model header, materials, texture layers, groups
   and meshes as structs; on the host those structs keep the Wii layout with native fields
   and 32-bit pointer slots (FE10_P32). The file arrives relocated by the IS-container loader
   (pointers = big-endian window addresses). fe10_gs_native() swaps those records in place to
   native order. Vertex arrays, display lists and matrix palettes stay big-endian: GX reads
   them as on the Wii (Aurora GXSetArray with le = false, display lists as GX streams).
   Of the envelope block (header +0x48, CPU skinning) only the header is converted for now.
   Called once per file from rA gModelResourceOpenMode (the first load, before the game's own fixups). */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <unordered_set>

extern "C" uintptr_t fe10_win;
extern "C" void fe10_heapcheck(int frame);

namespace {
uint8_t* W(uint32_t v) { return v ? (uint8_t*)(fe10_win + v) : nullptr; }
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
void sw32(uint8_t* p) {
    uint32_t v = be32(p);
    __builtin_memcpy(p, &v, 4);   /* particle records may sit at odd offsets */
}
void sw16(uint8_t* p) {
    uint8_t t = p[0];
    p[0] = p[1];
    p[1] = t;
}
void sw32s(uint8_t* p, int n) {
    for (int i = 0; i < n; i++) sw32(p + 4 * i);
}
void sw16s(uint8_t* p, int n) {
    for (int i = 0; i < n; i++) sw16(p + 2 * i);
}
} // namespace

extern "C" void fe10_gs_native(void* model) {
    uint8_t* h = (uint8_t*)model;
    if (!h) return;
    if (be32(h + 4) != 0x20040723) {   /* version stamp of every .gs: else converted already */
        if (getenv("FE10_TRACE_GS")) fprintf(stderr, "fe10: .gs %p already native\n", model);
        return;
    }
    static const bool trace = getenv("FE10_TRACE_GS") != nullptr;
    /* pointers that lead to sub-records, read big-endian before the header is swapped */
    uint32_t mats = be32(h + 0x34), grps = be32(h + 0x38);
    uint32_t lists[3] = {be32(h + 0x3C), be32(h + 0x40), be32(h + 0x44)};
    uint32_t env = be32(h + 0x48);
    uint16_t nMat = (uint16_t)(h[0x54] << 8 | h[0x55]), nGrp = (uint16_t)(h[0x56] << 8 | h[0x57]);
    /* header (0x64) */
    sw32s(h + 0x00, 3);           /* name, version, id */
    sw32s(h + 0x0C, 6);           /* bbox min/max */
    sw32s(h + 0x24, 10);          /* array and list pointers, envelope */
    sw16s(h + 0x4C, 8);           /* counts */
    sw32(h + 0x60);
    /* envelope block header: the game relocates its two offsets natively (gModelResourceOpenMode); the
       batches and records stay big-endian (the skinning kernels are not ported yet) */
    if (env) {
        uint8_t* e = W(env);
        sw32s(e, 2);
        sw16s(e + 8, 2);
    }
    /* materials (0x20) and their texture layers (0x1C) */
    for (int i = 0; i < nMat && mats; i++) {
        uint8_t* m = W(mats) + 0x20 * i;
        uint32_t layers = be32(m + 0x14);
        int nLay = m[6];
        sw32(m + 0x00);
        sw16(m + 0x04);
        sw32s(m + 0x14, 3);
        for (int j = 0; j < nLay && layers; j++) {
            uint8_t* l = W(layers) + 0x1C * j;
            sw16(l + 0x00);
            sw16(l + 0x04);
            sw32s(l + 0x08, 5);
        }
    }
    /* groups (0x24) */
    for (int i = 0; i < nGrp && grps; i++) {
        uint8_t* g = W(grps) + 0x24 * i;
        sw32s(g + 0x00, 7);
        sw16s(g + 0x1C, 2);
        sw32(g + 0x20);
    }
    /* meshes (0x20), three linked lists */
    std::unordered_set<uint32_t> seen;
    int nMesh = 0;
    for (uint32_t l : lists) {
        for (uint32_t m = l; m && seen.insert(m).second; nMesh++) {
            uint8_t* p = W(m);
            uint32_t next = be32(p + 4);
            sw32s(p + 0x00, 2);
            sw16s(p + 0x08, 4);
            sw32s(p + 0x10, 4);
            m = next;
        }
    }
    if (trace)
        fprintf(stderr, "fe10: .gs %p native: %d materials, %d groups, %d meshes\n", model, nMat, nGrp, nMesh);
    fe10_heapcheck(-2);   /* FE10_HEAPCHECK: right after the conversion */
}

/* `.g` node hierarchy (graphics.md section 3): header {flags, strtab_off, node_count,
   nodes_off} and 0xF4-byte nodes, all 32-bit fields: every word to native order. Called from
   rA gAnimSkeletonRelocate before the game relocates the file (once per load). */
extern "C" void fe10_g_native(void* g) {
    uint8_t* h = (uint8_t*)g;
    if (!h || be32(h + 0x0C) != 0x10) return;   /* nodes_off is always 0x10 in the file */
    uint32_t n = be32(h + 8);
    sw32s(h, 4);
    sw32s(h + 0x10, (int)(n * (0xF4 / 4)));
    fe10_heapcheck(-2);   /* FE10_HEAPCHECK: right after the conversion */
}

/* debugging: the game heap block around p (header 0x20 bytes before the data, size at +0x10) */
static void blockInfo(const char* what, const void* p, uint32_t used) {
    if (!getenv("FE10_TRACE_GS")) return;
    const uint8_t* b = (const uint8_t*)p - 0x20;
    int32_t size = *(const int32_t*)(b + 0x10);
    fprintf(stderr, "fe10: %s %p: block size %#x, converted up to +%#x%s\n", what, p, size < 0 ? -size : size, used,
            used + 0x20 > (uint32_t)(size < 0 ? -size : size) ? "  OVERRUN" : "");
}

/* `.ga` sub-blocks. Type 5 (event keys, rA fn_80009CD0.c): {u16 count, u16, u32 self, u16
   offset[count]} and key sets {u16 frame, u8, u8 n, {u16 id, s16 value}[n]}. Types 6..0xC, 0xE,
   0xF (material curves): {u16, u16, u32 self, u16 offset[material count]} and curves {u16 n, u16
   interp, {u16 frame, s16 value}[n]}; the material count is where the first curve starts.
   Type 0 (node visibility), 1 (camera tracks) and 0xD (particles, convertParticles) are
   converted too; 2 and 3 have no known reader and stay big-endian. */
/* `.ga` sub-block 0xD: particle emitters (rA gParticleSystemBuild / gParticleAnimStep, GParticle.c).
   Header {u32 magic 0x12345678, u16 flags (0x8000 = relocated), u16 segment count}, then
   0x34-byte segments: u32 name offset, u16 x4, u16 flags, s16/u16 fields up to +0x1C (mat
   +0x0A, sizes +0x0E..+0x1A), u16 node +0x1C, u16 count +0x1E, offsets (relative to the .ga
   header) +0x20 emit records, +0x24 entries, +0x28 tracks, +0x2C keys, u32 +0x30.
   Emit records: 0xC bytes = 6 x s16 {?, t0, t1, x, y, z}; entries 8 bytes = 4 x u16 {index,
   ?, first track, track count}; tracks 0xC bytes {u16 id, u8 shift, u8, u16, u16 key count,
   u32 first key}; keys 4 bytes {s16 frame, s16 value}. Records may sit at odd offsets.
   All to native order; the offsets stay offsets (the game's gParticleResourceRelocate relocates them). */
static void convertParticles(uint8_t* b, uint8_t* ga) {
    auto u16be = [](const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); };
    if (be32(b) != 0x12345678) return;   /* converted already, or not this layout */
    int nSeg = u16be(b + 6);
    if (u16be(b + 4) & 0x8000) return;   /* relocated: written by the game, so native already */
    sw32(b);
    sw16s(b + 4, 2);
    for (int i = 0; i < nSeg; i++) {
        uint8_t* s = b + 8 + 0x34 * i;
        int count = u16be(s + 0x1E);
        uint32_t recs = be32(s + 0x20), ents = be32(s + 0x24), trks = be32(s + 0x28), keys = be32(s + 0x2C);
        sw32(s);
        sw16s(s + 4, 14);
        sw32s(s + 0x20, 5);
        if (recs) sw16s(ga + recs, 6 * count);
        int nTrk = 0;
        for (int j = 0; j < count && ents; j++) {
            uint8_t* en = ga + ents + 8 * j;
            int last = u16be(en + 4) + u16be(en + 6);
            if (last > nTrk) nTrk = last;
            sw16s(en, 4);
        }
        uint32_t nKey = 0;
        for (int j = 0; j < nTrk && trks; j++) {
            uint8_t* t = ga + trks + 0xC * j;
            uint32_t last = be32(t + 8) + u16be(t + 6);
            if (last > nKey) nKey = last;
            sw16(t);
            sw16s(t + 4, 2);
            sw32(t + 8);
        }
        if (keys) sw16s(ga + keys, 2 * (int)nKey);
    }
}

static void convertBlock(uint32_t type, uint8_t* b, uint8_t* ga) {
    auto u16be = [](const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); };
    std::unordered_set<uint16_t> done;   /* key sets shared by several entries: swap once */
    if (type == 0 || type == 1) {
        /* 0 (node visibility, rA fn_8000DB10.c): key sets {u16 n, u16 node, {u16 frame, s16 v}[n]};
           1 (camera, rA fn_8000BF68.cpp): tracks {u16 n, u8 kind, u8 shift, {s16 f, s16 v}[n]} */
        uint16_t n = u16be(b);
        sw16s(b, 2);
        for (int i = 0; i < n; i++) {
            uint16_t off = u16be(b + 8 + 2 * i);
            sw16(b + 8 + 2 * i);
            if (off == 0xFFFF || !done.insert(off).second) continue;
            uint8_t* k = b + off;
            uint16_t cnt = u16be(k);
            if (type == 0) sw16s(k, 2); else sw16(k);
            sw16s(k + 4, 2 * cnt);
        }
    } else if (type == 5) {
        uint16_t n = u16be(b);
        sw16s(b, 2);
        for (int i = 0; i < n; i++) {
            uint16_t off = u16be(b + 8 + 2 * i);
            sw16(b + 8 + 2 * i);
            if (off == 0xFFFF || !done.insert(off).second) continue;
            uint8_t* k = b + off;
            int cnt = k[3];
            sw16(k);
            sw16s(k + 4, 2 * cnt);
        }
    } else if (type == 0xD) {
        convertParticles(b, ga);
    } else if ((type >= 6 && type <= 0xC) || type == 0xE || type == 0xF) {
        uint32_t first = 0xFFFF;
        for (int i = 0; 8 + 2 * i < (int)first; i++) {
            uint16_t off = u16be(b + 8 + 2 * i);
            if (off != 0xFFFF && off < first) first = off;
            if (i > 4096) return;   /* not this layout */
        }
        int nMat = (int)(first - 8) / 2;
        sw16s(b, 2);
        for (int i = 0; i < nMat; i++) {
            uint16_t off = u16be(b + 8 + 2 * i);
            sw16(b + 8 + 2 * i);
            if (off == 0xFFFF || !done.insert(off).second) continue;
            uint8_t* c = b + off;
            uint16_t cnt = u16be(c);
            sw16s(c, 2);
            sw16s(c + 4, 2 * cnt);
        }
    }
}

/* `.ga` animation (graphics.md section 5): to native order and relocated in one step; replaces
   the game's GAnim_Relocate (rA equiv fn_8000BC20.c, a C file with host-sized structs) on the
   host. Header words (except the u8 chunk count at +0x08), tracks, curves and keys become
   native; offsets become 32-bit window addresses. Sub-block list nodes are converted, and
   the contents of types 0, 1, 5, 6..0xD, 0xE and 0xF by convertBlock. */
extern "C" void fe10_ga_native(void* anim) {
    uint8_t* h = (uint8_t*)anim;
    if (!h) return;
    if (getenv("FE10_NO_GA")) return;   /* debugging */
    if (be32(h + 0x20) != 0x30) {   /* tracks offset is 0x30 in every file: else converted already */
        if (getenv("FE10_TRACE_GS")) fprintf(stderr, "fe10: .ga %p already native\n", anim);
        return;
    }
    uint32_t base = (uint32_t)((uintptr_t)h - fe10_win);
    uint32_t flags = be32(h + 0x0C), nTracks = be32(h + 0x1C);
    uint32_t tracks = be32(h + 0x20), curves = be32(h + 0x24), keys = be32(h + 0x2C);
    uint32_t chunks = be32(h + 0x00);
    int nChunks = h[8];
    sw32s(h + 0x00, 2);
    sw32s(h + 0x0C, 9);
    uint32_t* w = (uint32_t*)h;
    for (int o : {1, 8, 9, 10, 11})
        if (w[o]) w[o] += base;
    /* tracks: node, flags, first curve, curve count */
    uint32_t nCurves = 0;
    for (uint32_t i = 0; i < nTracks && tracks; i++) {
        uint8_t* t = h + tracks + 16 * i;
        sw32s(t, 4);
        uint32_t* tw = (uint32_t*)t;
        if (tw[2] + tw[3] > nCurves) nCurves = tw[2] + tw[3];
    }
    uint32_t nKeys = 0;
    if (flags & 0x30) {           /* s16 (0x10) / packed32 (0x20): 12-byte curves */
        for (uint32_t i = 0; i < nCurves && curves; i++) {
            uint8_t* c = h + curves + 12 * i;
            sw16(c + 0);
            sw16s(c + 4, 2);
            sw32(c + 8);
            uint32_t k = *(uint32_t*)(c + 8) + *(uint16_t*)(c + 6);
            if (k > nKeys) nKeys = k;
        }
        for (uint32_t i = 0; i < nKeys && keys; i++) {
            if (flags & 0x10) sw16s(h + keys + 4 * i, 2);
            else sw32(h + keys + 4 * i);
        }
    } else {                      /* float mode: 20-byte curves, 16-byte keys (not on the disc) */
        for (uint32_t i = 0; i < nCurves && curves; i++) {
            uint8_t* c = h + curves + 20 * i;
            sw32s(c, 5);
            uint32_t k = *(uint32_t*)(c + 12) + *(uint32_t*)(c + 4);
            if (k > nKeys) nKeys = k;
        }
        for (uint32_t i = 0; i < nKeys && keys; i++) sw32s(h + keys + 16 * i, 4);
        fprintf(stderr, "fe10: .ga %p in float mode (frame lookup table left big-endian)\n", anim);
    }
    /* sub-block list: {type, block, next} */
    if (nChunks < 1) {
        w[0] = 0;
    } else if (chunks) {
        w[0] = chunks + base;
        for (uint32_t c = chunks; c;) {
            uint8_t* n = h + c;
            uint32_t next = be32(n + 8);
            sw32s(n, 3);
            uint32_t* nw = (uint32_t*)n;
            nw[1] += base;
            if (nw[0] != 13) *(uint32_t*)(W(nw[1]) + 4) = nw[1] + 8;
            convertBlock(nw[0], W(nw[1]), h);
            if (next) nw[2] = next + base;
            c = next;
        }
    }
    {
        uint32_t used = tracks + 16 * nTracks;
        if (curves + 12 * nCurves > used) used = curves + 12 * nCurves;
        if (keys + 4 * nKeys > used) used = keys + 4 * nKeys;
        blockInfo(".ga", anim, used);
    }
    fe10_heapcheck(-2);   /* FE10_HEAPCHECK: right after the conversion */
}

/* TPL archive pairs (rA tplGetEntry): {texture header, palette header} as two 32-bit window
   addresses in the archive. The game's callers read the pair as `T**` (73 files: `(*t)->x2`,
   `d = *tplGetEntry(...)`), i.e. 8-byte pointers on the host. tplGetEntry returns a host slot
   per pair holding both as native pointers, rewritten on every call (archives are freed and
   reloaded at the same addresses). Slots are never freed (one per distinct pair address). */
#include <mutex>
#include <unordered_map>
extern "C" void* fe10_tex_pair(const void* pair) {
    static std::mutex mu;
    static std::unordered_map<const void*, void**> slots;
    if (!pair) return nullptr;
    void** s;
    {
        std::lock_guard<std::mutex> g(mu);
        void**& e = slots[pair];
        if (!e) e = new void*[2];
        s = e;
    }
    const uint32_t* w = (const uint32_t*)pair;
    s[0] = W(w[0]);
    s[1] = W(w[1]);
    return s;
}
