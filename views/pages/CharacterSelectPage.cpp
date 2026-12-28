/**
 * 文件作用：角色选择页：画三张角色卡，点卡片选中，点「开始游戏」确认后进入流程，点「返回」回主菜单。
 */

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

/* 卡片的位置和大小 */
#define CARD_TOP 140
#define CARD_BOTTOM 560
#define CARD_WIDTH 320
#define CARD_GAP 40

/* 返回按钮和开始按钮的位置和点击范围 */
#define BACK_BTN_LEFT 400
#define BACK_BTN_TOP 606
#define BACK_BTN_RIGHT 600
#define BACK_BTN_BOTTOM 662
#define CONFIRM_BTN_LEFT 680
#define CONFIRM_BTN_TOP 606
#define CONFIRM_BTN_RIGHT 880
#define CONFIRM_BTN_BOTTOM 662

/* 当前选中的角色下标 */
static int selectedIndex = 0;

/* 作用：把配置表里的 UTF-8 文字转成 outtextxy 能用的宽字符 */
/* 用到的参数/数据：src 原文字、dst 结果、dstSize 结果能放多少个宽字符
   要用的函数/取数接口：MultiByteToWideChar（CP_UTF8）
*/
static void utf8_to_wide(const char* src, wchar_t* dst, int dstSize) {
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

/* 作用：清掉还没处理的按键和鼠标消息（进页或切页前用，防止连点带过去） */
/* 用到的参数/数据：无
   要用的函数/取数接口：peekmessage
   用到的宏/枚举：EX_MOUSE、EX_KEY
*/
static void discard_input_messages(void) {
    struct ExMessage msg;

    while (peekmessage(&msg, EX_MOUSE | EX_KEY)) {
        /* 取出来直接丢掉 */
    }
}

/* 作用：按字号设置本页文字，字重固定为常规（不带字重的 settextstyle 会沿用上一页的粗体） */
/* 用到的参数/数据：height 字高
   要用的函数/取数接口：settextstyle
   用到的宏/枚举：FW_NORMAL
*/
static void use_font(int height) {
    settextstyle(height, 0, L"微软雅黑", 0, 0, FW_NORMAL, false, false, false);
}

/* 作用：在 left 到 right 这段宽度里居中写一行字 */
/* 用到的参数/数据：text 要写的字、left/right 左右边界、y 纵坐标
   要用的函数/取数接口：textwidth、outtextxy
*/
static void draw_text_centered(const wchar_t* text, int left, int right, int y) {
    outtextxy((left + right - textwidth(text)) / 2, y, text);
}

/* 作用：画一个圆角按钮；enabled=0 是灰色，primary=1 是橙色，其余是米白色 */
/* 用到的参数/数据：left/top/right/bottom 按钮范围、label 按钮字、enabled 是否可用、primary 是否主按钮
   要用的函数/取数接口：solidroundrect、roundrect、setlinestyle、use_font、textheight、draw_text_centered
   用到的宏/枚举：PS_SOLID
*/
static void draw_button(int left, int top, int right, int bottom, const wchar_t* label, int enabled, int primary) {
    COLORREF fillColor;
    COLORREF lineColor;
    COLORREF textColor;

    if (!enabled) {
        fillColor = RGB(225, 222, 214);
        lineColor = RGB(200, 196, 188);
        textColor = RGB(150, 146, 138);
    } else if (primary) {
        fillColor = RGB(232, 150, 50);
        lineColor = RGB(190, 116, 30);
        textColor = RGB(255, 255, 255);
    } else {
        fillColor = RGB(246, 243, 236);
        lineColor = RGB(170, 165, 155);
        textColor = RGB(60, 56, 50);
    }

    setfillcolor(fillColor);
    solidroundrect(left, top, right, bottom, 16, 16);
    setlinecolor(lineColor);
    setlinestyle(PS_SOLID, 2);
    roundrect(left, top, right, bottom, 16, 16);
    setlinestyle(PS_SOLID, 1);

    use_font(24);
    settextcolor(textColor);
    draw_text_centered(label, left, right, top + (bottom - top - textheight(label)) / 2);
}

/* 作用：把一段字按宽度自动换行画出来，遇到换行符另起一行，超过 maxLines 就停 */
/* 用到的参数/数据：text 要画的一整段、x 左边界、y 第一行纵坐标、maxWidth 每行最大宽度、lineHeight 行高、maxLines 最多画几行
   要用的函数/取数接口：textwidth、outtextxy
*/
static void draw_wrapped_text(const wchar_t* text, int x, int y, int maxWidth, int lineHeight, int maxLines) {
    wchar_t line[MAX_TEXT_LEN * 2 + 8];
    int len = 0;
    int lineIndex = 0;
    int lineCapacity = (int)(sizeof(line) / sizeof(line[0]));

    if (text == NULL) {
        return;
    }
    while (text[0] != 0 && lineIndex < maxLines) {
        if (text[0] == L'\n') {
            line[len] = 0;
            if (len > 0) {
                outtextxy(x, y + lineIndex * lineHeight, line);
                lineIndex++;
            }
            len = 0;
            text++;
            continue;
        }
        if (len + 2 > lineCapacity) {
            break;
        }
        line[len] = text[0];
        line[len + 1] = 0;
        if (len > 0 && textwidth(line) > maxWidth) {
            line[len] = 0;
            outtextxy(x, y + lineIndex * lineHeight, line);
            lineIndex++;
            len = 0;
            continue;
        }
        len++;
        text++;
    }
    if (len > 0 && lineIndex < maxLines) {
        line[len] = 0;
        outtextxy(x, y + lineIndex * lineHeight, line);
    }
}

/* 作用：画一张角色卡：名字、初始武器、属性、天赋 */
/* 用到的参数/数据：left 卡片左边界、character 角色数据、selected 是否选中
   要用的函数/取数接口：data_get_weapon、utf8_to_wide、draw_text_centered、draw_wrapped_text、solidroundrect、roundrect、line、swprintf
   用到的宏/枚举：CARD_TOP、CARD_BOTTOM、CARD_WIDTH、MAX_NAME_LEN、MAX_TEXT_LEN、PS_SOLID
*/
static void draw_card(int left, const struct CharacterDef* character, int selected) {
    int right = left + CARD_WIDTH;
    wchar_t name[MAX_NAME_LEN * 2];
    wchar_t weaponName[MAX_NAME_LEN * 2];
    wchar_t weaponText[96];
    wchar_t attr[7][64];
    wchar_t talentText[MAX_TEXT_LEN * 2];
    wchar_t talent[MAX_TEXT_LEN * 2 + 8];
    const struct WeaponDef* weapon;
    int i;

    if (selected) {
        setfillcolor(RGB(255, 242, 207));
        setlinecolor(RGB(230, 140, 40));
    } else {
        setfillcolor(RGB(252, 250, 245));
        setlinecolor(RGB(190, 185, 172));
    }
    solidroundrect(left, CARD_TOP, right, CARD_BOTTOM, 16, 16);
    setlinestyle(PS_SOLID, selected ? 3 : 1);
    roundrect(left, CARD_TOP, right, CARD_BOTTOM, 16, 16);
    setlinestyle(PS_SOLID, 1);

    /* 角色名 */
    utf8_to_wide(character->name, name, MAX_NAME_LEN * 2);
    use_font(32);
    settextcolor(RGB(52, 46, 40));
    draw_text_centered(name, left, right, CARD_TOP + 22);

    /* 初始武器 */
    weapon = data_get_weapon(character->initWeaponId);
    if (weapon != NULL) {
        utf8_to_wide(weapon->name, weaponName, MAX_NAME_LEN * 2);
    } else {
        swprintf(weaponName, MAX_NAME_LEN * 2, L"未知");
    }
    swprintf(weaponText, 96, L"初始武器：%ls", weaponName);
    use_font(16);
    settextcolor(RGB(120, 110, 96));
    draw_text_centered(weaponText, left, right, CARD_TOP + 72);

    setlinecolor(RGB(212, 206, 192));
    line(left + 28, CARD_TOP + 100, right - 28, CARD_TOP + 100);

    /* 属性 */
    swprintf(attr[0], 64, L"生命上限：%d", character->maxHp);
    swprintf(attr[1], 64, L"移动速度：%d", character->moveSpeed);
    swprintf(attr[2], 64, L"攻击伤害：%d", character->damage);
    swprintf(attr[3], 64, L"攻击速度：%d%%", character->attackSpeedPercent);
    swprintf(attr[4], 64, L"暴击率：%d%%", character->critRate);
    swprintf(attr[5], 64, L"暴击伤害：%d%%", character->critDamage);
    swprintf(attr[6], 64, L"每秒回复：%d", character->hpRegen);
    use_font(18);
    settextcolor(RGB(60, 56, 50));
    for (i = 0; i < 7; i++) {
        outtextxy(left + 28, CARD_TOP + 114 + i * 27, attr[i]);
    }

    /* 天赋说明，按卡片宽度自动换行 */
    utf8_to_wide(character->talentDesc, talentText, MAX_TEXT_LEN * 2);
    swprintf(talent, MAX_TEXT_LEN * 2 + 8, L"天赋：%ls", talentText);
    use_font(16);
    settextcolor(RGB(110, 100, 88));
    draw_wrapped_text(talent, left + 28, CARD_TOP + 312, CARD_WIDTH - 56, 22, 4);
}

/* 作用：刚进入本页时调用一次，重置选中的角色下标 */
/* 用到的参数/数据：无参数；本页的 selectedIndex 归 0
   要用的函数/取数接口：discard_input_messages
*/
void character_select_page_enter(void) {
    selectedIndex = 0;
    /* 上一页点进来的那一下还留在消息队列里，清掉，免得误点 */
    discard_input_messages();
}

/* 作用：每帧画本页界面，处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读角色表（count、characters[]）；selectedIndex；写 runtimeData.selectedCharacterId
   要用的函数/取数接口：data_character_count、data_get_character、draw_card、draw_button、peekmessage、flow_start_new_game、view_goto
   用到的宏/枚举：MAX_CHARACTERS、CARD_TOP、CARD_BOTTOM、CARD_WIDTH、CARD_GAP、*_BTN_*、PHASE_BATTLE、PHASE_TUTORIAL、PAGE_*
*/
void character_select_page_draw(int dlt) {
    struct GameRunTimeData* rt = &runtimeData;
    struct ExMessage msg;
    const struct CharacterDef* characters[MAX_CHARACTERS];
    int count;
    int startX = 0;
    int canStart;
    int i;

    (void)dlt;

    count = data_character_count();
    if (count < 0) {
        count = 0;
    }
    if (count > MAX_CHARACTERS) {
        count = MAX_CHARACTERS;
    }
    for (i = 0; i < MAX_CHARACTERS; i++) {
        characters[i] = NULL;
    }
    for (i = 0; i < count; i++) {
        characters[i] = data_get_character(i);
    }
    if (selectedIndex < 0 || selectedIndex >= count) {
        selectedIndex = 0;
    }
    canStart = 0;
    if (selectedIndex >= 0 && selectedIndex < count && characters[selectedIndex] != NULL) {
        canStart = 1;
    }
    if (count > 0) {
        startX = (WINDOW_WIDTH - (count * CARD_WIDTH + (count - 1) * CARD_GAP)) / 2;
    }

    setbkmode(TRANSPARENT);

    /* 标题和提示 */
    use_font(44);
    settextcolor(RGB(52, 46, 40));
    draw_text_centered(L"选择角色", 0, WINDOW_WIDTH, 34);
    use_font(18);
    settextcolor(RGB(130, 120, 106));
    draw_text_centered(L"点击卡片选择角色，再点「开始游戏」", 0, WINDOW_WIDTH, 96);

    /* 角色卡 */
    if (count == 0) {
        use_font(24);
        settextcolor(RGB(150, 146, 138));
        draw_text_centered(L"暂无角色数据", 0, WINDOW_WIDTH, 330);
    }
    for (i = 0; i < count; i++) {
        if (characters[i] == NULL) {
            continue;
        }
        draw_card(startX + i * (CARD_WIDTH + CARD_GAP), characters[i], i == selectedIndex);
    }

    /* 底部按钮 */
    draw_button(BACK_BTN_LEFT, BACK_BTN_TOP, BACK_BTN_RIGHT, BACK_BTN_BOTTOM, L"返回", 1, 0);
    draw_button(CONFIRM_BTN_LEFT, CONFIRM_BTN_TOP, CONFIRM_BTN_RIGHT, CONFIRM_BTN_BOTTOM, L"开始游戏", canStart, 1);

    /* 鼠标点击 */
    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) {
            continue;
        }
        if (msg.x >= BACK_BTN_LEFT && msg.x <= BACK_BTN_RIGHT &&
            msg.y >= BACK_BTN_TOP && msg.y <= BACK_BTN_BOTTOM) {
            view_goto(PAGE_MAIN_MENU);
            discard_input_messages();
            break;
        }
        if (msg.x >= CONFIRM_BTN_LEFT && msg.x <= CONFIRM_BTN_RIGHT &&
            msg.y >= CONFIRM_BTN_TOP && msg.y <= CONFIRM_BTN_BOTTOM) {
            if (canStart) {
                rt->selectedCharacterId = selectedIndex;
                flow_start_new_game(rt->selectedCharacterId, rt->wantTutorial);
                if (rt->game.phase == PHASE_BATTLE) {
                    /* 流程没走剧情直接开打，就跟着进战斗页 */
                    view_goto(PAGE_BATTLE);
                } else if (rt->game.phase == PHASE_TUTORIAL) {
                    view_goto(PAGE_TUTORIAL);
                } else {
                    view_goto(PAGE_STORY);
                }
                discard_input_messages();
            }
            break;
        }
        for (i = 0; i < count; i++) {
            int cardLeft = startX + i * (CARD_WIDTH + CARD_GAP);
            if (msg.x >= cardLeft && msg.x <= cardLeft + CARD_WIDTH &&
                msg.y >= CARD_TOP && msg.y <= CARD_BOTTOM) {
                if (characters[i] != NULL) {
                    selectedIndex = i;
                }
                break;
            }
        }
    }
}
