/**
 * 文件作用：胜利结算页：显示通关成绩，用鼠标点「回主菜单」或「查看结局」。
 */

#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../global/GameState.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；本页没有 static 状态需要重置
*/
void victory_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.result.elapsedMs / totalKills / goldGot / score / rating、runtimeData.game.phase
   要用的函数/取数接口：flow_abandon_game、story_page_set_id(STORY_ID_VICTORY)、view_goto(PAGE_MAIN_MENU / PAGE_STORY)、audio_play_sfx、peekmessage、swprintf、EasyX 绘制函数
   用到的宏/枚举：STORY_ID_VICTORY、PAGE_MAIN_MENU、PAGE_STORY
*/
void victory_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 从 runtimeData.game.result 读通关数据（总用时、击杀、金币、得分、评级），用 outtextxy 分行写出来。
    2. 画两个按钮，鼠标左键点击：
       - 「回主菜单」→ flow_abandon_game(); view_goto(PAGE_MAIN_MENU)
       - 「查看结局」→ story_page_set_id(STORY_ID_VICTORY); view_goto(PAGE_STORY)
    */
}