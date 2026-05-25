// config.h
#ifndef CONFIG_H
#define CONFIG_H

#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// 地图设置
#define WIDTH 120               // 宽
#define HEIGHT 25               // 高
#define MAX_LENGTH (WIDTH * HEIGHT)
#define INITIAL_DELAY 150000    // 初始延迟
#define FRUIT_PERMILLE 2        // 食物占可用面积的千分比
#define BOMB_PERMILLE 10        // 静态炸弹占可用面积的千分比
#define BOMB_RESET_PERCENT 20   // 吃到食物时随机重置炸弹位置的百分比
#define FLASH_TICKS 4           // 闪烁持续帧数
#define INITIAL_SNAKE_LENGTH 6  // 初始身体长度

// 敌人设置
#define MOVING_BOMB_COUNT 10                     // 移动炸弹数量
#define MOVING_BOMB_MAX_LEN 30                   // 移动炸弹最大长度
#define SINGLE_BOMB_PERCENT 20                   // 长度为1的移动炸弹百分比
#define TURN_PERCENT 20                          // 非长度为1移动炸弹每帧转弯概率（%）
#define MIN_DIST_FROM_SNAKE 20                   // 移动炸弹重生时距离蛇身的最小曼哈顿距离
#define BOMB_TARGETING_DISTANCE 3                // 移动炸弹瞄准蛇头前的距离（格数）
#define BOOM_RANDOM_TURN_TO_PLAYER 80            // 移动炸弹在随机转向时，优先转向玩家的概率（%）
#define FORCED_TURN_WHEN_PLAYER_NEAR_PERCENT 100 // 前方有玩家身体时的强制转向概率（%）
#define VERTICAL_TURN_BALANCE_THRESHOLD 0        // 当跨度差异 ≤ 阈值时，有概率优先选择纵向
#define VERTICAL_TURN_PROBABILITY 75             // 当距离差异小于阈值时选择纵向的概率（%）
#define DEATH_BOMB_CONVERSION_PERMILLE 5         // 死亡炸弹随机转换千分比

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point body[MAX_LENGTH];
    int length;             
    int dir;             
} MovingBomb;


enum eDirection { STOP = 0, UP, DOWN, LEFT, RIGHT };

#endif // CONFIG_H