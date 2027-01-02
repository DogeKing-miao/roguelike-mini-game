/**
 * 文件作用：教程关页面：显示当前教程提示和小怪进度，键盘移动角色，鼠标可点右上角「暂停」按钮和「跳过」按钮，Esc 也能暂停；教程关只有几只简单小怪，不限时。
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
void tutorial_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面，处理键盘移动和鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.tutorial.step、levelKillCount、phase
   要用的函数/取数接口：data_get_tutorial_step(step)、flow_move_player(dirX, dirY, dlt)、flow_pause、flow_tutorial_skip、view_goto(PAGE_PAUSE / PAGE_BATTLE / PAGE_STORY)、audio_play_sfx、peekmessage、GetAsyncKeyState(WASD/方向键/Esc)、EasyX 绘制函数
   用到的宏/枚举：TUTORIAL_ENEMY_COUNT、TUTORIAL_STEP_MOVE / ATTACK / REWARD / CLEAR、PHASE_DEFEAT、PAGE_PAUSE / BATTLE / STORY
*/
void tutorial_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 从 runtimeData.game.tutorial 读当前 step，用 data_get_tutorial_step 查提示文字，
       再用 outtextxy 写标题、当前步骤提示、小怪进度（runtimeData.game.levelKillCount / TUTORIAL_ENEMY_COUNT），
       并画右上角「暂停」按钮和「跳过」按钮（不画「商店」按钮，商店放在暂停页里：暂停后从暂停页点「商店」）。
       教程关不限时，本页不要画倒计时。
    2. 键盘输入：按 WASD 或方向键得到 dirX、dirY（-1 / 0 / 1），
       调用 flow_move_player(dirX, dirY, dlt)；没按键就传 0, 0；
       按 Esc（WM_KEYDOWN, VK_ESCAPE）→ flow_pause(); view_goto(PAGE_PAUSE)。
       武器会自动攻击最近的敌人，本页不用写攻击输入。
    3. 鼠标左键点右上角「暂停」按钮 → flow_pause(); view_goto(PAGE_PAUSE)（和 Esc 两种方式都能暂停）。
       鼠标左键点「跳过」按钮 → flow_tutorial_skip()；然后 view_goto(PAGE_BATTLE)。
    4. 如果 runtimeData.game.tutorial.done 为 1，也跳去 PAGE_BATTLE；如果 phase 变成 PHASE_DEFEAT，跳 PAGE_STORY 自动播失败鼓励剧情。
    */
}