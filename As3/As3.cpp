#include "raylib.h"
#include "GameConfig.h"
#include "Game.h"

int main() {
    GameConfig config;
    InitWindow(config.screenWidth, config.screenHeight, "Crazy Bird Challenge");
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        game.Update(dt);
        game.Draw();
    }

    CloseWindow();
    return 0;
}