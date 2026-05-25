// main.c
#include "config.h"
#include "snake.h"
#include "map_object.h"
#include "enemy.h"
#include "ui.h"

void setupGame() {
    initscr(); cbreak(); noecho(); curs_set(0); timeout(0); keypad(stdscr, TRUE);
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
        init_pair(3, COLOR_BLUE, COLOR_BLACK);
        init_pair(4, COLOR_WHITE, COLOR_BLACK);
        init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(8, COLOR_RED, COLOR_BLACK);
        init_pair(6, COLOR_YELLOW, COLOR_BLACK);
    }
    srand(time(NULL));
    initSnake();
    generateFruits();
    generateBombs();
    generateMovingBombs();
    deathBombIndex = rand() % MOVING_BOMB_COUNT;
}

void logic() {
    if (nextDir == STOP) { dir = STOP; return; }
    if (paused) return;
    if (nextDir != dir) dir = nextDir;

    if ((dir == UP || dir == DOWN) && (frame_count % 1 == 1)) {
        updateMovingBombs();
        frame_count++;
        return;
    }
    
    moveSnake();
    moveSteps++;
    updateMovingBombs();

    // 撞自己截断
    for (int i = 1; i < length; i++) {
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            length = i; selfHit++; flash_type = 2; flash_ticks = FLASH_TICKS;
            gameSpeed = INITIAL_DELAY - ((length - 1) * 2000);
            if (gameSpeed < 20000) gameSpeed = 20000;
            if (length > maxLength) maxLength = length;
            return;
        }
    }

    // 吃食物
    for (int f = 0; f < fruitCount; f++) {
        if (snake[0].x == fruits[f].x && snake[0].y == fruits[f].y) {
            fruitEaten++;
            if (length < MAX_LENGTH) length++;
            if (length > maxLength) maxLength = length;
            gameSpeed = INITIAL_DELAY - ((length - 1) * 2000);
            if (gameSpeed < 20000) gameSpeed = 20000;
            flash_type = 1; flash_ticks = FLASH_TICKS;
            
            if (fruitCount <= MAX_FRUIT_COUNT_VALUE) {
                placeRandomFruitAt(f);
            } else {
                fruits[f] = fruits[fruitCount - 1];
                fruitCount--;
            }

            if (bombCount > 0) {
                int toChange = bombCount * BOMB_RESET_PERCENT / 100;
                if (toChange < 1) toChange = 1;
                int idxs[bombCount];
                for (int i = 0; i < bombCount; i++) idxs[i] = i;
                for (int i = bombCount - 1; i > 0; i--) {
                    int r = rand() % (i + 1);
                    int tmp = idxs[i]; idxs[i] = idxs[r]; idxs[r] = tmp;
                }
                for (int k = 0; k < toChange && k < bombCount; k++) {
                    placeRandomBombAtWithMinDist(idxs[k], 5);
                }
            }
            break;
        }
    }

    // 吃静态炸弹
    for (int b = 0; b < bombCount; b++) {
        if (snake[0].x == bombs[b].x && snake[0].y == bombs[b].y) {
            bombHit++; length -= 3; flash_type = 2; flash_ticks = FLASH_TICKS;
            if (length <= 0) dir = STOP;
            else {
                gameSpeed = INITIAL_DELAY - ((length - 1) * 2000);
                if (gameSpeed < 20000) gameSpeed = 20000;
            }
            if (length > maxLength) maxLength = length;
            placeRandomBombAt(b);
            break;
        }
    }
      
    // 吃敌人
    for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
        if (movingBombs[mb].length <= 0) continue;
        for (int j = 0; j < movingBombs[mb].length; j++) {
            if (snake[0].x == movingBombs[mb].body[j].x && snake[0].y == movingBombs[mb].body[j].y) {
                if (mb == deathBombIndex) { dir = STOP; return; }
                bombHit++;
                int truncated_len = movingBombs[mb].length - j;
                length -= truncated_len; flash_type = 2; flash_ticks = FLASH_TICKS;
                
                if (length <= 0) dir = STOP;
                else {
                    gameSpeed = INITIAL_DELAY - ((length - 1) * 2000);
                    if (gameSpeed < 20000) gameSpeed = 20000;
                }
                if (length > maxLength) maxLength = length;
                movingBombs[mb].length = 0;
                break;
            }
        }
    }
    frame_count++;
    if (frame_count >= 100000) frame_count = 0;
    if (rand() % 1000 < DEATH_BOMB_CONVERSION_PERMILLE) {
        int new_db_idx; int attempts = 0;
        do { new_db_idx = rand() % MOVING_BOMB_COUNT; attempts++; } while (new_db_idx == deathBombIndex && attempts < 100);
        deathBombIndex = new_db_idx;
    }
}

int main() {
    printf("\n\n\n");
    printf("               Snake_Linux               \n\n");
    printf("         Click Enter to Start Game       \n\n");
    printf("             Powered By:BiliBili         \n\n");
    printf("                         @盒盒Note_Block \n\n");
    printf("\n\n");
    getchar(); 
    
    setupGame();
    while (dir != STOP) {
        input();
        logic();
        draw();
        usleep(gameSpeed);
    }
    endwin(); 

    printf("\n\n");
    printf("                 Your Dead                 \n\n");
    printf("Max Body Length: %-4d        \n", maxLength);
    printf("Food Collected: %-4d        \n", fruitEaten);
    printf("Bombs Hit: %-4d             \n", bombHit);
    printf("Times Self-Collided: %-4d       \n", selfHit);
    printf("Total Steps: %-4d            \n\n", moveSteps);
    printf("\n\n");
    return 0;
}