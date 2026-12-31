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

std::string button(const std::string& id, const std::string& label) { return managerButton("mod-" + id, label); }

// One line of the details: a label, and a value that Left and Right change. The launcher adds
// "-prev" or "-next" to the ID for action(). `label` and `value` are plain text.
std::string valueRow(const std::string& id, const std::string& label, const std::string& value,
                     const std::string& help = {}) {
    return buttonMarkup("mod-" + id, "manager-button", "<span class='mod-setting-label'>" + escapeMarkup(label) +
                        "</span>" + adjustmentArrow(-1, "arrow") + "<span class='mod-setting-value'>" +
                        escapeMarkup(value) + "</span>" + adjustmentArrow(1, "arrow"),
                        {.classes = "mod-setting", .help = help});
}

std::string counted(size_t count, const char* noun) {
    return std::to_string(count) + " " + noun + (count == 1 ? "" : "s");
}

constexpr const char* unsafeFolderNote =
    "<p class='mod-conflict'>Settings cannot be edited: the folder name cannot be used in settings.ini.</p>";

// One setting of a mod's mod.json: a row to change it ("mod-cfg-<row>-<setting>") or, when
// `editable` is false or it is a free string, its value only. Every manifest string is escaped.
std::string settingMarkup(const mods::Manifest& manifest, const std::string& index, size_t k, bool editable) {
    const auto& setting = manifest.settings[k];
    std::string shown = mods::setting_value(manifest, setting);
    if (setting.type == mods::settingBool) shown = shown == "on" ? "On" : "Off";
    for (const auto& option : setting.options)
        if (option.value == shown) {
            shown = option.label;
            break;
        }
    const bool typed = setting.type == mods::settingString && setting.options.empty();
    if (editable && !typed)
        return valueRow("cfg-" + index + "-" + std::to_string(k), setting.label, shown, setting.description);
    std::string html = "<div class='mod-value'><span class='mod-setting-label'>" + escapeMarkup(setting.label) +
                       "</span><span class='mod-setting-value'>" + escapeMarkup(shown) + "</span></div>";
    if (!setting.description.empty()) html += "<p>" + escapeMarkup(setting.description) + "</p>";
    if (editable) html += "<p>Edit it in settings.ini.</p>";
    return html;
}

bool settingsEditable(const mods::Manifest& manifest) {
    return manifest.settings.empty() || !mods::setting_key(manifest, manifest.settings.front().name).empty();
}

// The settings of a switched-on mod: one row per setting declared in its mod.json.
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

size_t ModManager::selected() const {
    for (size_t i = 0; i < rows_.size(); ++i)
        if (rows_[i].manifest.id == selected_) return i;
    return 0;
}

bool ModManager::select(size_t index) {
    if (confirming() || showingPanel() || index >= rows_.size() || index == selected()) return false;
    selected_ = rows_[index].manifest.id;
    return true;
}

std::string ModManager::focusId(std::string_view after) const {
    if (rows_.empty()) return {};
    const auto index = selected();
    const auto id = std::to_string(index);
    const bool up = after.starts_with("mod-up-"), down = after.starts_with("mod-down-");
    if (up || down) {
        // The mod has another row now, and the first and last rows have one button only.
        if (rows_.size() < 2) return "mod-toggle-" + id;
        const bool first = index == 0, last = index + 1 == rows_.size();
        return ((up && !first) || last ? "mod-up-" : "mod-down-") + id;
    }
    if (after.starts_with("mod-cfg-") || after.starts_with("mod-variant-")) return std::string(after);
    return "mod-toggle-" + id;
}

std::string ModManager::summary() const {
    if (rows_.empty()) return {};
    const auto on = std::count_if(rows_.begin(), rows_.end(), [](const Row& row) { return row.switchedOn; });
    return std::to_string(on) + " of " + std::to_string(rows_.size());
}

std::string ModManager::html() {
    if (!loaded_) refresh();
    std::string html;
    if (!status_.empty()) html += "<p class='mod-conflict'>" + escapeMarkup(status_) + "</p>";
    if (showingPanel()) {
        for (size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].manifest.id == panel_ && rows_[i].panel.present) return html + panelHtml(i);
        panel_.clear();
        panelValues_.clear();
    }
    if (rows_.empty()) {
        removing_.clear();
        return html + "<p class='mod-empty'>No mods installed.<br/>Drop a mod folder or .zip here, or use the "
                      "buttons above.</p>";
    }
    html += "<div id='mod-columns'><div id='mod-list'>";
    for (size_t i = 0; i < rows_.size(); ++i) html += rowHtml(i);
    if (rows_.size() > 1)
        html += ordered_ ? "<p class='mod-note'>Mods higher in the list take priority. Drag to reorder.</p>"
                         : "<p class='mod-note'>Drag a mod to set priority. Mods higher in the list will take "
                           "priority.</p>";
    return html + "</div><div id='mod-detail'>" + details() + "</div></div>";
}

// One line of the list. While a removal waits for its answer the lines are not buttons.
std::string ModManager::rowHtml(size_t i) const {
    const auto& row = rows_[i];
    const auto index = std::to_string(i);
    std::string html = "<div class='mod-row" + std::string(i == selected() ? " current" : "") + "' id='mod-row-" +
                       index + "'>";
    if (rows_.size() > 1) // Without its ID a handle moves nothing.
        html += "<div class='mod-handle'" + (confirming() ? "" : " id='mod-drag-" + index + "'") +
                "><div class='grip'></div><div class='grip'></div><div class='grip'></div></div>";
    std::string note, noteClass = "mod-sub";
    if (row.switchedOn && !row.enabled) {
        note = "Not loaded";
        noteClass += " mod-conflict mod-blocked";
    } else if (!row.shared.empty()) {
        // Rows are in priority order: the first mod above this one hides it, else it hides the others.
        const auto& other = row.shared.front();
        const bool hidden = other.decided && other.row < i;
        note = (!other.decided ? "Shares files with " : hidden ? "Partly hidden by " : "Wins over ") +
               rows_[other.row].manifest.name;
        if (!other.decided || hidden) noteClass += " mod-conflict";
    } else if (!row.manifest.version.empty()) {
        note = "Version " + row.manifest.version;
    }
    std::string contents = "<div class='pointer'></div><div class='mod-label'><div class='mod-name'>" + escapeMarkup(row.manifest.name) + "</div>";
    if (!note.empty()) contents += "<div class='" + noteClass + "'>" + escapeMarkup(note) + "</div>";
    contents += std::string("</div><div class='mod-switch") + (row.switchedOn ? " on" : "") + "' id='mod-switch-" + index + "'><span>" +
                (row.switchedOn ? "On" : "Off") + "</span><div class='mod-track'><div class='mod-knob'></div></div></div>";
    if (confirming()) html += std::string("<div class='mod-item") + (row.switchedOn ? "" : " off") + "'>" + contents + "</div>";
    else html += buttonMarkup("mod-toggle-" + index, "manager-button", contents,
                              {.classes = row.switchedOn ? "mod-item" : "mod-item off",
                               .row = static_cast<int>(i)});
    return html + "</div>";
}

std::string ModManager::details() const {
    if (rows_.empty()) return {};
    const size_t i = selected();
    const auto& row = rows_[i];
    const auto& manifest = row.manifest;
    const auto index = std::to_string(i);
    std::string html = "<div id='mod-body'><div class='mod-title'>" + escapeMarkup(manifest.name) + "</div>";
    if (confirming())
        return html + confirmationMarkup("Remove " + manifest.name + "?\nIts folder will be deleted from "
                                         "your mods folder. This cannot be undone.", "mod-remove-confirm", "Remove mod") + "</div>";
    if (!manifest.version.empty() || !manifest.author.empty()) {
        html += "<p class='mod-meta'>";
        if (!manifest.version.empty()) html += "Version " + escapeMarkup(manifest.version);
        if (!manifest.version.empty() && !manifest.author.empty()) html += " \xC2\xB7 ";
        if (!manifest.author.empty()) html += "by " + escapeMarkup(manifest.author);
        html += "</p>";
    }
    if (!manifest.description.empty()) html += "<p>" + escapeMarkup(manifest.description) + "</p>";
    for (const auto& issue : row.issues)
        html += std::string("<p class='") + (issue.blocking ? "mod-conflict mod-blocked" : "mod-conflict") + "'>" +
                escapeMarkup(issue.text) + "</p>";
    for (const auto& other : row.shared) {
        html += "<p class='mod-conflict'>Shares ";
        if (other.disc) html += counted(other.disc, "disc file");
        if (other.disc && other.textures) html += " and ";
        if (other.textures) html += counted(other.textures, "texture");
        html += " with " + escapeMarkup(rows_[other.row].manifest.name) + ". ";
        html += !other.decided ? "Move one of them to choose which wins."
                : other.row < i ? "That mod is higher in the list, so its versions are used."
                                : "This mod is higher in the list, so its versions are used.";
        html += "</p>";
    }
    const auto fact = [](const char* name, const std::string& value) {
        return std::string("<div class='fact'><div class='fact-name'>") + name + "</div><div class='fact-value'>" + value + "</div></div>";
    };
    html += fact("Load order", std::to_string(i + 1)) +
            fact("Conflicts", row.shared.empty() ? "None" : counted(row.shared.size(), "mod")) +
            fact("State", !row.switchedOn ? "Off" : row.enabled ? "On" : "Not loaded");
    if (!manifest.variants.empty()) {
        std::string label = row.variant;
        for (size_t v = 0; v < manifest.variants.size(); ++v)
            if (manifest.variants[v] == row.variant) label = manifest.labels[v];
        html += valueRow("variant-" + index, "Variant", label);
    }
    if (row.switchedOn) html += settingsMarkup(manifest, index);
    else if (!manifest.settings.empty()) html += "<p class='mod-meta'>Turn the mod on to change its settings.</p>";
    html += "</div><div class='mod-actions'>"; // Below the part that scrolls.
    if (row.panel.present) html += button("panel-" + index, "Panel");
    if (i > 0) html += button("up-" + index, "Move up");
    if (i + 1 < rows_.size()) html += button("down-" + index, "Move down");
    return html + button("remove-" + index, "Remove") + "</div>";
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
            html += "<div class='mod-value'><span>" + escapeMarkup(item.label.empty() ? item.name : item.label) +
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
    // A saved order puts the mods it names first, for disc files and textures alike. Between two
    // mods it does not name, each kind of file has its own default, so the list cannot tell.
    const auto placed = [&](size_t row) {
        return std::find(order.begin(), order.end(), rows_[row].manifest.id) != order.end();
    };
    const auto share = [&](const auto& entries, size_t Shared::*count) {
        for (const auto& [key, owners] : entries)
            for (size_t row : owners)
                for (size_t other : owners) {
                    if (row == other) continue;
                    auto& shared = rows_[row].shared;
                    auto at = std::find_if(shared.begin(), shared.end(), [&](const Shared& s) { return s.row >= other; });
                    if (at == shared.end() || at->row != other)
                        at = shared.insert(at, Shared{.row = other, .decided = placed(row) || placed(other)});
                    ++((*at).*count);
                }
    };
    share(discOwners, &Shared::disc);
    share(textureOwners, &Shared::textures);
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
    auto operation = spec.substr(separator + 1);
    const auto key = mods::setting_key(manifest, setting.name);
    if (key.empty()) return;
    const auto current = mods::setting_value(manifest, setting);
    std::string next;
    size_t option = 0;
    // The row's two arrows. Options and switches wrap, numbers stop at their limits.
    const bool forward = operation == "next";
    if (forward || operation == "prev") {
        if (setting.type == mods::settingBool) operation = "toggle";
        else if (setting.options.empty()) operation = forward ? "inc" : "dec";
    }
    if (!setting.options.empty() && (forward || operation == "prev")) {
        const size_t count = setting.options.size();
        while (option < count && setting.options[option].value != current) ++option;
        next = setting.options[option == count ? 0 : (option + (forward ? 1 : count - 1)) % count].value;
    } else if (setting.type == mods::settingBool && operation == "toggle") {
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
    // The next mod takes the place of the removed one, or the one above when it was the last.
    else if (rows_.size() > 1)
        selected_ = (row + 1 != rows_.end() ? row + 1 : row - 1)->manifest.id;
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
    selected_ = row.manifest.id;
    if (verb == "variant") {
        if (extra == std::string_view::npos || row.manifest.variants.empty()) return;
        const auto choice = input.substr(extra + 1);
        const size_t count = row.manifest.variants.size();
        size_t variant = 0;
        if (choice == "next" || choice == "prev") {
            while (variant < count && row.manifest.variants[variant] != row.variant) ++variant;
            variant = variant == count ? 0 : (variant + (choice == "next" ? 1 : count - 1)) % count;
        } else if (!read_index(choice, variant) || variant >= count) {
            return;
        }
        if (row.variant != row.manifest.variants[variant])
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
    selected_ = moved;
    ids.erase(ids.begin() + source);
    ids.insert(ids.begin() + target, std::move(moved));

    // Keep entries for temporarily missing mods.
    for (auto& id : mods::read_order())
        if (std::find(ids.begin(), ids.end(), id) == ids.end()) ids.push_back(std::move(id));

    save("mod-order.ids", mods::encode_order(ids));
}

} // namespace fe10::ui
