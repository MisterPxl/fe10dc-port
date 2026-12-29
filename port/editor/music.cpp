#include "music.hpp"

#include <algorithm>
#include <cstring>
#include <set>

namespace fe10::editor::rd {
namespace {
constexpr const char* table_file = "Sound/sound_data_en.cms";
constexpr const char* archive_file = "Sound/sound_us.brsar";
constexpr uint32_t sound_size = 0x24, chapter_size = 0x34, map_theme = 8;
constexpr uint8_t loudness = 80; // of an own piece: the themes of the disc's maps have 57 to 110, 80 on average

uint32_t le(const Bytes& b, size_t at, int bytes = 4) {
    uint32_t n = 0;
    for (int i = bytes; i-- > 0;) n = n << 8 | b[at + size_t(i)];
    return n;
}

string text(const Bytes& b, size_t at) {
    if (at >= b.size()) return {};
    const auto from = b.begin() + std::ptrdiff_t(at);
    return {from, std::find(from, b.end(), uint8_t(0))};
}

// Offsets of the records of a table: a count, then records of one size. Nothing when it runs past the data.
std::vector<uint32_t> table(const Image& image, const char* name, uint32_t size) {
    const auto label = image.find(name);
    if (!label || label->offset + uint64_t(4) > image.data.size()) return {};
    const uint32_t count = be(image.data, label->offset);
    if (label->offset + 4 + uint64_t(count)*size > image.data.size()) return {};
    std::vector<uint32_t> out;
    for (uint32_t i = 0; i < count; ++i) out.push_back(label->offset + 4 + i*size);
    return out;
}

// Rows for the chapters that the disc does not have, like that of the first one. The table moves to the end of the data.
// They come before the row without a chapter, which serves every other one: the game takes the first that fits.
void add_chapters(Image& image, const std::vector<uint32_t>& rows, const std::vector<Slot>& slots, size_t count) {
    auto& data = image.data;
    const auto label = std::find_if(image.labels.begin(), image.labels.end(), [](auto& l) { return l.name == "SND_MAP_BGM_DATA"; });
    const std::set<uint32_t> fields(image.pointers.begin(), image.pointers.end());
    const auto model = std::find_if(rows.begin(), rows.end(), [&](uint32_t at) { return be(data, at) && text(data, be(data, at)) == slots[0].script; });
    if (model == rows.end()) return;
    align(data);
    label->offset = uint32_t(data.size());
    word(data, uint32_t(rows.size() + count - campaign::disc_chapters));
    std::vector<uint32_t> names; // of the new rows
    const auto copy = [&](uint32_t from) {
        const auto to = uint32_t(data.size());
        for (uint32_t i = 0; i < chapter_size; i += 4) {
            word(data, be(data, from + i));
            if (fields.count(from + i)) image.pointers.push_back(to + i);
        }
        return to;
    };
    const auto rest = std::find_if(rows.begin(), rows.end(), [&](uint32_t at) { return !be(data, at); });
    for (auto at = rows.begin(); at != rest; ++at) copy(*at);
    for (size_t i = campaign::disc_chapters; i < count; ++i) names.push_back(copy(*model));
    for (auto at = rest; at != rows.end(); ++at) copy(*at);
    for (size_t i = 0; i < names.size(); ++i) set_be(data, names[i], uint32_t(push(data, slots[campaign::disc_chapters + i].script)));
}

bool read_table(const Disc& disc, Image& out) {
    Bytes file, raw;
    return disc(table_file, file) && lz10_read(file, raw) && out.read(raw);
}

// Label of a sound of the archive -> file of its stream, relative to Sound/. Empty when the layout is unknown.
std::map<string, string> streams(const Bytes& b) {
    std::map<string, string> out;
    const auto word = [&](uint64_t at) { return at + 4 <= b.size() ? be(b, size_t(at)) : 0u; };
    if (b.size() < 0x28 || std::memcmp(b.data(), "RSAR", 4) != 0) return out;
    const uint64_t names = uint64_t(word(0x10)) + 8, info = uint64_t(word(0x18)) + 8;
    const uint64_t strings = names + word(names), sounds = info + word(info + 4), files = info + word(info + 3*8 + 4);
    const uint32_t string_count = word(strings), sound_count = word(sounds), file_count = word(files);
    for (uint32_t i = 0; i < sound_count && sounds + 8*uint64_t(i) < b.size(); ++i) {
        const uint64_t sound = info + word(sounds + 8 + 8*uint64_t(i));
        const uint32_t name = word(sound), file = word(sound + 4);
        if (name >= string_count || file >= file_count) continue;
        const uint32_t path = word(info + word(files + 8 + 8*uint64_t(file)) + 0x10);
        if (path) out[text(b, size_t(names + word(strings + 4 + 4*uint64_t(name))))] = text(b, size_t(info + path));
    }
    return out;
}

bool starts(const string& s, const char* with) { return s.rfind(with, 0) == 0; }
} // namespace

string wav_stream(const Bytes& wav, Bytes& out) {
    if (wav.size() < 12 || std::memcmp(wav.data(), "RIFF", 4) != 0 || std::memcmp(&wav[8], "WAVE", 4) != 0) return "it is not a WAV file";
    uint32_t channels = 0, rate = 0, bits = 0, kind = 0, first = 0, last = 0;
    size_t data = 0, size = 0;
    bool loops = false;
    for (size_t at = 12; at + 8 <= wav.size();) {
        const size_t body = at + 8, length = std::min<size_t>(le(wav, at + 4), wav.size() - body);
        if (std::memcmp(&wav[at], "fmt ", 4) == 0 && length >= 16) {
            kind = le(wav, body, 2), channels = le(wav, body + 2, 2), rate = le(wav, body + 4), bits = le(wav, body + 14, 2);
            if (kind == 0xfffe && length >= 26) kind = le(wav, body + 24, 2); // the extensible form
        } else if (std::memcmp(&wav[at], "data", 4) == 0 && !data) {
            data = body, size = length;
        } else if (std::memcmp(&wav[at], "smpl", 4) == 0 && length >= 52 && le(wav, body + 28)) {
            first = le(wav, body + 44), last = le(wav, body + 48); // the last sample is part of the loop
            loops = true;
        }
        at = body + length + (length & 1);
    }
    if (!data || !channels) return "it is not a WAV file";
    if (kind != 1 || (bits != 16 && bits != 24)) return "it needs PCM samples of 16 or 24 bits";
    if (channels > 2) return "it needs one or two channels";
    if (rate < 8000 || rate > 48000) return "it needs 8000 to 48000 samples per second";
    const uint32_t width = bits/8, step = width*channels;
    uint32_t count = uint32_t(size/step);
    if (count < rate) return "it needs at least one second of sound";
    if (loops) {
        if (first >= last || last >= count) return "its loop is outside the sound";
        count = last + 1; // nothing plays after the loop
    }

    // As build_rstm of tools/formats/brstm.py with --pcm16: the disc has ADPCM only, which would cost quality here.
    constexpr uint32_t block = 4096, base = 0x48;
    const uint32_t blocks = (count + block - 1)/block, rest = count - (blocks - 1)*block, padded = (rest*2 + 31) & ~31u;
    const uint32_t described = 0xb0 + 8*channels, head = ((described + 0x38*channels + 31) & ~31u) - 0x40;
    const uint32_t samples = 0x40 + head, bytes = ((blocks - 1)*block*2 + padded)*channels;
    Bytes b(samples + 0x20 + size_t(bytes));
    auto put = [&](size_t at, std::initializer_list<uint32_t> words) { for (auto w : words) set_be(b, at, w), at += 4; };
    std::memcpy(&b[0], "RSTM", 4);
    put(4, {0xfeff0100, uint32_t(b.size()), 0x00400002, 0x40, head, 0, 0, samples, 0x20 + bytes});
    std::memcpy(&b[0x40], "HEAD", 4);
    put(0x44, {head, 0x01000000, 0x60 - base, 0x01000000, 0x94 - base, 0x01000000, 0xac - base});
    put(0x60, {0x01010000 | channels << 8, rate << 16, first, count, samples + 0x20, blocks, block*2, block, rest*2, rest, padded, 0, 0});
    put(0x94, {0x01010000, 0x01010000, 0xa0 - base, 0x7f400000, 0, channels << 24 | (channels > 1 ? 1u << 8 : 0u), channels << 24});
    for (uint32_t c = 0; c < channels; ++c) {
        put(0xb0 + 8*c, {0x01000000, described + 0x38*c - base});
        put(described + 0x38*c, {0x01000000, described + 0x38*c + 8 - base});
    }
    std::memcpy(&b[samples], "DATA", 4);
    put(samples + 4, {0x20 + bytes, 0x18});
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t n = i/block, stride = n + 1 < blocks ? block*2 : padded;
        for (uint32_t c = 0; c < channels; ++c) {
            const size_t from = data + size_t(i)*step + (c + 1)*width - 2; // the two high bytes
            const size_t to = samples + 0x20 + size_t(n)*block*2*channels + c*stride + (i - n*block)*2;
            b[to] = wav[from + 1];
            b[to + 1] = wav[from];
        }
    }
    out = std::move(b);
    return {};
}

string add_music(const Project& p, const std::vector<Slot>& slots, const Disc& disc, const Disc& art, Files& out) {
    std::set<string> own, chosen;
    for (auto& c : p.chapters) if (!c.music.empty()) (own_music(c.music) ? own : chosen).insert(c.music);
    if (own.empty() && chosen.empty()) return {};
    const string unknown = " has an unknown layout.";
    Image image;
    if (!read_table(disc, image)) return string("Cannot read ") + table_file + " of your disc.";
    auto& data = image.data;
    const auto sounds = table(image, "SND_BGM_DATA", sound_size);
    auto chapters = table(image, "SND_MAP_BGM_DATA", chapter_size);
    if (sounds.empty() || chapters.empty()) return table_file + unknown;
    if (std::any_of(p.chapters.begin() + std::ptrdiff_t(std::min(p.chapters.size(), campaign::disc_chapters)), p.chapters.end(), [](auto& c) { return !c.music.empty(); })) {
        add_chapters(image, chapters, slots, p.chapters.size());
        chapters = table(image, "SND_MAP_BGM_DATA", chapter_size);
    }
    std::map<string, uint32_t> by_name; // of the table
    for (auto at : sounds) by_name.emplace(text(data, be(data, at)), at);

    std::map<string, uint32_t> plays; // a value of `music` -> a record of the table
    for (auto& name : chosen) {
        const auto found = by_name.find(name);
        if (found == by_name.end() || data[found->second + 9] == 0) return "Your disc has no music called " + name + ".";
        plays[name] = found->second;
    }
    if (!own.empty()) {
        // The archive has no room for a new sound. Those of the disc's own scenes never play in a campaign, whose
        // scripts replace them: an own piece takes the file of one, and the game finds it by the name of that one.
        Bytes archive;
        if (!disc(archive_file, archive)) return string("Cannot read ") + archive_file + " of your disc.";
        const auto files = streams(archive);
        std::set<string> busy;
        for (auto at : sounds) {
            const auto name = text(data, be(data, at));
            const auto stream = files.find(text(data, be(data, at + 4)));
            const bool scene = name != "BGM_EVT_CLASS_CHANGE1" && name != "BGM_EVT_IKE1"; // the executable names these two
            if (stream != files.end() && (chosen.count(name) || !scene || !(starts(name, "BGM_EVT_") || starts(name, "BGM_ROOM_")))) busy.insert(stream->second);
        }
        auto next = sounds.begin();
        for (auto& path : own) {
            string file;
            for (; next != sounds.end(); ++next) {
                const auto stream = files.find(text(data, be(data, *next + 4)));
                if (!starts(text(data, be(data, *next)), "BGM_EVT_") || stream == files.end() || !busy.insert(stream->second).second) continue;
                file = stream->second;
                break;
            }
            if (file.empty()) return "This campaign has more music of its own than the game can hold.";
            Bytes wav, made;
            const string why = art(path, wav) ? wav_stream(wav, made) : "it cannot be read";
            if (!why.empty()) return "Music art/" + path + ": " + why + ".";
            out["Sound/" + file] = std::move(made);
            data[*next + 9] = loudness;
            data[*next + 0x22] = data[*next + 0x23] = 0xff; // hearing it does not unlock the title of the disc
            plays[path] = *next;
        }
    }
    for (size_t n = 0; n < p.chapters.size(); ++n) {
        const auto& c = p.chapters[n];
        if (c.music.empty()) continue;
        const uint32_t name = be(data, plays.at(c.music));
        bool found = false;
        for (auto at : chapters) { // a slot has one record, or one more for a story that branched
            if (!be(data, at) || text(data, be(data, at)) != slots[n].script) continue;
            for (uint32_t i = 0; i < 4; ++i) // the theme, and those of the other sides, which the disc leaves out
                if (!i || be(data, at + map_theme + 4*i)) set_be(data, at + map_theme + 4*i, name);
            found = true;
        }
        if (!found) return table_file + unknown;
    }
    out[table_file] = lz10_write(image.write());
    return {};
}

std::vector<Record> pieces(const Disc& disc, const std::map<string, string>& names) {
    Image image;
    std::vector<Record> out;
    if (!read_table(disc, image)) return out;
    std::map<string, uint32_t> known;
    std::vector<std::pair<int, Record>> room;
    for (auto at : table(image, "SND_BGM_DATA", sound_size)) known.emplace(text(image.data, be(image.data, at)), at);
    for (auto& [name, at] : known) {
        const auto title = names.find("MSR_BGM_ROOM_" + (starts(name, "BGM_ROOM_") ? name.substr(9) : ""));
        const string plain = starts(name, "BGM_ROOM_") ? "BGM_" + name.substr(9) : "";
        if (title == names.end() || title->second.empty() || !known.count(plain)) continue;
        room.push_back({image.data[at + 0x22] << 8 | image.data[at + 0x23], {plain, title->second}});
    }
    std::sort(room.begin(), room.end(), [](auto& a, auto& b) { return std::tie(a.first, a.second.id) < std::tie(b.first, b.second.id); });
    for (auto& r : room) out.push_back(std::move(r.second));
    return out;
}

} // namespace fe10::editor::rd
