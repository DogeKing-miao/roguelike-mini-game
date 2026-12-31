#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Settings.h"
#include "../../utils/Audio.h"

static struct SettingsData settings;

void settings_page_enter(void) {
    settings_load(&settings);
}

void settings_page_draw(int dlt) {
    (void)dlt;

    setbkmode(TRANSPARENT);
    settextcolor(RGB(0, 0, 0));
    setlinecolor(RGB(0, 0, 0));

    settextstyle(40, 0, L"微软雅黑");
    const wchar_t* title = L"设置";
    outtextxy((WINDOW_WIDTH - textwidth(title)) / 2, 70, title);

    const wchar_t* rowLabels[2] = { L"音乐", L"音效" };
    int rowTops[2] = { 160, 260 };
    int rowHeight = 46;
    int toggleLeft = 410;
    int toggleRight = 550;
    int minusLeft = 590;
    int minusRight = 640;
    int plusLeft = 750;
    int plusRight = 800;
    int valueLeft = 650;
    int valueRight = 740;
    int resetLeft = 410;
    int resetRight = 610;
    int backLeft = 670;
    int backRight = 870;
    int bottomButtonTop = 430;
    int bottomButtonBottom = 484;

    settextstyle(26, 0, L"微软雅黑");
    for (int i = 0; i < 2; ++i) {
        int top = rowTops[i];
        int bottom = top + rowHeight;
        int enabled = (i == 0) ? settings.musicOn : settings.sfxOn;
        int volume = (i == 0) ? settings.musicVolume : settings.sfxVolume;

        outtextxy(290, top + (rowHeight - textheight(rowLabels[i])) / 2, rowLabels[i]);

        rectangle(toggleLeft, top, toggleRight, bottom);
        const wchar_t* toggleText = enabled ? L"开" : L"关";
        outtextxy(toggleLeft + (toggleRight - toggleLeft - textwidth(toggleText)) / 2,
                  top + (rowHeight - textheight(toggleText)) / 2, toggleText);

        rectangle(minusLeft, top, minusRight, bottom);
        const wchar_t* minusText = L"-";
        outtextxy(minusLeft + (minusRight - minusLeft - textwidth(minusText)) / 2,
                  top + (rowHeight - textheight(minusText)) / 2, minusText);

        wchar_t volumeText[16];
        swprintf_s(volumeText, 16, L"%d", volume);
        outtextxy(valueLeft + (valueRight - valueLeft - textwidth(volumeText)) / 2,
                  top + (rowHeight - textheight(volumeText)) / 2, volumeText);

        rectangle(plusLeft, top, plusRight, bottom);
        const wchar_t* plusText = L"+";
        outtextxy(plusLeft + (plusRight - plusLeft - textwidth(plusText)) / 2,
                  top + (rowHeight - textheight(plusText)) / 2, plusText);
    }

    settextstyle(24, 0, L"微软雅黑");
    rectangle(resetLeft, bottomButtonTop, resetRight, bottomButtonBottom);
    const wchar_t* resetText = L"重置默认";
    outtextxy(resetLeft + (resetRight - resetLeft - textwidth(resetText)) / 2,
              bottomButtonTop + (bottomButtonBottom - bottomButtonTop - textheight(resetText)) / 2,
              resetText);

    rectangle(backLeft, bottomButtonTop, backRight, bottomButtonBottom);
    const wchar_t* backText = L"返回";
    outtextxy(backLeft + (backRight - backLeft - textwidth(backText)) / 2,
              bottomButtonTop + (bottomButtonBottom - bottomButtonTop - textheight(backText)) / 2,
              backText);

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }

        if (msg.x >= resetLeft && msg.x <= resetRight &&
            msg.y >= bottomButtonTop && msg.y <= bottomButtonBottom) {
            settings_reset_default(&settings);
            audio_set_enabled(settings.musicOn, settings.sfxOn);
            audio_set_volume(settings.musicVolume, settings.sfxVolume);
            audio_play_sfx("res/sounds/click.wav");
            return;
        }

        if (msg.x >= backLeft && msg.x <= backRight &&
            msg.y >= bottomButtonTop && msg.y <= bottomButtonBottom) {
            audio_play_sfx("res/sounds/click.wav");
            settings_save(&settings);
            if (runtimeData.settingsOrigin == 1) {
                view_goto(PAGE_PAUSE);
            } else {
                view_goto(PAGE_MAIN_MENU);
            }
            return;
        }

        for (int i = 0; i < 2; ++i) {
            int top = rowTops[i];
            int bottom = top + rowHeight;
            if (msg.y < top || msg.y > bottom) {
                continue;
            }

            int* enabledPtr = (i == 0) ? &settings.musicOn : &settings.sfxOn;
            int* volumePtr = (i == 0) ? &settings.musicVolume : &settings.sfxVolume;

            if (msg.x >= toggleLeft && msg.x <= toggleRight) {
                *enabledPtr = (*enabledPtr == 1) ? 0 : 1;
                audio_set_enabled(settings.musicOn, settings.sfxOn);
                audio_play_sfx("res/sounds/click.wav");
                return;
            }
            if (msg.x >= minusLeft && msg.x <= minusRight) {
                *volumePtr -= 10;
                if (*volumePtr < 0) {
                    *volumePtr = 0;
                }
                audio_set_volume(settings.musicVolume, settings.sfxVolume);
                audio_play_sfx("res/sounds/click.wav");
                return;
            }
            if (msg.x >= plusLeft && msg.x <= plusRight) {
                *volumePtr += 10;
                if (*volumePtr > 100) {
                    *volumePtr = 100;
                }
                audio_set_volume(settings.musicVolume, settings.sfxVolume);
                audio_play_sfx("res/sounds/click.wav");
                return;
            }
        }
    }
}