#pragma once

/* default behavior is to fill the container
 */

void Row::align(Widget *widget) {
    if (flags & ALIGN_YFILL) {
        widget->y = y;
        widget->height = height;
    } 



    else if (flags & ALIGN_TOP) widget->y = y;
    else if (flags & ALIGN_BOTTOM) widget->y = y + height - widget->height;
    else widget->y = y + (height - widget->height) / 2.f;

    float w = widget->width();
    if (flags & ALIGN_XFILL) w = (width() - padding_.x1 - padding_.x2) / size();
    widget->width(w);

}
void Row::remove(Widget *widget) {
    widget->x = x + padding_.x1
    shift_ -= widget->width + spacing_;
    content_.erase(widget);
}














// PAIN

struct Row : Panel {
    
    Row(int x, int y, int width, int height);
    Row(Rectangle area);

    void prepend(Widget *widget) {
        if (ALIGN_TOP) widget->x = x + padding_.x1
        widget->x = x
            + float(flags & ALIGN_RIGHT != 0) * width
            + float(flags & ALIGN_LEFT != 0) * width
        shift_ += widget->width + spacing_;
    }

    void append(Widget *widget) {
        widget->x = x + shift_;
        shift_ += widget->width + spacing_;
    }

    // returns a rectangle that represents a geographic partition if the row was divided into [count] equally sized areas
    Rectangle partition(unsigned count) const {
        for (Rectangle *item : { &items... }) {
            item->x = x + shift;
            shift += item->width + spacing;
        }
    }

    void append(Widget *widget) {
        auto widget = create<T>(Args ...args);


        // problem: constructor must have (x, y, width, height)
        // problem: user can resize widget
    }

    void layout() override {
        for (widget

    }

protected:

    void layout(Widget *) override {
        widget->x = x + shift_;
        shift_ += widget->width + spacing_;
    }

private:

    float shift_;

};

