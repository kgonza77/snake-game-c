
#include "raylib.h"
#include "snake.h"
#include "game.h"

/** handles keyboard polling, frame timing, and drawing */

int main(void)
{
    // Window dimensions
    int screenWidth = 800;
    int screenHeight = 600;

    // Create the snake
    GameState game;
    InitializeGame(&game);

    // Control how often the snake moves (in seconds)
    float moveTimer = 0.0f;
    float moveInterval = 0.2f; // Move every 0.2 seconds

    // Create the game window
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose()){

        // Capture keyboard input and process one direction request
        ProcessGameInput(
            &game,
            IsKeyDown(KEY_UP),
            IsKeyDown(KEY_DOWN),
            IsKeyDown(KEY_LEFT),
            IsKeyDown(KEY_RIGHT)
        );

        // Add the time since the last frame to the move timer
        moveTimer += GetFrameTime();

        // Move the snake only if the move timer exceeds the move interval
        if (moveTimer >= moveInterval)
        {
            UpdateGame(&game);

            moveTimer = 0.0f;
        }

        BeginDrawing();

        // Draw the background
        ClearBackground(DARKGRAY);

        // Draw the snake
        DrawRectangle(
            game.snake.x,
            game.snake.y,
            game.snake.size,
            game.snake.size,
            GREEN
        );

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
