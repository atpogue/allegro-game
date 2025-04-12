#pragma once
#include <functional>
#include "widget.hh"

// TODO: Button has layout attached, can contain other widgets
struct Button : Widget {

    enum State { NORMAL, HOVERED, CLICKED, DISABLED, STATE_COUNT };

    struct Style {
        struct Property {
            std::type_info type;
            union Value {
                ALLEGRO_COLOR color;
                ALLEGRO_BITMAP image;
            } value;
        } outline, fill;
    } style;

    std::function<void(unsigned button)> on_click;

    Button(float x, float y, float w, float h);
    Button(RectF area);

    void draw() const override;
    void handle_event(const ALLEGRO_EVENT &event) override;
    void update(double dt) override;

    State state() const;

    Style style[2][STATE_COUNT];

protected:

    State state_; // the graphic state of the button
    unsigned clicked_; // the last mouse button pressed (0 means none)

};

