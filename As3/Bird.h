#pragma once
#pragma once
#include "GameObject.h"

class Bird : public GameObject {
private:
    Vector2 position{};
    Vector2 velocity{};
    Vector2 startPosition{};
    float radius = 18.0f;

protected:
    void SetVelocity(Vector2 vel) { velocity = vel; }

public:
    Bird(Vector2 startPos, float r)
        : position(startPos), startPosition(startPos), radius(r) {
    }

    void Launch(Vector2 initialVelocity);
    void Update(float dt, float gravity);
    void Draw() const override;
    void Reset() override;

    // Stage 2 virtual ability hooks
    virtual bool ActivateAbility() { return false; }
    virtual bool CanPierce() const { return false; }
    virtual void ConsumePierce() {}

    void SetPosition(Vector2 pos) { position = pos; }
    Vector2 GetPosition() const { return position; }
    Vector2 GetVelocity() const { return velocity; }
    float GetRadius() const { return radius; }
};