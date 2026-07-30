/**
* @brief	扫雷的核心程序头文件
* @date		2026-07-25
 ____                                             |
/    \           ___            ___    __    __   | ___    ___     __
|       |    |  /   \  |    |  /   \  /  \  /  \  |/   \  /   \  |/
|       |    |  |      |    |  |      |   \/   |  |    |  |---/  |
\____/  \____/  \___/  \____/  \___/  |        |  \____/  \____  |
                        -Cucumber-
*/

#pragma once

#include <graphics.h>
#include <time.h>
#include <stdio.h>

// 宏定义
#define MAP_SIZE	10
#define PX_0		64
#define WIN_SIZE	MAP_SIZE*PX_0
#define MINE_NUM	10

// 全局变量声明
extern HWND hwnd;

// 函数声明
void Game();
int play(int Map[][MAP_SIZE+2]);
void drawMap(int Map[MAP_SIZE + 2][MAP_SIZE + 2], IMAGE* img);
void gridUnfold(int Map[][MAP_SIZE + 2], int x, int y);

