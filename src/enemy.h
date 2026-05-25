// enemy.h
#ifndef ENEMY_H
#define ENEMY_H

#include "config.h"

extern MovingBomb movingBombs[MOVING_BOMB_COUNT];
extern int deathBombIndex;

void generateMovingBombs();
void placeRandomMovingBombAt(int idx, int minDist);
void updateMovingBombs();

#endif // ENEMY_H