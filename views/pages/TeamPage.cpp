/**
 * 文件作用：团队介绍页：显示项目名、版本、成员分工和致谢，点击按钮返回主菜单。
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
void team_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 GAME_VERSION、data_team_count / data_get_team_member(i)
   要用的函数/取数接口：view_goto(PAGE_MAIN_MENU)、audio_play_sfx、peekmessage、EasyX 绘制函数
   用到的宏/枚举：MAX_TEAM_MEMBERS、MAX_NAME_LEN、GAME_VERSION、PAGE_MAIN_MENU、TeamMemberDef.name / duty
*/
void team_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 outtextxy 分行写项目名、版本号 GAME_VERSION、团队成员和分工、致谢
       （成员名单以后填在代码里，或者用 data_get_team_member 从团队表读）。
    2. 画「返回主菜单」按钮，鼠标左键点击 → view_goto(PAGE_MAIN_MENU)。
    */
}