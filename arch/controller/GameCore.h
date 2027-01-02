/**
 * 文件作用：主循环的声明：对外只提供一个 game_core_start，App.cpp 调它启动游戏。
 */

#pragma once

#include "../views/View.h"

void game_core_start(enum PageId initial_page);
