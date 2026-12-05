#include "Game.h"

Game::Game()
    : bird(config.slingshotAnchor, config.birdRadius),
    slingshot(config.slingshotAnchor) {
    level.SetupDefaultLevel();
    ResetGame();
}

void Game::ResetGame() {
    level.ResetAll();
    bird.Reset();
    slingshot.Reset();
    score = 0;
    attemptsLeft = config.maxAttempts;
    shotTimer = 0.0f;
    state = GameState::TITLE;
}

void Game::Update(float dt) {
    if (IsKeyPressed(KEY_R)) {
        ResetGame();
        return;
    }

    if (state == GameState::TITLE) {
        if (IsKeyPressed(KEY_ENTER)) {
            state = GameState::AIMING;
        }
    }
    else if (state == GameState::AIMING) {
        if (IsKeyPressed(KEY_P)) {
            stateBeforePause = GameState::AIMING;
            state = GameState::PAUSED;
            return;
        }

        Vector2 launchVel{};
        if (slingshot.HandleInput(bird, config, launchVel)) {
            bird.Launch(launchVel);
            attemptsLeft--;
            shotTimer = 0.0f;
            state = GameState::FLYING;
        }
    }
    else if (state == GameState::FLYING) {
        if (IsKeyPressed(KEY_P)) {
            stateBeforePause = GameState::FLYING;
            state = GameState::PAUSED;
            return;
        }

        // Stage 2: Activate dash and block-pierce ability mid-flight
        if (IsKeyPressed(KEY_SPACE)) {
            bird.ActivateAbility();
        }

        shotTimer += dt;
        bool hitOccurred = false;

        const int subSteps = 3;
        float subDt = dt / subSteps;

        for (int i = 0; i < subSteps; i++) {
            bird.Update(subDt, config.gravity);
            int points = 0;
            if (level.CheckFirstCollision(bird, points)) {
                score += points;

                // Pierce through 1 block if dash ability is active
                if (points == 10 && bird.CanPierce()) {
                    bird.ConsumePierce();
                }
                else {
                    hitOccurred = true;
                    break;
                }
            }
        }

        if (level.CountRemainingTargets() == 0) {
            state = GameState::WIN;
            return;
        }

        Vector2 pos = bird.GetPosition();
        bool outOfBounds = (pos.x < -bird.GetRadius() ||
            pos.x > config.screenWidth + bird.GetRadius() ||
            pos.y + bird.GetRadius() >= config.groundY);

        if (hitOccurred || outOfBounds || shotTimer >= config.shotTimeout) {
            if (attemptsLeft > 0) {
                bird.Reset();
                slingshot.Reset();
                state = GameState::AIMING;
            }
            else {
                state = GameState::LOSE;
            }
        }
    }
    else if (state == GameState::PAUSED) {
        if (IsKeyPressed(KEY_P)) {
            state = stateBeforePause;
        }
    }
}

void Game::Draw() const {
    BeginDrawing();
    ClearBackground(SKYBLUE);

    DrawRectangle(0, (int)config.groundY, config.screenWidth, config.screenHeight - (int)config.groundY, DARKGREEN);

    level.DrawAll();
    slingshot.Draw(bird);
    bird.Draw();

    DrawText(TextFormat("Score: %d", score), 20, 20, 22, BLACK);
    DrawText(TextFormat("Attempts: %d", attemptsLeft), 20, 50, 22, BLACK);
    DrawText(TextFormat("Targets Left: %d", level.CountRemainingTargets()), 20, 80, 22, BLACK);
    DrawText("Drag = Launch | SPACE = Dash/Pierce | P = Pause | R = Restart | Esc = Quit", 20, config.screenHeight - 30, 18, WHITE);

    if (state == GameState::TITLE) {
        DrawRectangle(0, 0, config.screenWidth, config.screenHeight, Fade(BLACK, 0.45f));
        DrawText("CRAZY BIRD CHALLENGE", 280, 220, 36, GOLD);
        DrawText("Press ENTER to Start", 360, 280, 26, WHITE);
    }
    else if (state == GameState::PAUSED) {
        DrawRectangle(0, 0, config.screenWidth, config.screenHeight, Fade(BLACK, 0.45f));
        DrawText("PAUSED (Press P to Resume)", 310, 260, 28, WHITE);
    }
    else if (state == GameState::WIN) {
        DrawRectangle(0, 0, config.screenWidth, config.screenHeight, Fade(BLACK, 0.45f));
        DrawText("YOU WIN!", 410, 230, 42, LIME);
        DrawText(TextFormat("Final Score: %d | Press R to Restart", score), 300, 290, 24, WHITE);
    }
    else if (state == GameState::LOSE) {
        DrawRectangle(0, 0, config.screenWidth, config.screenHeight, Fade(BLACK, 0.45f));
        DrawText("YOU LOSE!", 400, 230, 42, RED);
        DrawText("Press R to Restart", 385, 290, 24, WHITE);
    }

    EndDrawing();
}