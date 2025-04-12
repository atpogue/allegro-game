#pragma once
#include <string>
#include <vector>

struct List : Widget {

    std::string name, tooltip;
    std::vector<std::string> items;

    List(float x, float y, float w, float h);
    List(Vector2<float> pos, Vector2<float> size);

    virtual void draw() const override;
    void handle_event(const ALLEGRO_EVENT *event) override;

};
