// One loaded script mod, as the services see it (fe10/svc.h: Fe10Mod).
#pragma once

#include "fe10/mod_catalog.hpp"
#include "fe10/svc.h"

#include <map>
#include <set>
#include <string>

struct Fe10Mod {
    fe10::mods::Manifest manifest;
    std::string root; // active root: the mod folder, or its selected variant (host text)
    bool failed = false;
    std::string error;

    struct Setting {
        int type = FE10_CONFIG_STRING;
        std::string fallback; // in the stored form
    };
    std::map<std::string, Setting> config;
    std::set<std::string> buffers; // fe10::vfs::key of the buffers this mod added
};

namespace fe10::script {

// Marks the mod as stopped, logs why and removes its buffers. Idempotent.
void fail(Fe10Mod& mod, const std::string& message);
// Removes the mod's buffers (mod stopped or session ending).
void release(Fe10Mod& mod);
// Declares the settings of the mod's manifest ("settings" in mod.json), so a script reads
// them with fe10.config without declaring them itself. Called before the script starts.
void declare_manifest_settings(Fe10Mod& mod);
// Writes settings.ini when a config value changed since the last call.
void flush_settings();

} // namespace fe10::script
