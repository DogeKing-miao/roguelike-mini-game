/**
 * 文件作用：页面切换的实现：记下要去的页面、真正切页（调用新页 enter），并按当前页编号调用对应页面的 draw。
 */

#include <windows.h>
#include <string.h>
#include "View.h"
#include "Pages.h"
#include "../global/GameRunTimeData.h"

/* 作用：按页面编号调用对应页面的 enter()，把这一页的状态恢复成初始值 */
/* 用到的参数/数据：参数 page（PageId）；调用 15 个页面的 *_page_enter 函数
   要用的函数/取数接口：main_menu_page_enter、player_mode_page_enter、character_select_page_enter、help_page_enter、story_page_enter、tutorial_page_enter、battle_page_enter、upgrade_page_enter、shop_page_enter、level_result_page_enter、pause_page_enter、defeat_page_enter、victory_page_enter、settings_page_enter、team_page_enter
   用到的宏/枚举：PAGE_MAIN_MENU ~ PAGE_TEAM（View.h）
*/
static void view_enter_page(enum PageId page) {
    switch (page) {
    case PAGE_MAIN_MENU:
        main_menu_page_enter();
        break;
    case PAGE_PLAYER_MODE:
        player_mode_page_enter();
        break;
    case PAGE_CHARACTER_SELECT:
        character_select_page_enter();
        break;
    case PAGE_HELP:
        help_page_enter();
        break;
    case PAGE_STORY:
        story_page_enter();
        break;
    case PAGE_TUTORIAL:
        tutorial_page_enter();
        break;
    case PAGE_BATTLE:
        battle_page_enter();
        break;
    case PAGE_UPGRADE:
        upgrade_page_enter();
        break;
    case PAGE_SHOP:
        shop_page_enter();
        break;
    case PAGE_LEVEL_RESULT:
        level_result_page_enter();
        break;
    case PAGE_PAUSE:
        pause_page_enter();
        break;
    case PAGE_DEFEAT:
        defeat_page_enter();
        break;
    case PAGE_VICTORY:
        victory_page_enter();
        break;
    case PAGE_SETTINGS:
        settings_page_enter();
        break;
    case PAGE_TEAM:
        team_page_enter();
        break;
    case PAGE_NONE:
    default:
        break;
    }
}

/* 作用：请求切页：只把目标记到 nextPage，等主循环统一处理 */
/* 用到的参数/数据：参数 page；写 runtimeData.nextPage
   要用的函数/取数接口：只在下一帧由 view_apply_pending 真正切页
   用到的宏/枚举：PageId（PAGE_*）
*/
void view_goto(enum PageId page) {
    runtimeData.nextPage = page;
}

/* 作用：真正切页：把 nextPage 换成 currentPage，并调用新页面的 enter() */
/* 用到的参数/数据：无参数；读/写 runtimeData.nextPage、runtimeData.currentPage
   要用的函数/取数接口：view_enter_page
   用到的宏/枚举：PAGE_NONE
*/
void view_apply_pending(void) {
    if (runtimeData.nextPage == PAGE_NONE) {
        return;
    }
    runtimeData.currentPage = runtimeData.nextPage;
    runtimeData.nextPage = PAGE_NONE;
    view_enter_page(runtimeData.currentPage);
}

/* 作用：画当前页面：按 currentPage 调用对应页面的 draw(dlt) */
/* 用到的参数/数据：参数 dlt；读 runtimeData.currentPage
   要用的函数/取数接口：15 个页面的 *_page_draw(dlt) 函数
   用到的宏/枚举：PAGE_MAIN_MENU ~ PAGE_TEAM（View.h）
*/
void view_draw_current(int dlt) {
    switch (runtimeData.currentPage) {
    case PAGE_MAIN_MENU:
        main_menu_page_draw(dlt);
        break;
    case PAGE_PLAYER_MODE:
        player_mode_page_draw(dlt);
        break;
    case PAGE_CHARACTER_SELECT:
        character_select_page_draw(dlt);
        break;
    case PAGE_HELP:
        help_page_draw(dlt);
        break;
    case PAGE_STORY:
        story_page_draw(dlt);
        break;
    case PAGE_TUTORIAL:
        tutorial_page_draw(dlt);
        break;
    case PAGE_BATTLE:
        battle_page_draw(dlt);
        break;
    case PAGE_UPGRADE:
        upgrade_page_draw(dlt);
        break;
    case PAGE_SHOP:
        shop_page_draw(dlt);
        break;
    case PAGE_LEVEL_RESULT:
        level_result_page_draw(dlt);
        break;
    case PAGE_PAUSE:
        pause_page_draw(dlt);
        break;
    case PAGE_DEFEAT:
        defeat_page_draw(dlt);
        break;
    case PAGE_VICTORY:
        victory_page_draw(dlt);
        break;
    case PAGE_SETTINGS:
        settings_page_draw(dlt);
        break;
    case PAGE_TEAM:
        team_page_draw(dlt);
        break;
    case PAGE_NONE:
    default:
        break;
    }
}
