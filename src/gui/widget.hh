#pragma once
#include <allegro5/allegro.h>
#include "rectangle.hh"
#include "vector2.hh"

struct MoveEvent {
    
    MoveEvent(Widget *widget, float x, float y);

    ALLEGRO_EVENT_SOURCE source;
    Widget *widget;
    float x, y;

};

struct ResizeEvent {
    
    ResizeEvent(Widget *widget, float width, float height);

    Widget *widget;
    float width, height;

};

/* A graphical user-interface element. */
struct Widget {

    ALLEGRO_EVENT_SOURCE event_source;

    Widget(float x, float y, float width, float height);
    Widget(RectF area);

    virtual void draw() const = 0;
    virtual void handle_event(const ALLEGRO_EVENT &event) = 0;
    virtual void update(double dt) {}

    /* A focused widget should handle events from input devices like the keyboard.
     * Default implementation is never focused. */
    virtual bool focused() const { return false; }

    /* Returns false if widget was unable to move.
     * Default implementation always succeeds and propogates up a move event to its parent. */
    virtual bool move(float x, float y);
    inline bool move(Vec2F coord) { return pos(coord.x, coord.y); }

    /* Returns false if widget was unable to resize.
     * Default implementation always succeeds and propogates up a resize event to its parent. */
    virtual bool resize(float width, float height);
    inline bool resize(Vec2F dim) { return resize(dim.x, dim.y); }

    /* the pixel coordinates of the upper-left corner of the widget on the display */
    inline Vec2F position() const { return { x_, y_ }; }
    /* the pixel width and pixel height of the widget */
    inline Vec2F size() const { return { w_, h_ }; } 
    inline float x() const { return x_; }
    inline float y() const { return y_; }
    inline float width() const { return w_; }
    inline float height() const { return h_; }
    inline RectF area() const { return {width_, height_, x_, y_}; }

private:

    float width_, height_, x_, y_;

};

