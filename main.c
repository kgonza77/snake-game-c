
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

    // Store directional input until the next simulation tick.
    int pendingUp = 0;
    int pendingDown = 0;
    int pendingLeft = 0;
    int pendingRight = 0;

    // Create the game window
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose()){

        // Remember the most recent directional keypress.
        if (IsKeyPressed(KEY_UP))
        {
            pendingUp = 1;
            pendingDown = 0;
            pendingLeft = 0;
            pendingRight = 0;
        }
        else if (IsKeyPressed(KEY_DOWN))
        {
            pendingUp = 0;
            pendingDown = 1;
            pendingLeft = 0;
            pendingRight = 0;
        }
        else if (IsKeyPressed(KEY_LEFT))
        {
            pendingUp = 0;
            pendingDown = 0;
            pendingLeft = 1;
            pendingRight = 0;
        }
        else if (IsKeyPressed(KEY_RIGHT))
        {
            pendingUp = 0;
            pendingDown = 0;
            pendingLeft = 0;
            pendingRight = 1;
        }

        moveTimer += GetFrameTime();

        if (moveTimer >= moveInterval)
        {
            // Consume one buffered direction per simulation tick.
            StepGame(
                &game,
                pendingUp,
                pendingDown,
                pendingLeft,
                pendingRight
            );

            pendingUp = 0;
            pendingDown = 0;
            pendingLeft = 0;
            pendingRight = 0;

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
