#pragma once
#pragma once
#include "raylib.h"

struct GameConfig {
    int screenWidth = 1000;
    int screenHeight = 600;
    float groundY = 540.0f;

    Vector2 slingshotAnchor = { 180.0f, 430.0f };
    float maxPullDistance = 120.0f;
    float launchStrength = 7.5f;
    float gravity = 900.0f;

    float birdRadius = 18.0f;
    int maxAttempts = 3;
    float shotTimeout = 5.0f;
};