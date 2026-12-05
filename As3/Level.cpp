#include "Level.h"

Level::~Level() {
    for (GameObject* obj : objects) {
        delete obj;
    }
    objects.clear();
}

void Level::SetupDefaultLevel() {
    // 6 breakable blocks
    objects.push_back(new Block({ 620.0f, 440.0f, 25.0f, 100.0f }));
    objects.push_back(new Block({ 710.0f, 440.0f, 25.0f, 100.0f }));
    objects.push_back(new Block({ 615.0f, 415.0f, 125.0f, 25.0f }));

    objects.push_back(new Block({ 770.0f, 440.0f, 25.0f, 100.0f }));
    objects.push_back(new Block({ 860.0f, 440.0f, 25.0f, 100.0f }));
    objects.push_back(new Block({ 765.0f, 415.0f, 125.0f, 25.0f }));

    // 3 targets
    objects.push_back(new Target({ 677.5f, 520.0f }, 20.0f));
    objects.push_back(new Target({ 827.5f, 520.0f }, 20.0f));
    objects.push_back(new Target({ 677.5f, 395.0f }, 20.0f));
}

void Level::DrawAll() const {
    for (const GameObject* obj : objects) {
        obj->Draw();
    }
}

void Level::ResetAll() {
    for (GameObject* obj : objects) {
        obj->Reset();
    }
}

bool Level::CheckFirstCollision(const Bird& bird, int& outPointsEarned) {
    outPointsEarned = 0;

    for (GameObject* obj : objects) {
        if (!obj->IsActive()) continue;

        if (Block* block = dynamic_cast<Block*>(obj)) {
            if (CheckCollisionCircleRec(bird.GetPosition(), bird.GetRadius(), block->GetBounds())) {
                block->OnHit();
                outPointsEarned = 10;
                return true;
            }
        }
        else if (Target* target = dynamic_cast<Target*>(obj)) {
            if (CheckCollisionCircles(bird.GetPosition(), bird.GetRadius(), target->GetCenter(), target->GetRadius())) {
                target->OnHit();
                outPointsEarned = 100;
                return true;
            }
        }
    }

    return false;
}

int Level::CountRemainingTargets() const {
    int count = 0;
    for (const GameObject* obj : objects) {
        if (obj->IsActive() && dynamic_cast<const Target*>(obj) != nullptr) {
            count++;
        }
    }
    return count;
}