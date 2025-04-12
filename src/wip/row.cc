#include "panel.hh"

Panel::Panel(float x, float y, float w, float h)
    : Widget(), Rectangle(x, y, w, h)
    , contents_()
{}

Panel::Panel(Vector2<float> pos, Vector2<float> size)
    : Rectangle(pos, size)
    , contents_()
{}

Panel::~Panel() {
    for (auto widget : contents_) delete widget;
}

void Panel::draw() const {
    for (auto widget : contents_) widget->draw();
}

void Panel::handle_event(const ALLEGRO_EVENT &event) {
    switch(event.type) {
    case ALLEGRO_EVENT_JOYSTICK_AXIS:
    case ALLEGRO_EVENT_JOYSTICK_BUTTON_DOWN:
    case ALLEGRO_EVENT_JOYSTICK_BUTTON_UP:
    case ALLEGRO_EVENT_JOYSTICK_CONFIGURATION:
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

    for (auto widget : contents_) widget->handle_event(event);
}

void Panel::update(double dt) {
    for (auto widget : contents_) widget->update(dt);
}

