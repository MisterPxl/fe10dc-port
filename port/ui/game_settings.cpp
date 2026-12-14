#include "game_settings.hpp"
#include "game_settings_rml.hpp"
#include "rml_fonts.hpp"

#include <aurora/input.hpp>
#include <aurora/rmlui.hpp>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace fe10::ui::game_settings {
namespace {
using namespace aurora::input;
using Rml::StringUtilities::EncodeRml;

class SettingsView final : public Rml::EventListener {
public:
    Rml::ElementDocument* document = nullptr;
    LayerId layer = kInvalidLayerId;
    PointerInput pending;
    bool pressed = false;
    int page = -1;
    int selected = -1;
    std::string markup;
    std::string help;

    Rml::Element* get(const std::string& id) const { return document->GetElementById(id); }

    void ProcessEvent(Rml::Event& event) override {
        const bool click = event.GetId() == Rml::EventId::Click;
        auto* node = event.GetTargetElement();
        while (node && node != document && !node->HasAttribute("data-row") && node->GetId() != "settings-back")
            node = node->GetParentNode();
        if (!node || node == document) return;
        if (node->GetId() == "settings-back") {
            if (click) pending.back = true;
            return;
        }
        if (!click) {
            if (moving) pending.hover = node->GetAttribute<int>("data-row", -1);
            return;
        }
        pending.clicked = node->GetAttribute<int>("data-row", -1);
        pending.direction = 0;
        // RmlUi can dispatch Click to the focusable row instead of its arrow.
        for (auto* hit = document->GetContext()->GetHoverElement(); hit && hit != node; hit = hit->GetParentNode()) {
            if (hit->HasAttribute("data-direction")) {
                pending.direction = hit->GetAttribute<int>("data-direction", 0);
                break;
            }
        }
    }

    EventResult pointer(const InputEvent& event) {
        if (event.source.kind != InputSource::Kind::Mouse) return EventResult::Pass;
        if (event.payload.is<InputEvent::Cancelled>()) {
            pressed = false;
            pending = {};
        } else if (auto* movement = event.payload.get_if<InputEvent::PointerChanged>()) {
            using Phase = InputEvent::PointerChanged::Phase;
            if (movement->phase == Phase::Down || movement->phase == Phase::Up) {
                // Right click keeps using the game's Cancel action.
                if (movement->button != SDL_BUTTON_LEFT) return EventResult::Pass;
                pending.primary = true;
                if (movement->phase == Phase::Down) {
                    pressed = true;
                    pointerPosition = movement->position;
                } else {
                    pressed = false;
#ifdef __APPLE__
                    // Captured releases can arrive in a different coordinate space on macOS.
                    auto release = *movement;
                    release.position = pointerPosition;
                    aurora::rmlui::process_input({event.source, event.timestampNs, release});
                    return EventResult::Consume;
#endif
                }
            } else if (movement->phase == Phase::Move) {
                pointerPosition = movement->position;
                moving = true;
            } else {
                pressed = false;
                pending = {};
            }
        } else if (auto* scroll = event.payload.get_if<InputEvent::Scroll>()) {
            // Wheel events can arrive without a preceding motion at their position.
            aurora::rmlui::process_input({event.source, event.timestampNs,
                InputEvent::PointerChanged{.position = scroll->position, .modifiers = scroll->modifiers}});
        } else {
            return EventResult::Pass;
        }
        aurora::rmlui::process_input(event);
        moving = false;
        return EventResult::Consume;
    }

private:
    SDL_FPoint pointerPosition{};
    bool moving = false;
};

// Aurora event dispatch and game frame updates both run under the graphics lock.
SettingsView view;

std::string value(const GRow& row, int index) {
    return index >= 0 && index < (int)row.names.size() ? EncodeRml(row.names[index]) : std::string{};
}

std::string rowMarkup(const GRows& rows) {
    std::string result;
    for (int i = 0; i < (int)rows.size(); ++i) {
        const auto& row = rows[i];
        if (row.kind == GRow::Info) {
            result += row.warn ? "<div class='settings-note warning'>" : "<div class='settings-note'>";
            result += EncodeRml(row.label) + "</div>";
            continue;
        }
        const auto index = std::to_string(i);
        result += "<button class='option settings-option" + std::string(row.enabled ? "" : " unavailable") +
                  "' id='setting-" + index + "' data-row='" + index + "'><div class='settings-label'>" +
                  EncodeRml(row.label) + "</div>";
        if (row.kind == GRow::Toggle || row.kind == GRow::Choice) {
            result += "<div class='settings-chevron' data-direction='-1'>&lt;</div>"
                      "<div class='settings-value'>" + value(row, row.cur) + "</div>"
                      "<div class='settings-chevron' data-direction='1'>&gt;</div>";
        } else if (row.kind == GRow::Binding) {
            for (int column = 0; column < 2; ++column)
                result += "<div class='settings-value binding" + std::string(row.cur == column ? " active" : "") +
                          "' data-direction='" + (column == 0 ? "-1" : "1") + "'>" + value(row, column) + "</div>";
        } else if (row.kind == GRow::Section) {
            result += "<div class='settings-chevron'>&gt;</div>";
        }
        result += "</button>";
    }
    return result;
}
} // namespace

bool open() {
    if (view.layer != kInvalidLayerId) return true;
    if (!view.document) {
        auto* context = aurora::rmlui::get_context();
        if (!context) return false;
        static bool attempted;
        if (attempted) return false;
        attempted = true;
        if (loadFonts()) view.document = context->LoadDocumentFromMemory(gameSettingsDocument);
        if (!view.document) {
            std::fprintf(stderr, "fe10-menu: RmlUi settings unavailable, using the game-style menu\n");
            return false;
        }
        view.document->AddEventListener(Rml::EventId::Click, &view);
        view.document->AddEventListener(Rml::EventId::Mouseover, &view);
        if (std::getenv("FE10_TRACE_MENU")) std::fprintf(stderr, "fe10-menu: RmlUi settings ready\n");
    }
    view.layer = register_layer({
        .label = "Game settings",
        .priority = kImGuiLayerPriority + 1,
        .onEvent = [](const InputEvent& event, void*) { return view.pointer(event); },
        .pointerMode = [](void*) { return PointerMode::Visible; },
    });
    view.document->Show();
    return true;
}

void hide() {
    if (view.layer == kInvalidLayerId) return;
    aurora::rmlui::process_input({{.kind = InputSource::Kind::Mouse}, 0, InputEvent::Cancelled{}});
    unregister_layer(view.layer);
    view.layer = kInvalidLayerId;
    view.document->Hide();
    view.pressed = false;
    view.pending = {};
    view.page = -1;
}

PointerInput takePointerInput() {
    auto input = view.pending;
    view.pending = {};
    input.primary |= view.pressed;
    return input;
}

void show(int page, const char* title, bool atRoot, const GRows& rows, int selected,
          bool revealSelection, bool resetScroll) {
    const auto size = view.document->GetContext()->GetDimensions();
    aurora::rmlui::set_ui_scale(std::min(size.x / 740.f, size.y / 590.f));
    auto* list = view.get("settings-rows");
    const bool pageChanged = view.page != page;
    if (pageChanged) {
        view.get("settings-title")->SetInnerRML(EncodeRml(title));
        view.get("settings-back")->SetInnerRML(atRoot ? "Close" : "Back");
        view.page = page;
    }
    auto markup = rowMarkup(rows);
    const bool rebuilt = markup != view.markup;
    if (rebuilt) {
        float scroll = list->GetScrollTop();
        list->SetInnerRML(markup);
        list->SetScrollTop(scroll);
        view.markup = std::move(markup);
    }
    if (pageChanged || resetScroll) list->SetScrollTop(0);
    if (rebuilt || pageChanged || view.selected != selected) {
        if (auto* prior = view.get("setting-" + std::to_string(view.selected))) prior->SetClass("selected", false);
        if (auto* item = view.get("setting-" + std::to_string(selected))) {
            item->SetClass("selected", true);
            if (revealSelection || pageChanged)
                item->ScrollIntoView({Rml::ScrollAlignment::Nearest, Rml::ScrollAlignment::Nearest,
                                      Rml::ScrollBehavior::Instant, Rml::ScrollParentage::Closest});
        }
        view.selected = selected;
    }
    const auto& help = rows[selected].help;
    if (help != view.help) {
        view.get("settings-help")->SetInnerRML(EncodeRml(help));
        view.get("settings-help")->SetScrollTop(0);
        view.help = help;
    }
}

} // namespace fe10::ui::game_settings
