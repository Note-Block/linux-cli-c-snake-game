// enemy.c
#include "enemy.h"
#include "snake.h"
#include "map_object.h"

MovingBomb movingBombs[MOVING_BOMB_COUNT];
int deathBombIndex = -1;

void placeRandomMovingBombAt(int idx, int minDist) {
    int attempts = 0;
    int success = 0;
    
    if (rand() % 100 < SINGLE_BOMB_PERCENT) {
        movingBombs[idx].length = 1;
    } else {
        movingBombs[idx].length = (rand() % (MOVING_BOMB_MAX_LEN - 1)) + 2;
    }
    movingBombs[idx].dir = rand() % 4;

    do {
        int conflict = 0;
        int hx = rand() % (WIDTH - 2) + 1;
        int hy = rand() % (HEIGHT - 2) + 1;
        
        Point temp_body[MOVING_BOMB_MAX_LEN];
        temp_body[0].x = hx;
        temp_body[0].y = hy;

        int current_x = hx;
        int current_y = hy;
        
        for (int j = 0; j < movingBombs[idx].length; j++) {
            if (j > 0) {
                if (movingBombs[idx].dir == 0) current_y += 1;
                else if (movingBombs[idx].dir == 1) current_y -= 1;
                else if (movingBombs[idx].dir == 2) current_x += 1;
                else current_x -= 1;
                
                if (current_x <= 0) current_x = WIDTH - 2;
                else if (current_x >= WIDTH - 1) current_x = 1;
                if (current_y <= 0) current_y = HEIGHT - 2;
                else if (current_y >= HEIGHT - 1) current_y = 1;
                
                temp_body[j].x = current_x;
                temp_body[j].y = current_y;
            }

            for (int s = 0; s < length; s++) {
                int d = abs(snake[s].x - temp_body[j].x) + abs(snake[s].y - temp_body[j].y);
                if (d <= minDist) { conflict = 1; break; }
            }
            if (conflict) break;
            
            for (int f = 0; f < fruitCount; f++) {
                if (fruits[f].x == temp_body[j].x && fruits[f].y == temp_body[j].y) { conflict = 1; break; }
            }
            if (conflict) break;
            
            for (int b = 0; b < bombCount; b++) {
                if (bombs[b].x == temp_body[j].x && bombs[b].y == temp_body[j].y) { conflict = 1; break; }
            }
            if (conflict) break;
            
            for (int other = 0; other < MOVING_BOMB_COUNT; other++) {
                if (other == idx || movingBombs[other].length <= 0) continue;
                for (int oj = 0; oj < movingBombs[other].length; oj++) {
                    if (movingBombs[other].body[oj].x == temp_body[j].x && movingBombs[other].body[oj].y == temp_body[j].y) { conflict = 1; break; }
                }
                if (conflict) break;
            }
            if (conflict) break;
        }

        if (!conflict) {
            for (int j = 0; j < movingBombs[idx].length; j++) {
                movingBombs[idx].body[j] = temp_body[j];
            }
            success = 1;
        }
        attempts++;
        if (attempts > MAX_LENGTH * 10) break;
    } while (!success);
    
    if (!success) movingBombs[idx].length = 0;
}

void generateMovingBombs() {
    for (int i = 0; i < MOVING_BOMB_COUNT; i++) {
        placeRandomMovingBombAt(i, MIN_DIST_FROM_SNAKE);
    }
}

void updateMovingBombs() {
    for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
        if (movingBombs[mb].length <= 0) {
            if (mb == deathBombIndex) {
                int new_db_idx = rand() % MOVING_BOMB_COUNT;
                deathBombIndex = new_db_idx;
            }
            placeRandomMovingBombAt(mb, MIN_DIST_FROM_SNAKE);
            continue;
        }
        
        if (movingBombs[mb].length > 0) {
            int player_ahead = 0;
            for (int check_dist = 1; check_dist <= 3; check_dist++) {
                int check_x = movingBombs[mb].body[0].x;
                int check_y = movingBombs[mb].body[0].y;
                
                if (movingBombs[mb].dir == 0) check_y -= check_dist;
                else if (movingBombs[mb].dir == 1) check_y += check_dist;
                else if (movingBombs[mb].dir == 2) check_x -= check_dist;
                else check_x += check_dist;
                
                if (check_x <= 0) check_x = WIDTH - 2;
                else if (check_x >= WIDTH - 1) check_x = 1;
                if (check_y <= 0) check_y = HEIGHT - 2;
                else if (check_y >= HEIGHT - 1) check_y = 1;
                
                for (int s = 1; s < length; s++) {
                    if (snake[s].x == check_x && snake[s].y == check_y) {
                        player_ahead = 1;
                        break;
                    }
                }
                if (player_ahead) break;
            }
            
            if (player_ahead && rand() % 100 < FORCED_TURN_WHEN_PLAYER_NEAR_PERCENT) {
                int newDir;
                do {
                    newDir = rand() % 4;
                    if (movingBombs[mb].dir == 0 && newDir == 1) continue;
                    if (movingBombs[mb].dir == 1 && newDir == 0) continue;
                    if (movingBombs[mb].dir == 2 && newDir == 3) continue;
                    if (movingBombs[mb].dir == 3 && newDir == 2) continue;
                } while (newDir == movingBombs[mb].dir);
                movingBombs[mb].dir = newDir;
            } else if (rand() % 100 < TURN_PERCENT) {
                int newDir;
                if (rand() % 100 < BOOM_RANDOM_TURN_TO_PLAYER) {
                    int target_x = snake[0].x;
                    int target_y = snake[0].y;
                    
                    if (dir == UP) target_y -= BOMB_TARGETING_DISTANCE;
                    else if (dir == DOWN) target_y += BOMB_TARGETING_DISTANCE;
                    else if (dir == LEFT) target_x -= BOMB_TARGETING_DISTANCE;
                    else if (dir == RIGHT) target_x += BOMB_TARGETING_DISTANCE;
                    
                    if (target_x <= 0) target_x = WIDTH - 2;
                    else if (target_x >= WIDTH - 1) target_x = 1;
                    if (target_y <= 0) target_y = HEIGHT - 2;
                    else if (target_y >= HEIGHT - 1) target_y = 1;
                    
                    int dx = target_x - movingBombs[mb].body[0].x;
                    int dy = target_y - movingBombs[mb].body[0].y;
                    
                    int dist_diff = abs(abs(dx) - abs(dy));
                    if (dist_diff <= VERTICAL_TURN_BALANCE_THRESHOLD && rand() % 100 < VERTICAL_TURN_PROBABILITY) {
                        newDir = (dy > 0) ? DOWN : UP;
                    } else if (abs(dx) > abs(dy)) {
                        newDir = (dx > 0) ? RIGHT : LEFT;
                    } else {
                        newDir = (dy > 0) ? DOWN : UP;
                    }
                    
                    int is_180 = (movingBombs[mb].dir == 0 && newDir == 1) ||
                                 (movingBombs[mb].dir == 1 && newDir == 0) ||
                                 (movingBombs[mb].dir == 2 && newDir == 3) ||
                                 (movingBombs[mb].dir == 3 && newDir == 2);
                    
                    if (is_180) {
                        if (movingBombs[mb].dir == 0 || movingBombs[mb].dir == 1) {
                            newDir = (dx >= 0) ? RIGHT : LEFT;
                        } else {
                            newDir = (dy >= 0) ? DOWN : UP;
                        }
                    }
                } else {
                    do {
                        newDir = rand() % 4;
                        if (movingBombs[mb].dir == 0 && newDir == 1) continue;
                        if (movingBombs[mb].dir == 1 && newDir == 0) continue;
                        if (movingBombs[mb].dir == 2 && newDir == 3) continue;
                        if (movingBombs[mb].dir == 3 && newDir == 2) continue;
                    } while (newDir == movingBombs[mb].dir);
                }
                movingBombs[mb].dir = newDir;
            }
        }
        
        for (int j = movingBombs[mb].length - 1; j > 0; j--) {
            movingBombs[mb].body[j] = movingBombs[mb].body[j - 1];
        }
        
        int nx = movingBombs[mb].body[0].x;
        int ny = movingBombs[mb].body[0].y;
        if (movingBombs[mb].dir == 0) ny--;
        else if (movingBombs[mb].dir == 1) ny++;
        else if (movingBombs[mb].dir == 2) nx--;
        else nx++;
        
        if (nx <= 0) nx = WIDTH - 2;
        else if (nx >= WIDTH - 1) nx = 1;
        if (ny <= 0) ny = HEIGHT - 2;
        else if (ny >= HEIGHT - 1) ny = 1;
        
        movingBombs[mb].body[0].x = nx;
        movingBombs[mb].body[0].y = ny;
        
        int hitSnake = 0;
        for (int j = 0; j < movingBombs[mb].length; j++) {
            for (int s = 1; s < length; s++) {
                if (movingBombs[mb].body[j].x == snake[s].x && movingBombs[mb].body[j].y == snake[s].y) {
                    hitSnake = 1;
                    break;
                }
            }
            if (hitSnake) break;
        }
        if (hitSnake) {
            int max_allowed_food = MAX_FRUIT_COUNT_VALUE * 2;
            if (max_allowed_food > MAX_LENGTH) max_allowed_food = MAX_LENGTH;
            
            for (int j = 0; j < movingBombs[mb].length && fruitCount < max_allowed_food; j++) {
                int conflict = 0;
                for (int f = 0; f < fruitCount; f++) if (fruits[f].x == movingBombs[mb].body[j].x && fruits[f].y == movingBombs[mb].body[j].y) { conflict = 1; break; }
                for (int b = 0; b < bombCount; b++) if (bombs[b].x == bombs[b].x && bombs[b].y == movingBombs[mb].body[j].y) { conflict = 1; break; }
                for (int other = 0; other < MOVING_BOMB_COUNT; other++) {
                    if (other == mb || movingBombs[other].length <= 0) continue;
                    for (int oj = 0; oj < movingBombs[other].length; oj++) {
                        if (movingBombs[other].body[oj].x == movingBombs[mb].body[j].x && movingBombs[other].body[oj].y == movingBombs[mb].body[j].y) { conflict = 1; break; }
                    }
                    if (conflict) break;
                }
                
                if (!conflict) {
                    fruits[fruitCount].x = movingBombs[mb].body[j].x;
                    fruits[fruitCount].y = movingBombs[mb].body[j].y;
                    fruitCount++;
                }
            }
            movingBombs[mb].length = 0;
            if (mb == deathBombIndex) {
                int new_db_idx;
                int attempts = 0;
                do {
                    new_db_idx = rand() % MOVING_BOMB_COUNT;
                    attempts++;
                } while (new_db_idx == mb && attempts < 100);
                deathBombIndex = new_db_idx;
            }
            continue;
        }
        
        int hitBomb = 0;
        for (int s = 0; s < bombCount; s++) {
            if (movingBombs[mb].body[0].x == bombs[s].x && movingBombs[mb].body[0].y == bombs[s].y) {
                hitBomb = 1;
                break;
            }
        }
        if (!hitBomb) {
            for (int other = 0; other < MOVING_BOMB_COUNT; other++) {
                if (other == mb || movingBombs[other].length <= 0) continue;
                if (movingBombs[mb].body[0].x == movingBombs[other].body[0].x &&
                    movingBombs[mb].body[0].y == movingBombs[other].body[0].y) {
                    hitBomb = 1;
                    break;
                }
            }
        }
        if (hitBomb) {
            int newDir;
            do {
                newDir = rand() % 4;
                if (movingBombs[mb].dir == 0 && newDir == 1) continue;
                if (movingBombs[mb].dir == 1 && newDir == 0) continue;
                if (movingBombs[mb].dir == 2 && newDir == 3) continue;
                if (movingBombs[mb].dir == 3 && newDir == 2) continue;
            } while (newDir == movingBombs[mb].dir);
            movingBombs[mb].dir = newDir;
        }
        
        for (int f = 0; f < fruitCount; f++) {
            for (int j = 0; j < movingBombs[mb].length; j++) {
                if (movingBombs[mb].body[j].x == fruits[f].x && movingBombs[mb].body[j].y == fruits[f].y) {
                    placeRandomFruitAt(f);
                    break;
                }
            }
        }
    }
}