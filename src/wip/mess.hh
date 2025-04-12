#pragma once
#include <allegro5/allegro.h>
#include <string>
#include <unordered_map>
#include <vector>
#include "widget.hh"
#include "layout.hh"
#include "vector2.hh"

// if (button("Button", button_style))
//      printf("click!\n");

// positioning/layout elements don't need to be stored in widget tree
//      but if they were the tree could be rebuilt from the root on window resize
// widget add method cannot be abstract because different layouts take different parameters
//      widget add methods are implmeneted by derived class, protected create method
//          base add widget method is virtual protected, can be overriden

// propogates up: handle_event update
// propogates down: draw layout

Window &&create_main_menu(ALLEGRO_DISPLAY *display) {
    Window window(display, RowLayout());

    auto &root = create<Row>();
    root.create<Spacer>();
    auto &options = root.create<Column>();
    root.create<Spacer>();

    options.name("options");
    options.create<Button>(play)
        .name("play")
        .create<Text>(font, color, "Play");
    options.create<Button>(load)
        .name("load")
        .create<Label>(font, color, "Load");
    options.create<Button>(settings)
        .name("settings")
        .create<Label>(font, color, "Settings");
    options.create<Button>(quit)
        .name("quit")
        .create<Label>(font, color, "Quit");

    // grid.create ??
    grid.create<Button>({1,2},{3,4},onclick);
    grid.create<Button>({1,2},onclick);


    root.layout();
    return std::move(window);
}

// simple:
void MainMenu::layout(ALLEGRO_DISPLAY *display) {
    Rectangle area_menu;
    Button button_play, button_load, button_settings, button_exit;

    Row row_menu = Layout(display).column().partition(3).row();
    area_menu = row_menu;
    row_menu -= Rectangle{10.f, 10.f, 10.f, 10.f};
    row_menu.spacing(10.f);
    row_menu.append(label_title, button_play, button_load, button_settings, button_exit);

    Layout(button_play).fill(label_play);
    Layout(button_load).fill(label_load);
    Layout(button_settings).fill(label_settings);
    Layout(button_exit).fill(label_exit);
}


#include <cstdint>
const std::uint8_t
    ALIGN_CENTER    = 0b000000,
    ALIGN_TOP       = 0b000001,
    ALIGN_BOTTOM    = 0b000010,
    ALIGN_LEFT      = 0b000100,
    ALIGN_RIGHT     = 0b001000,
    ALIGN_XFILL     = 0b010000,
    ALIGN_YFILL     = 0b100000;

float make_row(float spacing, std::derived_from<Rectangle> auto &...items) {
    float shift = 0.0f;
    for (Rectangle *item : { &items... }) {
        item->x = x + shift;
        shift += item->width + spacing;
    }
    return shift - spacing;
}


// problems in ever direction
// abstraction and generic design causes fuckery
// don't know alignment user wants
// don't know widget user wants
// needs to be extendible
/*
 * window.()
 *  .row(FILL)
 *  .column()
 *      .parent()
 *  .column()
 *      .text("title")
 *          .parent()
 *      .button(play)
 *          .text("play")
 *          .parent()
 *      .button(load)
 *          .text("load")
 *          .parent()
 *      .button(settings)
 *          .text("settings")
 *          .parent()
 *      .button(exit)
 *          .text("exit")
 *          .parent()
 *      .parent()
 *  .column();
 *          
 *
 *
 *  .append()
 *  .append()
 *  .append()
 *
 *
 **/



// PANEL:
// encapsulate a group of widgets into a single object
// default order is the order that they were addded
// on [update/draw/handle_event], call [update/draw/handle_event] in order for each child
// apply a visual layout to the widgets according to their order

    
// TODO: copy, move assignment and constructors

// Concerns:
// widget should not change name after being mapped in parents lookup table
//      name of widget stored outside of widget
// passing new pointer to object is bad (responsibility of lifetime pass off)

struct Panel : Widget {

    void operator+=(Widget *widget) { add(widget); }

    // returns false if the widget already attached to the panel
    bool attach(Widget *widget) {
        bool success = widgets_.insert(widget).second
            && layout_.append(widget);

            layout_.append(widget);
            return true;
        }
        return false;
    }




        auto [it, success] = lookup_.emplace(name, content_.size());
        if (!success && it->second < content_.size()) content_[it->second] = &widget;
        else content_.push_back(&widget);
    }

    // position of widget managed internally?

    // creates a new sub-widget
    // if the name is found, the widget its associated with will be deleted and replaced with the created widget
    // if the name isn't found, it will be created and associated with the created widget
    template <std::derived_from<Widget> T, typename... Args>
    T &create(Args ...args) {
        T *widget = new T(args...);
        layout_.append(widget);




        auto [it, success] = lookup_.emplace(name, content_.size());
        if (!success && it->second < content_.size()) {
            delete content_[it->second];
            content_[it->second] = widget;
        } else content_.push_back(widget);
        return *widget;
    }

    bool remove(std::string widget);
    bool remove(size_t i);

    const Widget *operator[](size_t i) const { return i < content_.size() ? content_[i] : nullptr; }
          Widget *operator[](size_t i)       { return i < content_.size() ? content_[i] : nullptr; }

    const Widget *operator[](std::string widget) const { return content_.at(lookup_[widget]); }
          Widget *operator[](std::string widget)       { return content_.at(lookup_[widget]); }

    std::pair<bool, size_t> index_of(std::string widget) const;

    size_t size() const { return content_.size(); }

    void draw() const override;
    void handle_event(const ALLEGRO_EVENT &event) override;
    void update(double dt) override;

    auto begin() const { return content_.cbegin(); }
    auto begin()       { return content_.begin(); }
    auto end() const { return content_.cend(); }
    auto end()       { return content_.end(); }

    virtual void layout(size_t i) = 0;
    void layout(std::string name) { layout(index_of(name)); }
    void layout() { for (size_t i = 0u; i < content_.size(); layout(i++)); }

};

