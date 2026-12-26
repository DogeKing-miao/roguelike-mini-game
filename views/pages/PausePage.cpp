/**
 * 文件作用：暂停页：显示暂停菜单和放弃确认弹窗，所有按钮都用鼠标点击；战斗页/教程页按 Esc 或点右上角「暂停」按钮进入本页，暂停期间计时也停住。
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

/* 放弃确认弹窗开着吗：1 打开，0 关闭 */
static int abandonDialogVisible = 0;

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；重置本页 static abandonDialogVisible = 0
*/
void pause_page_enter(void) {
    /* TODO: 把 abandonDialogVisible 重置为 0（关闭放弃确认弹窗） */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.phase / pausedFromPhase / level / player.hp / player.gold、runtimeData.settingsOrigin，本页 static abandonDialogVisible
   要用的函数/取数接口：flow_resume、flow_restart_level、flow_open_shop、flow_abandon_game、view_goto(PAGE_TUTORIAL / BATTLE / SHOP / SETTINGS / MAIN_MENU)、audio_play_sfx、peekmessage、EasyX 绘制函数
   用到的宏/枚举：PHASE_TUTORIAL、PAGE_TUTORIAL / BATTLE / SHOP / SETTINGS / MAIN_MENU
*/
void pause_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 先画一层深色遮罩，再画 5 个按钮：「继续游戏」「重开本关」「商店」「设置」「返回主菜单」和状态摘要（不要单独再放功能重复的「放弃本局」按钮）。
    2. 鼠标左键点击按钮：
       - 继续游戏 → flow_resume(); 按 phase 跳回 PAGE_TUTORIAL 或 PAGE_BATTLE
       - 重开本关 → flow_restart_level(); 按 phase 跳回：PHASE_TUTORIAL → PAGE_TUTORIAL，否则 PAGE_BATTLE（玩家、击杀、伤害、用时、累计金币都会回滚到本关开头）
       - 商店 → flow_open_shop(); view_goto(PAGE_SHOP)（逛完点「继续游戏」会回到暂停页）
       - 设置 → runtimeData.settingsOrigin = 1; view_goto(PAGE_SETTINGS)
       - 返回主菜单 → abandonDialogVisible = 1（弹放弃确认框）
    3. abandonDialogVisible 为 1 时：画弹窗、「确认放弃本局并返回主菜单？」「当前进度会丢失，确定吗？」
       和「确定」「取消」按钮，只处理弹窗里的鼠标点击。
    4. 点「确定」→ flow_abandon_game(); view_goto(PAGE_MAIN_MENU)；
       点「取消」→ abandonDialogVisible = 0。
       弹窗打开时不要处理后面的暂停菜单按钮。
    */
}