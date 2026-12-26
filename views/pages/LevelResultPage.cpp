#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

void level_result_page_enter(void) {
}

void level_result_page_draw(int dlt) {
    (void)dlt;
    struct GameState* state = &runtimeData.game;

    settextcolor(RGB(0, 0, 0));
    settextstyle(32, 0, L"微软雅黑");
    const wchar_t* title = L"关卡结算";
    outtextxy((WINDOW_WIDTH - textwidth(title)) / 2, 40, title);

    wchar_t line[128];
    settextstyle(26, 0, L"微软雅黑");

    swprintf_s(line, 128, L"通过关卡：第 %d 关 / %d", state->level, TOTAL_LEVELS);
    outtextxy((WINDOW_WIDTH - textwidth(line)) / 2, 130, line);

    swprintf_s(line, 128, L"本关击杀：%d 只", state->levelKillCount);
    outtextxy((WINDOW_WIDTH - textwidth(line)) / 2, 185, line);

    swprintf_s(line, 128, L"本关用时：%.1f 秒", (float)state->levelTimeMs / 1000.0f);
    outtextxy((WINDOW_WIDTH - textwidth(line)) / 2, 240, line);

    swprintf_s(line, 128, L"获得金币：%d（击杀获得，过关没有额外金币）", state->levelGoldGained);
    outtextxy((WINDOW_WIDTH - textwidth(line)) / 2, 295, line);

    swprintf_s(line, 128, L"获得经验：%d", state->levelExpGained);
    outtextxy((WINDOW_WIDTH - textwidth(line)) / 2, 350, line);

    int btnLeft = 520;
    int btnTop = 480;
    int btnRight = 760;
    int btnBottom = 550;
    setlinecolor(RGB(0, 0, 0));
    rectangle(btnLeft, btnTop, btnRight, btnBottom);
    settextcolor(RGB(0, 0, 0));
    settextstyle(26, 0, L"微软雅黑");
    const wchar_t* btnText = L"继续";
    outtextxy(btnLeft + (btnRight - btnLeft - textwidth(btnText)) / 2,
              btnTop + (btnBottom - btnTop - textheight(btnText)) / 2, btnText);

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }
        if (msg.x >= btnLeft && msg.x <= btnRight && msg.y >= btnTop && msg.y <= btnBottom) {
            audio_play_sfx("res/sounds/click.wav");
            flow_confirm_level_result();
            if (state->phase == PHASE_UPGRADE) {
                view_goto(PAGE_UPGRADE);
            } else if (state->phase == PHASE_SHOP) {
                view_goto(PAGE_SHOP);
            } else if (state->phase == PHASE_BATTLE) {
                view_goto(PAGE_BATTLE);
            } else if (state->phase == PHASE_VICTORY) {
                view_goto(PAGE_VICTORY);
            }
            return;
        }
    }
}