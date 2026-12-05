#include "Target.h"

void Target::Draw() const {
    if (!IsActive()) return;
    DrawCircleV(center, radius, LIME);
    DrawCircleLines((int)center.x, (int)center.y, radius, DARKGREEN);
    // Eyes
    DrawCircle((int)(center.x - 6), (int)(center.y - 4), 3, BLACK);
    DrawCircle((int)(center.x + 6), (int)(center.y - 4), 3, BLACK);
}

void Target::Reset() {
    SetActive(true);
}

void Target::OnHit() {
    SetActive(false);
}