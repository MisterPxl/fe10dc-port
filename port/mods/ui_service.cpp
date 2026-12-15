// fe10.ui: values a mod shows in its launcher panel (fe10/svc.h, docs/port/MOD_FORMAT.md "panel").
//
// The launcher runs before any script, so a panel is declared in mod.json; its "status"
// items show the values a script stored here during an earlier session. The file is
// <user dir>/mod-ui/<folder>.json: {"version": 1, "values": {"<key>": "<text>", ...}}. The
// launcher reads it as untrusted input with the same limits. Built without exceptions.
#include "script_mod.hpp"
#include "service_util.hpp"

#include "fe10/json.hpp"
#include "fe10/mods.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace {
namespace fs = std::filesystem;
using fe10::mods::host_path;
using namespace fe10::script::util;

constexpr size_t maxKeys = 32;
constexpr size_t maxText = 256;
constexpr size_t maxFile = size_t(64) << 10;

struct Status {
    std::map<std::string, std::string> values;
    bool dirty = false;
};
std::map<std::string, Status> gStatus; // mod folder -> values, read from the file at first use

bool key_ok(const char* key) { return word(key, "_-", 64); }
bool text_ok(const char* text) {
    if (!text) return false;
    const size_t n = strlen(text);
    return n <= maxText && !has_control(text) && utf8(text, n);
}

fs::path dir() { return host_path(fe10_user_dir()) / "mod-ui"; }

Status* status_of(Fe10Mod* mod) {
    if (!mod || !file_name(mod->manifest.id.c_str())) return nullptr;
    const auto found = gStatus.find(mod->manifest.id);
    if (found != gStatus.end()) return &found->second;
    Status& status = gStatus[mod->manifest.id];
    std::vector<uint8_t> bytes;
    if (read_file(dir() / host_path(mod->manifest.id + ".json"), maxFile, bytes)) {
        const auto doc = fe10::json::parse(std::string_view(reinterpret_cast<const char*>(bytes.data()), bytes.size()));
        const fe10::json::Value* values = doc && doc->number_or("version", 0) == 1 ? doc->find("values") : nullptr;
        if (values && values->is_object())
            for (const auto& [key, value] : values->object)
                if (status.values.size() < maxKeys && key_ok(key.c_str()) && value.is_string() &&
                    strlen(value.string.c_str()) == value.string.size() && text_ok(value.string.c_str()))
                    status.values[key] = value.string;
    }
    return &status;
}

Fe10Result ui_set_status(Fe10Mod* mod, const char* key, const char* text) {
    if (!mod || !key_ok(key) || !text_ok(text)) return FE10_INVALID_ARGUMENT;
    if (mod->failed) return FE10_UNAVAILABLE;
    Status* status = status_of(mod);
    if (!status) return FE10_UNAVAILABLE;
    auto it = status->values.find(key);
    if (it == status->values.end() && status->values.size() >= maxKeys) return FE10_ERROR;
    if (it != status->values.end() && it->second == text) return FE10_OK;
    status->values[key] = text;
    status->dirty = true;
    return FE10_OK;
}

Fe10Result ui_clear_status(Fe10Mod* mod, const char* key) {
    if (!mod || !key_ok(key)) return FE10_INVALID_ARGUMENT;
    if (mod->failed) return FE10_UNAVAILABLE;
    Status* status = status_of(mod);
    if (!status) return FE10_UNAVAILABLE;
    if (!status->values.erase(key)) return FE10_NOT_FOUND;
    status->dirty = true;
    return FE10_OK;
}

const Fe10UiService gUi = {FE10_SERVICE_HEADER(Fe10UiService, 1, 0), ui_set_status, ui_clear_status};
} // namespace

namespace fe10::script {
void register_ui_service() { fe10_service_register(FE10_UI_SERVICE, &gUi.header); }

void flush_ui() {
    for (auto& [folder, status] : gStatus) {
        if (!status.dirty) continue;
        status.dirty = false;
        fe10::json::Value values;
        values.type = fe10::json::Value::Type::Object;
        for (const auto& [key, text] : status.values) {
            fe10::json::Value v;
            v.type = fe10::json::Value::Type::String;
            v.string = text;
            values.object.emplace_back(key, std::move(v));
        }
        fe10::json::Value doc;
        doc.type = fe10::json::Value::Type::Object;
        fe10::json::Value version;
        version.type = fe10::json::Value::Type::Number;
        version.number = 1;
        doc.object.emplace_back("version", std::move(version));
        doc.object.emplace_back("values", std::move(values));
        const std::string text = fe10::json::dump(doc);
        if (!write_file(dir(), folder + ".json", reinterpret_cast<const uint8_t*>(text.data()), text.size()))
            fprintf(stderr, "fe10: mod '%s': launcher panel values not written\n", folder.c_str());
    }
}
} // namespace fe10::script
