/**
 * 文件作用：主菜单：显示 5 个按钮和退出确认弹窗，所有操作都用鼠标点击。
 */

#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

/* 退出确认弹窗开着吗：1 打开，0 关闭 */
static int exitDialogVisible = 0;

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；重置本页 static exitDialogVisible = 0
*/
void main_menu_page_enter(void) {
    /* TODO: 把 exitDialogVisible 重置为 0（关闭退出确认弹窗） */
    exitDialogVisible = 0;
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game、runtimeData.settingsOrigin、runtimeData.nextPage，本页 static exitDialogVisible
   要用的函数/取数接口：view_goto、game_runtime_request_exit、audio_play_sfx("res/sounds/click.wav")、peekmessage、EasyX 绘制函数
   用到的宏/枚举：GAME_VERSION、WINDOW_WIDTH、WINDOW_HEIGHT、PAGE_MAIN_MENU、PAGE_PLAYER_MODE、PAGE_SETTINGS、PAGE_HELP、PAGE_TEAM
*/
void main_menu_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 settextcolor + outtextxy 写标题、版本号 GAME_VERSION 和底部提示。
    2. 用 setfillcolor + solidrectangle 画按钮底色，用 setlinecolor + rectangle 画边框，
       再用 outtextxy 写 5 个按钮：「开始游戏」「设置」「玩法说明」「团队介绍」「退出游戏」。
       文字想居中，可以用 textwidth / textheight 算坐标。
    3. 输入只处理鼠标左键点击：用 EasyX 的 peekmessage(&msg, EX_MOUSE) 取鼠标消息，
       msg.message == WM_LBUTTONDOWN 时，用 msg.x、msg.y 判断点中了哪个按钮矩形：
       - 开始游戏 → view_goto(PAGE_PLAYER_MODE)（先选新手还是老玩家）
       - 设置 → runtimeData.settingsOrigin = 0; view_goto(PAGE_SETTINGS)
       - 玩法说明 → view_goto(PAGE_HELP)
       - 团队介绍 → view_goto(PAGE_TEAM)
       - 退出游戏 → exitDialogVisible = 1
    4. exitDialogVisible 为 1 时：先画一层深色遮罩，再画居中的弹窗、「确认退出游戏？」和「确定」「取消」按钮。
    5. 弹窗打开时只处理弹窗里的鼠标点击：
       点「确定」→ game_runtime_request_exit()；点「取消」→ exitDialogVisible = 0。
    */
<<<<<<< Updated upstream
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
=======
    int screenW = WINDOW_WIDTH;
    int screenH = WINDOW_HEIGHT;
>>>>>>> Stashed changes
    initgraph(screenW, screenH, EX_SHOWCONSOLE);
    BeginBatchDraw();
    ExMessage msg;
    int running = 1;
    while (running) {
        cleardevice();
        setbkmode(TRANSPARENT);
        settextcolor(WHITE);
        settextstyle(192, 0, _T("微软雅黑"));
        int textW = textwidth(L"肉鸽游戏");
        int x = 0 + (screenW - textW) / 2;
        outtextxy(x, 100, L"肉鸽游戏");
        settextstyle(32, 0, _T("微软雅黑"));
        outtextxy(screenW - 150, screenH - 200, L"dev1.0.0");
        setfillcolor(WHITE);
        solidrectangle(x + 96, 400, 850, 470);
        solidrectangle(x + 96, 500, 850, 570);
        solidrectangle(x + 96, 600, 850, 670);
        solidrectangle(x + 96, 700, 850, 770);
        solidrectangle(x + 96, 800, 850, 870);
        settextstyle(48, 0, _T("微软雅黑"));
        settextcolor(BLACK);
        outtextxy(x + 128, 400, L"开始游戏");
        outtextxy(x + 128, 500, L"设置");
        outtextxy(x + 128, 600, L"玩法说明");
        outtextxy(x + 128, 700, L"团队介绍");
        outtextxy(x + 128, 800, L"退出游戏");
        if (exitDialogVisible) {
            setfillcolor(BLACK);
            solidrectangle(0, 0, screenW, screenH);
            setfillcolor(WHITE);
            solidrectangle(screenW / 4, screenH / 4, screenW / 4 * 3, screenH / 4 * 3);
            settextstyle(48, 0, _T("微软雅黑"));
            settextcolor(BLACK);
            outtextxy(screenW / 2 - 96, 400, L"确认退出游戏？");
            settextcolor(WHITE);
            setfillcolor(BLACK);
            solidrectangle(screenW / 2 - 300, 600, screenW / 2 - 100, 670);
            setfillcolor(BLACK);
            solidrectangle(screenW / 2 + 100, 600, screenW / 2 + 300, 670);
            outtextxy(screenW / 2 - 288, 600, L"确定");
            outtextxy(screenW / 2 + 128, 600, L"取消");


        }
        FlushBatchDraw();
        Sleep(16);
        while (peekmessage(&msg, EX_MOUSE)) {
            if (msg.message != WM_LBUTTONDOWN) continue;
            if (exitDialogVisible) {
                if (msg.message == WM_LBUTTONDOWN && msg.x > screenW / 2 - 300 && msg.x < screenW / 2 - 100 &&
                    msg.y > 600 && msg.y < 670) {

                    game_runtime_request_exit();
                }
                else if (msg.message == WM_LBUTTONDOWN && msg.x > screenW / 2 + 100 && msg.x < screenW / 2 + 300 &&
                    msg.y > 600 && msg.y < 670)
                    exitDialogVisible = 0;
            }
            else {
                if (msg.message == WM_LBUTTONDOWN && msg.x > x + 96 && msg.x < 850 &&
                    msg.y > 400 && msg.y < 470) {
                    view_goto(PAGE_PLAYER_MODE);
                }

                else if (msg.message == WM_LBUTTONDOWN && msg.x > x + 96 && msg.x < 850 &&
                    msg.y > 500 && msg.y < 570)
                {
                    runtimeData.settingsOrigin = 0;
                    view_goto(PAGE_SETTINGS);
                }
                else if (msg.message == WM_LBUTTONDOWN && msg.x > x + 96 && msg.x < 850 &&
                    msg.y > 600 && msg.y < 670)
                {
                    view_goto(PAGE_HELP);
                }
                else if (msg.message == WM_LBUTTONDOWN && msg.x > x + 96 && msg.x < 850 &&
                    msg.y > 700 && msg.y < 770)
                {
                    view_goto(PAGE_TEAM);
                }
                else if (msg.message == WM_LBUTTONDOWN && msg.x > x + 96 && msg.x < 850 &&
                    msg.y > 800 && msg.y < 870)
                {
                    exitDialogVisible = 1;
                }

            }

        }

    }EndBatchDraw();
}