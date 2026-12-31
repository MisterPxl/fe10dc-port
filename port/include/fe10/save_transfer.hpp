#ifndef FE10_SAVE_TRANSFER_HPP
#define FE10_SAVE_TRANSFER_HPP

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace fe10::saves {

// What a menu shows of a slot. A slot can hold a chapter save, a battle save or both.
struct SlotInfo {
    bool save = false, battle = false;
    bool damaged = false;
    std::string title;      // "Part I, Chapter 4", of the battle save when it is the only one.
    std::string difficulty;
    std::string time;       // Hours and minutes played, "12:41".
    unsigned turn = 0;      // Of the battle save.
    uint64_t saved = 0;     // Console clock of the newest save in the slot.
};

struct Source {
    std::string err;
    bool unreadable = false;   // The file is there, but another program holds it or access is denied.
    std::string what;
    std::filesystem::path path;
    std::vector<uint8_t> dat;
    std::vector<uint8_t> banner;
    int rdSlot = -1;
    std::vector<uint8_t> rdSave, rdSusp;

    bool full() const { return !dat.empty(); }
    const uint8_t* save(int slot) const;
    const uint8_t* susp(int slot) const;
    bool has(int slot) const;
    std::string slotText(int slot) const;
    SlotInfo slotInfo(int slot) const;
};

std::string displayPath(const std::filesystem::path& path);
// wait: on Windows, tries for up to a second while another program holds the file.
Source readSource(std::filesystem::path path, bool wait = true);
// Neither full() nor err: there are no saves yet. A damaged save file has err, not unreadable.
Source localSaves(bool wait = true);
std::filesystem::path dolphinDat();

struct RestorePreview {
    Source source, current;
    std::filesystem::path destination;
    bool hasCurrentSave = false, hasCurrentBanner = false;
    std::string err;
};

std::vector<std::filesystem::path> saveBackups();
RestorePreview previewRestore(const std::filesystem::path& folder);
std::string restoreBackup(const RestorePreview& preview, std::string* backup = nullptr);

// A leading '!' indicates a transfer error. An import returns an empty string on success.
std::string exportAll(const std::filesystem::path& dst);
std::string exportAllToNewFolder(const std::filesystem::path& parent);
std::string exportSlot(int slot, std::filesystem::path dst, bool replace = true);
std::string importSaves(const Source& source, int from, int to, std::string* backup = nullptr);
std::string importSaves(const std::filesystem::path& path, int from, int to);

} // namespace fe10::saves
#endif
