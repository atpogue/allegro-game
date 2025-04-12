#include "panel.hh"

Panel::Panel(float x, float y, float w, float h)
    : Widget(x, y, w, h)
    , focus_(nullptr)
{}

Panel::Panel(Rectangle area)
    : Widget(area)
    , focus_(nullptr)
{}

Panel::~Panel() {
    for (size_t i = 0u; i < count(); i++) delete (*this)[i];
}

void Panel::draw() const {
    for (size_t i = 0u; i < count(); i++) (*this)[i]->draw();
}

void Panel::update(double dt) {
    for (size_t i = 0u; i < count(); i++) (*this)[i]->update(dt);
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
        if (!focused()) return;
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

    for (size_t i = 0u; i < count(); i++) (*this)[i]->handle_event(event);
}

