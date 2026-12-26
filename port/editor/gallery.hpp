// Pictures of the disc's models for the asset cards. A thread of its own reads and draws them, those on screen
// first, and keeps them for the life of the editor: the whole disc takes about a second.
#pragma once

#include "document.hpp"
#include "scenery.hpp"
#include "thumbnail.hpp"

#include <condition_variable>
#include <mutex>
#include <optional>
#include <thread>

namespace fe10::editor {

class Gallery {
public:
    static constexpr int size = 128, across = 16, page_size = size*across; // of the pages below, in pixels

    struct Subject {
        enum Kind { Unit, Scenery, File } kind = Unit;
        string place, name; // ymu folder and texture, map and model, or the folder and name of a PNG
        bool operator<(const Subject& o) const { return std::tie(kind, place, name) < std::tie(o.kind, o.place, o.name); }
        bool operator==(const Subject& o) const { return kind == o.kind && place == o.place && name == o.name; }
    };
    enum State { Waiting, Ready, Missing };
    struct Shown { State state = Waiting; int page = 0, column = 0, row = 0; };
    // Writes a picture into a square page and returns the page's texture for ImGui, 0 on failure.
    using Upload = std::function<uint64_t(int page, int x, int y, const rd::Picture&)>;

    Gallery() = default;
    ~Gallery() { close(); }
    Gallery(const Gallery&) = delete;
    Gallery& operator=(const Gallery&) = delete;

    void open(const fs::path& disc_files); // forgets everything of another disc
    void close();
    // From the UI thread, each frame a card is on screen.
    Shown look(const Subject& subject);
    // Once a frame: takes what the thread has finished. Pictures need an upload; without one they stay Waiting.
    void update(const Upload& upload);
    // A larger picture of one asset, seen from `yaw`, in the first cells of page 0. It lags behind the angle asked:
    // a new one is drawn when the last has arrived. False until there is one of this asset.
    static constexpr int large = 2*size;
    bool turn(const Subject& subject, float yaw);
    // One more large picture, made by the caller, at most `large` a side, to the right of that one. It shows after the next update,
    // also without a disc.
    void pose(rd::Picture picture) { posed = std::move(picture); }
    uint64_t texture(int page) const { return size_t(page) < pages.size() ? pages[size_t(page)] : 0; }
    // All scenery of the disc, read by the thread. True once, when it has arrived.
    bool take_pieces(std::vector<rd::Piece>& out, string& error);
    bool idle();

private:
    struct Done { Subject subject; rd::Picture picture; bool large = false; };
    std::map<Subject, Shown> shown;
    std::vector<uint64_t> pages;
    int count = 0;
    std::vector<Subject> asked; // this frame
    std::optional<Subject> turned; // whose large picture is in the page
    std::optional<rd::Picture> posed; // to upload
    bool turning = false;          // one is on its way

    std::thread worker;
    std::mutex mutex;
    std::condition_variable wake;
    bool stop = false, busy = false;
    std::vector<Subject> wanted;
    std::optional<std::pair<Subject, float>> spin;
    std::vector<Done> done;
    std::optional<std::vector<rd::Piece>> pieces;
    string pieces_error;

    void run(rd::Disc disc);
};
// One picture, at once. Empty when the disc has no such model or nothing of it can be seen.
rd::Picture portrait(const rd::Disc& disc, const Gallery::Subject& subject, int size, rd::View view = {});

} // namespace fe10::editor
