#pragma once
#pragma once
#include "Bird.h"
#include "GameConfig.h"

class Slingshot {
private:
    Vector2 anchor{};
    bool dragging = false;

public:
    Slingshot(Vector2 anchorPos) : anchor(anchorPos) {}

    bool HandleInput(Bird& bird, const GameConfig& config, Vector2& outVelocity);
    void Draw(const Bird& bird) const;
    void Reset() { dragging = false; }
};