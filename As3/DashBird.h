#pragma once
#pragma once
#include "Bird.h"

class DashBird : public Bird {
private:
    bool abilityUsed = false;
    bool pierceAvailable = false;

public:
    DashBird(Vector2 startPos, float r) : Bird(startPos, r) {}

    bool ActivateAbility() override;
    bool CanPierce() const override { return pierceAvailable; }
    void ConsumePierce() override { pierceAvailable = false; }

    void Draw() const override;
    void Reset() override;
};