/**
 * 文件作用：团队介绍页：显示项目名、版本、成员分工和致谢，点击按钮返回主菜单。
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

void utf8_to_wide(const char* src, wchar_t* dst, int dstSize) {
    if (dst == NULL || dstSize <= 0) {
        return;
    }
    dst[0] = 0;
    if (src == NULL) {
        return;
    }
    if (MultiByteToWideChar(CP_UTF8, 0, src, -1, dst, dstSize) == 0) {
        dst[0] = 0;
    }
    dst[dstSize - 1] = 0;
}


/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；本页没有 static 状态需要重置
*/
void team_page_enter(void) {
    /* 这一页没有自己的状态要重置 */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 GAME_VERSION、data_team_count / data_get_team_member(i)
   要用的函数/取数接口：view_goto(PAGE_MAIN_MENU)、audio_play_sfx、peekmessage、EasyX 绘制函数
   用到的宏/枚举：MAX_TEAM_MEMBERS、MAX_NAME_LEN、GAME_VERSION、PAGE_MAIN_MENU、TeamMemberDef.name / duty
*/
void team_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 outtextxy 分行写项目名、版本号 GAME_VERSION、团队成员和分工、致谢
       （成员名单以后填在代码里，或者用 data_get_team_member 从团队表读）。
    2. 画「返回主菜单」按钮，鼠标左键点击 → view_goto(PAGE_MAIN_MENU)。
    */
    int screenW = WINDOW_WIDTH;
    int screenH = WINDOW_HEIGHT;
    wchar_t buf[192];
    wchar_t mName[MAX_NAME_LEN * 2];
    wchar_t mDuty[MAX_TEXT_LEN * 2];

    setfillcolor(BLACK);
    solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    setbkmode(TRANSPARENT);


    settextstyle(56, 0, _T("微软雅黑"));
    settextcolor(0xFFFFFF);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(L"团队介绍") / 2, 80, L"团队介绍");

    settextstyle(26, 0, _T("微软雅黑"));
    settextcolor(0xFFFFFF);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(L"制作成员与分工") / 2, 220, L"制作成员与分工");


    int count = data_team_count();
    for (int i = 0; i < count; i++) {
        const struct TeamMemberDef* m = NULL;
        m = data_get_team_member(i);
        if (m == NULL) continue;

        utf8_to_wide(m->name, mName, MAX_NAME_LEN * 2);
        utf8_to_wide(m->duty, mDuty, MAX_TEXT_LEN * 2);
        swprintf_s(buf, 192, L"%s：%s", mName, mDuty);

        settextcolor(0xFFFFFF);
        settextstyle(22, 0, _T("微软雅黑"));
        outtextxy(WINDOW_WIDTH / 2 - textwidth(buf) / 2, 275 + i * 38, buf);
    }

    settextstyle(22, 0, _T("微软雅黑"));
    settextcolor(0xB4B4B4);
    outtextxy(WINDOW_WIDTH - textwidth(GAME_VERSION) - 30,
        WINDOW_HEIGHT - textheight(GAME_VERSION) - 20,
        GAME_VERSION);

    int btnX = WINDOW_WIDTH / 2 - 100;
    int btnY = 630;
    setfillcolor(0xFFFFFF);
    solidrectangle(btnX, btnY, btnX + 200, btnY + 50);
    setlinecolor(0xFFFFFF);
    rectangle(btnX, btnY, btnX + 200, btnY + 50);
    settextstyle(24, 0, _T("微软雅黑"));
    settextcolor(0x000000);
    const wchar_t* label = L"返回主菜单";
    outtextxy(btnX + (200 - textwidth(label)) / 2, btnY + (50 - textheight(label)) / 2, label);


    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message == WM_LBUTTONDOWN && msg.x > btnX && msg.x < btnX + 200 && msg.y > btnY && msg.y < btnY + 50) {
            view_goto(PAGE_MAIN_MENU);
        }
    }
}