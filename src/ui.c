// ui.c
#include "ui.h"
#include "snake.h"
#include "map_object.h"
#include "enemy.h"

int maxLength = 0;
int fruitEaten = 0;
int bombHit = 0;
int selfHit = 0;
int moveSteps = 0;
int paused = 0;

int flash_type = 0;
int flash_x = 0, flash_y = 0;
int flash_ticks = 0;

void draw() {
    clear();
    int i, j;
    int gold_x = -1, gold_y = -1;
    int indicator_type = 0;
    int area_len;
    char base_ch = (dir == LEFT || dir == RIGHT) ? '-' : '|';

    if (dir == RIGHT || dir == LEFT) {
        area_len = WIDTH - 2;
        for (int k = 1; k < area_len; k++) {
            int x = (dir == RIGHT) ? (((snake[0].x - 1 + k) % area_len) + 1) : (((snake[0].x - 1 - k + area_len) % area_len) + 1);
            int y = snake[0].y;
            int found = 0;
            for (int s = 1; s < length; s++) {
                if (snake[s].x == x && snake[s].y == y && k < length) { indicator_type = 2; gold_x = x; gold_y = y; found = 1; break; }
            }
            if (found) break;
            for (int b = 0; b < bombCount; b++) if (bombs[b].x == x && bombs[b].y == y) { indicator_type = 2; gold_x = x; gold_y = y; found = 1; break; }
            if (found) break;
            for (int f = 0; f < fruitCount; f++) if (fruits[f].x == x && fruits[f].y == y) { indicator_type = 1; gold_x = x; gold_y = y; found = 1; break; }
            if (found) break;
            for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
                if (movingBombs[mb].length <= 0) continue;
                for (int j = 0; j < movingBombs[mb].length; j++) {
                    if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) {
                        indicator_type = (mb == deathBombIndex) ? 8 : 2;
                        gold_x = x; gold_y = y; found = 1; break;
                    }
                }
                if (found) break;
            }
            if (found) break;
        }
        int line_pair = (indicator_type == 1) ? 6 : (indicator_type == 8 ? 8 : (indicator_type == 2 ? 8 : 4));
        if (has_colors()) attron(COLOR_PAIR(line_pair));
        for (int k = 1; k < area_len; k++) {
            int x = (dir == RIGHT) ? (((snake[0].x - 1 + k) % area_len) + 1) : (((snake[0].x - 1 - k + area_len) % area_len) + 1);
            int y = snake[0].y;
            int is_entity = 0;
            for (int s = 1; s < length; s++) if (snake[s].x == x && snake[s].y == y && k < length) { is_entity = 1; break; }
            if (!is_entity) for (int b = 0; b < bombCount && !is_entity; b++) if (bombs[b].x == x && bombs[b].y == y) is_entity = 1;
            if (!is_entity) for (int f = 0; f < fruitCount && !is_entity; f++) if (fruits[f].x == x && fruits[f].y == y) is_entity = 1;
            if (!is_entity) {
                for (int mb = 0; mb < MOVING_BOMB_COUNT && !is_entity; mb++) {
                    if (movingBombs[mb].length <= 0) continue;
                    for (int j = 0; j < movingBombs[mb].length; j++) {
                        if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) { is_entity = 1; break; }
                    }
                }
            }
            if (is_entity) continue;
            if (x == gold_x && y == gold_y) mvaddch(y, x, '+');
            else mvaddch(y, x, base_ch);
        }
        if (has_colors()) attroff(COLOR_PAIR(line_pair));
    } else {
        area_len = HEIGHT - 2;
        for (int k = 1; k < area_len; k++) {
            int y = (dir == DOWN) ? (((snake[0].y - 1 + k) % area_len) + 1) : (((snake[0].y - 1 - k + area_len) % area_len) + 1);
            int x = snake[0].x;
            int found = 0;
            for (int s = 1; s < length; s++) {
                if (snake[s].x == x && snake[s].y == y && k < length) { indicator_type = 2; gold_x = x; gold_y = y; found = 1; break; }
            }
            if (found) break;
            for (int b = 0; b < bombCount; b++) if (bombs[b].x == x && bombs[b].y == y) { indicator_type = 2; gold_x = x; gold_y = y; found = 1; break; }
            if (found) break;
            for (int f = 0; f < fruitCount; f++) if (fruits[f].x == x && fruits[f].y == y) { indicator_type = 1; gold_x = x; gold_y = y; found = 1; break; }
            if (found) break;
            for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
                if (movingBombs[mb].length <= 0) continue;
                for (int j = 0; j < movingBombs[mb].length; j++) {
                    if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) {
                        indicator_type = (mb == deathBombIndex) ? 8 : 2;
                        gold_x = x; gold_y = y; found = 1; break;
                    }
                }
                if (found) break;
            }
            if (found) break;
        }
        int line_pair = (indicator_type == 1) ? 6 : (indicator_type == 8 ? 8 : (indicator_type == 2 ? 8 : 4));
        if (has_colors()) attron(COLOR_PAIR(line_pair));
        for (int k = 1; k < area_len; k++) {
            int y = (dir == DOWN) ? (((snake[0].y - 1 + k) % area_len) + 1) : (((snake[0].y - 1 - k + area_len) % area_len) + 1);
            int x = snake[0].x;
            int is_entity = 0;
            for (int s = 1; s < length; s++) if (snake[s].x == x && snake[s].y == y && k < length) { is_entity = 1; break; }
            if (!is_entity) for (int b = 0; b < bombCount && !is_entity; b++) if (bombs[b].x == x && bombs[b].y == y) is_entity = 1;
            if (!is_entity) for (int f = 0; f < fruitCount && !is_entity; f++) if (fruits[f].x == x && fruits[f].y == y) is_entity = 1;
            if (!is_entity) {
                for (int mb = 0; mb < MOVING_BOMB_COUNT && !is_entity; mb++) {
                    if (movingBombs[mb].length <= 0) continue;
                    for (int j = 0; j < movingBombs[mb].length; j++) {
                        if (movingBombs[mb].body[j].x == x && movingBombs[mb].body[j].y == y) { is_entity = 1; break; }
                    }
                }
            }
            if (is_entity) continue;
            if (x == gold_x && y == gold_y) mvaddch(y, x, '+');
            else mvaddch(y, x, base_ch);
        }
        if (has_colors()) attroff(COLOR_PAIR(line_pair));
    }

    if (has_colors()) attron(COLOR_PAIR(1));
    for (i = 0; i < HEIGHT; i++) { mvaddch(i, 0, '#'); mvaddch(i, WIDTH - 1, '#'); }
    for (j = 0; j < WIDTH; j++) { mvaddch(0, j, '#'); mvaddch(HEIGHT - 1, j, '#'); }
    if (has_colors()) attroff(COLOR_PAIR(1));

    for (i = 0; i < length; i++) {
        if (has_colors()) attron(COLOR_PAIR(2));
        if (i == 0 && has_colors()) attron(A_BOLD);
        mvaddch(snake[i].y, snake[i].x, (i == 0) ? 'O' : 'o');
        if (i == 0 && has_colors()) attroff(A_BOLD);
        if (has_colors()) attroff(COLOR_PAIR(2));
    }
    for (int b = 0; b < bombCount; b++) {
        int bomb_on_line = (bombs[b].x == gold_x && bombs[b].y == gold_y && indicator_type == 2);
        if (has_colors()) attron(COLOR_PAIR(7));
        if (bomb_on_line && has_colors()) attron(A_BOLD);
        mvaddch(bombs[b].y, bombs[b].x, 'X');
        if (bomb_on_line && has_colors()) attroff(A_BOLD);
        if (has_colors()) attroff(COLOR_PAIR(7));
    }
    for (int f = 0; f < fruitCount; f++) {
        if (has_colors()) attron(COLOR_PAIR(3));
        int is_on_line = (fruits[f].x == gold_x && fruits[f].y == gold_y && indicator_type == 1);
        if (is_on_line && has_colors()) attron(A_BOLD);
        mvaddch(fruits[f].y, fruits[f].x, '@');
        if (is_on_line && has_colors()) attroff(A_BOLD);
        if (has_colors()) attroff(COLOR_PAIR(3));
    }
    for (int mb = 0; mb < MOVING_BOMB_COUNT; mb++) {
        if (movingBombs[mb].length <= 0) continue;
        int mb_pair = (mb == deathBombIndex) ? 8 : 7;
        if (has_colors()) attron(COLOR_PAIR(mb_pair));
        for (int j = 0; j < movingBombs[mb].length; j++) {
            int on_line = (movingBombs[mb].body[j].x == gold_x && movingBombs[mb].body[j].y == gold_y && (indicator_type == 2 || indicator_type == 8));
            if (on_line && has_colors()) attron(A_BOLD);
            mvaddch(movingBombs[mb].body[j].y, movingBombs[mb].body[j].x, 'X');
            if (on_line && has_colors()) attroff(A_BOLD);
        }
        if (has_colors()) attroff(COLOR_PAIR(mb_pair));
    }
    
    mvprintw(HEIGHT + 1, 0, "Length: %d | Max: %d | Food Count: %d / %d", length, maxLength, fruitCount, MAX_FRUIT_COUNT_VALUE);
    mvprintw(HEIGHT + 2, 0, "Controls: Arrows or WASD. Press 'q' to quit. Space to pause.");
    mvprintw(HEIGHT + 3, 0, paused ? "-- PAUSED --" : "             ");
    mvprintw(HEIGHT + 4, 0, "Food: %d | Bomb: %d | Self-Hit: %d | Steps: %d", fruitEaten, bombHit, selfHit, moveSteps);
    
    if (flash_ticks > 0) {
        int cp = (flash_type == 1) ? 6 : 8;
        if (has_colors()) attron(COLOR_PAIR(cp));
        if (has_colors()) attron(A_BOLD);
        for (int s = 0; s < length; s++) mvaddch(snake[s].y, snake[s].x, (s == 0) ? 'O' : 'o');
        if (has_colors()) attroff(A_BOLD);
        if (has_colors()) attroff(COLOR_PAIR(cp));
        flash_ticks--;
        if (flash_ticks == 0) flash_type = 0;
    }
    refresh();
}

void input() {
    int c = getch();
    switch (c) {
        case KEY_LEFT:  case 'a': case 'A': if (dir != RIGHT) nextDir = LEFT;  break;
        case KEY_RIGHT: case 'd': case 'D': if (dir != LEFT)  nextDir = RIGHT; break;
        case KEY_UP:    case 'w': case 'W': if (dir != DOWN)  nextDir = UP;    break;
        case KEY_DOWN:  case 's': case 'S': if (dir != UP)    nextDir = DOWN;  break;
        case ' ': paused = !paused; break;
        case 'q': case 'Q': nextDir = STOP; break;
        default: break;
    }
}