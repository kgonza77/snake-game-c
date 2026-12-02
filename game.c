
#include "game.h"

void InitializeGame(GameState *game)
{
    game->width = 800;
    game->height = 600;
    game->tick = 0;

    game->snake.x = 400;
    game->snake.y = 250;
    game->snake.size = 20;
    game->snake.directionX = 1;
    game->snake.directionY = 0;
}

// Advances the simulation by one logical tick, independent of frame time.
void UpdateGame(GameState *game)
{
    MoveSnake(&game->snake);

    game->tick++;
}

void ProcessGameInput(GameState *game, int upPressed, int downPressed, int leftPressed, int rightPressed)
{
    ProcessDirectionInput(
        &game->snake,
        upPressed,
        downPressed,
        leftPressed,
        rightPressed
    );
}

void StepGame(GameState *game, int upPressed, int downPressed, int leftPressed, int rightPressed)
{
    ProcessGameInput(
        game,
        upPressed,
        downPressed,
        leftPressed,
        rightPressed
    );
    UpdateGame(game);
}