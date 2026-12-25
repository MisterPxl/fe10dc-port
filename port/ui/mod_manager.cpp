#include "mod_manager.hpp"
#include "ui_markup.hpp"

#include "fe10/mods.h"

#include <dolphin/gx.h>
#include <aurora/texture.hpp>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <string_view>
#include <tuple>
#include <utility>

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;
using namespace std::string_view_literals;

bool read_index(std::string_view text, size_t& index) {
    if (text.empty()) return false;
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, index);
    return result.ec == std::errc{} && result.ptr == end;
}

std::string button(const std::string& id, const std::string& label, bool selected = false) {
    return managerButton("mod-" + id, label, {.classes = selected ? "mod-selected" : ""});
}

constexpr const char* unsafeFolderNote =
    "<p class='mod-conflict'>Settings cannot be edited: the folder name cannot be used in settings.ini.</p>";

// One setting of a mod's mod.json, with its controls ("mod-cfg-<row>-<setting>-<operation>",
// handled by change()) or, when `editable` is false, its value only. Every manifest string is
// escaped by managerButton() or escapeMarkup().
std::string settingMarkup(const mods::Manifest& manifest, const std::string& index, size_t k, bool editable) {
    const auto& setting = manifest.settings[k];
    const auto value = mods::setting_value(manifest, setting);
    const auto id = "cfg-" + index + "-" + std::to_string(k) + "-";
    std::string html = "<div class='mod-options'><span>" + escapeMarkup(setting.label) + "</span>";
    if (!editable) {
        std::string shown = setting.type == mods::settingBool ? (value == "on" ? "On" : "Off") : value;
        for (const auto& option : setting.options)
            if (option.value == value) shown = option.label;
        html += "<span>" + escapeMarkup(shown) + "</span>";
    } else if (setting.type == mods::settingBool) {
        html += button(id + "toggle", value == "on" ? "On" : "Off", value == "on");
    } else if (!setting.options.empty()) {
        for (size_t o = 0; o < setting.options.size(); ++o) {
            const bool selected = setting.options[o].value == value;
            html += button(id + "o" + std::to_string(o),
                           setting.options[o].label + (selected ? " (selected)" : ""), selected);
        }
    } else if (setting.type == mods::settingString) {
        html += "<span>" + escapeMarkup(value) + "</span><span>Edit it in settings.ini.</span>";
    } else {
        html += button(id + "dec", "\xE2\x88\x92") + "<span>" + escapeMarkup(value) + "</span>" + button(id + "inc", "+");
    }
    html += "</div>";
    if (!setting.description.empty()) html += "<p>" + escapeMarkup(setting.description) + "</p>";
    return html;
}

bool settingsEditable(const mods::Manifest& manifest) {
    return manifest.settings.empty() || !mods::setting_key(manifest, manifest.settings.front().name).empty();
}

// The "Settings" lines of a switched-on mod: one control per setting declared in its mod.json.
std::string settingsMarkup(const mods::Manifest& manifest, const std::string& index) {
    if (manifest.settings.empty()) return {};
    if (!settingsEditable(manifest)) return unsafeFolderNote;
    std::string html;
    for (size_t k = 0; k < manifest.settings.size(); ++k) html += settingMarkup(manifest, index, k, true);
    return html;
}

// The "panel" of a mod.json. read_manifest() keeps only what the game needs, so the launcher
// reads the file again. A file read_manifest() refuses gives no panel and no problems: its
// blocking issue is already shown.
mods::Panel readPanel(const std::string& directory, const mods::Manifest& manifest, std::vector<std::string>& problems) {
    mods::Panel panel;
    if (!manifest.json || !manifest.present) return panel;
    const auto path = mods::host_path(directory + "/" + manifest.id + "/mod.json");
    std::error_code ec;
    const auto size = fs::file_size(path, ec);
    if (ec || size > (1u << 20)) return panel;
    std::ifstream file(path, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(file), {}};
    const auto document = fe10::json::parse(text);
    if (!document || !document->is_object()) return panel;
    if (const auto* id = document->find("id"); id && (!id->is_string() || !mods::valid_package_id(id->string)))
        return panel;
    mods::parse_panel(document->find("panel"), manifest.settings, false, panel, &problems);
    return panel;
}

// <user dir>/mod-ui/<folder>.json, written by the mod's script during the last game session.
// Untrusted: parse_panel_values() checks every entry. Missing or refused: no values.
std::vector<std::pair<std::string, std::string>> readPanelValues(const std::string& folder) {
    std::vector<std::pair<std::string, std::string>> values;
    if (folder.empty() || folder == "." || folder == ".." || folder.find_first_of("/\\") != std::string::npos)
        return values;
    const auto path = mods::host_path(fe10_user_dir()) / "mod-ui" / mods::host_path(folder + ".json");
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) return values;
    const auto size = fs::file_size(path, ec);
    if (ec || size > mods::maxPanelValuesFile) return values;
    std::ifstream file(path, std::ios::binary);
    std::string text(mods::maxPanelValuesFile + 1, '\0');
    file.read(text.data(), static_cast<std::streamsize>(text.size()));
    text.resize(static_cast<size_t>(file.gcount()));
    mods::parse_panel_values(text, values);   // refuses a file that grew past the limit
    return values;
}

template<typename Key>
void add_owner(std::map<Key, std::vector<size_t>>& entries, const Key& key, size_t row) {
    auto& owners = entries[key];
    // Multiple folders in one mod can provide the same replacement.
    if (owners.empty() || owners.back() != row) owners.push_back(row);
}
} // namespace

std::string ModManager::html() {
    if (!loaded_) refresh();
    std::string html;
    if (!status_.empty()) html += "<p class='mod-conflict'>" + escapeMarkup(status_) + "</p>";
    if (confirming()) {
        for (const auto& row : rows_) {
            if (row.manifest.id != removing_) continue;
            return html + confirmationMarkup("Remove " + row.manifest.name + "?\nIts folder will be deleted from "
                                             "your mods folder. This cannot be undone.",
                                             "mod-remove-confirm", "Remove mod");
        }
        removing_.clear();
    }
    if (showingPanel()) {
        for (size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].manifest.id == panel_ && rows_[i].panel.present) return html + panelHtml(i);
        panel_.clear();
        panelValues_.clear();
    }
    if (rows_.empty()) return html + "<p>No mods installed.</p>";

    if (rows_.size() > 1) {
        html += ordered_ ? "<p>Mods higher in the list take priority.</p>"
                         : "<p>Drag a mod to set priority. Mods higher in the list will take priority.</p>";
    }
    for (size_t i = 0; i < rows_.size(); ++i) {
        const auto& row = rows_[i];
        const auto index = std::to_string(i);
        html += "<div class='mod-row' id='mod-row-" + index + "'>";
        if (rows_.size() > 1)
            html += "<span class='mod-handle' id='mod-drag-" + index + "'>Drag</span>";
        html += "<strong>" + escapeMarkup(row.manifest.name) + "</strong>";
        if (!row.manifest.description.empty()) html += "<p>" + escapeMarkup(row.manifest.description) + "</p>";
        if (!row.manifest.version.empty() || !row.manifest.author.empty()) {
            html += "<p>";
            if (!row.manifest.version.empty()) html += "Version " + escapeMarkup(row.manifest.version);
            if (!row.manifest.version.empty() && !row.manifest.author.empty()) html += " \xC2\xB7 ";
            if (!row.manifest.author.empty()) html += "by " + escapeMarkup(row.manifest.author);
            html += "</p>";
        }
        html += "<div class='mod-options'>";
        if (row.switchedOn && !row.enabled) html += "<span class='mod-conflict mod-blocked'>Not loaded</span>";
        html += button("toggle-" + index, row.switchedOn ? "Disable" : "Enable");
        if (i > 0) html += button("up-" + index, "Move up");
        if (i + 1 < rows_.size()) html += button("down-" + index, "Move down");
        if (row.panel.present) html += button("panel-" + index, "Panel");
        html += button("remove-" + index, "Remove");
        html += "</div>";
        if (!row.manifest.variants.empty()) {
            html += "<div class='mod-options'><span>Variant</span>";
            for (size_t v = 0; v < row.manifest.variants.size(); ++v) {
                const bool selected = row.manifest.variants[v] == row.variant;
                html += button("variant-" + index + "-" + std::to_string(v),
                               row.manifest.labels[v] + (selected ? " (selected)" : ""), selected);
            }
            html += "</div>";
        }
        if (row.switchedOn) html += settingsMarkup(row.manifest, index);
        for (const auto& issue : row.issues)
            html += std::string("<p class='") + (issue.blocking ? "mod-conflict mod-blocked" : "mod-conflict") + "'>" +
                    escapeMarkup(issue.text) + "</p>";
        if (row.discConflicts || row.textureConflicts) {
            html += "<p class='mod-conflict'>Shares ";
            if (row.discConflicts)
                html += std::to_string(row.discConflicts) + (row.discConflicts == 1 ? " disc file" : " disc files");
            if (row.discConflicts && row.textureConflicts) html += " and ";
            if (row.textureConflicts)
                html += std::to_string(row.textureConflicts) + (row.textureConflicts == 1 ? " texture" : " textures");
            html += " with other enabled mods.</p>";
        }
        html += "</div>";
    }
    return html;
}

std::string ModManager::panelHtml(size_t index) const {
    const auto& row = rows_[index];
    const auto& manifest = row.manifest;
    const auto& panel = row.panel;
    const auto id = std::to_string(index);
    std::string html = "<div class='mod-panel'><p><strong>" +
                       escapeMarkup(panel.title.empty() ? manifest.name : panel.title) + "</strong></p>";
    const bool settings = std::any_of(panel.items.begin(), panel.items.end(),
                                      [](const mods::PanelItem& item) { return item.type == mods::panelSetting; });
    const bool editable = row.switchedOn && settingsEditable(manifest);
    if (settings && !settingsEditable(manifest)) html += unsafeFolderNote;
    else if (settings && !row.switchedOn) html += "<p class='mod-conflict'>Enable the mod to change its settings.</p>";
    for (const auto& item : panel.items) {
        switch (item.type) {
        case mods::panelHeading: html += "<p><strong>" + escapeMarkup(item.text) + "</strong></p>"; break;
        case mods::panelText: html += "<p>" + escapeMarkup(item.text, true) + "</p>"; break;
        case mods::panelSetting:
            for (size_t k = 0; k < manifest.settings.size(); ++k)
                if (manifest.settings[k].name == item.name) html += settingMarkup(manifest, id, k, editable);
            break;
        case mods::panelStatus: {
            const auto value = std::find_if(panelValues_.begin(), panelValues_.end(),
                                            [&](const auto& entry) { return entry.first == item.name; });
            const std::string& shown = value != panelValues_.end() ? value->second
                                       : !item.fallback.empty() ? item.fallback : std::string("\xE2\x80\x94");
            html += "<div class='mod-options'><span>" + escapeMarkup(item.label.empty() ? item.name : item.label) +
                    "</span><span>" + escapeMarkup(shown) + "</span></div>";
            break;
        }
        default: break;
        }
    }
    if (panel.items.empty()) html += "<p>This panel is empty.</p>";
    return html + "</div>";
}

void ModManager::loadPanelValues() { panelValues_ = readPanelValues(panel_); }

void ModManager::refresh() {
    scans_.clear();
    removing_.clear();
    rebuild();
    if (!showingPanel()) return;
    // The mod may be gone or have lost its panel.
    if (std::none_of(rows_.begin(), rows_.end(), [&](const Row& row) { return row.manifest.id == panel_ && row.panel.present; }))
        back();
    else
        loadPanelValues();
}

bool ModManager::back() {
    if (confirming()) {
        removing_.clear();
        return true;
    }
    if (!showingPanel()) return false;
    panel_.clear();
    panelValues_.clear();
    return true;
}

void ModManager::rebuild() {
    loaded_ = true;
    const std::string directory = fe10_mods_dir();
    auto manifests = mods::discover(directory);
    const auto order = mods::read_order();
    ordered_ = !order.empty();
    mods::order_by_priority(manifests, order, false);
    rows_.clear();
    std::map<std::string, std::vector<size_t>> discOwners;
    std::map<TextureKey, std::vector<size_t>> textureOwners;
    std::vector<std::vector<std::string>> panelProblems;
    for (auto& manifest : manifests) {
        const size_t index = rows_.size();
        const auto variant = mods::selected_variant(manifest);
        const bool enabled = mods::enabled(manifest);
        const bool switchedOn = mods::switched_on(manifest);
        if (enabled) {
            const auto root = mods::active_root(directory, manifest, variant);
            const auto layout = mods::texture_layout(manifest, root);
            std::vector<std::string> folders;
            std::string scanKey = root;
            for (int c = 0; c < mods::categoryCount; ++c) {
                for (auto& folder : mods::texture_folders(manifest, layout, c)) {
                    scanKey += '\n' + folder;
                    folders.push_back(std::move(folder));
                }
            }
            // Large texture packs hold thousands of files. Walk each active root once per refresh.
            const auto [cached, fresh] = scans_.try_emplace(scanKey);
            auto& scan = cached->second;
            if (fresh) {
                for (const auto& folder : mods::disc_folders(root)) {
                    const auto files = mods::host_path(folder);
                    mods::visit_files(files, true, [&](const fs::directory_entry& entry) {
                        auto key = mods::path_text(entry.path().lexically_relative(files));
                        for (auto& c : key)
                            if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
                        scan.disc.push_back(std::move(key));
                    });
                }
                // A path in both folders counts once for this mod.
                std::sort(scan.disc.begin(), scan.disc.end());
                scan.disc.erase(std::unique(scan.disc.begin(), scan.disc.end()), scan.disc.end());
                for (const auto& folder : folders) {
                    mods::visit_files(mods::host_path(folder), false, [&](const fs::directory_entry& entry) {
                        auto key = aurora::texture::parse_replacement_filename(
                            mods::path_text(entry.path().filename()));
                        if (!key) return;
                        scan.textures.push_back(TextureKey{key->textureHash, key->tlutHash, key->width,
                                                           key->height, key->format, key->hasTlut});
                    });
                }
            }
            for (const auto& key : scan.disc) add_owner(discOwners, key, index);
            for (const auto& key : scan.textures) add_owner(textureOwners, key, index);
        }
        auto panel = readPanel(directory, manifest, panelProblems.emplace_back());
        rows_.push_back({std::move(manifest), variant, enabled, switchedOn});
        rows_.back().panel = std::move(panel);
    }
    // Cheap: reads settings only, so every toggle, variant change and reorder can redo it.
    std::vector<mods::Manifest> catalog;
    for (const auto& row : rows_) catalog.push_back(row.manifest);
    for (auto& issue : mods::issues(catalog)) {
        const auto row = std::find_if(rows_.begin(), rows_.end(), [&](const Row& r) { return r.manifest.id == issue.mod; });
        if (row != rows_.end()) row->issues.push_back(std::move(issue));
    }
    for (size_t i = 0; i < rows_.size(); ++i)
        for (auto& text : panelProblems[i]) rows_[i].issues.push_back({rows_[i].manifest.id, false, std::move(text)});
    for (const auto& [key, owners] : discOwners)
        if (owners.size() > 1)
            for (size_t row : owners) ++rows_[row].discConflicts;
    for (const auto& [key, owners] : textureOwners)
        if (owners.size() > 1)
            for (size_t row : owners) ++rows_[row].textureConflicts;
}

void ModManager::save(const std::string& key, const std::string& value) {
    status_.clear();
    fe10_setting_set(key.c_str(), value.c_str());
    if (!fe10_settings_save()) {
        fe10_settings_load();
        status_ = "Mod settings could not be saved.";
    }
    rebuild();
}

void ModManager::change(size_t index, std::string_view spec) {
    const auto& manifest = rows_[index].manifest;
    const auto separator = spec.find('-');
    size_t k = 0;
    if (!rows_[index].switchedOn || separator == std::string_view::npos ||
        !read_index(spec.substr(0, separator), k) || k >= manifest.settings.size()) return;
    const auto& setting = manifest.settings[k];
    const auto operation = spec.substr(separator + 1);
    const auto key = mods::setting_key(manifest, setting.name);
    if (key.empty()) return;
    const auto current = mods::setting_value(manifest, setting);
    std::string next;
    size_t option = 0;
    if (setting.type == mods::settingBool && operation == "toggle") {
        next = current == "on" ? "off" : "on";
    } else if (!setting.options.empty() && operation.starts_with("o") && read_index(operation.substr(1), option) &&
               option < setting.options.size()) {
        next = setting.options[option].value;
    } else if (setting.options.empty() && (operation == "inc" || operation == "dec") &&
               (setting.type == mods::settingInt || setting.type == mods::settingFloat)) {
        const double sign = operation == "inc" ? 1 : -1;
        double value = std::strtod(current.c_str(), nullptr);
        if (setting.type == mods::settingInt) {
            value += sign;
            if (setting.hasMin) value = std::max(value, std::ceil(setting.min));
            if (setting.hasMax) value = std::min(value, std::floor(setting.max));
            next = std::to_string(static_cast<long long>(value));
        } else {
            const double step = setting.hasMin && setting.hasMax && setting.max > setting.min
                                    ? (setting.max - setting.min) / 20 : 0.1;
            // Round to a few digits below the step: repeated steps would drift (0.1 + 0.2).
            const double scale = std::pow(10.0, std::ceil(-std::log10(step)) + 3);
            value = std::round((value + sign * step) * scale) / scale;
            if (!std::isfinite(value)) return;
            if (value == 0) value = 0;   // not "-0"
            if (setting.hasMin) value = std::max(value, setting.min);
            if (setting.hasMax) value = std::min(value, setting.max);
            next = mods::setting_float_text(value);
        }
    } else {
        return;
    }
    if (next != current) save(key, next);
}

void ModManager::remove() {
    const auto id = std::exchange(removing_, {});
    status_.clear();
    const auto row = std::find_if(rows_.begin(), rows_.end(), [&](const Row& entry) { return entry.manifest.id == id; });
    // IDs are folder names read from the mods folder. Refuse anything that could leave it.
    if (row == rows_.end() || id.empty() || id == "." || id == ".." ||
        id.find_first_of("/\\") != std::string::npos) return;
    const auto folder = mods::host_path(fe10_mods_dir()) / mods::host_path(id);
    std::error_code ec;
    fs::remove_all(folder, ec); // A linked mod folder loses its link, not the target's files.
    if (ec || fs::exists(fs::symlink_status(folder, ec)))
        status_ = "Could not remove " + row->manifest.name + ". Check the mods folder permissions.";
    refresh();
}

void ModManager::action(std::string id) {
    if (id == "mod-remove-confirm") {
        if (confirming()) remove();
        return;
    }
    if (confirming()) return;
    const std::string_view action = "mod-"sv;
    std::string_view input = id;
    if (!input.starts_with(action)) return;
    input.remove_prefix(action.size());
    const auto separator = input.find('-');
    if (separator == std::string_view::npos) return;
    const auto verb = input.substr(0, separator);
    input.remove_prefix(separator + 1);
    const auto extra = input.find('-');
    size_t index = 0;
    if (!read_index(input.substr(0, extra), index) || index >= rows_.size()) return;
    const auto& row = rows_[index];
    if (showingPanel()) {
        // Only the controls of the open panel's settings.
        if (verb == "cfg" && row.manifest.id == panel_ && extra != std::string_view::npos)
            change(index, input.substr(extra + 1));
        return;
    }
    if (verb == "variant") {
        size_t variant = 0;
        if (extra != std::string_view::npos && read_index(input.substr(extra + 1), variant) &&
            variant < row.manifest.variants.size() && row.variant != row.manifest.variants[variant])
            save("mods." + row.manifest.id + ".variant", row.manifest.variants[variant]);
    } else if (verb == "cfg") {
        if (extra != std::string_view::npos) change(index, input.substr(extra + 1));
    } else if (extra == std::string_view::npos) {
        if (verb == "toggle") save("mods." + row.manifest.id, row.switchedOn ? "off" : "on");
        if (verb == "remove") {
            status_.clear();
            removing_ = row.manifest.id;
            return;
        }
        if (verb == "panel" && row.panel.present) {
            status_.clear();
            panel_ = row.manifest.id;
            loadPanelValues();
            return;
        }
        if (verb == "up" && index > 0)
            reorder("mod-drag-" + std::to_string(index), "mod-row-" + std::to_string(index - 1));
        if (verb == "down" && index + 1 < rows_.size())
            reorder("mod-drag-" + std::to_string(index), "mod-row-" + std::to_string(index + 1));
    }
}

void ModManager::reorder(std::string from, std::string to) {
    size_t source = 0, target = 0;
    if (!from.starts_with("mod-drag-") || !to.starts_with("mod-row-") ||
        !read_index(std::string_view(from).substr(9), source) ||
        !read_index(std::string_view(to).substr(8), target) ||
        source >= rows_.size() || target >= rows_.size() || source == target) return;

    std::vector<std::string> ids;
    for (const auto& row : rows_) ids.push_back(row.manifest.id);
    std::string moved = ids[source];
    ids.erase(ids.begin() + source);
    ids.insert(ids.begin() + target, std::move(moved));

    // Keep entries for temporarily missing mods.
    for (auto& id : mods::read_order())
        if (std::find(ids.begin(), ids.end(), id) == ids.end()) ids.push_back(std::move(id));

    save("mod-order.ids", mods::encode_order(ids));
}

} // namespace fe10::ui
