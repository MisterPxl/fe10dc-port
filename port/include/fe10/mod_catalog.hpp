#pragma once

#include <array>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace fe10::mods {

struct Manifest {
    std::string id, name, description;
    int priority = 0;
    bool defaultEnabled = true;
    bool ignoreCategories = false;
    bool present = false;
    std::vector<std::string> variants, labels;
};

inline constexpr const char* categories[] = {"portraits", "illustrations", "fonts", "other", "icons", "labels"};
inline constexpr int categoryCount = 6;
inline constexpr int otherCategory = 3;

struct TextureLayout {
    std::array<std::string, categoryCount> hd, original;
    std::vector<std::string> extra;
};

// UTF-8 text, as used by SDL, RmlUi and Aurora.
std::filesystem::path path_from_text(const std::string& path);
std::string path_text(const std::filesystem::path& path);
// Host narrow text, as returned by fe10_user_dir(), fe10_mods_dir() and settings.ini.
// The catalog's directories, mod IDs and texture folders use this encoding.
std::filesystem::path host_path(const std::string& path);
std::string host_text(const std::filesystem::path& path);
Manifest read_manifest(const std::string& directory, const std::string& id);
std::vector<Manifest> discover(const std::string& directory);
bool enabled(const Manifest& manifest);
std::string selected_variant(const Manifest& manifest);
std::string active_root(const std::string& directory, const Manifest& manifest, const std::string& variant);
void visit_files(const std::filesystem::path& root, bool skipHidden,
                 const std::function<void(const std::filesystem::directory_entry&)>& visit);
TextureLayout texture_layout(const Manifest& manifest, const std::string& root);
// A texture pack outside the mods folder ("Load HD Textures"): <pack>/textures, or the pack folder itself.
TextureLayout pack_layout(const std::string& root);
bool category_hd(int category);
std::vector<std::string> texture_folders(const Manifest& manifest, const TextureLayout& layout, int category);

// Order is stored highest priority first. Unlisted mods retain their legacy precedence.
std::vector<std::string> read_order();
std::string encode_order(const std::vector<std::string>& ids);
void order_by_priority(std::vector<Manifest>& mods, const std::vector<std::string>& order, bool disc);

} // namespace fe10::mods
