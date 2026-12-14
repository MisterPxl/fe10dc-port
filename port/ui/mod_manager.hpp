#pragma once

#include "fe10/mod_catalog.hpp"

#include <string>
#include <vector>

namespace fe10::ui {

class ModManager {
public:
    std::string html();
    void action(std::string id);
    void reorder(std::string from, std::string to);
    void refresh();

private:
    struct Row {
        mods::Manifest manifest;
        std::string variant;
        bool enabled;
        size_t discConflicts = 0;
        size_t textureConflicts = 0;
    };

    void save(const std::string& key, const std::string& value);
    std::vector<Row> rows_;
    std::string status_;
    bool loaded_ = false;
    bool ordered_ = false;
};

} // namespace fe10::ui
