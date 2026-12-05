#include "Bird.h"

void Bird::Launch(Vector2 initialVelocity) {
    velocity = initialVelocity;
}

void Bird::Update(float dt, float gravity) {
    if (!IsActive()) return;

    velocity.y += gravity * dt;
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
}

void Bird::Draw() const {
    if (!IsActive()) return;

    DrawCircleV(position, radius, RED);
    DrawCircleLines((int)position.x, (int)position.y, radius, MAROON);
}

void Bird::Reset() {
    position = startPosition;
    velocity = { 0.0f, 0.0f };
    SetActive(true);
}