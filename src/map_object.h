// map_object.h
#ifndef MAP_OBJECT_H
#define MAP_OBJECT_H

#include "config.h"

extern Point fruits[MAX_LENGTH];
extern int fruitCount;
extern int MAX_FRUIT_COUNT_VALUE;
extern Point bombs[MAX_LENGTH];
extern int bombCount;

void generateFruits();
void generateBombs();
void placeRandomFruitAt(int idx);
void placeRandomBombAt(int idx);
void placeRandomBombAtWithMinDist(int idx, int minDist);

#endif // MAP_OBJECT_H