#pragma once

#include <string>
#include <string_view>

namespace fe10::ui {

inline std::string escapeMarkup(std::string_view text, bool multiline = false) {
    std::string markup;
    for (char c : text) {
        switch (c) {
        case '&': markup += "&amp;"; break;
        case '<': markup += "&lt;"; break;
        case '>': markup += "&gt;"; break;
        case '"': markup += "&quot;"; break;
        case '\'': markup += "&#39;"; break;
        case '\n': markup += multiline ? "<br/>" : "\n"; break;
        default: markup += c; break;
        }
    }
    return markup;
}

struct ButtonAttributes {
    std::string_view classes;
    std::string_view help;
    std::string_view title;
    bool cancelConfirmation = false;
    int row = -1;
};

// The caller supplies escaped text or intentional markup for the button contents.
inline std::string buttonMarkup(std::string_view id, std::string_view classes, std::string_view contents,
                                const ButtonAttributes& attributes = {}) {
    std::string markup = "<button id='" + escapeMarkup(id) + "' class='" + escapeMarkup(classes);
    if (!attributes.classes.empty()) markup += " " + escapeMarkup(attributes.classes);
    markup += "'";
    if (!attributes.help.empty()) markup += " data-help='" + escapeMarkup(attributes.help) + "'";
    if (!attributes.title.empty()) markup += " title='" + escapeMarkup(attributes.title) + "'";
    if (attributes.cancelConfirmation) markup += " data-confirm-cancel='true'";
    if (attributes.row >= 0) markup += " data-row='" + std::to_string(attributes.row) + "'";
    return markup + ">" + std::string(contents) + "</button>";
}

inline std::string managerButton(std::string_view id, std::string_view text,
                                 const ButtonAttributes& attributes = {}) {
    return buttonMarkup(id, "manager-button", escapeMarkup(text, true), attributes);
}

inline std::string confirmationMarkup(std::string_view prompt, std::string_view confirmId,
                                      std::string_view confirmLabel) {
    return "<p>" + escapeMarkup(prompt, true) + "</p>" + managerButton(confirmId, confirmLabel);
}

inline std::string adjustmentArrow(int direction, std::string_view classes) {
    return "<div class='" + std::string(classes) + "' data-direction='" + std::to_string(direction) +
           "'>" + (direction < 0 ? "&lt;" : "&gt;") + "</div>";
}

// A range input over 0..max. `row`, when set, names the settings row it drives.
inline std::string sliderMarkup(std::string_view id, int row = -1, int max = 0, int value = 0) {
    std::string markup = "<input type='range' class='slider' id='" + escapeMarkup(id) + "' min='0' max='" +
                         std::to_string(max) + "' step='1' value='" + std::to_string(value) + "'";
    if (row >= 0) markup += " data-row='" + std::to_string(row) + "'";
    return markup + "/>";
}

} // namespace fe10::ui
