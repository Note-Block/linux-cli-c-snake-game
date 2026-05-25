// map_object.c
#include "map_object.h"
#include "snake.h"
#include "enemy.h"

Point fruits[MAX_LENGTH];
int fruitCount = 0;
int MAX_FRUIT_COUNT_VALUE = 0;
Point bombs[MAX_LENGTH];
int bombCount = 0;

void placeRandomFruitAt(int idx) {
    int x, y, conflict;
    int attempts = 0;
    do {
        conflict = 0;
        x = rand() % (WIDTH - 2) + 1;
        y = rand() % (HEIGHT - 2) + 1;

        for (int i = 0; i < length; i++) {
            if (snake[i].x == x && snake[i].y == y) { conflict = 1; break; }
        }
        if (!conflict) {
            for (int f = 0; f < fruitCount; f++) {
                if (f != idx && fruits[f].x == x && fruits[f].y == y) { conflict = 1; break; }
            }
        }
        if (!conflict) {
            for (int b = 0; b < bombCount; b++) {
                if (bombs[b].x == x && bombs[b].y == y) { conflict = 1; break; }
            }
        }
        if (!conflict) {
            for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
                if (movingBombs[mb].length > 0) {
                    for (int j = 0; j < movingBombs[mb].length; j++) {
                        if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) { conflict = 1; break; }
                    }
                }
                if (conflict) break;
            }
        }
        attempts++;
        if (attempts > MAX_LENGTH * 2) break;
    } while (conflict);

    fruits[idx].x = x;
    fruits[idx].y = y;
}

void placeRandomBombAt(int idx) {
    int x, y, conflict;
    int attempts = 0;
    do {
        conflict = 0;
        x = rand() % (WIDTH - 2) + 1;
        y = rand() % (HEIGHT - 2) + 1;
        for (int i = 0; i < length; i++) {
            if (snake[i].x == x && snake[i].y == y) { conflict = 1; break; }
        }
        if (!conflict) {
            for (int f = 0; f < fruitCount; f++) {
                if (fruits[f].x == x && fruits[f].y == y) { conflict = 1; break; }
            }
        }
        if (!conflict) {
            for (int b = 0; b < bombCount; b++) {
                if (b != idx && bombs[b].x == x && bombs[b].y == y) { conflict = 1; break; }
            }
        }
        if (!conflict) {
            for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
                if (movingBombs[mb].length > 0) {
                    for (int j = 0; j < movingBombs[mb].length; j++) {
                        if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) { conflict = 1; break; }
                    }
                }
                if (conflict) break;
            }
        }
        attempts++;
        if (attempts > MAX_LENGTH * 2) break;
    } while (conflict);
    bombs[idx].x = x;
    bombs[idx].y = y;
}

void placeRandomBombAtWithMinDist(int idx, int minDist) {
    int x, y, conflict;
    int attempts = 0;
    do {
        conflict = 0;
        x = rand() % (WIDTH - 2) + 1;
        y = rand() % (HEIGHT - 2) + 1;
        for (int s = 0; s < length; s++) {
            int d = abs(snake[s].x - x) + abs(snake[s].y - y);
            if (d <= minDist) { conflict = 1; break; }
        }
        if (!conflict) {
            for (int f = 0; f < fruitCount; f++) {
                if (fruits[f].x == x && fruits[f].y == y) { conflict = 1; break; }
            }
        }
        if (!conflict) {
            for (int b = 0; b < bombCount; b++) {
                if (b != idx && bombs[b].x == x && bombs[b].y == y) { conflict = 1; break; }
            }
        }
        if (!conflict) {
            for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
                if (movingBombs[mb].length > 0) {
                    for (int j = 0; j < movingBombs[mb].length; j++) {
                        if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) { conflict = 1; break; }
                    }
                }
                if (conflict) break;
            }
        }
        attempts++;
        if (attempts > MAX_LENGTH * 4) break;
    } while (conflict);
    bombs[idx].x = x;
    bombs[idx].y = y;
}

void generateBombs() {
    int area = (WIDTH - 2) * (HEIGHT - 2);
    bombCount = area * BOMB_PERMILLE / 1000;
    if (bombCount < 1) bombCount = 1;
    if (bombCount > MAX_LENGTH) bombCount = MAX_LENGTH;
    for (int b = 0; b < bombCount; b++) placeRandomBombAt(b);
}

void generateFruits() {
    int area = (WIDTH - 2) * (HEIGHT - 2);
    MAX_FRUIT_COUNT_VALUE = area * FRUIT_PERMILLE / 1000;
    if (MAX_FRUIT_COUNT_VALUE < 1) MAX_FRUIT_COUNT_VALUE = 1;
    if (MAX_FRUIT_COUNT_VALUE > MAX_LENGTH) MAX_FRUIT_COUNT_VALUE = MAX_LENGTH;
    
    fruitCount = MAX_FRUIT_COUNT_VALUE;
    for (int f = 0; f < fruitCount; f++) {
        placeRandomFruitAt(f);
    }
}