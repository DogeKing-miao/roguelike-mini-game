/**
 * 文件作用：战斗页：画战场和状态栏；键盘 WASD/方向键移动，鼠标可点右上角「暂停」按钮，Esc 也能暂停，武器自动攻击。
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

/* 右上角「暂停」按钮的位置和点击范围 */
#define PAUSE_BTN_LEFT 1156
#define PAUSE_BTN_TOP 22
#define PAUSE_BTN_RIGHT 1260
#define PAUSE_BTN_BOTTOM 66

/* 顶部状态栏的颜色 */
#define HUD_BG_COLOR RGB(43, 51, 64)
#define HUD_TEXT_COLOR RGB(245, 243, 236)
#define HUD_GOLD_COLOR RGB(250, 205, 100)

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

/* 作用：清掉还没处理的按键和鼠标消息（进页时用，防止上一页的操作带进来） */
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

/* 作用：画一条进度条，条里写当前值和上限（血条、经验条共用） */
/* 用到的参数/数据：x、y 是左上角，width、height 是大小，value、maxValue 是当前值和上限，color 是填充色，label 是条里的字
   要用的函数/取数接口：solidrectangle、use_font、textheight、outtextxy
*/
static void draw_meter(int x, int y, int width, int height, int value, int maxValue, COLORREF color, const wchar_t* label) {
    int fillWidth = 0;

    if (maxValue > 0 && value > 0) {
        if (value >= maxValue) {
            fillWidth = width;
        } else {
            fillWidth = width * value / maxValue;
        }
    }

    setfillcolor(RGB(72, 81, 96));
    solidrectangle(x, y, x + width, y + height);
    if (fillWidth > 0) {
        setfillcolor(color);
        solidrectangle(x, y, x + fillWidth, y + height);
    }
    use_font(16);
    settextcolor(HUD_TEXT_COLOR);
    outtextxy(x + 10, y + (height - textheight(label)) / 2, label);
}

/* 作用：画顶部状态栏：关卡、计时、波次、金币、血条、经验条、武器栏和暂停按钮 */
/* 用到的参数/数据：参数 state；读 level、isBossLevel、levelRemainMs、wavesSpawned、levelKillCount、player 里的血量和金币、weapons[]
   要用的函数/取数接口：data_get_level、data_get_weapon、utf8_to_wide、draw_meter、swprintf、outtextxy、solidroundrect、roundrect
   用到的宏/枚举：TOTAL_LEVELS、MAX_WEAPON_SLOTS、MAX_NAME_LEN、HUD_BG_COLOR、HUD_TEXT_COLOR、HUD_GOLD_COLOR
*/
static void battle_draw_hud(const struct GameState* state) {
    const struct Player* player = &state->player;
    const struct LevelDef* levelDef;
    wchar_t text[128];
    wchar_t weaponName[MAX_NAME_LEN * 2];
    int seconds;
    int weaponX;
    int hasWeapon = 0;

    setfillcolor(HUD_BG_COLOR);
    solidrectangle(0, 0, WINDOW_WIDTH, FIELD_TOP);
    setlinecolor(RGB(224, 176, 88));
    line(0, FIELD_TOP - 1, WINDOW_WIDTH, FIELD_TOP - 1);

    /* 第一行：关卡、时间、波次、金币 */
    use_font(22);
    settextcolor(HUD_TEXT_COLOR);
    swprintf(text, 128, L"关卡 %d/%d", state->level, TOTAL_LEVELS);
    outtextxy(24, 10, text);

    if (state->isBossLevel) {
        outtextxy(180, 10, L"不限时");
    } else {
        seconds = (state->levelRemainMs + 999) / 1000;
        if (seconds < 0) {
            seconds = 0;
        }
        swprintf(text, 128, L"剩余 %02d:%02d", seconds / 60, seconds % 60);
        outtextxy(180, 10, text);
    }

    levelDef = data_get_level(state->level);
    if (state->isBossLevel) {
        swprintf(text, 128, L"Boss 关  击杀 %d", state->levelKillCount);
    } else if (levelDef != NULL) {
        swprintf(text, 128, L"波次 %d/%d  击杀 %d", state->wavesSpawned, levelDef->totalWaves, state->levelKillCount);
    } else {
        swprintf(text, 128, L"波次 %d  击杀 %d", state->wavesSpawned, state->levelKillCount);
    }
    outtextxy(360, 10, text);

    settextcolor(HUD_GOLD_COLOR);
    swprintf(text, 128, L"金币 %d", player->gold);
    outtextxy(780, 10, text);

    /* 第二行：血条、经验条 */
    swprintf(text, 128, L"生命 %d/%d", player->hp, player->maxHp);
    draw_meter(24, 48, 270, 22, player->hp, player->maxHp, RGB(205, 74, 64), text);
    swprintf(text, 128, L"等级 %d  经验 %d/%d", player->level, player->exp, player->nextExp);
    draw_meter(320, 48, 300, 22, player->exp, player->nextExp, RGB(72, 140, 210), text);

    /* 武器栏：从 x=660 开始往右排，到暂停按钮前放不下就停 */
    use_font(16);
    settextcolor(HUD_TEXT_COLOR);
    weaponX = 660;
    outtextxy(weaponX, 50, L"武器：");
    weaponX += textwidth(L"武器：");
    for (int i = 0; i < MAX_WEAPON_SLOTS; i++) {
        const struct WeaponDef* weaponDef;
        wchar_t item[64];
        int itemWidth;

        if (player->weapons[i].weaponId < 0) {
            continue;
        }
        weaponDef = data_get_weapon(player->weapons[i].weaponId);
        if (weaponDef == NULL) {
            continue;
        }
        hasWeapon = 1;
        utf8_to_wide(weaponDef->name, weaponName, MAX_NAME_LEN * 2);
        swprintf(item, 64, L"%ls Lv%d", weaponName, player->weapons[i].level);
        itemWidth = textwidth(item);
        if (weaponX + itemWidth > PAUSE_BTN_LEFT - 20) {
            break;
        }
        outtextxy(weaponX, 50, item);
        weaponX += itemWidth + 14;
    }
    if (!hasWeapon) {
        outtextxy(weaponX, 50, L"无");
    }

    /* 暂停按钮 */
    setfillcolor(RGB(238, 190, 86));
    solidroundrect(PAUSE_BTN_LEFT, PAUSE_BTN_TOP, PAUSE_BTN_RIGHT, PAUSE_BTN_BOTTOM, 18, 18);
    setlinecolor(RGB(180, 130, 40));
    setlinestyle(PS_SOLID, 2);
    roundrect(PAUSE_BTN_LEFT, PAUSE_BTN_TOP, PAUSE_BTN_RIGHT, PAUSE_BTN_BOTTOM, 18, 18);
    setlinestyle(PS_SOLID, 1);
    use_font(20);
    settextcolor(RGB(50, 42, 30));
    outtextxy(PAUSE_BTN_LEFT + (PAUSE_BTN_RIGHT - PAUSE_BTN_LEFT - textwidth(L"暂停")) / 2,
              PAUSE_BTN_TOP + (PAUSE_BTN_BOTTOM - PAUSE_BTN_TOP - textheight(L"暂停")) / 2, L"暂停");
}

/* 作用：画战场里的网格、敌人、玩家、子弹 */
/* 用到的参数/数据：参数 state；读 enemies[]、bullets[]、player 的位置和血量
   要用的函数/取数接口：data_get_enemy、fillcircle、solidcircle、solidrectangle、line、rectangle、outtextxy
   用到的宏/枚举：FIELD_LEFT、FIELD_RIGHT、FIELD_TOP、FIELD_BOTTOM、MAX_ENEMIES、MAX_BULLETS、ENEMY_KIND_MELEE、ENEMY_KIND_RANGED、ENEMY_KIND_BOSS
*/
static void battle_draw_field(const struct GameState* state) {
    const struct Player* player = &state->player;

    setfillcolor(RGB(236, 240, 228));
    solidrectangle(FIELD_LEFT, FIELD_TOP, FIELD_RIGHT, FIELD_BOTTOM);

    /* 地面网格 */
    setlinecolor(RGB(222, 227, 214));
    for (int x = FIELD_LEFT + 80; x < FIELD_RIGHT; x += 80) {
        line(x, FIELD_TOP, x, FIELD_BOTTOM);
    }
    for (int y = FIELD_TOP + 80; y < FIELD_BOTTOM; y += 80) {
        line(FIELD_LEFT, y, FIELD_RIGHT, y);
    }
    setlinecolor(RGB(186, 182, 168));
    rectangle(FIELD_LEFT, FIELD_TOP, FIELD_RIGHT, FIELD_BOTTOM);

    /* 敌人：近战红、远程紫、Boss 深红，受击时闪白；掉过血的头顶画血条 */
    for (int i = 0; i < MAX_ENEMIES; i++) {
        const struct Enemy* enemy = &state->enemies[i];
        const struct EnemyDef* enemyDef;
        int kind;
        int radius;
        int px;
        int py;
        COLORREF bodyColor;

        if (!enemy->alive) {
            continue;
        }
        kind = enemy->kind;
        enemyDef = data_get_enemy(enemy->typeId);
        if (enemyDef != NULL) {
            kind = enemyDef->kind;
        }
        radius = (int)(enemy->radius + 0.5f);
        if (radius < 6) {
            radius = 6;
        }
        px = (int)(enemy->x + 0.5f);
        py = (int)(enemy->y + 0.5f);

        if (enemy->hitFlashMs > 0) {
            bodyColor = RGB(255, 255, 255);
        } else if (kind == ENEMY_KIND_RANGED) {
            bodyColor = RGB(130, 102, 200);
        } else if (kind == ENEMY_KIND_BOSS || enemy->isBoss) {
            bodyColor = RGB(150, 42, 42);
        } else {
            bodyColor = RGB(208, 86, 70);
        }
        setfillcolor(bodyColor);
        setlinecolor(RGB(60, 52, 52));
        fillcircle(px, py, radius);

        if (enemy->maxHp > 0 && enemy->hp < enemy->maxHp) {
            int hp = enemy->hp;
            int barWidth = radius * 2;
            int barLeft = px - barWidth / 2;

            if (hp < 0) {
                hp = 0;
            }
            setfillcolor(RGB(60, 60, 60));
            solidrectangle(barLeft, py - radius - 9, barLeft + barWidth, py - radius - 5);
            setfillcolor(RGB(235, 90, 80));
            solidrectangle(barLeft, py - radius - 9, barLeft + barWidth * hp / enemy->maxHp, py - radius - 5);
        }
    }

    /* 玩家：活着才画，无敌时变浅蓝；脸上的小点表示朝向 */
    if (player->alive) {
        int radius = (int)(player->radius + 0.5f);
        int px = (int)(player->x + 0.5f);
        int py = (int)(player->y + 0.5f);
        int dotX = px;
        int dotY = py;

        if (radius < 8) {
            radius = 8;
        }
        if (player->invincibleMs > 0) {
            setfillcolor(RGB(120, 180, 240));
        } else {
            setfillcolor(RGB(50, 120, 200));
        }
        setlinecolor(RGB(30, 70, 130));
        fillcircle(px, py, radius);

        if (player->facing == 0) {
            dotY -= radius / 2;
        } else if (player->facing == 1) {
            dotY += radius / 2;
        } else if (player->facing == 2) {
            dotX -= radius / 2;
        } else {
            dotX += radius / 2;
        }
        setfillcolor(RGB(255, 255, 255));
        solidcircle(dotX, dotY, radius / 4 + 1);
    }

    /* 子弹：玩家发的橙色，敌人发的紫色 */
    for (int i = 0; i < MAX_BULLETS; i++) {
        const struct Bullet* bullet = &state->bullets[i];
        int radius;

        if (!bullet->alive) {
            continue;
        }
        radius = bullet->radius;
        if (radius < 3) {
            radius = 3;
        }
        if (bullet->owner == 0) {
            setfillcolor(RGB(245, 170, 50));
            setlinecolor(RGB(190, 115, 20));
        } else {
            setfillcolor(RGB(200, 80, 160));
            setlinecolor(RGB(130, 40, 110));
        }
        fillcircle((int)(bullet->x + 0.5f), (int)(bullet->y + 0.5f), radius);
    }
}

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；本页没有 static 状态需要重置
   要用的函数/取数接口：discard_input_messages
*/
void battle_page_enter(void) {
    /* 先把进页前积压的按键和点击清掉，免得上一页按的 Esc 一进来就生效 */
    discard_input_messages();
}

/* 作用：每帧画本页界面，处理键盘移动和鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 phase、player、weapons[]；键盘 WASD/方向键 → dirX、dirY
   要用的函数/取数接口：battle_draw_field、battle_draw_hud、peekmessage、GetAsyncKeyState、flow_pause、flow_move_player、view_goto
   用到的宏/枚举：PAUSE_BTN_*、PHASE_BATTLE、PHASE_PAUSE、PHASE_UPGRADE、PHASE_SHOP、PHASE_LEVEL_RESULT、PHASE_DEFEAT、PHASE_VICTORY、PAGE_*
*/
void battle_page_draw(int dlt) {
    struct GameState* state = &runtimeData.game;
    struct ExMessage msg;
    int dirX = 0;
    int dirY = 0;
    int wantPause = 0;

    setbkmode(TRANSPARENT);
    battle_draw_field(state);
    battle_draw_hud(state);

    /* 收集这一帧的暂停请求：右上角按钮或 Esc */
    while (peekmessage(&msg, EX_MOUSE | EX_KEY)) {
        if (msg.message == WM_LBUTTONDOWN) {
            if (msg.x >= PAUSE_BTN_LEFT && msg.x <= PAUSE_BTN_RIGHT &&
                msg.y >= PAUSE_BTN_TOP && msg.y <= PAUSE_BTN_BOTTOM) {
                wantPause = 1;
            }
        } else if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE) {
            wantPause = 1;
        }
    }

    /* 只有战斗阶段才移动和暂停，其他阶段交给下面的切页处理 */
    if (state->phase == PHASE_BATTLE) {
        if (wantPause) {
            flow_pause();
        } else {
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
    }

    /* 流程切了阶段就跟着去对应页面 */
    switch (state->phase) {
    case PHASE_PAUSE:
        view_goto(PAGE_PAUSE);
        break;
    case PHASE_UPGRADE:
        view_goto(PAGE_UPGRADE);
        break;
    case PHASE_SHOP:
        view_goto(PAGE_SHOP);
        break;
    case PHASE_LEVEL_RESULT:
        view_goto(PAGE_LEVEL_RESULT);
        break;
    case PHASE_DEFEAT:
        view_goto(PAGE_DEFEAT);
        break;
    case PHASE_VICTORY:
        view_goto(PAGE_VICTORY);
        break;
    default:
        break;
    }
}
