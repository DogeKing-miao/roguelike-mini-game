/**
 * 文件作用：胜利结算页（最简版）：白底，只显示“胜利”和“返回主菜单”。
 */

#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../controller/GameFlow.h"

namespace {

const COLORREF COL_BG = RGB(255, 255, 255);
const COLORREF COL_TITLE = RGB(4, 120, 87);
const COLORREF COL_BTN_TEXT = RGB(31, 41, 55);
const COLORREF COL_BTN_BORDER = RGB(31, 41, 55);
const COLORREF COL_BTN_HOVER = RGB(241, 245, 249);

bool in_rect(int mx, int my, int x, int y, int w, int h) {
    return mx >= x && mx <= x + w && my >= y && my <= y + h;
}

void set_ui_font(int size, bool bold) {
    if (bold) {
        settextstyle(size, 0, L"微软雅黑", 0, 0, FW_BOLD, false, false, false);
    } else {
        settextstyle(size, 0, L"微软雅黑");
    }
    setbkmode(TRANSPARENT);
}

void draw_button(int x, int y, int w, int h, const wchar_t* label, bool hover) {
    setfillcolor(hover ? COL_BTN_HOVER : COL_BG);
    solidroundrect(x, y, x + w, y + h, 10, 10);

    setlinecolor(COL_BTN_BORDER);
    roundrect(x, y, x + w, y + h, 10, 10);

    set_ui_font(22, true);
    settextcolor(COL_BTN_TEXT);
    outtextxy(x + (w - textwidth(label)) / 2,
              y + (h - textheight(label)) / 2,
              label);
}

}  /* namespace */

static bool menuHover = false;

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
void victory_page_enter(void) {
    menuHover = false;
}

/* 作用：每帧画本页界面并处理鼠标点击 */
void victory_page_draw(int dlt) {
    (void)dlt;

    const int btnW = 220;
    const int btnH = 60;
    const int btnX = WINDOW_WIDTH / 2 - btnW / 2;
    const int btnY = 400;

    int mouseX = -1;
    int mouseY = -1;
    bool clickedMenu = false;

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message == WM_MOUSEMOVE) {
            mouseX = msg.x;
            mouseY = msg.y;
        } else if (msg.message == WM_LBUTTONDOWN) {
            if (in_rect(msg.x, msg.y, btnX, btnY, btnW, btnH)) {
                clickedMenu = true;
            }
        }
    }

    menuHover = (mouseX >= 0 && in_rect(mouseX, mouseY, btnX, btnY, btnW, btnH));

    /* 白色背景 */
    setfillcolor(COL_BG);
    solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    /* 标题：胜利 */
    set_ui_font(64, true);
    settextcolor(COL_TITLE);
    const wchar_t* title = L"胜利";
    outtextxy(WINDOW_WIDTH / 2 - textwidth(title) / 2, 230, title);

    /* 按钮 */
    draw_button(btnX, btnY, btnW, btnH, L"返回主菜单", menuHover);

    /* 点击处理 */
    if (clickedMenu) {
        flow_abandon_game();
        view_goto(PAGE_MAIN_MENU);
    }

    /* 本页使用过粗体；离开页面前恢复普通字重，避免影响主菜单字体 */
    settextstyle(20, 0, L"微软雅黑", 0, 0, FW_NORMAL, false, false, false);
}
