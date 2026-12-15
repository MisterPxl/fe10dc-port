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
// Writes settings.ini when a config value changed since the last call, and the launcher
// panel values (fe10.ui) that changed.
void flush_settings();

// The services of their own files, registered by fe10_services_init.
void register_save_service();    // save_service.cpp
void register_texture_service(); // texture_service.cpp
void register_ui_service();      // ui_service.cpp
// Removes the mod's script textures (also part of release()).
void texture_release(Fe10Mod& mod);
// Writes the fe10.ui values that changed (part of flush_settings()).
void flush_ui();

} // namespace fe10::script
