#pragma once
#include <allegro5/allegro.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "widget.hh"
#include "layout.hh"
#include "vector2.hh"


// Intended Behavior:
// is widget
// contains widgets
// forwards mouse events to contained widgets

struct GridLayout : Layout {

    GridLayout(Rectf area, int columns, int rows);

private:


};

struct RowLayout {

    RowLayout(Rectf area, AlignX xalign, AlignY yalign);
    void append(std::derived_from<Widget> &widget);
    void prepend(std::derived_from<Widget> &widget);

private:

    std::list<Widget *> widgets;

};

struct ColumnLayout {

    ColumnLayout(AlignX, AlignY);
    void append(std::derived_from<Widget> &widget);
    void prepend(std::derived_from<Widget> &widget);

private:



};

struct Row : Panel {

    Row(float x, float y, float width, float height);
    Row(Rectangle area);

    void operator+=(Widget *widget) { append(widget); }

    void append(std::derived_from<Widget> &&widget) {
        widgets_.emplace_back(widget);
        layout(widget);
    }

    void prepend(std::derived_from<Widget> &&widget) {
        for (Widget *subwidget : widgets_) subwidget->x += widget->width + spacing;
        widgets_.emplace_front(widget);
    }

private:

    std::list<Widget *> widgets_;

    void layout() {
        shift_ = 0.f;
        for (auto it = begin(); it != end(); it++) layout(*it);
    }

    void layout(Widget *widget) {
        widget->x = x + shift_;
        switch(xalign_) {
        case ALIGN_RIGHT:   widget->x += width - widget->width - shift_; break;
        case ALIGN_XCENTER: widget->x += (width - widget->width - shift_) / 2.f; break;
        case ALIGN_XFILL:   widget->width = width; break;
        }
        shift_ += widget->width + spacing_;

        widget->y = y;
        switch(yalign_) {
        case ALIGN_BOTTOM:  widget->y += height - widget->height; break;
        case ALIGN_YCENTER: widget->y += (height - widget->height) / 2.f; break;
        case ALIGN_YFILL:   widget->height = height; break;
        }
    }

};


// if (button("Button", button_style))
//      printf("click!\n");



// PANEL:
// encapsulate a group of widgets into a single object
// default order is the order that they were addded
// on [update/draw/handle_event], call [update/draw/handle_event] in order for each child
// apply a visual layout to the widgets according to their order

    
// TODO: copy, move assignment and constructors

// Concerns:
// widget should not change tag after being mapped in parents lookup table
//      tag of widget stored outside of widget
// passing new pointer to object is bad (responsibility of lifetime pass off)

// end goal: window["title"] returns Label widget for title
//      window hashes std::string tag to a size_t id and asks children if they contain that id
//      only one instance of that id should exist in the widget tree


// Widget::Widget(float x, float y, float width, float height)

// Layout is Widget
// Rectangle &Layout::operator()()

// Key press events propagate up the widget tree, starting at the focus widget

// Window is not Widget
// Widget *Window::operator[](std::string label)
// Widget *Window::get_focus()
// Widget *Window::set_focus(std::string label)
// void Window::popagate_event_up(ALLEGRO_EVENT &event)
// void Window::popagate_event_down(ALLEGRO_EVENT &event)

// or

// Widget *Window::get_focus()
// Widget *Window::set_focus(Widget *widget)
// void Window::popagate_event_up(ALLEGRO_EVENT &event)
// void Window::popagate_event_down(ALLEGRO_EVENT &event)

bool Widget::contains(size_t id) const { return false; }

struct Row : Widget {

    Row(int x, int y, int width, int height);
    virtual ~Row();

    bool contains(size_t id) const { return content_.contains(id); }

    const Widget *operator[](size_t id) const { return content_[id]; }
          Widget *operator[](size_t id)       { return content_[id]; }

    auto begin() const { return content_.cbegin(); }
    auto begin()       { return content_.begin(); }
    auto end() const { return content_.cend(); }
    auto end()       { return content_.end(); }

    size_t size() const { return content_.size(); }

    void draw() const override;
    void handle_event(const ALLEGRO_EVENT &event) override;
    void update(double dt) override;

private:

    std::unordered_map<size_t, Widget *> content_;

};



    ////////////////////////////////////////////////////////////////////////////////////

public:

    // creates a new sub-widget
    template <std::derived_from<Widget> T, typetag... Args>
    T &append(std::string tag, Args ...args) {
        T *widget = new T(args...);
        auto [it, success] = lookup_.emplace(tag, content_.size());
        if (!success && it->second < content_.size()) {
            delete content_[it->second];
            content_[it->second] = widget;
        } else content_.push_back(widget);
        return *widget;
    }

    bool remove(std::string widget);
    bool remove(size_t i);

    const Widget *operator[](std::string widget) const { return content_.at(lookup_[widget]); }
          Widget *operator[](std::string widget)       { return content_.at(lookup_[widget]); }

    std::pair<bool, size_t> index_of(std::string widget) const;

    virtual void layout(size_t i) = 0;
    void layout(std::string tag) { layout(index_of(tag)); }
    void layout() { for (size_t i = 0u; i < content_.size(); layout(i++)); }

protected:

    // the widget passed is not owned/managed by the Row object
    // if the tag is found, the widget its associated with will be deleted and replaced with the created widget
    // if the tag isn't found, it will be created and associated with the created widget
    void add(std::string tag, Widget *widget) {
        auto [it, success] = lookup_.emplace(tag, content_.size());
        if (!success) { // if tag already exists
            if (it->second < content_.size()) // if valid index
                content_[it->second] = widget;
            else {
                it->second = content_.size();
                content_.emplace_back(tag, widget);
            }
        } else content_.emplace_back(tag, widget);
    }

private:

    std::vector<std::pair<std::string, Widget *>> content_;
    std::unordered_map<std::string, size_t> lookup_;

};

