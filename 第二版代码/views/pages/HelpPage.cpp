/**
 * 文件作用：玩法说明页：显示操作说明，点击「返回主菜单」按钮回去。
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
void help_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData（无特殊字段，只需返回主菜单）
   要用的函数/取数接口：view_goto(PAGE_MAIN_MENU)、audio_play_sfx、peekmessage、EasyX 绘制函数
   用到的宏/枚举：GAME_VERSION、START_GOLD、TUTORIAL_ENEMY_COUNT、TOTAL_LEVELS、LEVEL_TIME_MIN_MS、LEVEL_TIME_MAX_MS、LEVEL_START_HEAL_PERCENT、MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL、UPGRADE_CARD_COUNT、SHOP_ITEM_COUNT、MAX_CRIT_RATE、PAGE_MAIN_MENU
*/
void help_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 settextcolor + outtextxy 写标题和操作说明：
       WASD/方向键移动、按 Esc 或点右上角「暂停」按钮暂停（暂停页用鼠标选：继续游戏/重开本关/商店/设置/返回主菜单）、剧情页按 Enter 跳过、开局有 3 个角色可以选（每个角色固定 1 把初始武器）、选新手会进教程关打 3 只简单小怪（不限时）/选老玩家直接第 1 关、开局送 50 金币、武器自动攻击最近的敌人且无限子弹、鼠标点击页面按钮、击败敌人自动获得经验和金币（无掉落物、无背包，保留 6 格装备栏）、
       升级三选一只能选 1 张（无刷新、无跳过）、强化卡只有攻击力/攻速/生命上限/移速/暴击率/暴击伤害/每秒回复 7 种、商店只卖武器/药品/强化剂/升级武器 4 类且按页签过滤、每件限购一次买完标「已售空」（无商店刷新），商店从暂停页或关卡结算后进入；
       普通关 30~60 秒倒计时：刷完所有波次并清场可提前过关，或倒计时归零且存活也过关，过关不发额外金币，进下一关回 30% 血；第 10 关 Boss 不限时；
       敌人只有近战、远程和 Boss（普通怪放大）；死亡后会自动播放失败鼓励剧情，然后到失败页可回主菜单或重新开始本关。
    2. 说明文字直接写死在代码里就可以。
    3. 画「返回主菜单」按钮，鼠标左键点击 → view_goto(PAGE_MAIN_MENU)。
    */
}