#include "Slingshot.h"
#include <cmath>

bool Slingshot::HandleInput(Bird& bird, const GameConfig& config, Vector2& outVelocity) {
    Vector2 mouse = GetMousePosition();

    if (!dragging) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            float dx = mouse.x - bird.GetPosition().x;
            float dy = mouse.y - bird.GetPosition().y;
            float dist = std::sqrt(dx * dx + dy * dy);

            if (dist <= bird.GetRadius() + 20.0f) {
                dragging = true;
            }
        }
    }
    else {
        float dx = mouse.x - anchor.x;
        float dy = mouse.y - anchor.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > config.maxPullDistance && dist > 0.0f) {
            dx = (dx / dist) * config.maxPullDistance;
            dy = (dy / dist) * config.maxPullDistance;
        }

        bird.SetPosition({ anchor.x + dx, anchor.y + dy });

        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            dragging = false;

            Vector2 pull = { anchor.x - bird.GetPosition().x, anchor.y - bird.GetPosition().y };
            float pullLen = std::sqrt(pull.x * pull.x + pull.y * pull.y);

            if (pullLen < 5.0f) {
                bird.SetPosition(anchor);
                return false;
            }

            outVelocity = { pull.x * config.launchStrength, pull.y * config.launchStrength };
            return true;
        }
    }

    return false;
}

void Slingshot::Draw(const Bird& bird) const {
    DrawLineEx({ anchor.x, anchor.y }, { anchor.x, 540.0f }, 8.0f, BROWN);

    if (dragging) {
        DrawLineEx(anchor, bird.GetPosition(), 4.0f, DARKBROWN);
    }
}