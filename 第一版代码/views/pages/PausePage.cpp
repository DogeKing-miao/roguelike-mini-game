#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

static int abandonDialogVisible = 0;

void pause_page_enter(void) {
    abandonDialogVisible = 0;
}

void pause_page_draw(int dlt) {
    (void)dlt;
    struct GameState* state = &runtimeData.game;

    setbkmode(TRANSPARENT);
    settextcolor(RGB(0, 0, 0));
    setlinecolor(RGB(0, 0, 0));

    settextstyle(40, 0, L"微软雅黑");
    const wchar_t* title = L"暂停";
    outtextxy((WINDOW_WIDTH - textwidth(title)) / 2, 80, title);

    wchar_t summary[160];
    if (state->pausedFromPhase == PHASE_TUTORIAL || state->isTutorial || state->level == 0) {
        swprintf_s(summary, 160, L"教程关    生命：%d / %d    金币：%d",
                   state->player.hp, state->player.maxHp, state->player.gold);
    } else {
        swprintf_s(summary, 160, L"第 %d 关    生命：%d / %d    金币：%d",
                   state->level, state->player.hp, state->player.maxHp, state->player.gold);
    }
    settextstyle(22, 0, L"微软雅黑");
    outtextxy((WINDOW_WIDTH - textwidth(summary)) / 2, 150, summary);

    int buttonLeft = 460;
    int buttonRight = 820;
    int buttonTop = 220;
    int buttonHeight = 52;
    int buttonGap = 14;
    const wchar_t* buttonTexts[5] = {
        L"继续游戏",
        L"重开本关",
        L"商店",
        L"设置",
        L"返回主菜单"
    };

    settextstyle(26, 0, L"微软雅黑");
    for (int i = 0; i < 5; ++i) {
        int top = buttonTop + i * (buttonHeight + buttonGap);
        int bottom = top + buttonHeight;
        rectangle(buttonLeft, top, buttonRight, bottom);
        const wchar_t* text = buttonTexts[i];
        outtextxy(buttonLeft + (buttonRight - buttonLeft - textwidth(text)) / 2,
                  top + (buttonHeight - textheight(text)) / 2, text);
    }

    int dialogLeft = 330;
    int dialogRight = 950;
    int dialogTop = 180;
    int dialogBottom = 540;
    int cancelLeft = 450;
    int cancelRight = 610;
    int confirmLeft = 670;
    int confirmRight = 830;
    int dialogButtonTop = 410;
    int dialogButtonBottom = 466;

    if (abandonDialogVisible) {
        setfillcolor(RGB(255, 255, 255));
        solidrectangle(dialogLeft, dialogTop, dialogRight, dialogBottom);
        setlinecolor(RGB(0, 0, 0));
        rectangle(dialogLeft, dialogTop, dialogRight, dialogBottom);

        settextcolor(RGB(0, 0, 0));
        settextstyle(36, 0, L"微软雅黑");
        const wchar_t* dialogTitle = L"确认放弃本局并返回主菜单？";
        outtextxy(dialogLeft + (dialogRight - dialogLeft - textwidth(dialogTitle)) / 2, 220, dialogTitle);

        settextstyle(24, 0, L"微软雅黑");
        const wchar_t* dialogMessage = L"当前进度会丢失，确定吗？";
        outtextxy(dialogLeft + (dialogRight - dialogLeft - textwidth(dialogMessage)) / 2, 292, dialogMessage);

        settextstyle(26, 0, L"微软雅黑");
        rectangle(cancelLeft, dialogButtonTop, cancelRight, dialogButtonBottom);
        const wchar_t* cancelText = L"取消";
        outtextxy(cancelLeft + (cancelRight - cancelLeft - textwidth(cancelText)) / 2,
                  dialogButtonTop + (dialogButtonBottom - dialogButtonTop - textheight(cancelText)) / 2,
                  cancelText);

        rectangle(confirmLeft, dialogButtonTop, confirmRight, dialogButtonBottom);
        const wchar_t* confirmText = L"确定";
        outtextxy(confirmLeft + (confirmRight - confirmLeft - textwidth(confirmText)) / 2,
                  dialogButtonTop + (dialogButtonBottom - dialogButtonTop - textheight(confirmText)) / 2,
                  confirmText);
    }

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }

        if (abandonDialogVisible) {
            if (msg.x >= confirmLeft && msg.x <= confirmRight &&
                msg.y >= dialogButtonTop && msg.y <= dialogButtonBottom) {
                audio_play_sfx("res/sounds/click.wav");
                abandonDialogVisible = 0;
                flow_abandon_game();
                view_goto(PAGE_MAIN_MENU);
                return;
            }
            if (msg.x >= cancelLeft && msg.x <= cancelRight &&
                msg.y >= dialogButtonTop && msg.y <= dialogButtonBottom) {
                audio_play_sfx("res/sounds/click.wav");
                abandonDialogVisible = 0;
                return;
            }
            continue;
        }

        if (msg.x < buttonLeft || msg.x > buttonRight) {
            continue;
        }

        for (int i = 0; i < 5; ++i) {
            int top = buttonTop + i * (buttonHeight + buttonGap);
            int bottom = top + buttonHeight;
            if (msg.y < top || msg.y > bottom) {
                continue;
            }

            audio_play_sfx("res/sounds/click.wav");
            if (i == 0) {
                flow_resume();
                if (state->phase == PHASE_TUTORIAL) {
                    view_goto(PAGE_TUTORIAL);
                } else {
                    view_goto(PAGE_BATTLE);
                }
            } else if (i == 1) {
                flow_restart_level();
                if (state->phase == PHASE_TUTORIAL) {
                    view_goto(PAGE_TUTORIAL);
                } else {
                    view_goto(PAGE_BATTLE);
                }
            } else if (i == 2) {
                flow_open_shop();
                view_goto(PAGE_SHOP);
            } else if (i == 3) {
                runtimeData.settingsOrigin = 1;
                view_goto(PAGE_SETTINGS);
            } else {
                abandonDialogVisible = 1;
            }
            return;
        }
    }
}