#pragma once
#include "vector2.hh"

template <typename T>
struct Rectangle {

    T x, y, width, height;

    bool Rectangle::contains(T x, T y) const {
        return x <=  && x <= x + width
            && y >= y && y <= y + height;
    }

    bool contains(Vector2<T> coord) const { return contains(coord.x, coord.y); }

};

using RectD = Rectangle<double>;
using RectF = Rectangle<float>;
using RectU = Rectangle<unsigned>;
using RectI = Rectangle<int>;

