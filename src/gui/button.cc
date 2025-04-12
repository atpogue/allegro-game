#include "button.hh"

Button::Button(float x, float y, float w, float h)
    : Widget(x, y, w, h)
    , state_{NORMAL}
    , clicked_{0u}
{}

Button::Button(RectF area)
    : Widget(area)
    , state_{NORMAL}
    , clicked_{0u}
{}

void Button::draw() const {
    switch (style[state_].outline.type) {
    case typeid(ALLEGRO_BITMAP):
        break;
    case typeid(ALLEGRO_COLOR):
        break;
    }

    switch (style[state_].fill.type) {
    case typeid(ALLEGRO_BITMAP):
        al_draw_rectangle_outline(x(), y(), width(), height(), style[state_].fill.value.color);
        break;
    case typeid(ALLEGRO_COLOR):
        al_draw_rectangle(x(), y(), width(), height(), style[state_].fill.value.color);
        break;
    }

    if (style.fill.enabled[state_]) draw_fill(style.fill.color[state_]);
    if (style.outline.enabled[state_]) draw_fill(style.outline.color[state_]);
    /*
    if (clicked_ == 1) draw_fill(al_color_name("white"));
    if (hovered) draw_fill(al_color_name("cadetblue"));
    draw_outline(al_color_name("cadetblue"), 2.f);
    */
}

void Button::update(double dt) {
    if (state_ == CLICKED && unclick_delay_) unclick_delay_ -= dt;
    else state_ = HOVERED;
}

void Button::handle_event(const ALLEGRO_EVENT &event) {
    switch (event.type) {
    case ALLEGRO_EVENT_MOUSE_AXES:
        if (contains(event.mouse.x, event.mouse.y)) {
            state_ = HOVERED;
        } else {
            state_ = NORMAL;
        } break;
    case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
        if (contains(event.mouse.x, event.mouse.y)) {
            state_ = CLICKED;
            clicked_ = event.mouse.button;
        } break;
    case ALLEGRO_EVENT_MOUSE_BUTTON_UP:
        if (clicked_ == event.mouse.button && contains(event.mouse.x, event.mouse.y)) {
            if (on_click) on_click(clicked_);
            state_ = HOVERED;
            clicked_ = 0u;
        } break;
    }
}

