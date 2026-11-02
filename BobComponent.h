#pragma once

#include "Component.h"
#include "BodyComponent.h"

class BobComponent : public Component {
public:
    BobComponent(GameObject& parent) : Component(parent) {
    }

    void update() override {
        auto body = parent().get<BodyComponent>();
        if (!body) return;

        if (body->y() >= bottomY) {
            goingDown = false;
            body->y() = bottomY;
        }

        if (body->y() <= topY) {
            goingDown = true;
            body->y() = topY;
        }

        if (goingDown) {
            body->y() += speed;
        }
        else {
            body->y() -= speed;
        }
    }

    void draw() override {}

    double speed = 2;
    bool goingDown = true;

    double topY = 100;
    double bottomY = 400;
};