/**
 * 文件作用：升级页：显示三张强化卡，用鼠标点卡片三选一（没有刷新，也没有跳过）。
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
void upgrade_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.upgrade.cardIds / selectedIndex、runtimeData.game.player.gold、runtimeData.game.phase
   要用的函数/取数接口：data_get_upgrade(cardId)、flow_select_upgrade(cardIndex)、view_goto(PAGE_TUTORIAL / BATTLE / SHOP / VICTORY)、audio_play_sfx、peekmessage、EasyX 绘制函数
   用到的宏/枚举：UPGRADE_CARD_COUNT、MAX_NAME_LEN、MAX_TEXT_LEN、PHASE_TUTORIAL / BATTLE / SHOP / VICTORY
*/
void upgrade_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 从 runtimeData.game.upgrade.cardIds 读 3 张卡的编号，用 data_get_upgrade 查名字和说明；
       用 solidrectangle / rectangle 画三张卡，用 outtextxy 写名字、说明和当前金币数；
       只画 3 张卡，不要画刷新按钮，也不要画跳过按钮（升级只能三选一）。
    2. 鼠标左键点击某张卡的「选择」按钮 → flow_select_upgrade(卡片下标 0~2)。
    3. 操作完看 runtimeData.game.phase 跳页：
       PHASE_TUTORIAL → PAGE_TUTORIAL；PHASE_BATTLE → PAGE_BATTLE；PHASE_SHOP → PAGE_SHOP；PHASE_VICTORY → PAGE_VICTORY。
    */
}