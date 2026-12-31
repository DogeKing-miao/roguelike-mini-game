/**
 * 文件作用：主循环的实现（C++，直接调用 EasyX）：开窗口、每帧推进流程 + 绘制当前页、切页、关窗口。
 */

#include <windows.h>
#include <easyx.h>
#include "GameCore.h"
#include "GameFlow.h"
#include "Rules.h"
#include "../global/Const.h"
#include "../global/GameData.h"
#include "../global/GameRunTimeData.h"
#include "../utils/Audio.h"
#include "../utils/Settings.h"
#include "../views/View.h"

#include "GameCore.h"
#include "GameFlow.h"
#include "../global/Const.h"
#include "../global/GameRunTimeData.h"
#include "../views/View.h"

/* 窗口原来的消息处理函数，我们接管后再转给它 */
static WNDPROC g_oldWndProc = NULL;

/*
    作用：先处理窗口消息：如果收到 WM_CLOSE（点了右上角 X），不直接关窗口，
          只把 runtimeData.isExit 设成 1，让主循环自己收尾退出。
*/
/* 用到的参数/数据：参数 hwnd、message、wParam、lParam；数据 runtimeData.isExit、g_oldWndProc
   要用的函数/取数接口：CallWindowProc
   用到的宏/枚举：WM_CLOSE
*/
static LRESULT CALLBACK game_core_window_proc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CLOSE) {
        runtimeData.isExit = 1;
        return 0;
    }
    return CallWindowProc(g_oldWndProc, hwnd, message, wParam, lParam);
}

/* 作用：开一个 1280×720 的 EasyX 窗口，改标题、接管关闭消息，背景设成米白色 */
/* 用到的参数/数据：无参数；数据 g_oldWndProc
   要用的函数/取数接口：initgraph、SetWindowTextW、GetWindowLongPtrW、SetWindowLongPtrW、setbkcolor
   用到的宏/枚举：WINDOW_WIDTH、WINDOW_HEIGHT、GAME_WINDOW_TITLE、RGB、GWLP_WNDPROC
*/
static void game_core_setup(void) {
    HWND hwnd = initgraph(WINDOW_WIDTH, WINDOW_HEIGHT); /* 创建窗口，拿到窗口句柄 */
    if (hwnd != NULL) {
        SetWindowTextW(hwnd, GAME_WINDOW_TITLE);        /* 改窗口标题 */
        g_oldWndProc = (WNDPROC)GetWindowLongPtr(hwnd, GWLP_WNDPROC); /* 记下原来的窗口处理函数 */
        SetWindowLongPtr(hwnd, GWLP_WNDPROC, (LONG_PTR)game_core_window_proc); /* 换成我们的，用来拦关闭按钮 */
    }
    setbkcolor(RGB(247, 246, 240)); /* 背景色：米白色 */
}

/* 作用：关闭图形窗口 */
/* 用到的参数/数据：无参数
   要用的函数/取数接口：closegraph
*/
static void game_core_end(void) {
    closegraph();
}

/* 作用：游戏主循环：初始化 → 每帧推进流程并画当前页 → 切页 → 控制帧率 → 关窗口 */
/* 用到的参数/数据：参数 initial_page；数据 runtimeData（isExit、currentPage）、previous / frameStart / dlt
   要用的函数/取数接口：data_init、rules_seed(GetTickCount64())、game_runtime_init、game_core_setup、view_goto、view_apply_pending、flow_update、view_draw_current、GetTickCount64、BeginBatchDraw、cleardevice、EndBatchDraw、Sleep
   用到的宏/枚举：PAGE_NONE、HEARTBEAT_MS、WINDOW_WIDTH、WINDOW_HEIGHT
*/
void game_core_start(enum PageId initial_page) {
    struct SettingsData startupSettings;

    if (!data_init()) {
        MessageBoxW(NULL, L"配置表初始化失败，请检查 GameData.cpp 的数据表。", L"肉鸽小游戏", MB_OK | MB_ICONERROR);
        return;
    }
    rules_seed((unsigned int)GetTickCount64());

    /* 声音初始化 + 读取设置；Audio 即使还是空实现，这里也不会崩 */
    audio_init();
    settings_load(&startupSettings);
    audio_set_enabled(startupSettings.musicOn, startupSettings.sfxOn);
    audio_set_volume(startupSettings.musicVolume, startupSettings.sfxVolume);

    game_runtime_init();        /* 共用数据清零 */
    game_core_setup();          /* 开窗口 */
    view_goto(initial_page);    /* 记下第一页 */
    view_apply_pending();       /* 真正切到第一页，并调用它的 enter() */

    unsigned int previous = (unsigned int)GetTickCount64(); /* 上一帧开始的时间（毫秒） */
    while (!runtimeData.isExit && runtimeData.currentPage != PAGE_NONE) {
        unsigned int frameStart = (unsigned int)GetTickCount64(); /* 本帧开始的时间 */
        int dlt = (int)(frameStart - previous);                   /* 两帧之间隔了多少毫秒 */
        previous = frameStart;

        flow_update(dlt);           /* 先推进游戏逻辑（只处理当前阶段） */

        BeginBatchDraw();           /* 开始批量画：先画在内存里，等会儿一起显示 */
        cleardevice();              /* 用背景色擦干净窗口 */
        view_draw_current(dlt);     /* 让当前页面画这一帧、处理输入 */
        EndBatchDraw();             /* 把这一帧真正显示出来 */

        view_apply_pending();       /* 页面里调了 view_goto 的话，这里统一切页 */

        unsigned int cost = (unsigned int)GetTickCount64() - frameStart; /* 这一帧花了多久 */
        if (cost < (unsigned int)HEARTBEAT_MS) {
            Sleep((DWORD)((unsigned int)HEARTBEAT_MS - cost)); /* 不够 16ms 就补睡一会儿 */
        }
    }

    audio_shutdown();
    game_core_end();
}
