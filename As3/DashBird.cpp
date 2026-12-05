#include "DashBird.h"

bool DashBird::ActivateAbility() {
    if (abilityUsed || !IsActive()) return false;

    abilityUsed = true;
    pierceAvailable = true;

    Vector2 v = GetVelocity();
    SetVelocity({ v.x * 1.6f, v.y * 0.4f });
    return true;
}

void DashBird::Draw() const {
    Bird::Draw();
    if (!IsActive()) return;

    // Visual indicator when dash/pierce ability is active
    if (pierceAvailable) {
        DrawCircleLines((int)GetPosition().x, (int)GetPosition().y, GetRadius() + 5.0f, GOLD);
    }
}

void DashBird::Reset() {
    Bird::Reset();
    abilityUsed = false;
    pierceAvailable = false;
}