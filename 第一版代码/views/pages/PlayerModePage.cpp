#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../utils/Audio.h"

void player_mode_page_enter(void) {
    return;
}

void player_mode_page_draw(int dlt) {
    (void)dlt;

    int btnLeft = 390;
    int btnRight = 890;
    int newbieTop = 260;
    int newbieBottom = 340;
    int veteranTop = 380;
    int veteranBottom = 460;
    int backTop = 500;
    int backBottom = 580;

    setbkmode(TRANSPARENT);
    settextcolor(RGB(0, 0, 0));
    settextstyle(40, 0, L"微软雅黑");
    const wchar_t* title = L"你是新手还是老玩家？";
    outtextxy((WINDOW_WIDTH - textwidth(title)) / 2, 100, title);

    setlinecolor(RGB(0, 0, 0));
    settextstyle(26, 0, L"微软雅黑");

    rectangle(btnLeft, newbieTop, btnRight, newbieBottom);
    const wchar_t* newbieText = L"我是新手（先打教程关）";
    outtextxy((btnLeft + btnRight - textwidth(newbieText)) / 2,
              newbieTop + (newbieBottom - newbieTop - textheight(newbieText)) / 2,
              newbieText);

    rectangle(btnLeft, veteranTop, btnRight, veteranBottom);
    const wchar_t* veteranText = L"我是老玩家（直接第 1 关）";
    outtextxy((btnLeft + btnRight - textwidth(veteranText)) / 2,
              veteranTop + (veteranBottom - veteranTop - textheight(veteranText)) / 2,
              veteranText);

    rectangle(btnLeft, backTop, btnRight, backBottom);
    const wchar_t* backText = L"返回";
    outtextxy((btnLeft + btnRight - textwidth(backText)) / 2,
              backTop + (backBottom - backTop - textheight(backText)) / 2,
              backText);

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }
        if (msg.x >= btnLeft && msg.x <= btnRight &&
            msg.y >= newbieTop && msg.y <= newbieBottom) {
            audio_play_sfx("res/sounds/click.wav");
            runtimeData.wantTutorial = 1;
            view_goto(PAGE_CHARACTER_SELECT);
            return;
        }
        if (msg.x >= btnLeft && msg.x <= btnRight &&
            msg.y >= veteranTop && msg.y <= veteranBottom) {
            audio_play_sfx("res/sounds/click.wav");
            runtimeData.wantTutorial = 0;
            view_goto(PAGE_CHARACTER_SELECT);
            return;
        }
        if (msg.x >= btnLeft && msg.x <= btnRight &&
            msg.y >= backTop && msg.y <= backBottom) {
            audio_play_sfx("res/sounds/click.wav");
            view_goto(PAGE_MAIN_MENU);
            return;
        }
    }
}