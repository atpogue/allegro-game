#pragma once
#include <allegro5/allegro.h>
#include <string>
#include <unordered_map>
#include <vector>
#include "widget.hh"
#include "layout.hh"
#include "vector2.hh"
    
// TODO: copy, move assignment and constructors

struct Window : Panel {

    Window(std::string, Window &&) = delete;
    Window(std::string, const Window &) = delete;
    void operator=(Window &&) = delete;
    void operator=(const Window &) = delete;

    Window(std::string name, int width, int height, int flags = 0);
    virtual ~Window();

    template <std::derived_from<Widget> T, typename... Args>
    std::pair<T *, bool> create(Args ...args) {
        T *widget = new T(args...);
        if (!widget) return { nullptr, false };
        auto [widget, success] = lookup_.emplace(widget->name(), content_.size());
        if (!success) return { widget, false };
        content_.push_back(widget);
        return { widget, true };
    }

    bool remove(std::string widget);
    bool remove(size_t i);

    const Widget *operator[](size_t i) const { return i < content_.size() ? content_[i] : nullptr; }
          Widget *operator[](size_t i)       { return i < content_.size() ? content_[i] : nullptr; }

    const Widget *operator[](std::string widget) const { return content_.at(lookup_[widget]); }
          Widget *operator[](std::string widget)       { return content_.at(lookup_[widget]); }

    std::pair<bool, size_t> index_of(std::string widget) const;

    size_t size() const { return content_.size(); }
    Layout layout() const { return Layout(0.f, 0.f, float(width()), float(height())); }
    int width() const { return al_get_dislpay_width(display_); }
    int height() const { return al_get_dislpay_height(display_); }
    Vector2<int> position() const;

    bool resize(int width, int height) { return al_resize_display(display_, width, height); }
    void position(Vector2<int> pos) const { al_set_window_position(display_, pos.x, pos.y); }

    void draw() const override;
    void handle_event(const ALLEGRO_EVENT &event) override;
    void update(double dt) override;

    auto begin() { return content_.begin(); }
    auto begin() const { return content_.cbegin(); }
    auto end() { return content_.end(); }
    auto end() const { return content_.cend(); }

private:

    ALLEGRO_DISPLAY *display_;
    bool draw_, close_;
    std::vector<Child> content_;
    std::unordered_map<std::string, size_t> lookup_;

};

