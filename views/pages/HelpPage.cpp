/**
 * 文件作用：玩法说明页：显示操作与规则说明，点击「返回主菜单」回到主菜单。
 *
 * 说明：本页暂时不加载任何图片素材，背景、面板、按钮全部用 EasyX 绘制；
 *       后续统一接入夜林素材时，只需替换背景/面板绘制，不必改规则文字。
 */

#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

namespace {

const COLORREF HELP_BG_TOP = RGB(6, 12, 24);
const COLORREF HELP_BG_BOTTOM = RGB(16, 34, 54);
const COLORREF HELP_PANEL = RGB(10, 22, 38);
const COLORREF HELP_PANEL_SHADOW = RGB(3, 8, 16);
const COLORREF HELP_PANEL_BORDER = RGB(54, 78, 108);
const COLORREF HELP_GOLD = RGB(236, 196, 112);
const COLORREF HELP_GOLD_HOVER = RGB(248, 214, 142);
const COLORREF HELP_TEXT = RGB(238, 243, 250);
const COLORREF HELP_MUTED = RGB(160, 178, 198);
const COLORREF HELP_DARK_TEXT = RGB(24, 20, 12);

const int HELP_PANEL_X = 64;
const int HELP_PANEL_Y = 116;
const int HELP_PANEL_W = 1152;
const int HELP_PANEL_H = 476;
const int HELP_LEFT_BULLET_X = 92;
const int HELP_LEFT_TEXT_X = 112;
const int HELP_RIGHT_BULLET_X = 650;
const int HELP_RIGHT_TEXT_X = 670;
const int HELP_ROW_START_Y = 138;
const int HELP_ROW_HEIGHT = 102;

struct HelpSection {
    const wchar_t* title;
    const wchar_t* line1;
    const wchar_t* line2;
};

/* 全部文字写死在代码里；数值与当前 Const.h 保持一致（10 关 / 3 角色 / 6 武器栏 / 50 金币等）。 */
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

void help_text_left(int x, int y, const wchar_t* text, int size, COLORREF color, bool bold = false) {
    help_set_font(size, bold);
    settextcolor(color);
    outtextxy(x, y, text);
}

void help_text_center(int cx, int y, const wchar_t* text, int size, COLORREF color, bool bold = false) {
    help_set_font(size, bold);
    settextcolor(color);
    outtextxy(cx - textwidth(text) / 2, y, text);
}

/* 深色夜林氛围的渐变背景（纯代码，不加载图片） */
void draw_help_background(void) {
    for (int y = 0; y < WINDOW_HEIGHT; y += 8) {
        float t = (float)y / (float)(WINDOW_HEIGHT - 1);
        int r = HELP_BG_TOP & 0xFF;
        int g = (HELP_BG_TOP >> 8) & 0xFF;
        int b = (HELP_BG_TOP >> 16) & 0xFF;
        int r2 = HELP_BG_BOTTOM & 0xFF;
        int g2 = (HELP_BG_BOTTOM >> 8) & 0xFF;
        int b2 = (HELP_BG_BOTTOM >> 16) & 0xFF;
        setfillcolor(RGB(
            r + (int)((r2 - r) * t),
            g + (int)((g2 - g) * t),
            b + (int)((b2 - b) * t)));
        solidrectangle(0, y, WINDOW_WIDTH, y + 8);
    }

    /* 顶部一条很淡的金色横线，作为版式装饰 */
    setlinecolor(RGB(78, 68, 42));
    line(64, 104, WINDOW_WIDTH - 64, 104);
}

void draw_help_panel(void) {
    setfillcolor(HELP_PANEL_SHADOW);
    solidroundrect(HELP_PANEL_X + 4, HELP_PANEL_Y + 5,
                   HELP_PANEL_X + HELP_PANEL_W + 4, HELP_PANEL_Y + HELP_PANEL_H + 5, 20, 20);

    setfillcolor(HELP_PANEL);
    solidroundrect(HELP_PANEL_X, HELP_PANEL_Y,
                   HELP_PANEL_X + HELP_PANEL_W, HELP_PANEL_Y + HELP_PANEL_H, 20, 20);
    setlinecolor(HELP_PANEL_BORDER);
    roundrect(HELP_PANEL_X, HELP_PANEL_Y,
              HELP_PANEL_X + HELP_PANEL_W, HELP_PANEL_Y + HELP_PANEL_H, 20, 20);
}

void draw_help_section(int bulletX, int textX, int y, const HelpSection& section) {
    setfillcolor(HELP_GOLD);
    solidcircle(bulletX, y + 12, 4);

    help_text_left(textX, y, section.title, 21, HELP_GOLD, true);
    help_text_left(textX, y + 31, section.line1, 16, HELP_TEXT);
    help_text_left(textX, y + 57, section.line2, 15, HELP_MUTED);
}

}  /* namespace */

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
void help_page_enter(void) {
    /* 本页没有 static 状态需要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
void help_page_draw(int dlt) {
    (void)dlt;

    const int buttonX = 520, buttonY = 624, buttonW = 240, buttonH = 50;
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

    draw_help_background();

    help_text_center(WINDOW_WIDTH / 2, 26, L"玩法说明", 42, HELP_GOLD, true);
    help_text_center(WINDOW_WIDTH / 2, 82, L"肉鸽小游戏 · 操作与规则", 16, HELP_MUTED);

    draw_help_panel();

    for (int i = 0; i < 4; i++) {
        int y = HELP_ROW_START_Y + i * HELP_ROW_HEIGHT;
        draw_help_section(HELP_LEFT_BULLET_X, HELP_LEFT_TEXT_X, y, kLeftSections[i]);
        draw_help_section(HELP_RIGHT_BULLET_X, HELP_RIGHT_TEXT_X, y, kRightSections[i]);
    }

    /* 返回主菜单按钮 */
    setfillcolor(hoverBack ? HELP_GOLD_HOVER : HELP_GOLD);
    solidroundrect(buttonX, buttonY, buttonX + buttonW, buttonY + buttonH, 10, 10);
    setlinecolor(HELP_GOLD);
    roundrect(buttonX, buttonY, buttonX + buttonW, buttonY + buttonH, 10, 10);
    help_set_font(20, true);
    settextcolor(HELP_DARK_TEXT);
    outtextxy(buttonX + (buttonW - textwidth(L"返回主菜单")) / 2,
              buttonY + (buttonH - textheight(L"返回主菜单")) / 2,
              L"返回主菜单");

    wchar_t footer[64];
    swprintf_s(footer, 64, L"版本 %ls · 完整规则以游戏内为准", GAME_VERSION);
    help_text_center(WINDOW_WIDTH / 2, 697, footer, 12, HELP_MUTED);

    if (clickedBack) {
        audio_play_sfx("res/sounds/click.wav");
        /* 离开前恢复普通字重，避免字体状态影响主菜单 */
        settextstyle(20, 0, L"微软雅黑", 0, 0, FW_NORMAL, false, false, false);
        view_goto(PAGE_MAIN_MENU);
        return;
    }

    /* 本页用了粗体，帧末也恢复普通字重；下一页自己会重新设置字体 */
    settextstyle(20, 0, L"微软雅黑", 0, 0, FW_NORMAL, false, false, false);
}
