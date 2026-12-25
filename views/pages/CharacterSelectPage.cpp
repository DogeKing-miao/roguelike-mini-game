/**
 * 文件作用：角色选择页：用鼠标点角色卡，再点「确认」开始游戏（每个角色固定带 1 把初始武器，不选武器）。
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

/* 当前选中的角色下标（鼠标点角色卡改它） */
static int selectedIndex = 0;

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；重置本页 static selectedIndex = 0
*/
void character_select_page_enter(void) {
    /* TODO: 把 selectedIndex 重置为 0（默认选中 0 号角色） */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 data_character_count / data_get_character(i)、data_get_weapon(initWeaponId)，本页 static selectedIndex；写 runtimeData.selectedCharacterId
   要用的函数/取数接口：flow_start_new_game(selectedCharacterId, wantTutorial)、view_goto(PAGE_STORY / PAGE_MAIN_MENU)、audio_play_sfx、swprintf、peekmessage、EasyX 绘制函数
   用到的宏/枚举：MAX_CHARACTERS、MAX_NAME_LEN、MAX_TEXT_LEN、CharacterDef、WeaponDef、PAGE_STORY、PAGE_MAIN_MENU
*/
void character_select_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 data_get_character 查角色表（一共 3 个角色，编号 0~2），用 solidrectangle / rectangle 画角色卡，用 outtextxy 写角色名、属性、简介，以及该角色固定带的那把初始武器名字（character->initWeaponId 查武器表），选中的卡换个颜色。
    2. 鼠标左键点击角色卡：把 selectedIndex 改成这张卡的角色下标（不用选武器，每个角色只有 1 把初始武器）。
    3. 鼠标左键点击「确认」按钮：
       - 把选中编号写进 runtimeData.selectedCharacterId；
       - 调 flow_start_new_game(runtimeData.selectedCharacterId, runtimeData.wantTutorial)；
       - view_goto(PAGE_STORY) 去看开场剧情。
    4. 鼠标左键点击「返回」按钮：view_goto(PAGE_MAIN_MENU)。
    */
}