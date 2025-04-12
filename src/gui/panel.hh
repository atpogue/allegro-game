#pragma once
#include "widget.hh"

/** Panel defines a type of widget that contains other widgets.
 * The storage of the widget is not specified, is implementation dependent.
 * Most events are propogated down.
 * Keyboard events are propaged up from focus.
 **/

/** Constaints
 * Some Panels like the Grid requires additional arguments for adding a widget (row, column).
 * Some Panels like Row and Column have multiple add widget functions (append, prepend, insert).
 *  This means the add widget function cannot be abstracted away.
 * Different Panels may require different storage solutions for performance reasons.
 *  This means storage method should not be specified in base class.
 **/

/** Alternative
 * Ownerships of widgets is external.
 * Containers are only responsible for layout, order, and propagation.
 **/

struct Panel : Widget {

    Panel(float x, float y, float width, float height);
    Panel(RectF area);
    virtual ~Panel();

    virtual const Widget *operator[](int index) const = 0;
    virtual       Widget *operator[](int index)       = 0;
    virtual size_t count() const = 0;

    /* would be neat but function with deduced return type cannot be virtual...
    virtual std::input_iterator auto begin() = 0;
    virtual std::input_iterator auto end() = 0;
    */

    void draw() const override;
    void handle_event(const ALLEGRO_EVENT &event) override;
    void update(double dt) override;
    bool focused() const override { return focus_ != nullptr; }

    inline const Widget *get_focus() const { return focus_; }
    inline       Widget *get_focus()       { return focus_; }

private:

    Widget *focus_;

};

