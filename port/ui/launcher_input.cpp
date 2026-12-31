#include "launcher.hpp"

#include "fe10/input_bindings.hpp"

#include <aurora/rmlui.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace fe10::ui {
using namespace aurora::input;

void Launcher::input(const InputEvent& event) {
    if (launching || picking || visible.empty() || pending != Action::None || busy()) return;
    const auto id = event.source.kind == InputSource::Kind::Controller ? gamepad_for_source(event.source.id) : 0;
    if (const auto* changed = event.payload.get_if<InputEvent::KeyChanged>()) key(*changed);
    else if (const auto* changed = event.payload.get_if<InputEvent::ButtonChanged>()) button(*changed, id);
    else if (const auto* changed = event.payload.get_if<InputEvent::AxisChanged>()) axis(*changed, id);
    else pointer(event);
}

void Launcher::key(const InputEvent::KeyChanged& key) {
    if (!key.pressed) return;
    if (key.repeat && key.scancode == capturedKey) return;
    if (!key.repeat) capturedKey = SDL_SCANCODE_UNKNOWN;
    shortcutPad = 0;
    shortcutMouse = false;
    if (capturing()) {
        if (key.repeat) return;
        if (key.scancode == SDL_SCANCODE_ESCAPE) back();
        else if (controllers.captureKey(key.scancode)) {
            capturedKey = key.scancode;
            renderScreen(controllers.focusId());
        }
        return;
    }
    switch (key.scancode) {
    case SDL_SCANCODE_UP: focus(neighbour(-1)); break;
    case SDL_SCANCODE_DOWN: focus(neighbour(1)); break;
    case SDL_SCANCODE_LEFT: adjust(-1); break;
    case SDL_SCANCODE_RIGHT: adjust(1); break;
    case SDL_SCANCODE_TAB: {
        int step = key.modifiers & SDL_KMOD_SHIFT ? -1 : 1;
        if (page >= 0) openTab(tabs.adjacentPage(step));
        else focus(visible.index() + step);
        break;
    }
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_KP_ENTER:
    case SDL_SCANCODE_SPACE:
        if (!key.repeat) activate();
        break;
    case SDL_SCANCODE_ESCAPE: if (!key.repeat) back(); break;
    default: break;
    }
}

void Launcher::button(const InputEvent::ButtonChanged& button, SDL_JoystickID id) {
    if (!button.pressed) return;
    if (id) shortcutPad = id;
    auto* pad = id ? SDL_GetGamepadFromID(id) : nullptr;
    const auto pressed = fe10::input::bindingButton(pad, button.button, fe10::input::padByLabel());
    if (capturing()) {
        // A keyboard capture has nothing to hear from a pad, so Cancel stays available on it.
        if (controllers.capturingKeys()) {
            if (pressed == SDL_GAMEPAD_BUTTON_EAST) back();
        } else if (controllers.captureButton(id, button.button)) {
            renderScreen(controllers.focusId());
        }
        return;
    }
    switch (pressed) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: focus(neighbour(-1)); break;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: focus(neighbour(1)); break;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: adjust(-1); break;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: adjust(1); break;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: if (page >= 0) openTab(tabs.adjacentPage(-1)); break;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: if (page >= 0) openTab(tabs.adjacentPage(1)); break;
    case SDL_GAMEPAD_BUTTON_SOUTH: activate(); break;
    case SDL_GAMEPAD_BUTTON_EAST: back(); break;
    default: break;
    }
}

void Launcher::axis(const InputEvent::AxisChanged& axis, SDL_JoystickID id) {
    if (id && std::abs(axis.value) > 0.6f) shortcutPad = id;
    if (capturing()) {
        if (controllers.captureAxis(id, axis.axis, axis.value)) {
            stickHeld = axis.axis == SDL_GAMEPAD_AXIS_LEFTY;
            stickPad = id;
            renderScreen(controllers.focusId());
        }
        return;
    }
    if (axis.axis != SDL_GAMEPAD_AXIS_LEFTY) return;
    if (stickPad == id && std::abs(axis.value) < kAxisNeutral) stickHeld = false;
    if ((!stickHeld || stickPad != id) && std::abs(axis.value) > 0.6f) {
        focus(neighbour(axis.value > 0 ? 1 : -1));
        stickHeld = true;
        stickPad = id;
    }
}

// Pointer events, text and cancellations go on to the document.
void Launcher::pointer(const InputEvent& event) {
    if (event.payload.is<InputEvent::Cancelled>()) stickHeld = false;
    if (capturing() && controllers.capturingKeys() && captureMouse(event)) return;
    if (const auto* pointer = event.payload.get_if<InputEvent::PointerChanged>();
        pointer && pointer->phase == InputEvent::PointerChanged::Phase::Down &&
        event.source.kind == InputSource::Kind::Mouse) {
        shortcutPad = 0;
        shortcutMouse = true;
    }
#ifdef __APPLE__
    // Captured macOS releases can report a different coordinate space.
    // Use the last motion in window coordinates, or the press for a click.
    using Pointer = InputEvent::PointerChanged;
    if (event.payload.is<InputEvent::Cancelled>()) mouseHeld = false;
    if (auto* ptr = event.payload.get_if<Pointer>(); ptr && event.source.kind == InputSource::Kind::Mouse) {
        if (ptr->phase == Pointer::Phase::Cancel) mouseHeld = false;
        if (ptr->phase == Pointer::Phase::Down && ptr->button == SDL_BUTTON_LEFT) {
            mouseHeld = true;
            mousePosition = ptr->position;
        }
        if (mouseHeld && ptr->phase == Pointer::Phase::Move) mousePosition = ptr->position;
        if (mouseHeld && ptr->phase == Pointer::Phase::Up && ptr->button == SDL_BUTTON_LEFT) {
            mouseHeld = false;
            auto release = *ptr;
            release.position = mousePosition;
            aurora::rmlui::process_input({event.source, event.timestampNs, release});
            return;
        }
    }
#endif
    aurora::rmlui::process_input(event);
    if (const auto* moved = event.payload.get_if<InputEvent::PointerChanged>();
        moved && moved->phase == InputEvent::PointerChanged::Phase::Move &&
        event.source.kind == InputSource::Kind::Mouse)
        hover(moved->position.x, moved->position.y);
}

// Rows rebuilt or scrolled under a still pointer must not take the highlight from the keys or
// the pad, so it follows the pointer's own movement instead of RmlUi's hover events.
void Launcher::hover(float x, float y) {
    if (hoverPosition && hoverPosition->x == x && hoverPosition->y == y) return;
    hoverPosition = SDL_FPoint{x, y};
    if (launching || picking || pending != Action::None) return;
    for (auto* element = document->GetContext()->GetHoverElement(); element; element = element->GetParentNode()) {
        const int index = visible.indexOf(element);
        if (index < 0) continue;
        // Not revealed: scrolling under the pointer would pick the next row.
        if (index != visible.index()) focus(index, false);
        return;
    }
}

// A mouse button or the wheel as a binding. A click on Cancel stays a click.
bool Launcher::captureMouse(const InputEvent& event) {
    if (event.source.kind != InputSource::Kind::Mouse) return false;
    if (const auto* scroll = event.payload.get_if<InputEvent::Scroll>()) {
        if (scroll->delta.y == 0 || !controllers.captureWheel(scroll->delta.y < 0 ? 1 : -1)) return false;
    } else {
        const auto* pointer = event.payload.get_if<InputEvent::PointerChanged>();
        if (!pointer || pointer->phase != InputEvent::PointerChanged::Phase::Down) return false;
        auto* hovered = get("manager")->GetContext()->GetHoverElement();
        if (closestElement(hovered, get("manager"),
                           [](const Rml::Element& element) { return element.GetId() == "manager-back"; }))
            return false;
        if (!controllers.captureMouse(pointer->button)) return false;
    }
    renderScreen(controllers.focusId());
    return true;
}

void Launcher::ProcessEvent(Rml::Event& event) {
    if (launching || picking || pending != Action::None) return;
    if (event.GetId() == Rml::EventId::Change) {
        if (!sliders.syncing()) slide(*event.GetTargetElement(), (int)std::lround(event.GetParameter<float>("value", 0)));
        return;
    }
    auto* current = event.GetCurrentElement();
    if (current == get("manager")) {
        if (screen == Screen::None || busy()) return;
        current = event.GetTargetElement();
        if (event.GetId() == Rml::EventId::Dragdrop) {
            auto* handle = static_cast<Rml::Element*>(event.GetParameter<void*>("drag_element", nullptr));
            if (!handle || !handle->IsClassSet("mod-handle")) return;
            while (current && !current->IsClassSet("mod-row")) current = current->GetParentNode();
            if (current) {
                source = handle->GetId();
                target = current->GetId();
                pending = Action::Reorder;
            }
            return;
        }
        current = closestElement(current, get("manager"), [](const Rml::Element& element) {
            return element.GetId() == "manager-back" || element.IsClassSet("manager-button");
        });
        if (!current) return;
    }
    if (event.GetId() != Rml::EventId::Click) return;
    if (const int chosenPage = tabs.pageFor(*current); chosenPage >= 0) {
        if (std::getenv("FE10_TRACE_LAUNCHER"))
            std::fprintf(stderr, "fe10-launcher: click %s\n", current->GetId().c_str());
        if (page >= 0) openTab(chosenPage);
        return;
    }
    const int index = visible.indexOf(current);
    if (index < 0) return;
    if (index != visible.index()) focus(index);
    // On a mod's row only the switch turns it on or off: the rest of the row opens its details.
    if (current->IsClassSet("mod-item")) {
        showMod(*current);
        if (!closestElement(document->GetContext()->GetHoverElement(), current,
                            [](const Rml::Element& element) { return element.IsClassSet("mod-switch"); }))
            return;
    }
    // A click on a binding cell picks its column before the row opens.
    if (screen == Screen::Controllers && current->IsClassSet("binding-row"))
        if (const int side = adjustmentDirection(*current)) adjust(side);
    if (auto* choice = closestElement(document->GetContext()->GetHoverElement(), current,
                                      [](const Rml::Element& element) { return element.HasAttribute("data-choice"); });
        choice && page >= 0) {
        pick(choice->GetAttribute<int>("data-choice", -1));
        return;
    }
    activate(adjustmentDirection(*current, 1));
}

void Launcher::pick(int choice) {
    const auto& button = visible.current();
    if (button.action == Action::Direct) {
        if (direct == (choice != 0)) return;
        direct = !direct;
        renderDirect();
    } else {
        if (button.action != Action::Option || choice < 0 || !draft.set(page, button.index, choice)) return;
        renderValue(button.index);
        hint();
    }
    audio.play(LauncherSound::Move);
}

void Launcher::adjust(int direction) {
    if (screen == Screen::Diagnostics) {
        if (diagnostics.turnPage(direction)) renderScreen();
        return;
    }
    if (screen == Screen::Controllers) {
        using fe10::input::Column;
        if (!controllers.modal() && visible.current().element->IsClassSet("binding-row") &&
            controllers.setColumn(direction < 0 ? Column::Keyboard : Column::Controller)) {
            showColumn();
            audio.play(LauncherSound::Move);
        }
        return;
    }
    // Along the buttons in the band under the title.
    if (auto& current = *visible.current().element; screen != Screen::None && current.IsClassSet("tab")) {
        const int next = visible.index() + direction;
        if (next >= 0 && next < visible.size() && visible.at(next).element->IsClassSet("tab")) focus(next);
        return;
    }
    if (screen == Screen::Mods) {
        adjustMod(direction);
        return;
    }
    if (visible.current().action == Action::Direct) {
        direct = !direct;
        renderDirect();
        audio.play(LauncherSound::Move);
        return;
    }
    if (screen == Screen::Appearance && visible.current().element->GetId() == volumeId) {
        setLauncherVolume(art.appearance.preferences().volume + direction);
        return;
    }
    if (visible.current().action != Action::Option) return;
    const int row = visible.current().index;
    if (!draft.step(page, row, direction)) return;
    audio.play(LauncherSound::Move);
    renderValue(row);
    hint();
}

// Mouse on a slider. Keyboard and pad reach the same rows through adjust().
void Launcher::slide(Rml::Element& slider, int value) {
    if (slider.GetId() == volumeSliderId) {
        if (screen != Screen::Appearance) return;
        if (const int index = visible.indexOf(get(volumeId)); index >= 0 && index != visible.index()) focus(index);
        setLauncherVolume(value);
        return;
    }
    const int row = slider.GetAttribute<int>("data-row", -1);
    if (page < 0 || page >= (int)pages.size() || row < 0 || row >= (int)pages[page].options.size()) return;
    const int index = visible.indexOf(get("row" + std::to_string(row)));
    if (index >= 0 && index != visible.index()) focus(index);
    const bool changed = draft.set(page, row, value);
    renderValue(row); // Also puts the slider back when the value is unavailable.
    if (!changed) return;
    audio.play(LauncherSound::Move);
    hint();
}

bool Launcher::onSlider() const {
    return visible.current().element->IsClassSet("slider");
}

// Applies at once, like the other Appearance rows. Updates the row in place so a drag keeps its slider.
void Launcher::setLauncherVolume(int volume) {
    volume = std::clamp(volume, 0, 100);
    const int previous = art.appearance.preferences().volume;
    if (volume == previous) return;
    const std::string error = art.appearance.setVolume(volume);
    configurePresentation();
    const int saved = art.appearance.preferences().volume;
    sliders.set(*get(volumeSliderId), 100, saved);
    if (auto* label = get(volumeId)->QuerySelector(".volume-value")) label->SetInnerRML(volumeLabel(saved));
    notice = error;
    get("manager-notice")->SetInnerRML(Rml::StringUtilities::EncodeRml(notice));
    if (saved != previous) audio.play(LauncherSound::Move);
}

void Launcher::activate(int direction) {
    const auto action = visible.current().action;
    if (onSlider()) return;
    if (action == Action::Option || action == Action::Direct) adjust(direction);
    else {
        audio.play(action == Action::Cancel ? LauncherSound::Back : LauncherSound::Confirm);
        step = direction;
        pending = action;
    }
}

// Home has nothing to go back to; Back there must not lead toward Quit.
void Launcher::back() {
    if (page < 0 && screen == Screen::None) return;
    audio.play(LauncherSound::Back);
    pending = Action::Cancel;
}

void Launcher::resetInput() {
    stickHeld = false;
    nextControllers = 0;
#ifdef __APPLE__
    mouseHeld = false;
#endif
}

} // namespace fe10::ui
