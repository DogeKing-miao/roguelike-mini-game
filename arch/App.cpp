/**
 * 文件作用：程序入口：一启动就从主菜单开始运行游戏。
 */

#include "controller/GameCore.h"
#include "views/View.h"

/*
    负责人：
    作用：整个程序的入口，程序从这里开始跑。
    怎么用：系统自动调用，不用手动调。
    参数：无。
    返回：0 表示正常结束。
*/
/* 用到的参数/数据：无
   要用的函数/取数接口：game_core_start(PAGE_MAIN_MENU)
   用到的宏/枚举：PAGE_MAIN_MENU（View.h）
*/
int main(void) {
    game_core_start(PAGE_MAIN_MENU);
    return 0;
}
