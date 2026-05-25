// snake.h
#ifndef SNAKE_H
#define SNAKE_H

#include "config.h"


extern Point snake[MAX_LENGTH];
extern int length;
extern enum eDirection dir;
extern enum eDirection nextDir;
extern int gameSpeed;
extern int frame_count;

void initSnake();
void moveSnake();

#endif // SNAKE_H