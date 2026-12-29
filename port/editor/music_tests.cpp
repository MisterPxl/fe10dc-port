// Streams made of WAV files, and the music of chapters in made-up sound tables. No disc bytes.
#include "music.hpp"

#include <cstdio>
#include <cstring>

using namespace fe10::editor::rd;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Music check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

static void little(Bytes& b, uint32_t n, int bytes) { for (int i = 0; i < bytes; ++i) b.push_back(uint8_t(n >> 8*i)); }
static void chunk(Bytes& b, const char* name, const Bytes& body) {
    b.insert(b.end(), name, name + 4);
    little(b, uint32_t(body.size()), 4);
    b.insert(b.end(), body.begin(), body.end());
    if (body.size() & 1) b.push_back(0);
}
static int sample(uint32_t i, uint32_t channel) { return int((i*37 + channel*1000)%60000) - 30000; }

struct Sound { uint32_t channels = 2, rate = 8000, bits = 16, count = 10000, kind = 1, first = 0, last = 0; };
static Bytes wav(const Sound& s) {
    Bytes format, data, out{'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E'};
    little(format, s.kind, 2);
    little(format, s.channels, 2);
    little(format, s.rate, 4);
    little(format, s.rate*s.channels*s.bits/8, 4);
    little(format, s.channels*s.bits/8, 2);
    little(format, s.bits, 2);
    if (s.kind == 0xfffe) { little(format, 22, 2), little(format, s.bits, 2), little(format, 3, 4), little(format, 1, 2); format.resize(40); }
    for (uint32_t i = 0; i < s.count; ++i) for (uint32_t c = 0; c < s.channels; ++c) {
        if (s.bits == 24) data.push_back(0x5a); // lost
        little(data, uint32_t(sample(i, c)), s.bits == 24 ? 2 : int(s.bits/8));
    }
    chunk(out, "LIST", {1, 2, 3}); // an odd size is padded
    chunk(out, "fmt ", format);
    chunk(out, "data", data);
    if (s.last) {
        Bytes loop(28);
        little(loop, 1, 4), little(loop, 0, 4), little(loop, 0, 4), little(loop, 0, 4);
        little(loop, s.first, 4), little(loop, s.last, 4), little(loop, 0, 4), little(loop, 0, 4);
        chunk(out, "smpl", loop);
    }
    return out;
}

static int check_stream() {
    for (Sound s : {Sound{}, Sound{1}, Sound{2, 44100, 24, 50000}, Sound{2, 48000, 16, 48000, 0xfffe}, Sound{2, 8000, 16, 12289, 1, 4099, 12287}}) {
        Bytes b;
        CHECK(wav_stream(wav(s), b).empty());
        const uint32_t count = s.last ? s.last + 1 : s.count, blocks = be(b, 0x74), start = be(b, 0x70), padded = be(b, 0x88);
        CHECK(std::memcmp(&b[0], "RSTM", 4) == 0 && be(b, 8) == b.size() && b[0x60] == 1 && b[0x61] == 1 && b[0x62] == s.channels);
        CHECK(be(b, 0x64) == s.rate << 16 && be(b, 0x68) == s.first && be(b, 0x6c) == count && be(b, 0x78) == 8192 && be(b, 0x7c) == 4096);
        CHECK(blocks == (count + 4095)/4096 && be(b, 0x84) == count - (blocks - 1)*4096 && b.size()%32 == 0);
        for (uint32_t i = 0; i < count; ++i) for (uint32_t c = 0; c < s.channels; ++c) {
            const uint32_t n = i/4096;
            const size_t at = start + size_t(n)*8192*s.channels + c*(n + 1 < blocks ? 8192 : padded) + (i%4096)*2;
            CHECK(at + 1 < b.size() && int16_t(b[at] << 8 | b[at + 1]) == sample(i, c));
        }
    }
    auto refused = [](const Sound& s, const char* why) {
        Bytes b{7};
        return wav_stream(wav(s), b).find(why) != string::npos && b == Bytes{7};
    };
    CHECK(refused({3}, "channels") && refused({2, 7999}, "8000 to 48000") && refused({2, 96000, 16, 96000}, "8000 to 48000"));
    CHECK(refused({2, 8000, 8}, "16 or 24") && refused({2, 8000, 32}, "16 or 24") && refused({2, 8000, 16, 10000, 3}, "PCM"));
    CHECK(refused({2, 8000, 16, 7999}, "one second") && refused({2, 8000, 16, 10000, 1, 5, 10000}, "loop") && refused({2, 8000, 16, 10000, 1, 9, 9}, "loop"));
    const auto whole = wav({1, 8000, 16, 8000, 1, 1, 7999});
    for (size_t n = 0; n + 80 < whole.size(); n += n < 120 ? 1 : 997) {
        Bytes b;
        CHECK(!wav_stream({whole.begin(), whole.begin() + std::ptrdiff_t(n)}, b).empty());
    }
    return 0;
}

// Tables with these pieces. `chapters` are C0101, C0102 and C0102 again.
static Bytes tables() {
    struct Row { const char *name, *stream; uint8_t volume; };
    constexpr Row rows[]{{"BGM_MAP00", "STRM_A", 97}, {"BGM_EVT_ONE", "STRM_B", 60}, {"BGM_ROOM_EVT_ONE", "STRM_B", 60}, {"BGM_EVT_TWO", "STRM_C", 70},
                         {"BGM_PRO01", "STRM_C", 60}, {"BGM_EVT_CLASS_CHANGE1", "STRM_D", 90}, {"BGM_EVT_LOST", "STRM_X", 90}, {"BGM_DUMMY", "STRM_A", 0},
                         {"BGM_EVT_THREE", "STRM_E", 70}, {"BGM_ROOM_MAP00", "STRM_A", 97}};
    Image image;
    auto& b = image.data;
    auto point = [&](size_t at, const string& s) { set_be(b, at, uint32_t(push(b, s))), image.pointers.push_back(uint32_t(at)); };
    image.labels.push_back({0, "SND_BGM_DATA"});
    word(b, uint32_t(std::size(rows)));
    b.resize(4 + std::size(rows)*0x24);
    image.labels.push_back({uint32_t(b.size()), "SND_MAP_BGM_DATA"});
    const size_t chapters = b.size() + 4;
    word(b, 3);
    b.resize(chapters + 3*0x34);
    for (size_t i = 0; i < std::size(rows); ++i) {
        point(4 + i*0x24, rows[i].name), point(8 + i*0x24, rows[i].stream);
        b[4 + i*0x24 + 9] = rows[i].volume;
        b[4 + i*0x24 + 0x23] = uint8_t(i);
    }
    for (size_t i = 0; i < 3; ++i) {
        point(chapters + i*0x34, i ? "C0102" : "C0101"), point(chapters + i*0x34 + 8, "BGM_MAP00");
        b[chapters + i*0x34 + 4] = i == 1 ? 2 : 0;
    }
    point(chapters + 0x34 + 12, "BGM_PRO01"); // the second side
    align(b);
    return lz10_write(image.write());
}

static Bytes archive() {
    constexpr const char* names[]{"STRM_A", "STRM_B", "STRM_C", "STRM_D", "STRM_E"};
    constexpr uint32_t count = 5, symbols = 0x40, strings = 8;
    Bytes b(symbols + 8);
    word(b, strings);
    word(b, 0);
    word(b, count);
    const size_t list = b.size();
    b.resize(list + 4*count);
    for (uint32_t i = 0; i < count; ++i) set_be(b, list + 4*i, uint32_t(push(b, names[i])) - symbols - 8);
    align(b);
    const uint32_t block = uint32_t(b.size()), info = block + 8, sounds = 0x30, files = sounds + 4 + 8*count, records = files + 4 + 8*count;
    b.resize(info + records + count*(0x2c + 0x1c));
    set_be(b, info + 4, sounds), set_be(b, info + 28, files);
    set_be(b, info + sounds, count), set_be(b, info + files, count);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t sound = records + i*0x2c, file = records + count*0x2c + i*0x1c;
        set_be(b, info + sounds + 8 + 8*i, sound), set_be(b, info + files + 8 + 8*i, file);
        set_be(b, info + sound, i), set_be(b, info + sound + 4, i);
        set_be(b, info + file + 0x10, uint32_t(push(b, string("strm/") + char('a' + i) + ".brstm")) - info);
    }
    std::memcpy(&b[0], "RSAR", 4);
    set_be(b, 0x10, symbols), set_be(b, 0x18, block);
    return b;
}

static string at(const Bytes& b, size_t i) { return be(b, i) ? string(reinterpret_cast<const char*>(&b[be(b, i)])) : string{}; }

static int check_tables() {
    const auto table = tables(), sounds = archive(), one = wav({}), two = wav({1});
    const auto disc_with = [](Bytes t, Bytes a) -> Disc {
        return [=](const string& path, Bytes& out) {
            out = path == "Sound/sound_data_en.cms" ? t : path == "Sound/sound_us.brsar" ? a : Bytes{};
            return !out.empty();
        };
    };
    const Disc disc = disc_with(table, sounds), art = [&](const string& path, Bytes& out) {
        out = path == "a.wav" ? one : path == "b.wav" ? two : path == "bad.wav" ? Bytes{1} : Bytes{};
        return !out.empty();
    };
    const std::vector<Slot> slots{{"C0101", ""}, {"C0102", ""}};
    Project p;
    p.chapters.resize(2);
    Files out;
    CHECK(add_music(p, slots, {}, {}, out).empty() && out.empty()); // reads nothing
    struct Seen { Image image; const uint32_t rows = 4, chapters = 4 + 10*0x24 + 4; };
    auto build = [&](const char* first, const char* second, Seen& seen) {
        p.chapters[0].music = first, p.chapters[1].music = second;
        out.clear();
        Bytes raw;
        auto why = add_music(p, slots, disc, art, out);
        if (why.empty() && (!lz10_read(out["Sound/sound_data_en.cms"], raw) || !seen.image.read(raw))) why = "unreadable";
        return why;
    };
    Seen seen;
    auto& b = seen.image.data;
    auto theme = [&](int record, int side) { return at(b, seen.chapters + size_t(record)*0x34 + 8 + size_t(side)*4); };
    CHECK(build("", "BGM_PRO01", seen).empty() && out.size() == 1);
    CHECK(theme(0, 0) == "BGM_MAP00" && theme(0, 1).empty() && theme(1, 0) == "BGM_PRO01" && theme(1, 1) == "BGM_PRO01" && theme(2, 0) == "BGM_PRO01");
    // Free are the streams that only BGM_EVT_* and the Sound Room play: one and three. Two is also a prologue.
    CHECK(build("a.wav", "a.wav", seen).empty() && out.size() == 2 && out.count("Sound/strm/b.brstm") && theme(0, 0) == "BGM_EVT_ONE" && theme(2, 0) == "BGM_EVT_ONE");
    CHECK(b[seen.rows + 0x24 + 9] == 80 && b[seen.rows + 0x24 + 0x23] == 0xff && b[seen.rows + 9] == 97);
    Bytes made;
    CHECK(wav_stream(one, made).empty() && out["Sound/strm/b.brstm"] == made);
    CHECK(build("a.wav", "b.wav", seen).empty() && out.size() == 3 && out.count("Sound/strm/e.brstm") && theme(0, 0) == "BGM_EVT_ONE" && theme(1, 0) == "BGM_EVT_THREE");
    CHECK(build("a.wav", "BGM_EVT_ONE", seen).empty() && out.count("Sound/strm/e.brstm") && theme(0, 0) == "BGM_EVT_THREE" && theme(1, 0) == "BGM_EVT_ONE");
    CHECK(build("BGM_NONE", "", seen).find("no music called BGM_NONE") != string::npos && build("BGM_DUMMY", "", seen).find("BGM_DUMMY") != string::npos);
    CHECK(build("bad.wav", "", seen).find("art/bad.wav: it is not") != string::npos && build("gone.wav", "", seen).find("cannot be read") != string::npos);
    p.chapters.resize(3);
    p.chapters[2].music = "c.wav";
    CHECK(add_music(p, {{"C0101", ""}, {"C0102", ""}, {"C0103", ""}}, disc, art, out).find("cannot be read") != string::npos);
    p.chapters[0].music = "a.wav", p.chapters[1].music = "b.wav";
    CHECK(add_music(p, {{"C0101", ""}, {"C0102", ""}, {"C0103", ""}}, disc, [&](const string&, Bytes& to) { to = one; return true; }, out).find("more music") != string::npos);
    { // More chapters than the disc: rows of their own. The first of them has music, the second keeps the theme of the first chapter.
        Project large;
        large.chapters.resize(fe10::campaign::disc_chapters + 2);
        large.chapters[fe10::campaign::disc_chapters].music = "BGM_PRO01";
        std::vector<Slot> places(large.chapters.size(), {"C0101", ""});
        places[fe10::campaign::disc_chapters].script = "C0556", places[fe10::campaign::disc_chapters + 1].script = "C0557";
        out.clear();
        Bytes raw;
        Image grown;
        CHECK(add_music(large, places, disc, art, out).empty() && lz10_read(out["Sound/sound_data_en.cms"], raw) && grown.read(raw));
        const auto label = std::find_if(grown.labels.begin(), grown.labels.end(), [](auto& l) { return l.name == "SND_MAP_BGM_DATA"; });
        CHECK(label != grown.labels.end());
        auto cell = [&](size_t row, size_t field) { return at(grown.data, label->offset + 4 + row*0x34 + field); };
        CHECK(cell(0, 0) == "C0101" && cell(2, 0) == "C0102" && cell(3, 0) == "C0556" && cell(4, 0) == "C0557");
        CHECK(cell(3, 8) == "BGM_PRO01" && cell(4, 8) == "BGM_MAP00" && cell(0, 8) == "BGM_MAP00");
    }
    p.chapters.resize(1);
    CHECK(add_music(p, {{"C0199", ""}}, disc, art, out).find("unknown layout") != string::npos);
    for (size_t n = 0; n < sounds.size(); n += 3) { // any answer, but no crash
        add_music(p, slots, disc_with(table, {sounds.begin(), sounds.begin() + std::ptrdiff_t(n)}), art, out);
        for (uint8_t v : {0x7f, 0xff}) {
            auto broken = sounds;
            broken[n] = v;
            add_music(p, slots, disc_with(table, broken), art, out);
        }
    }

    const auto list = pieces(disc, {{"MSR_BGM_ROOM_MAP00", "Dawn"}, {"MSR_BGM_ROOM_EVT_ONE", ""}, {"MSR_BGM_ROOM_GONE", "Gone"}});
    CHECK(list.size() == 1 && list[0].id == "BGM_MAP00" && list[0].name == "Dawn");
    CHECK(pieces([](const string&, Bytes&) { return false; }, {}).empty());
    return 0;
}

int main() {
    if (check_stream() || check_tables()) return 1;
    std::puts("Music checks passed.");
}
