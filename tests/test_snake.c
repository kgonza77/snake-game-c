#include "unity.h"
#include "snake.h"
#include "game.h"
#include "rng.h"

void setUp(void){}

void tearDown(void){}

// Snake movement tests
void test_move_snake_right(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = 1,
        .directionY = 0
    };

    MoveSnake(&snake);

    TEST_ASSERT_EQUAL_INT(120, snake.x);
    TEST_ASSERT_EQUAL_INT(100, snake.y);
}

void test_move_snake_left(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = -1,
        .directionY = 0
    };

    MoveSnake(&snake);

    TEST_ASSERT_EQUAL_INT(80, snake.x);
    TEST_ASSERT_EQUAL_INT(100, snake.y);
}

void test_move_snake_up(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = 0,
        .directionY = -1
    };

    MoveSnake(&snake);

    TEST_ASSERT_EQUAL_INT(100, snake.x);
    TEST_ASSERT_EQUAL_INT(80, snake.y);
}

void test_move_snake_down(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = 0,
        .directionY = 1
    };

    MoveSnake(&snake);

    TEST_ASSERT_EQUAL_INT(100, snake.x);
    TEST_ASSERT_EQUAL_INT(120, snake.y);
}

// Snake valid-turn tests
void test_change_direction_right_to_down(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = 1,
        .directionY = 0
    };

    ChangeSnakeDirection(&snake, 0, 1);

    TEST_ASSERT_EQUAL_INT(0, snake.directionX);
    TEST_ASSERT_EQUAL_INT(1, snake.directionY);
}

void test_change_direction_right_to_up(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = 1,
        .directionY = 0
    };

    ChangeSnakeDirection(&snake, 0, -1);

    TEST_ASSERT_EQUAL_INT(0, snake.directionX);
    TEST_ASSERT_EQUAL_INT(-1, snake.directionY);
}

// Revesal test
void test_change_direction_blocks_right_to_left(void)
{
    Snake snake = {
        .x = 100,
        .y = 100,
        .size = 20,
        .directionX = 1,
        .directionY = 0
    };

    ChangeSnakeDirection(&snake, -1, 0);

    TEST_ASSERT_EQUAL_INT(1, snake.directionX);
    TEST_ASSERT_EQUAL_INT(0, snake.directionY);
}

void test_simultaneous_down_and_left_does_not_reverse_right_movement(void)
{
    Snake snake = {
        400,
        250,
        20,
        1,
        0
    };

    // Simulate DOWN and LEFT being pressed simultaneously
    ProcessDirectionInput(
        &snake,
        0,  // UP not pressed
        1,  // DOWN pressed
        1,  // LEFT pressed
        0   // RIGHT not pressed
    );

    // Verify the snake did not reverse direction
    TEST_ASSERT_FALSE(
        snake.directionX == -1 &&
        snake.directionY == 0
    );

    // Verify the snake turned DOWN
    TEST_ASSERT_EQUAL_INT(0, snake.directionX);
    TEST_ASSERT_EQUAL_INT(1, snake.directionY);
}

void test_simultaneous_up_and_left_selects_up(void)
{
    Snake snake = {
        400, 250, 20, 1, 0
    };

    ProcessDirectionInput(
        &snake,
        1,  // UP
        0,  // DOWN
        1,  // LEFT
        0   // RIGHT
    );

    TEST_ASSERT_EQUAL_INT(0, snake.directionX);
    TEST_ASSERT_EQUAL_INT(-1, snake.directionY);
}

void test_simultaneous_left_and_right_blocks_reversal(void)
{
    Snake snake = {
        400, 250, 20, 1, 0
    };

    ProcessDirectionInput(
        &snake,
        0,  // UP
        0,  // DOWN
        1,  // LEFT
        1   // RIGHT
    );

    TEST_ASSERT_EQUAL_INT(1, snake.directionX);
    TEST_ASSERT_EQUAL_INT(0, snake.directionY);
}

//checks whether InitializeGame() creates the expected starting state
void test_InitializeGame_sets_initial_state(void)
{
    GameState game;

    InitializeGame(&game);

    TEST_ASSERT_EQUAL_INT(800, game.width);
    TEST_ASSERT_EQUAL_INT(600, game.height);
    TEST_ASSERT_EQUAL_UINT(0, game.tick);

    TEST_ASSERT_EQUAL_INT(400, game.snake.x);
    TEST_ASSERT_EQUAL_INT(250, game.snake.y);
    TEST_ASSERT_EQUAL_INT(20, game.snake.size);

    TEST_ASSERT_EQUAL_INT(1, game.snake.directionX);
    TEST_ASSERT_EQUAL_INT(0, game.snake.directionY);
}

// checks whether one call to UpdateGame() moves the snake exactly one grid cell to the right and increments the tick counter
void test_UpdateGame_advances_one_tick(void)
{
    GameState game;

    InitializeGame(&game);
    UpdateGame(&game);

    TEST_ASSERT_EQUAL_UINT(1, game.tick);
    TEST_ASSERT_EQUAL_INT(420, game.snake.x);
    TEST_ASSERT_EQUAL_INT(250, game.snake.y);
}


void test_UpdateGame_multiple_ticks_are_predictable(void)
{
    GameState game;

    InitializeGame(&game);

    UpdateGame(&game);
    UpdateGame(&game);
    UpdateGame(&game);

    TEST_ASSERT_EQUAL_UINT(3, game.tick);
    TEST_ASSERT_EQUAL_INT(460, game.snake.x);
    TEST_ASSERT_EQUAL_INT(250, game.snake.y);
}

// This test verifies the entire engine API sequence
void test_ProcessGameInput_changes_direction(void)
{
    GameState game;

    InitializeGame(&game);

    // Turn upward from the initial rightward direction.
    ProcessGameInput(&game, 1, 0, 0, 0);

    TEST_ASSERT_EQUAL_INT(0, game.snake.directionX);
    TEST_ASSERT_EQUAL_INT(-1, game.snake.directionY);

    UpdateGame(&game);

    TEST_ASSERT_EQUAL_UINT(1, game.tick);
    TEST_ASSERT_EQUAL_INT(400, game.snake.x);
    TEST_ASSERT_EQUAL_INT(230, game.snake.y);
}

// This test verifies that the same inputs produce the same states
void test_StepGame_identical_inputs_produce_identical_states(void)
{
    GameState gameA;
    GameState gameB;

    InitializeGame(&gameA);
    InitializeGame(&gameB);

    // Each row represents one simulation tick.
    int inputs[4][4] = {
        {1, 0, 0, 0},  // Up
        {0, 0, 1, 0},  // Left
        {0, 1, 0, 0},  // Down
        {0, 0, 0, 1}   // Right
    };

    for (int tick = 0; tick < 4; tick++)
    {
        StepGame(
            &gameA,
            inputs[tick][0],
            inputs[tick][1],
            inputs[tick][2],
            inputs[tick][3]
        );

        StepGame(
            &gameB,
            inputs[tick][0],
            inputs[tick][1],
            inputs[tick][2],
            inputs[tick][3]
        );

        TEST_ASSERT_EQUAL_UINT(gameA.tick, gameB.tick);
        TEST_ASSERT_EQUAL_INT(gameA.snake.x, gameB.snake.x);
        TEST_ASSERT_EQUAL_INT(gameA.snake.y, gameB.snake.y);
        TEST_ASSERT_EQUAL_INT(gameA.snake.directionX, gameB.snake.directionX);
        TEST_ASSERT_EQUAL_INT(gameA.snake.directionY, gameB.snake.directionY);

        TEST_ASSERT_EQUAL_UINT((unsigned int)(tick + 1), gameA.tick);
    }
}

void test_StepGame_advances_exactly_one_tick(void)
{
    GameState game;

    InitializeGame(&game);

    TEST_ASSERT_EQUAL_UINT(0, game.tick);

    // Advance without changing the snake's direction.
    StepGame(&game, 0, 0, 0, 0);

    TEST_ASSERT_EQUAL_UINT(1, game.tick);
    TEST_ASSERT_EQUAL_INT(420, game.snake.x);

    StepGame(&game, 0, 0, 0, 0);

    TEST_ASSERT_EQUAL_UINT(2, game.tick);
    TEST_ASSERT_EQUAL_INT(440, game.snake.x);

    StepGame(&game, 0, 0, 0, 0);

    TEST_ASSERT_EQUAL_UINT(3, game.tick);
    TEST_ASSERT_EQUAL_INT(460, game.snake.x);
}


void test_RandomGenerator_same_seed_produces_same_sequence(void)
{
    RandomGenerator rngA;
    RandomGenerator rngB;

    InitializeRandom(&rngA, 12345);
    InitializeRandom(&rngB, 12345);

    // Identical seeds must generate identical sequences.
    for (int i = 0; i < 10; i++)
    {
        uint32_t valueA = NextRandom(&rngA);
        uint32_t valueB = NextRandom(&rngB);

        TEST_ASSERT_EQUAL_UINT32(valueA, valueB);
    }
}

void test_RandomGenerator_different_seeds_produce_different_values(void)
{
    RandomGenerator rngA;
    RandomGenerator rngB;

    InitializeRandom(&rngA, 12345);
    InitializeRandom(&rngB, 67890);

    uint32_t valueA = NextRandom(&rngA);
    uint32_t valueB = NextRandom(&rngB);

    TEST_ASSERT_NOT_EQUAL(valueA, valueB);
}

void test_RandomGenerator_zero_seed_is_handled(void)
{
    RandomGenerator rng;

    InitializeRandom(&rng, 0);

    // The generator must never remain in the zero state.
    TEST_ASSERT_NOT_EQUAL(0, rng.state);

    uint32_t value = NextRandom(&rng);

    TEST_ASSERT_NOT_EQUAL(0, value);
}


void test_InitializeGameWithSeed_sets_rng_state(void)
{
    GameState game;

    InitializeGameWithSeed(&game, 12345);

    TEST_ASSERT_EQUAL_UINT32(12345, game.rng.state);
    TEST_ASSERT_EQUAL_UINT(0, game.tick);
    TEST_ASSERT_EQUAL_INT(400, game.snake.x);
    TEST_ASSERT_EQUAL_INT(250, game.snake.y);
}

void test_RandomGenerator_produces_known_sequence(void)
{
    RandomGenerator rng;

    InitializeRandom(&rng, 1);

    uint32_t first = NextRandom(&rng);
    uint32_t second = NextRandom(&rng);
    uint32_t third = NextRandom(&rng);

    TEST_ASSERT_EQUAL_UINT32(270369U, first);
    TEST_ASSERT_EQUAL_UINT32(67634689U, second);
    TEST_ASSERT_EQUAL_UINT32(2647435461U, third);
}

void test_GameState_same_seed_produces_same_random_sequence(void)
{
    GameState gameA;
    GameState gameB;

    InitializeGameWithSeed(&gameA, 12345);
    InitializeGameWithSeed(&gameB, 12345);

    for (int i = 0; i < 10; i++)
    {
        uint32_t valueA = NextRandom(&gameA.rng);
        uint32_t valueB = NextRandom(&gameB.rng);

        TEST_ASSERT_EQUAL_UINT32(valueA, valueB);
        TEST_ASSERT_EQUAL_UINT32(gameA.rng.state, gameB.rng.state);
    }

    TEST_ASSERT_EQUAL_UINT(0, gameA.tick);
    TEST_ASSERT_EQUAL_UINT(0, gameB.tick);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_move_snake_right);
    RUN_TEST(test_move_snake_left);
    RUN_TEST(test_move_snake_up);
    RUN_TEST(test_move_snake_down);

    RUN_TEST(test_change_direction_right_to_down);
    RUN_TEST(test_change_direction_right_to_up);
    RUN_TEST(test_change_direction_blocks_right_to_left);
    
    RUN_TEST(test_simultaneous_down_and_left_does_not_reverse_right_movement);
    RUN_TEST(test_simultaneous_up_and_left_selects_up);
    RUN_TEST(test_simultaneous_left_and_right_blocks_reversal);

    RUN_TEST(test_InitializeGame_sets_initial_state);
    RUN_TEST(test_UpdateGame_advances_one_tick);
    RUN_TEST(test_UpdateGame_multiple_ticks_are_predictable);
    RUN_TEST(test_ProcessGameInput_changes_direction);

    RUN_TEST(test_StepGame_identical_inputs_produce_identical_states);
    RUN_TEST(test_StepGame_advances_exactly_one_tick);

    RUN_TEST(test_RandomGenerator_same_seed_produces_same_sequence);
    RUN_TEST(test_RandomGenerator_different_seeds_produce_different_values);
    RUN_TEST(test_RandomGenerator_zero_seed_is_handled);

    RUN_TEST(test_InitializeGameWithSeed_sets_rng_state);
    RUN_TEST(test_RandomGenerator_produces_known_sequence);
    RUN_TEST(test_GameState_same_seed_produces_same_random_sequence);

    return UNITY_END();
}
