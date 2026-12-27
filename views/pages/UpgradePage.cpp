#include <stdio.h>
#include <windows.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

void upgrade_page_enter(void) {
    runtimeData.game.upgrade.selectedIndex = 0;
}

void upgrade_page_draw(int dlt) {
    (void)dlt;
    struct GameState* state = &runtimeData.game;

    settextcolor(RGB(0, 0, 0));
    settextstyle(32, 0, L"微软雅黑");
    const wchar_t* title = L"选择强化";
    outtextxy((WINDOW_WIDTH - textwidth(title)) / 2, 30, title);

    wchar_t info[128];
    swprintf_s(info, 128, L"还有 %d 次强化未选    金币：%d",
               state->pendingUpgrades, state->player.gold);
    settextstyle(22, 0, L"微软雅黑");
    outtextxy((WINDOW_WIDTH - textwidth(info)) / 2, 85, info);

    int cardWidth = 330;
    int cardTop = 150;
    int cardBottom = 620;
    int cardLeft[UPGRADE_CARD_COUNT] = { 110, 475, 840 };
    int cardValid[UPGRADE_CARD_COUNT] = { 0, 0, 0 };

    for (int i = 0; i < UPGRADE_CARD_COUNT; ++i) {
        int left = cardLeft[i];
        int right = left + cardWidth;
        int cardId = state->upgrade.cardIds[i];
        const struct UpgradeCardDef* card = data_get_upgrade(cardId);

        setlinecolor(RGB(0, 0, 0));
        rectangle(left, cardTop, right, cardBottom);

        if (card == 0) {
            settextcolor(RGB(0, 0, 0));
            settextstyle(24, 0, L"微软雅黑");
            const wchar_t* emptyText = L"这张卡为空";
            outtextxy(left + (cardWidth - textwidth(emptyText)) / 2, cardTop + 200, emptyText);
            continue;
        }

        cardValid[i] = 1;

        settextcolor(RGB(0, 0, 0));

        wchar_t nameText[64];
        nameText[0] = L'\0';
        MultiByteToWideChar(CP_UTF8, 0, card->name, -1, nameText, 64);
        nameText[63] = L'\0';
        settextstyle(26, 0, L"微软雅黑");
        outtextxy(left + 20, cardTop + 25, nameText);

        wchar_t descText[320];
        descText[0] = L'\0';
        MultiByteToWideChar(CP_UTF8, 0, card->desc, -1, descText, 320);
        descText[319] = L'\0';
        settextstyle(20, 0, L"微软雅黑");
        RECT descRect = { left + 20, cardTop + 80, right - 20, cardBottom - 110 };
        drawtext(descText, &descRect, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);

        int btnLeft = left + 90;
        int btnTop = cardBottom - 85;
        int btnRight = right - 90;
        int btnBottom = cardBottom - 35;
        rectangle(btnLeft, btnTop, btnRight, btnBottom);
        const wchar_t* pickText = L"选择";
        settextstyle(24, 0, L"微软雅黑");
        outtextxy(btnLeft + (btnRight - btnLeft - textwidth(pickText)) / 2,
                  btnTop + (btnBottom - btnTop - textheight(pickText)) / 2, pickText);
    }

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }
        for (int i = 0; i < UPGRADE_CARD_COUNT; ++i) {
            if (!cardValid[i]) {
                continue;
            }
            int left = cardLeft[i];
            int right = left + cardWidth;
            int btnLeft = left + 90;
            int btnTop = cardBottom - 85;
            int btnRight = right - 90;
            int btnBottom = cardBottom - 35;
            if (msg.x >= btnLeft && msg.x <= btnRight && msg.y >= btnTop && msg.y <= btnBottom) {
                audio_play_sfx("res/sounds/click.wav");
                flow_select_upgrade(i);
                if (state->phase == PHASE_TUTORIAL) {
                    view_goto(PAGE_TUTORIAL);
                } else if (state->phase == PHASE_BATTLE) {
                    view_goto(PAGE_BATTLE);
                } else if (state->phase == PHASE_SHOP) {
                    view_goto(PAGE_SHOP);
                } else if (state->phase == PHASE_VICTORY) {
                    view_goto(PAGE_VICTORY);
                }
                return;
            }
        }
    }
}