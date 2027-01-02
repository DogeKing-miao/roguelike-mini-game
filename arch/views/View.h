/**
 * 文件作用：页面切换的声明：定义所有页面编号 PageId，声明“请求切页、执行切页、画当前页”三个函数。
 */

#pragma once

/*
    页面编号：同一时间只显示一个页面，切页其实就是换这个编号。
    以后加新页面：这里加一个 PAGE_XXX，再到 View.cpp 的两个 switch 各加一行，最后在 pages 文件夹加一个 cpp。
*/
enum PageId {
    PAGE_NONE = 0,          /* 没有页面 */
    PAGE_MAIN_MENU,         /* P1 主菜单 */
    PAGE_PLAYER_MODE,       /* P2 新手/老玩家选择 */
    PAGE_CHARACTER_SELECT,  /* P3 角色选择 */
    PAGE_HELP,              /* P4 玩法说明 */
    PAGE_STORY,             /* P5 剧情 */
    PAGE_TUTORIAL,          /* P6 教程关 */
    PAGE_BATTLE,            /* P7 战斗 */
    PAGE_UPGRADE,           /* P8 升级三选一 */
    PAGE_SHOP,              /* P9 商店 */
    PAGE_LEVEL_RESULT,      /* P10 关卡结算 */
    PAGE_PAUSE,             /* P11 暂停 */
    PAGE_DEFEAT,            /* P12 失败结算 */
    PAGE_VICTORY,           /* P13 胜利结算 */
    PAGE_SETTINGS,          /* P14 设置 */
    PAGE_TEAM               /* P15 团队介绍 */
};

/*
    负责人：
    作用：请求去某一页：只把目标记到 runtimeData.nextPage，不会马上切。
    怎么用：页面里想跳转就调用；同一帧调多次以最后一次为准。
    参数：page - 目标页面编号。
    返回：无。
*/
void view_goto(enum PageId page);

/*
    负责人：
    作用：真正切页：如果 nextPage 有值，就把 currentPage 换成它，并调用新页面的 enter()。
    怎么用：GameCore 启动时和每帧末尾自动调用，页面不用自己调。
    参数：无。
    返回：无。
*/
void view_apply_pending(void);

/*
    负责人：
    作用：画当前页面：根据 currentPage 找到对应页面，调用它的 draw(dlt)。
    怎么用：GameCore 每帧调用；调用前已经清好屏，调用后统一刷新显示。
    参数：dlt - 这一帧过了多少毫秒。
    返回：无。
*/
void view_draw_current(int dlt);