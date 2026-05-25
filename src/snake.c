// snake.c
#include "snake.h"

Point snake[MAX_LENGTH];
int length;
enum eDirection dir;
enum eDirection nextDir;
int gameSpeed;
int frame_count = 0;

void initSnake() {
    length = INITIAL_SNAKE_LENGTH;
    snake[0].x = WIDTH / 2;
    snake[0].y = HEIGHT / 2;
    dir = RIGHT;
    nextDir = RIGHT;
    
    gameSpeed = INITIAL_DELAY - ((length - 1) * 8000);
    if (gameSpeed < 10000) gameSpeed = 20000;
}

void moveSnake() {
    for (int i = length - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    switch (dir) {
        case LEFT:  snake[0].x--; break;
        case RIGHT: snake[0].x++; break;
        case UP:    snake[0].y--; break;
        case DOWN:  snake[0].y++; break;
        default: break;
    }

    if (snake[0].x <= 0) snake[0].x = WIDTH - 2;
    else if (snake[0].x >= WIDTH - 1) snake[0].x = 1;
    if (snake[0].y <= 0) snake[0].y = HEIGHT - 2;
    else if (snake[0].y >= HEIGHT - 1) snake[0].y = 1;
}