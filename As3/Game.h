#pragma once
#pragma once
#include "GameConfig.h"
#include "DashBird.h"
#include "Slingshot.h"
#include "Level.h"

enum class GameState {
    TITLE,
    AIMING,
    FLYING,
    PAUSED,
    WIN,
    LOSE
};

class Game {
private:
    GameConfig config;
    GameState state = GameState::TITLE;
    GameState stateBeforePause = GameState::AIMING;

    DashBird bird;
    Slingshot slingshot;
    Level level;

    int score = 0;
    int attemptsLeft = 3;
    float shotTimer = 0.0f;

public:
    Game();
    void Update(float dt);
    void Draw() const;
    void ResetGame();
};