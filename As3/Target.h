#pragma once
#pragma once
#include "GameObject.h"

class Target : public GameObject {
private:
    Vector2 center{};
    float radius = 20.0f;

public:
    Target(Vector2 pos, float r) : center(pos), radius(r) {}

    void Draw() const override;
    void Reset() override;
    void OnHit();

    Vector2 GetCenter() const { return center; }
    float GetRadius() const { return radius; }
};