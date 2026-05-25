// ui.h
#ifndef UI_H
#define UI_H

#include "config.h"

extern int maxLength;
extern int fruitEaten;
extern int bombHit;
extern int selfHit;
extern int moveSteps;
extern int paused;
extern int flash_type;
extern int flash_x;
extern int flash_y;
extern int flash_ticks;

void draw();
void input();

#endif // UI_H