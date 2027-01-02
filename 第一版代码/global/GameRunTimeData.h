/**
 * 文件作用：整个程序公用的数据（runtimeData）：是否退出、新人/老玩家选择、选了哪个角色、设置页从哪来、当前页/下一页，以及这一局的 GameState。
 */

#pragma once

#include "GameState.h"
#include "../views/View.h"


/*
    这块“大家共用的白板”只有一份：
    页面只读里面的 game 来画界面；要改游戏状态就调用 flow_* 函数，不要自己直接改。
*/
struct GameRunTimeData {
    int isExit;                     /* 要不要退出：0 继续，1 准备退出 */
    int wantTutorial;               /* 新老玩家选择：1 新手（开场剧情后进教程关）；0 老玩家（直接进第 1 关） */
    int selectedCharacterId;        /* 角色选择页选的角色编号（每个角色固定带 1 把初始武器，不用选武器） */
    int settingsOrigin;             /* 设置页从哪来：0 主菜单，1 暂停页 */
    enum PageId currentPage;        /* 现在显示哪一页 enum枚举*/
    enum PageId nextPage;           /* 下一页去哪；view_goto() 写这里 */
    struct GameState game;          /* 这一局的所有数据 */
};

/* 全局唯一的一份运行时数据，定义在 GameRunTimeData.cpp */
extern struct GameRunTimeData runtimeData;

/*
    负责人：tutu
    作用：启动时把共用数据全部清零，并把页面设成“没有页面”。
    怎么用：GameCore.cpp 启动时调用一次。
    参数：无。
    返回：无。
*/
void game_runtime_init(void);

/*
    负责人：tutu
    作用：请求退出游戏：只把 isExit 设成 1。
    怎么用：点窗口右上角 X 或退出弹窗点“确定”时调用。
    参数：无。
    返回：无。
*/
void game_runtime_request_exit(void);
