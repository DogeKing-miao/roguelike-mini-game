/**
 * 文件作用：15 个页面的函数声明集中放这里：每个页面只需要写 enter（进入时重置）和 draw（每帧画图+处理输入）。
 *
 * 操作约定：
 * - 非战斗页面：所有按钮都用鼠标左键点击，不写 Enter / Esc / 方向键选菜单这类键盘操作。
 * - 战斗页和教程页：只用键盘 WASD 或方向键移动；武器每帧自动攻击射程内最近的敌人，不用鼠标瞄准，也没有攻击键。
 * - 战斗页和教程页的鼠标只负责点击右上角「暂停」和教程页「跳过」这类按钮，不负责瞄准或攻击。
 */

#pragma once

/* P1 主菜单 */
void main_menu_page_enter(void);
void main_menu_page_draw(int dlt);

/* P2 新手/老玩家选择 */
void player_mode_page_enter(void);
void player_mode_page_draw(int dlt);

/* P3 角色选择 */
void character_select_page_enter(void);
void character_select_page_draw(int dlt);

/* P4 玩法说明 */
void help_page_enter(void);
void help_page_draw(int dlt);

/* P5 剧情：额外可以设置播哪段剧情 */
void story_page_enter(void);
void story_page_draw(int dlt);
void story_page_set_id(int storyId);

/* P6 教程关 */
void tutorial_page_enter(void);
void tutorial_page_draw(int dlt);

/* P7 战斗 */
void battle_page_enter(void);
void battle_page_draw(int dlt);

/* P8 升级三选一 */
void upgrade_page_enter(void);
void upgrade_page_draw(int dlt);

/* P9 商店 */
void shop_page_enter(void);
void shop_page_draw(int dlt);

/* P10 关卡结算 */
void level_result_page_enter(void);
void level_result_page_draw(int dlt);

/* P11 暂停 */
void pause_page_enter(void);
void pause_page_draw(int dlt);

/* P12 失败结算 */
void defeat_page_enter(void);
void defeat_page_draw(int dlt);

/* P13 胜利结算 */
void victory_page_enter(void);
void victory_page_draw(int dlt);

/* P14 设置 */
void settings_page_enter(void);
void settings_page_draw(int dlt);

/* P15 团队介绍 */
void team_page_enter(void);
void team_page_draw(int dlt);