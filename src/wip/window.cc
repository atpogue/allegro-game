#include "window.hh"

namespace {
    ALLEGRO_DISPLAY *create_display(const char *title, int width, int height, int flags) {
        int old_flags = al_get_new_display_flags();
        al_set_new_display_flags(flags);
        ALLEGRO_DISPLAY *display = al_create_display(width, height);
        al_set_new_display_flags(old_flags);
        al_set_window_title(display, title);
        return display;
    }
}

Window::Window(std::string name, int w, int h, int flags)
    : Widget(name)
    , display_(create_display(name.data(), w, h, flags))
    , x_(0), y_(0), width_(w), height_(h)
    , layout_(0.f, 0.f, float(w), float(h))
    , draw_(true), close_(false)
    , content_(), lookup_()
{ 
    assert(display_);
}

Window::~Window() {
    for (auto widget : content_) delete widget;
    al_destroy_display(display_);
}

void Window::draw() const {
    if (!draw_) return;
    for (auto widget : content_) widget->draw();
}

void Window::handle_event(const ALLEGRO_EVENT &event) {
    switch(event.type) {
    case ALLEGRO_EVENT_DISPLAY_EXPOSE:
        if (event.display.source != display_) return;
        break;
    case ALLEGRO_EVENT_DISPLAY_RESIZE:
        if (event.display.source != display_) return;
        layout_.x = event.display.x;
        layout_.y = event.display.y;
        layout_.width = event.display.width;
        layout_.height = event.display.height;
        break;
    case ALLEGRO_EVENT_DISPLAY_CLOSE:
        if (event.display.source != display_) return;
        close_ = true;
        break;
    case ALLEGRO_EVENT_DISPLAY_LOST:
    case ALLEGRO_EVENT_DISPLAY_FOUND:
        // idk what this is
        return;
    case ALLEGRO_EVENT_DISPLAY_SWITCH_OUT:
        if (event.display.source != display_) return;
        al_clear_keyboard_state(display_);
        break;
    case ALLEGRO_EVENT_DISPLAY_SWITCH_IN:
        if (event.display.source != display_) return;
        break;
    case ALLEGRO_EVENT_DISPLAY_ORIENTATION:
        if (event.display.source != display_) return;
        break;
    case ALLEGRO_EVENT_DISPLAY_HALT_DRAWING:
        if (event.display.source == display_) {;
            draw_ = false;
            al_acknowledge_drawing_halt(display_);
        } return;
    case ALLEGRO_EVENT_DISPLAY_RESUME_DRAWING:
        if (event.display.source == display_) {
            draw_ = true;
            al_acknowledge_drawing_resume(display_);
        } return;
    case ALLEGRO_EVENT_DISPLAY_CONNECTED:
    case ALLEGRO_EVENT_DISPLAY_DISCONNECTED:
        return;
    case ALLEGRO_EVENT_KEY_DOWN:
    case ALLEGRO_EVENT_KEY_UP:
    case ALLEGRO_EVENT_KEY_CHAR:
        if (!has_focus) return;
        break;
    case ALLEGRO_EVENT_MOUSE_AXES:
    case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
    case ALLEGRO_EVENT_MOUSE_BUTTON_UP:
    case ALLEGRO_EVENT_MOUSE_WARPED:
        if (!contains(event.mouse.x, event.mouse.y)) return;
        break;
    case ALLEGRO_EVENT_TOUCH_BEGIN:
    case ALLEGRO_EVENT_TOUCH_END:
    case ALLEGRO_EVENT_TOUCH_MOVE:
    case ALLEGRO_EVENT_TOUCH_CANCEL:
        if (!contains(event.touch.x, event.touch.y)) return;
        break;
    case ALLEGRO_EVENT_DROP:
        if (!contains(event.drop.x, event.drop.y)) return;
        break;
    }

    for (auto widget : content_) widget->handle_event(event);
}

bool Window::update(double dt) {
    if (close_) return false;
    for (auto widget : content_) widget->update(dt);
}


std::pair<bool, size_t> Window::index_of(std::string widget) {
    auto it = lookup_.find(widget);
    if (it == lookup_.end()) return { false, 0u };
    return { true, it->second };
}

bool Window::remove(std::string widget) {
    auto it = lookup_.find(widget);
    if (it == lookup_.end()) return false;
    if (it->second < content_.size()) {
        delete content_[it->second];
        content_.erase(content_.begin() + it->second);
    }
    lookup_.erase(it);
    return true;
}

bool Window::remove(size_t i) {
    if (i >= content_.size()) return false;
    delete content_[i];
    lookup_.erase(content_[i]->name());
    content_.erase(content_.begin() + i);
    return true;
}

Vector2<int> Window::position() {
    Vector2<int> pos;
    al_get_window_position(display_, &(pos.x), &(pos.y));
    return pos;
}

