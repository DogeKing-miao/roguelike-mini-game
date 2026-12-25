/**
 * 文件作用：新老玩家选择页：开始游戏后先让玩家选「我是新手」还是「我是老玩家」；新手开场剧情后进教程关，老玩家直接进第 1 关。
 */

#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；本页没有 static 状态需要重置
*/
void player_mode_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；写 runtimeData.wantTutorial（1 新手 / 0 老玩家）
   要用的函数/取数接口：view_goto(PAGE_CHARACTER_SELECT / PAGE_MAIN_MENU)、audio_play_sfx、peekmessage、EasyX 绘制函数
   用到的宏/枚举：PAGE_CHARACTER_SELECT、PAGE_MAIN_MENU
*/
void player_mode_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 settextcolor + outtextxy 写标题「你是新手还是老玩家？」，再用 solidrectangle / rectangle 画三个按钮：
       「我是新手（先打教程关）」「我是老玩家（直接第 1 关）」「返回」。
    2. 只处理鼠标左键点击：
       - 点「我是新手」→ runtimeData.wantTutorial = 1; view_goto(PAGE_CHARACTER_SELECT)
       - 点「我是老玩家」→ runtimeData.wantTutorial = 0; view_goto(PAGE_CHARACTER_SELECT)
       - 点「返回」→ view_goto(PAGE_MAIN_MENU)
    */
}