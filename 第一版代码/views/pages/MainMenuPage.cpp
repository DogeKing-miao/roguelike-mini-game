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
    int screenW = WINDOW_WIDTH;
    int screenH = WINDOW_HEIGHT;
    int dialogLeft = screenW / 4;
    int dialogTop = screenH / 4;
    int dialogRight = screenW / 4 * 3;
    int dialogBottom = screenH / 4 * 3;
    int confirmLeft = screenW / 2 - 300;
    int confirmRight = screenW / 2 - 100;
    int cancelLeft = screenW / 2 + 100;
    int cancelRight = screenW / 2 + 300;
    int dialogButtonTop = dialogBottom - 110;
    int dialogButtonBottom = dialogBottom - 40;
    setfillcolor(BLACK);
    solidrectangle(0, 0, screenW, screenH);
    setbkmode(TRANSPARENT);
    settextstyle(24, 0, _T("微软雅黑"), 0, 0, FW_NORMAL, false, false, false);
    settextcolor(WHITE);
    settextstyle(192, 0, _T("微软雅黑"));
    int textW = textwidth(L"肉鸽游戏");
    int x = 0 + (screenW - textW) / 2;
    outtextxy(x, 50, L"肉鸽游戏");
    settextstyle(32, 0, _T("微软雅黑"));
    outtextxy(screenW - 150, screenH - 50, L"dev1.0.0");
    setfillcolor(WHITE);
    solidrectangle(x + 96, 300, 850, 360);
    solidrectangle(x + 96, 380, 850, 440);
    solidrectangle(x + 96, 460, 850, 520);
    solidrectangle(x + 96, 540, 850, 600);
    solidrectangle(x + 96, 620, 850, 680);
    settextstyle(48, 0, _T("微软雅黑"));
    settextcolor(BLACK);
    outtextxy(x + 128, 300, L"开始游戏");
    outtextxy(x + 128, 380, L"设置");
    outtextxy(x + 128, 460, L"玩法说明");
    outtextxy(x + 128, 540, L"团队介绍");
    outtextxy(x + 128, 620, L"退出游戏");
    if (exitDialogVisible) {
        setfillcolor(BLACK);
        solidrectangle(0, 0, screenW, screenH);
        setfillcolor(WHITE);
        solidrectangle(dialogLeft, dialogTop, dialogRight, dialogBottom);
        settextstyle(48, 0, _T("微软雅黑"));
        settextcolor(BLACK);
        const wchar_t* dialogTitle = L"确认退出游戏？";
        outtextxy((screenW - textwidth(dialogTitle)) / 2, dialogTop + 85, dialogTitle);
        settextcolor(WHITE);
        setfillcolor(BLACK);
        solidrectangle(confirmLeft, dialogButtonTop, confirmRight, dialogButtonBottom);
        solidrectangle(cancelLeft, dialogButtonTop, cancelRight, dialogButtonBottom);
        outtextxy(confirmLeft + (confirmRight - confirmLeft - textwidth(L"确定")) / 2,
            dialogButtonTop + (dialogButtonBottom - dialogButtonTop - textheight(L"确定")) / 2,
            L"确定");
        outtextxy(cancelLeft + (cancelRight - cancelLeft - textwidth(L"取消")) / 2,
            dialogButtonTop + (dialogButtonBottom - dialogButtonTop - textheight(L"取消")) / 2,
            L"取消");
    }

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }
        if (exitDialogVisible) {
            if (msg.x > confirmLeft && msg.x < confirmRight &&
                msg.y > dialogButtonTop && msg.y < dialogButtonBottom) {
                game_runtime_request_exit();
            }
            else if (msg.x > cancelLeft && msg.x < cancelRight &&
                msg.y > dialogButtonTop && msg.y < dialogButtonBottom) {
                exitDialogVisible = 0;
            }
            continue;
        }

        if (msg.x > x + 96 && msg.x < 850 && msg.y > 300 && msg.y < 360) {
            view_goto(PAGE_PLAYER_MODE);
            return;
        }
        if (msg.x > x + 96 && msg.x < 850 && msg.y > 380 && msg.y < 440) {
            runtimeData.settingsOrigin = 0;
            view_goto(PAGE_SETTINGS);
            return;
        }
        if (msg.x > x + 96 && msg.x < 850 && msg.y > 460 && msg.y < 520) {
            view_goto(PAGE_HELP);
            return;
        }
        if (msg.x > x + 96 && msg.x < 850 && msg.y > 540 && msg.y < 600) {
            view_goto(PAGE_TEAM);
            return;
        }
        if (msg.x > x + 96 && msg.x < 850 && msg.y > 620 && msg.y < 680) {
            exitDialogVisible = 1;
            return;
        }
    }
}
