/**
 * 文件作用：玩法说明页：纯黑底 + 白色说明块，风格与主菜单保持一致的简洁黑白。
 *
 * 说明：
 *   1. 本页不加载任何图片素材，背景、说明块、按钮全部用 EasyX 绘制；
 *   2. 只使用黑色、白色、浅灰（hover）三种颜色，不出现蓝/金/渐变等额外装饰。
 */

#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

namespace {

const COLORREF HELP_BLACK = RGB(0, 0, 0);
const COLORREF HELP_WHITE = RGB(255, 255, 255);
const COLORREF HELP_HOVER = RGB(220, 220, 220);

const int HELP_CARD_W = 540;
const int HELP_CARD_H = 108;
const int HELP_CARD_GAP_X = 20;
const int HELP_CARD_GAP_Y = 16;
const int HELP_CARD_X0 = 90;
const int HELP_CARD_Y0 = 150;

struct HelpSection {
    const wchar_t* title;
    const wchar_t* line1;
    const wchar_t* line2;
};

/* 文字写死在代码里，数值与当前 Const.h 保持一致。 */
const HelpSection kLeftSections[4] = {
    {
        L"移动与攻击",
        L"WASD / 方向键移动；武器自动锁定并攻击最近的敌人",
        L"默认无限子弹；鼠标左键点击页面按钮",
    },
    {
        L"开局与教程",
        L"开始游戏 → 新手/老玩家 → 选 3 个角色（各带初始武器）",
        L"新手打 3 只教程小怪（不限时）；老玩家直接第 1 关；初始 50 金币",
    },
    {
        L"暂停",
        L"按 Esc 或点右上角「暂停」；暂停时战斗和倒计时停住",
        L"暂停页：继续游戏 / 重开本关 / 商店 / 设置 / 返回主菜单",
    },
    {
        L"升级",
        L"经验满后三选一，必须选 1 张；没有刷新和跳过",
        L"7 种强化：攻击、攻速、生命上限、移速、暴击率、暴击伤害、回血",
    },
};

const HelpSection kRightSections[4] = {
    {
        L"商店",
        L"暂停页或关卡结算后进入；卖武器、药品、强化剂、升级武器",
        L"每件限购一次，买完「已售空」；没有商店刷新",
    },
    {
        L"关卡与敌人",
        L"共 10 关，第 10 关是 Boss；普通关 30~60 秒，Boss 关不限时",
        L"敌人只有近战、远程、Boss 三类；清完波次并清场可提前过关",
    },
    {
        L"经验、金币与装备",
        L"击杀敌人直接获得经验和金币；没有掉落物和背包",
        L"装备栏最多 6 把武器；过关不发额外金币，下一关开始回 30% 血",
    },
    {
        L"失败与通关",
        L"倒计时归零且存活也能过关；击败第 10 关 Boss 即通关",
        L"死亡后自动播失败剧情（Enter 跳过），之后可回主菜单 / 重开本关",
    },
};

void help_set_font(int size, bool bold) {
    settextstyle(size, 0, L"微软雅黑", 0, 0, bold ? FW_BOLD : FW_NORMAL, false, false, false);
    setbkmode(TRANSPARENT);
}

void help_text_center(int cx, int y, const wchar_t* text, int size, COLORREF color, bool bold = false) {
    help_set_font(size, bold);
    settextcolor(color);
    outtextxy(cx - textwidth(text) / 2, y, text);
}

void draw_help_card(int x, int y, const HelpSection& section) {
    /* 白底黑字，和主菜单的白色按钮保持同一种简洁风格 */
    setfillcolor(HELP_WHITE);
    solidrectangle(x, y, x + HELP_CARD_W, y + HELP_CARD_H);

    help_set_font(22, true);
    settextcolor(HELP_BLACK);
    outtextxy(x + 18, y + 8, section.title);

    help_set_font(16, false);
    outtextxy(x + 18, y + 37, section.line1);

    help_set_font(15, false);
    outtextxy(x + 18, y + 63, section.line2);
}

}  /* namespace */

/* 作用：刚进入本页时调用一次；本页没有 static 状态需要重置 */
void help_page_enter(void) {
}

/* 作用：每帧画本页界面并处理鼠标点击 */
void help_page_draw(int dlt) {
    (void)dlt;

    const int buttonX = 520, buttonY = 652, buttonW = 240, buttonH = 48;
    int mouseX = -1;
    int mouseY = -1;
    bool clickedBack = false;

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message == WM_MOUSEMOVE) {
            mouseX = msg.x;
            mouseY = msg.y;
        } else if (msg.message == WM_LBUTTONDOWN) {
            if (msg.x >= buttonX && msg.x <= buttonX + buttonW &&
                msg.y >= buttonY && msg.y <= buttonY + buttonH) {
                clickedBack = true;
            }
        }
    }

    bool hoverBack = (mouseX >= 0 &&
                      mouseX >= buttonX && mouseX <= buttonX + buttonW &&
                      mouseY >= buttonY && mouseY <= buttonY + buttonH);

    /* 纯黑背景 */
    setfillcolor(HELP_BLACK);
    solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    /* 白色标题，和主菜单标题同一套字体、同一套黑白 */
    help_text_center(WINDOW_WIDTH / 2, 28, L"玩法说明", 64, HELP_WHITE, true);

    for (int i = 0; i < 4; i++) {
        int leftX = HELP_CARD_X0;
        int rightX = HELP_CARD_X0 + HELP_CARD_W + HELP_CARD_GAP_X;
        int y = HELP_CARD_Y0 + i * (HELP_CARD_H + HELP_CARD_GAP_Y);
        draw_help_card(leftX, y, kLeftSections[i]);
        draw_help_card(rightX, y, kRightSections[i]);
    }

    /* 返回主菜单按钮：白底黑字 */
    setfillcolor(hoverBack ? HELP_HOVER : HELP_WHITE);
    solidrectangle(buttonX, buttonY, buttonX + buttonW, buttonY + buttonH);
    help_set_font(24, false);
    settextcolor(HELP_BLACK);
    outtextxy(buttonX + (buttonW - textwidth(L"返回主菜单")) / 2,
              buttonY + (buttonH - textheight(L"返回主菜单")) / 2,
              L"返回主菜单");

    if (clickedBack) {
        audio_play_sfx("res/sounds/click.wav");
        help_set_font(20, false);
        view_goto(PAGE_MAIN_MENU);
        return;
    }

    /* 本页用过粗体，帧末恢复普通字重，避免影响主菜单字体 */
    help_set_font(20, false);
}
