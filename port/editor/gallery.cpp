#include "gallery.hpp"
#include "formats.hpp"
#include "pack.hpp"
#include "portrait.hpp"

#include <algorithm>
#include <list>

namespace fe10::editor {
namespace {
using rd::Bytes;

// The packs of the last maps: cards come in the order of their names, not of their maps.
class Source {
    struct Map { string name; rd::Pack pack; std::vector<rd::Texture> textures; };
    static constexpr size_t most_maps = 6; // some 30 MB each
    const rd::Disc& disc;
    std::list<Map> maps;

    static const Bytes* file(const rd::Pack& pack, const string& name) {
        for (auto& e : pack) if (e.name == name) return &e.data;
        return nullptr;
    }
    bool open(const string& path, rd::Pack& pack) const {
        Bytes packed, raw;
        return disc(path, packed) && rd::lz10_read(packed, raw) && rd::pack_read(raw, pack);
    }
    rd::Picture unit(const string& folder, const string& texture, int size, rd::View view) const {
        rd::Pack pack;
        rd::Model model;
        std::vector<rd::Texture> textures;
        Bytes picture;
        const string place = "ymu/" + folder + "/";
        if (!open(place + "pack.cmp", pack)) return {};
        const auto* body = file(pack, "body.gs");
        // Some units of the disc name a texture that it does not have. Most have one after the folder's name.
        if (!body || !rd::model_read(*body, file(pack, "skeleton.g"), file(pack, "wait_1.ga"), model) ||
            (!disc(place + texture + ".tpl", picture) && !disc(place + folder + ".tpl", picture) &&
             !disc(place + folder + "_man.tpl", picture)) ||
            !rd::textures_read(picture, textures)) return {};
        return draw(model, textures, size, view);
    }
    rd::Picture scenery(const string& map, const string& name, int size, rd::View view) {
        auto found = std::find_if(maps.begin(), maps.end(), [&](auto& m) { return m.name == map; });
        if (found == maps.end()) {
            Map next{map, {}, {}};
            if (!open("zmap/" + map + "/map.cmp", next.pack)) return {};
            const auto* textures = file(next.pack, "texpack.tpl");
            if (!textures || !rd::textures_read(*textures, next.textures)) return {};
            maps.push_front(std::move(next));
            if (maps.size() > most_maps) maps.pop_back();
        } else maps.splice(maps.begin(), maps, found);
        const auto& m = maps.front();
        const auto* shape = file(m.pack, name + ".gs");
        rd::Model model;
        if (!shape || !rd::model_read(*shape, file(m.pack, name + ".g"), file(m.pack, name + ".ga"), model)) return {};
        return draw(model, m.textures, size, view);
    }
public:
    explicit Source(const rd::Disc& d) : disc(d) {}
    bool holds(const Gallery::Subject& s) const {
        return s.kind != Gallery::Subject::Scenery || std::any_of(maps.begin(), maps.end(), [&](auto& m) { return m.name == s.place; });
    }
    rd::Picture draw_one(const Gallery::Subject& s, int size, rd::View view = {}) {
        if (s.kind == Gallery::Subject::File) {
            Bytes file;
            rd::Picture picture;
            if (!rd::disc_folder(fs::u8path(s.place))(s.name, file) || !rd::png_read(file, picture).empty()) return {};
            return rd::stand(picture, size, size);
        }
        return s.kind == Gallery::Subject::Unit ? unit(s.place, s.name, size, view) : scenery(s.place, s.name, size, view);
    }
};
} // namespace

rd::Picture portrait(const rd::Disc& disc, const Gallery::Subject& subject, int size, rd::View view) {
    return Source(disc).draw_one(subject, size, view);
}

void Gallery::open(const fs::path& disc_files) {
    close();
    if (disc_files.empty()) return;
    stop = false;
    busy = true;
    worker = std::thread(&Gallery::run, this, rd::disc_folder(disc_files));
}

void Gallery::close() {
    if (worker.joinable()) {
        {
            std::lock_guard lock(mutex);
            stop = true;
        }
        wake.notify_one();
        worker.join();
    }
    shown.clear();
    asked.clear();
    wanted.clear();
    done.clear();
    spin.reset();
    turned.reset();
    turning = false;
    pieces.reset();
    pieces_error.clear();
    count = 0; // the pages stay, their pictures are written over
    busy = false;
}

void Gallery::run(rd::Disc disc) {
    std::vector<rd::Piece> list;
    auto why = rd::read_pieces(disc, list);
    std::unique_lock lock(mutex);
    pieces = std::move(list);
    pieces_error = std::move(why);
    Source source(disc);
    for (;;) {
        busy = false;
        wake.wait(lock, [&] { return stop || spin || !wanted.empty(); });
        if (stop) return;
        if (spin) {
            const auto [subject, yaw] = *spin;
            spin.reset();
            busy = true;
            lock.unlock();
            auto picture = source.draw_one(subject, large, {yaw, 20});
            lock.lock();
            done.push_back({subject, std::move(picture), true});
            if (wanted.empty()) continue;
        }
        auto next = std::find_if(wanted.begin(), wanted.end(), [&](auto& s) { return source.holds(s); });
        if (next == wanted.end()) next = wanted.begin();
        const Subject subject = *next;
        wanted.erase(next);
        busy = true;
        lock.unlock();
        auto picture = source.draw_one(subject, size);
        lock.lock();
        done.push_back({subject, std::move(picture)});
    }
}

Gallery::Shown Gallery::look(const Subject& subject) {
    if (!worker.joinable() || subject.place.empty()) return {Missing};
    const auto [found, fresh] = shown.try_emplace(subject);
    if (found->second.state == Waiting) asked.push_back(subject);
    return found->second;
}

bool Gallery::turn(const Subject& subject, float yaw) {
    if (!worker.joinable() || subject.place.empty()) return false;
    if (!turning) {
        turning = true;
        {
            std::lock_guard lock(mutex);
            spin = {subject, yaw};
        }
        wake.notify_one();
    }
    return turned && *turned == subject && texture(0);
}

void Gallery::update(const Upload& upload) {
    if (posed && upload) {
        if (pages.empty()) pages.resize(1);
        if (const auto made = upload(0, large, 0, *posed)) pages[0] = made;
        posed.reset();
    }
    if (!worker.joinable()) return;
    std::vector<Done> ready;
    {
        std::lock_guard lock(mutex);
        ready.swap(done);
        // Only what is on screen now; the picture being drawn comes back through `done`.
        wanted.clear();
        for (auto& s : asked)
            if (std::none_of(ready.begin(), ready.end(), [&](auto& d) { return d.subject == s; })) wanted.push_back(s);
        asked.clear();
    }
    wake.notify_one();
    auto put = [&](int page, int x, int y, const rd::Picture& picture) {
        const auto made = upload(page, x, y, picture);
        if (pages.size() <= size_t(page)) pages.resize(size_t(page) + 1);
        if (made) pages[size_t(page)] = made;
        return made != 0;
    };
    for (auto& [subject, picture, big] : ready) {
        if (big) {
            turning = false;
            if (upload && !picture.rgba.empty() && put(0, 0, 0, picture)) turned = subject;
            continue;
        }
        auto& cell = shown[subject];
        if (cell.state != Waiting) continue; // drawn twice
        if (picture.rgba.empty()) { cell.state = Missing; continue; }
        if (!upload) continue;
        while (count/across < 2 && count%across < 4) ++count; // of the two large pictures
        const Shown at{Ready, count/(across*across), count%across, count/across%across};
        if (!put(at.page, at.column*size, at.row*size, picture)) { cell.state = Missing; continue; }
        cell = at;
        ++count;
    }
}

bool Gallery::take_pieces(std::vector<rd::Piece>& out, string& error) {
    if (!worker.joinable()) return false;
    std::lock_guard lock(mutex);
    if (!pieces) return false;
    out = std::move(*pieces);
    error = std::move(pieces_error);
    pieces.reset();
    return true;
}

bool Gallery::idle() {
    std::lock_guard lock(mutex);
    return !busy && !spin && wanted.empty() && done.empty() && !pieces;
}
} // namespace fe10::editor
