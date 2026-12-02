#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "rng.h"

// Engine state shared by graphical and headless clients.
typedef struct {
    Snake snake;
    RandomGenerator rng;
    int width;
    int height;
    unsigned int tick;
} GameState;

void InitializeGame(GameState *game);
void UpdateGame(GameState *game);
void InitializeGameWithSeed(GameState *game, uint32_t seed);

// Accepts directional input independently of raylib.
void ProcessGameInput(
    GameState *game,
    int upPressed,
    int downPressed,
    int leftPressed,
    int rightPressed
);

// Applies one input and advances the engine by exactly one tick.
void StepGame(
    GameState *game,
    int upPressed,
    int downPressed,
    int leftPressed,
    int rightPressed
);

#endif