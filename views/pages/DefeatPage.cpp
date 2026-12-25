/**
 * 文件作用：失败结算页：显示失败成绩，用鼠标点「回主菜单」或「重新开始本关」（失败鼓励剧情在死亡时已自动播过，本页不再放剧情按钮）。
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
void defeat_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.result.levelReached / totalKills / goldGot / elapsedMs / score / rating、runtimeData.game.phase
   要用的函数/取数接口：flow_abandon_game、flow_restart_level、view_goto(PAGE_MAIN_MENU / PAGE_TUTORIAL / PAGE_BATTLE)、audio_play_sfx、peekmessage、swprintf、EasyX 绘制函数
   用到的宏/枚举：PHASE_TUTORIAL、PAGE_MAIN_MENU / TUTORIAL / BATTLE
*/
void defeat_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 从 runtimeData.game.result 读失败数据（到达关卡、击杀、金币、用时、得分、评级），用 outtextxy 分行写出来。
    2. 画两个按钮（注意错开 y 坐标不要重叠），鼠标左键点击：
       - 「回主菜单」→ flow_abandon_game(); view_goto(PAGE_MAIN_MENU)
       - 「重新开始本关」→ flow_restart_level(); 按 phase 跳回：PHASE_TUTORIAL → PAGE_TUTORIAL，否则 PAGE_BATTLE
       （失败鼓励剧情不是本页按钮：玩家死亡时自动进入剧情页播完，再回到本页，所以这里只放这两个按钮）
    */
}