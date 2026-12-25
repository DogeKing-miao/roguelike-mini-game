/**
 * 文件作用：关卡结算页：显示本关成绩，点击「继续」按钮后由流程决定下一步。
 */

#include <stdio.h>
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
void level_result_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.level / levelKillCount / levelTimeMs / levelGoldGained / phase
   要用的函数/取数接口：flow_confirm_level_result、view_goto(PAGE_UPGRADE / SHOP / BATTLE / VICTORY)、audio_play_sfx、peekmessage、swprintf、EasyX 绘制函数
   用到的宏/枚举：TOTAL_LEVELS、PHASE_UPGRADE / SHOP / BATTLE / VICTORY
*/
void level_result_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 从 runtimeData.game 读本关数据（level、levelKillCount、levelTimeMs、levelGoldGained 等，注明过关不发额外金币奖励，金币来自击杀），
       用 outtextxy 一行一行写出来。
    2. 画「继续」按钮，鼠标左键点击 → flow_confirm_level_result()。
    3. 再看 runtimeData.game.phase 跳页：
       PHASE_UPGRADE → PAGE_UPGRADE；PHASE_SHOP → PAGE_SHOP；
       PHASE_BATTLE → PAGE_BATTLE；PHASE_VICTORY → PAGE_VICTORY。
    */
}