/**
 * 文件作用：全局共用数据 runtimeData 的定义，以及“启动清零、请求退出”两个小函数。
 */

#include <string.h>

#include "GameRunTimeData.h"

/* 全局只有这一份的共用数据 */
struct GameRunTimeData runtimeData;

/* 作用：启动时把共用数据全部清 0 */
/* 用到的参数/数据：无参数；清零全局 runtimeData
   要用的函数/取数接口：memset
   用到的宏/枚举：PAGE_NONE（View.h）
*/
void game_runtime_init(void) {
    memset(&runtimeData, 0, sizeof(runtimeDate));
    memset(&runtimeData, 0, sizeof(runtimeData));
}

/* 作用：请求退出游戏，只把退出标志设成 1 */
/* 用到的参数/数据：无参数；写 runtimeData.isExit = 1
*/
void game_runtime_request_exit(void) {
    runtimeData.isExit = 1;
}
