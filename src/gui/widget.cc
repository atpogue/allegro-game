#include "widget.hh"

MoveRequest::MoveRequest(Widget *source, float x, float y)
    : widget{source}, x{x}, y{y}
{ }

MoveRequest::MoveRequest(const ALLEGRO_EVENT &event) 
    : widget{event.user.source}
    , x{event.user.data1}
    , y{event.user.data2}
    , status{event.user.data4}
{ }

ResizeRequest::ResizeRequest(Widget *widget, float w, float h)
    : widget{widget}, width{w}, height{h}
{ }

ResizeRequest::ResizeRequest(const ALLEGRO_EVENT &event)
    : widget{event.user.source}
    , width{event.user.data1}
    , height{event.user.data2}
    , status{event.user.data4}
{ }

Widget::Widget(float x, float y, float w, float h)
    : event_source{}, x_{x}, y_{y}, w_{w}, h_{h}
{
    al_init_user_event_source(&event_source_);
}

Widget::Widget(RectF area)
    : Widget(area.x, area.y, area.width, area.height)
{ }

Widget::~Widget() {
    al_destroy_user_event_source(event_source);
}

void Widget::request_resize(float w, float h) {
    w_ = w; h_ = h;
    ALLEGRO_EVENT event;
    event.user.type = RESIZE_EVENT;
    event.user.data1 = &x;
    event.user.data2 = &y;
    al_emit_user_event(&event_source, &event, NULL);
}

void Widget::request_move(float x, float y) {
    x_ = x; y_ = y;
    ALLEGRO_EVENT event;
    event.user.type = MOVE_EVENT;
    event.user.data1 = &x;
    event.user.data2 = &y;
    al_emit_user_event(&event_source, &event, NULL);
}

