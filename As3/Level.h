#pragma once
#pragma once
#include <vector>
#include "GameObject.h"
#include "Bird.h"
#include "Block.h"
#include "Target.h"

class Level {
private:
    std::vector<GameObject*> objects;

public:
    Level() = default;
    ~Level();

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    void SetupDefaultLevel();
    void DrawAll() const;
    void ResetAll();

    bool CheckFirstCollision(const Bird& bird, int& outPointsEarned);
    int CountRemainingTargets() const;
};