
#include "game.h"


void InitializeGameWithSeed(GameState *game, uint32_t seed)
{
    game->width = 800;
    game->height = 600;
    game->tick = 0;

    game->snake.x = 400;
    game->snake.y = 250;
    game->snake.size = 20;
    game->snake.directionX = 1;
    game->snake.directionY = 0;

    // Each simulation owns a reproducible random sequence.
    InitializeRandom(&game->rng, seed);
}

void InitializeGame(GameState *game)
{
    // Default seed for the graphical client and existing tests.
    InitializeGameWithSeed(game, 1);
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