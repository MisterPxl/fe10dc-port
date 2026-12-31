#pragma once

#include "ui_markup.hpp"

#include <RmlUi/Core.h>

#include <utility>
#include <vector>

namespace fe10::ui {

inline int wrapIndex(int index, int count) {
    return ((index % count) + count) % count;
}

inline void selectRow(Rml::Element* previous, Rml::Element* next, bool focus, bool reveal) {
    if (previous) previous->SetClass("selected", false);
    if (!next) return;
    next->SetClass("selected", true);
    if (focus) next->Focus();
    if (reveal)
        next->ScrollIntoView({Rml::ScrollAlignment::Nearest, Rml::ScrollAlignment::Nearest,
                              Rml::ScrollBehavior::Instant, Rml::ScrollParentage::Closest});
}

template<typename Item>
class FocusList {
public:
    bool empty() const { return items_.empty(); }
    int size() const { return static_cast<int>(items_.size()); }
    int index() const { return selected_; }
    const Item& current() const { return items_[selected_]; }
    const Item& at(int index) const { return items_[wrapIndex(index, size())]; }
    std::string focusedId() const { return selected_ < 0 ? std::string{} : current().element->GetId(); }

    // Clear before replacing the list's RML. Its entries borrow elements from the document.
    void clear() {
        if (selected_ >= 0) selectRow(current().element, nullptr, false, false);
        items_.clear();
        selected_ = -1;
    }

    void add(Item item) { items_.push_back(item); }
    int indexOf(const Rml::Element* element) const {
        for (int i = 0; i < size(); ++i)
            if (items_[i].element == element) return i;
        return -1;
    }

    int initialIndex(std::string_view keep) const {
        for (int i = 0; i < size(); ++i)
            if (items_[i].element->HasAttribute("data-confirm-cancel")) return i;
        if (!keep.empty())
            for (int i = 0; i < size(); ++i)
                if (items_[i].element->GetId() == keep) return i;
        return 0;
    }

    bool select(int index, bool reveal) {
        if (empty()) return false;
        auto* prior = selected_ >= 0 ? current().element : nullptr;
        const int next = wrapIndex(index, size());
        const bool changed = prior && next != selected_;
        selected_ = next;
        selectRow(prior, current().element, true, reveal);
        return changed;
    }

private:
    std::vector<Item> items_;
    int selected_ = -1;
};

template<typename Matches>
Rml::Element* closestElement(Rml::Element* start, const Rml::Element* boundary, Matches matches) {
    for (auto* element = start; element && element != boundary; element = element->GetParentNode())
        if (matches(*element)) return element;
    return nullptr;
}

inline int adjustmentDirection(Rml::Element& row, int fallback = 0) {
    // RmlUi can dispatch Click to the focusable row rather than the arrow under the pointer.
    auto* arrow = closestElement(row.GetContext()->GetHoverElement(), &row,
        [](const Rml::Element& element) { return element.HasAttribute("data-direction"); });
    for (auto* parent = arrow; parent; parent = parent->GetParentNode())
        if (parent == &row) return arrow->GetAttribute<int>("data-direction", fallback);
    return fallback;
}

// RmlUi sends Change when a slider's `max` or `value` is written. Listeners skip Change while syncing().
class SliderSync {
public:
    bool syncing() const { return syncing_; }

    void set(Rml::Element& slider, int max, int value) {
        syncing_ = true;
        slider.SetAttribute("max", max);
        slider.SetAttribute("value", value);
        syncing_ = false;
    }

private:
    bool syncing_ = false;
};

// Errors are marked by shape as well as colour. Drawn by the theme, so it needs no font glyph.
inline constexpr char errorMark[] = "<span class='error-mark'>!</span>";

inline void setHelp(Rml::Element& element, const std::string& text, bool error = false) {
    element.SetClass("error", error);
    // The launcher has one line for it: longer text is smaller, then takes two lines.
    element.SetClass("long", text.size() > 56);
    element.SetClass("lines", text.size() > 70);
    element.SetInnerRML((error ? errorMark : "") + Rml::StringUtilities::EncodeRml(text));
    element.SetScrollTop(0);
}

class TabStrip {
public:
    explicit TabStrip(Rml::Element& container) : container_(container) {}

    void add(std::string id, int page, std::string_view label) {
        tabs_.push_back({std::move(id), page, std::string(label)});
        markup_ += buttonMarkup(tabs_.back().id, "tab", escapeMarkup(label) + "<div class='tab-line'></div>");
    }

    void mount(Rml::EventListener& listener) {
        container_.SetInnerRML(markup_);
        for (const auto& tab : tabs_) {
            button(tab)->SetAttribute("data-page", tab.page);
            button(tab)->AddEventListener(Rml::EventId::Click, &listener);
        }
        markup_.clear();
    }

    void unmount(Rml::EventListener& listener) const {
        for (const auto& tab : tabs_) button(tab)->RemoveEventListener(Rml::EventId::Click, &listener);
    }

    void activate(int page) {
        for (int i = 0; i < static_cast<int>(tabs_.size()); ++i) {
            const bool active = tabs_[i].page == page;
            button(tabs_[i])->SetClass("active", active);
            if (active) active_ = i;
        }
    }

    int adjacentPage(int direction) const {
        return tabs_[wrapIndex(active_ + direction, static_cast<int>(tabs_.size()))].page;
    }

    int pageFor(const Rml::Element& element) const {
        for (const auto& tab : tabs_)
            if (element.GetId() == tab.id) return tab.page;
        return -1;
    }

private:
    struct Tab {
        std::string id;
        int page;
        std::string label;
    };

    Rml::Element* button(const Tab& tab) const { return container_.GetElementById(tab.id); }

    Rml::Element& container_;
    std::vector<Tab> tabs_;
    std::string markup_;
    int active_ = 0;
};

} // namespace fe10::ui
