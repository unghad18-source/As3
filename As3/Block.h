#pragma once
#pragma once
#include "GameObject.h"

class Block : public GameObject {
private:
    Rectangle bounds{};

public:
    Block(Rectangle rect) : bounds(rect) {}

    void Draw() const override;
    void Reset() override;
    void OnHit();

    Rectangle GetBounds() const { return bounds; }
};