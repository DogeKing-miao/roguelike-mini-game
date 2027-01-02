/**
 * 文件作用：战斗页：画战场和状态栏；键盘 WASD/方向键移动，鼠标可点右上角「暂停」按钮，Esc 也能暂停，武器自动攻击。
 */

#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../controller/Rules.h"
#include "../../utils/Audio.h"

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；本页没有 static 状态需要重置
*/
void battle_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面，处理键盘移动和鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.player / enemies[] / bullets[] / level / levelRemainMs / wavesSpawned / isBossLevel / phase
   要用的函数/取数接口：data_get_level(level)、data_get_enemy(enemy.typeId)、flow_move_player(dirX, dirY, dlt)、flow_pause、view_goto(PAGE_PAUSE / PAGE_UPGRADE / PAGE_SHOP / PAGE_LEVEL_RESULT / PAGE_STORY / PAGE_VICTORY)、audio_play_sfx、peekmessage、GetAsyncKeyState(WASD/方向键/Esc)、EasyX 绘制函数
   用到的宏/枚举：MAX_ENEMIES、MAX_BULLETS、WINDOW_WIDTH、WINDOW_HEIGHT、TOTAL_LEVELS、MAX_WEAPON_SLOTS、ENEMY_KIND_*、PHASE_PAUSE / UPGRADE / SHOP / LEVEL_RESULT / DEFEAT / VICTORY
*/
void battle_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 从 runtimeData.game 读数据来画：
       - 用 setfillcolor + solidrectangle 画背景和状态栏底框；
       - 用 setfillcolor + fillcircle / setlinecolor + circle 画玩家和敌人（按 typeId 给不同颜色：近战、远程、Boss 分开配色，Boss 画大一点）；
       - 用 setfillcolor + solidrectangle / setlinecolor + line 画子弹；
       - 用 settextcolor + outtextxy 写血量、经验、金币、关卡、武器栏和计时；普通关计时旁边写上波次进度（wavesSpawned / 关卡表 totalWaves），Boss 关写「不限时」；
       右上角画一个「暂停」按钮（不画「商店」按钮，商店从暂停页点进去）。两种暂停方式都能用：按 Esc 或鼠标点这个「暂停」按钮。
       击败敌人后经验和金币会直接加到玩家身上，不用画掉落物，也没有道具栏/背包。
    2. 输入：
       - 键盘 WASD 或方向键 → 算 dirX、dirY（-1 / 0 / 1）→ flow_move_player(dirX, dirY, dlt)；
       - 键盘 Esc（WM_KEYDOWN, VK_ESCAPE）→ flow_pause(); view_goto(PAGE_PAUSE)；
       - 鼠标左键点右上角「暂停」按钮 → flow_pause(); view_goto(PAGE_PAUSE)；
       进暂停页后用鼠标选继续/重开/商店/设置/返回主菜单。
       武器由 flow_update 里的 player_weapons_update 每帧自动找最近敌人开火，
       本页不要写攻击键，也不要用鼠标瞄准。
    3. 每帧最后看 runtimeData.game.phase 跳页：
       PHASE_PAUSE → PAGE_PAUSE；PHASE_UPGRADE → PAGE_UPGRADE；PHASE_SHOP → PAGE_SHOP；PHASE_LEVEL_RESULT → PAGE_LEVEL_RESULT；
       PHASE_DEFEAT → PAGE_STORY（自动播失败鼓励剧情，播完由 StoryPage 跳失败页）；PHASE_VICTORY → PAGE_VICTORY。
    4. 本页不要直接改 runtimeData.game 里的数值，只通过 flow_* 函数操作。
    */
}