#include "snake.h"

/*handles movement and direction changes*/

void MoveSnake(Snake *snake)
{
    snake->x += snake->directionX * snake->size;
    snake->y += snake->directionY * snake->size;
}


void ChangeSnakeDirection(Snake *snake, int newDirectionX, int newDirectionY)
{
    // Prevent the snake from immediately reversing direction
    if (snake->directionX == -newDirectionX &&
        snake->directionY == -newDirectionY)
    {
        return;
    }

    snake->directionX = newDirectionX;
    snake->directionY = newDirectionY;
}

void ProcessDirectionInput(Snake *snake, int upPressed, int downPressed, int leftPressed, int rightPressed)
{
    if (upPressed)
    {
        ChangeSnakeDirection(snake, 0, -1);
    }
    else if (downPressed)
    {
        ChangeSnakeDirection(snake, 0, 1);
    }
    else if (leftPressed)
    {
        ChangeSnakeDirection(snake, -1, 0);
    }
    else if (rightPressed)
    {
        ChangeSnakeDirection(snake, 1, 0);
    }
}