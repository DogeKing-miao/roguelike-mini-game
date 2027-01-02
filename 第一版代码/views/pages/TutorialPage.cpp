#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../controller/Rules.h"
#include "../../utils/Audio.h"

void tutorial_page_enter(void) {
}

void tutorial_page_draw(int dlt) {
    struct GameState* state = &runtimeData.game;
    struct ExMessage msg;

    setbkmode(TRANSPARENT);
    settextcolor(RGB(0, 0, 0));
    setlinecolor(RGB(0, 0, 0));

    setfillcolor(RGB(236, 240, 228));
    solidrectangle(FIELD_LEFT, FIELD_TOP, FIELD_RIGHT, FIELD_BOTTOM);
    setlinecolor(RGB(0, 0, 0));
    rectangle(FIELD_LEFT, FIELD_TOP, FIELD_RIGHT, FIELD_BOTTOM);

    for (int i = 0; i < MAX_ENEMIES; ++i) {
        const struct Enemy* enemy = &state->enemies[i];
        if (!enemy->alive) {
            continue;
        }
        if (enemy->isBoss) {
            setfillcolor(RGB(160, 30, 30));
        } else {
            setfillcolor(RGB(200, 70, 60));
        }
        solidcircle((int)enemy->x, (int)enemy->y, (int)enemy->radius);
    }

    for (int i = 0; i < MAX_BULLETS; ++i) {
        const struct Bullet* bullet = &state->bullets[i];
        if (!bullet->alive) {
            continue;
        }
        if (bullet->owner == 0) {
            setfillcolor(RGB(230, 170, 50));
        } else {
            setfillcolor(RGB(160, 70, 190));
        }
        int radius = bullet->radius;
        if (radius < 2) {
            radius = 2;
        }
        solidcircle((int)bullet->x, (int)bullet->y, radius);
    }

    setfillcolor(RGB(50, 120, 200));
    solidcircle((int)state->player.x, (int)state->player.y, (int)state->player.radius);

    setlinecolor(RGB(180, 180, 180));
    line(0, FIELD_TOP - 1, WINDOW_WIDTH, FIELD_TOP - 1);
    setlinecolor(RGB(0, 0, 0));
    settextcolor(RGB(0, 0, 0));

    settextstyle(30, 0, L"微软雅黑");
    outtextxy(24, 24, L"教程关");

    wchar_t hint[320];
    hint[0] = L'\0';
    const struct TutorialStepDef* stepDef = data_get_tutorial_step(state->tutorial.step);
    if (stepDef != NULL) {
        MultiByteToWideChar(CP_UTF8, 0, stepDef->hint, -1, hint, 320);
        hint[319] = L'\0';
    }
    settextstyle(24, 0, L"微软雅黑");
    outtextxy(180, 26, hint);

    wchar_t progress[64];
    swprintf_s(progress, 64, L"小怪进度：%d / %d", state->levelKillCount, TUTORIAL_ENEMY_COUNT);
    outtextxy(600, 26, progress);

    int skipLeft = 980;
    int skipRight = 1110;
    int pauseLeft = 1130;
    int pauseRight = 1260;
    int buttonTop = 22;
    int buttonBottom = 66;
    rectangle(skipLeft, buttonTop, skipRight, buttonBottom);
    const wchar_t* skipText = L"跳过";
    outtextxy(skipLeft + (skipRight - skipLeft - textwidth(skipText)) / 2,
              buttonTop + (buttonBottom - buttonTop - textheight(skipText)) / 2, skipText);
    rectangle(pauseLeft, buttonTop, pauseRight, buttonBottom);
    const wchar_t* pauseText = L"暂停";
    outtextxy(pauseLeft + (pauseRight - pauseLeft - textwidth(pauseText)) / 2,
              buttonTop + (buttonBottom - buttonTop - textheight(pauseText)) / 2, pauseText);

    int dirX = 0;
    int dirY = 0;
    int wantPause = 0;
    int wantSkip = 0;
    while (peekmessage(&msg, EX_MOUSE | EX_KEY)) {
        if (msg.message == WM_LBUTTONDOWN) {
            if (msg.x >= pauseLeft && msg.x <= pauseRight &&
                msg.y >= buttonTop && msg.y <= buttonBottom) {
                wantPause = 1;
            } else if (msg.x >= skipLeft && msg.x <= skipRight &&
                       msg.y >= buttonTop && msg.y <= buttonBottom) {
                wantSkip = 1;
            }
        } else if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE) {
            wantPause = 1;
        }
    }

    if (state->phase == PHASE_DEFEAT) {
        view_goto(PAGE_STORY);
        return;
    }
    if (state->tutorial.done) {
        view_goto(PAGE_BATTLE);
        return;
    }
    if (state->phase == PHASE_BATTLE) {
        view_goto(PAGE_BATTLE);
        return;
    }
    if (state->phase != PHASE_TUTORIAL) {
        return;
    }

    if (wantSkip) {
        audio_play_sfx("res/sounds/click.wav");
        flow_tutorial_skip();
        view_goto(PAGE_BATTLE);
        return;
    }
    if (wantPause) {
        audio_play_sfx("res/sounds/click.wav");
        flow_pause();
        view_goto(PAGE_PAUSE);
        return;
    }

    if ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) {
        dirX -= 1;
    }
    if ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) {
        dirX += 1;
    }
    if ((GetAsyncKeyState('W') & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000)) {
        dirY -= 1;
    }
    if ((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_DOWN) & 0x8000)) {
        dirY += 1;
    }
    flow_move_player(dirX, dirY, dlt);
}