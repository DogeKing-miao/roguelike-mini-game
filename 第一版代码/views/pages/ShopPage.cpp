/**
 * 文件作用：商店页：只卖 4 类东西——武器、药品、强化剂、升级武器；每件商品限购一次，买完标「已售空」；局内从暂停页点「商店」打开，也可以关卡结算后进；全部用鼠标点击购买（买完立刻生效，不放进背包）、切分类、升级武器、返回或进入下一关。
 */

#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../controller/Rules.h"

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


/* 作用：刚进入本页时调用一次，把分类页签恢复成默认（0 武器） */
void shop_page_enter(void) {
    /* TODO: 把 runtimeData.game.shop.categoryTab 重置为 0（默认显示武器分类） */
        for (int i = 0; i < SHOP_ITEM_COUNT; i++) {
            runtimeData.game.shop.sold[i] = 0;
    }
    runtimeData.game.shop.categoryTab = 0;
}

/* 作用：每帧画本页界面并处理鼠标点击 */
void shop_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 顶部画 4 个分类标签：「武器」「药品」「强化剂」「升级武器」，用 outtextxy 写当前金币数；同步把选中的标签下标记到 state->shop.categoryTab（或切标签时一起写）。
    2. 前 3 个分类（武器/药品/强化剂）：只画商品表中 category 等于当前页签的商品，商品卡片居中排列（共 SHOP_ITEM_COUNT=4 件商品分到 3 类里）；
       - 遍历 data_shop_count()，用 data_get_shop_item(i) 取商品，判断 item->category == state->shop.categoryTab 再画；
       - 用 solidrectangle / rectangle 画商品格，用 outtextxy 写商品名、价格和说明；
       - 每件商品限购一次：看 state->shop.sold[i]，为 1 就显示「已售空」并且按钮点不动，为 0 才显示购买按钮（按钮禁用还考虑金币不足、已拥有同武器、武器栏满、生命已满）。
       - 本页没有商店刷新功能，不要画刷新按钮。
    3. 第 4 个分类（升级武器）：
       - 不查商品表，直接看 runtimeData.game.player.weapons[0~5]，把已装备的武器名字和当前等级列出来；
       - 每把已装备的武器旁边画一个「升级」按钮，价格提示用 rules_weapon_upgrade_cost(当前等级) 算（升级武器可以重复升级到满级，不算「已售空」）。
    4. 底部按钮看 runtimeData.game.shop.fromLevelEnd：
       - 为 1（关卡结算后进的商店）画「下一关」按钮；
       - 为 0（暂停页里打开的商店）画「继续游戏」按钮。
    5. 鼠标左键点某个分类标签 → 把 state->shop.categoryTab 改成对应下标（0 武器、1 药品、2 强化剂、3 升级武器）。
    6. 鼠标左键点某件商品的购买按钮 → flow_shop_buy(真实商品下标 i)；买完立刻生效并标「已售空」，不能重复买，不放进背包。
    7. 鼠标左键点某把已装备武器旁边的「升级」按钮 → flow_shop_upgrade_weapon(武器槽下标 0~5)。
    8. fromLevelEnd 为 1 时，点「下一关」→ flow_enter_next_level(); view_goto(PAGE_BATTLE)。
    9. fromLevelEnd 为 0 时，点「继续游戏」→ flow_close_shop()；然后看 runtimeData.game.phase 跳回：
       PHASE_PAUSE → PAGE_PAUSE；PHASE_TUTORIAL → PAGE_TUTORIAL；其余 → PAGE_BATTLE。
    */
    int screenW = WINDOW_WIDTH;
    int screenH = WINDOW_HEIGHT;
    int tabX[4], tabY[4];
    wchar_t buf[64];
    wchar_t weaponName[MAX_NAME_LEN * 2];
    wchar_t itemName[MAX_NAME_LEN * 2];
    wchar_t itemDesc[MAX_TEXT_LEN * 2];
    int cardBtnX[8], cardBtnY[8], cardIdx[8];
    int upBtnX[6], upBtnY[6], upSlot[6];
    int bottomX, bottomY;
    int cardN = 0, upN = 0;
    int i;
    ExMessage msg;
    cleardevice();
    setbkmode(TRANSPARENT);
    settextcolor(0xA0D9F0);
    setfillcolor(0x3767B1);
    solidrectangle(0, 0, screenW, 80);
    settextstyle(32, 0, _T("微软雅黑"));
    int textW = textwidth(L"商店");
    int x = 0 + (screenW - textW) / 2;
    outtextxy(x, 22, L"商店");

    swprintf_s(buf, 64, L"金币：%d", runtimeData.game.player.gold);
    settextcolor(0x1E8CC8);
    settextstyle(22, 0, _T("微软雅黑"));
    int goldW = textwidth(buf);
    outtextxy(screenW - goldW - 24, 29, buf);

    static const wchar_t* tabName[4] = { L"武器", L"药品", L"强化剂", L"升级武器" };
    int tabTotalW = 4 * 150 + 3 * 16;
    int tabX0 = (screenW - tabTotalW) / 2;
    for (i = 0; i < 4; i++) {
        tabX[i] = tabX0 + i * (150 + 16);
        tabY[i] = 96;
        if (runtimeData.game.shop.categoryTab == i) {
            setfillcolor(0x468CC8);
        }
        else {
            setfillcolor(0xAAC8DC);
        }
        solidrectangle(tabX[i], tabY[i], tabX[i] + 150, tabY[i] + 40);
        setlinecolor(0x325A82);
        rectangle(tabX[i], tabY[i], tabX[i] + 150, tabY[i] + 40);
        settextcolor(0x14283C);
        settextstyle(20, 0, _T("微软雅黑"));
        int nameW = textwidth(tabName[i]);
        outtextxy(tabX[i] + (150 - nameW) / 2, tabY[i] + 10, tabName[i]);
    }
    if (runtimeData.game.shop.categoryTab == 3) {
        int rowX0 = (screenW - 900) / 2;
        for (int s = 0; s < MAX_WEAPON_SLOTS; s++) {
            int wid = runtimeData.game.player.weapons[s].weaponId;
            if (wid == -1) continue;
            const struct WeaponDef* w = NULL;
            if (data_weapon_count() > 0) w = data_get_weapon(wid);

            int rowY = 156 + upN * (70 + 12);
            setfillcolor(0xE6F5FA);
            solidrectangle(rowX0, rowY, rowX0 + 900, rowY + 70);
            setlinecolor(0x325A82);
            rectangle(rowX0, rowY, rowX0 + 900, rowY + 70);

            settextcolor(0x14283C);

            settextstyle(22, 0, _T("微软雅黑"));
            if (w != NULL) {
                utf8_to_wide(w->name, weaponName, MAX_NAME_LEN * 2);
                outtextxy(rowX0 + 16, rowY + 8, weaponName);
            }
            else {
                int found = 0;
                int shopTotal = data_shop_count();
                for (int k = 0; k < shopTotal; k++) {
                    const struct ShopItemDef* it = data_get_shop_item(k);
                    if (it != NULL && it->category == 0 && it->weaponId == wid) {
                        utf8_to_wide(it->name, weaponName, MAX_NAME_LEN * 2);
                        outtextxy(rowX0 + 16, rowY + 8, weaponName);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    swprintf_s(buf, 64, L"武器 #%d", wid);
                    outtextxy(rowX0 + 16, rowY + 8, buf);
                }
            }
            swprintf_s(buf, 64, L"Lv.%d / %d", runtimeData.game.player.weapons[s].level, WEAPON_MAX_LEVEL);
            settextstyle(18, 0, _T("微软雅黑"));
            outtextxy(rowX0 + 16, rowY + 40, buf);

            int btnX = rowX0 + 900 - 120 - 16;
            int btnY = rowY + (70 - 36) / 2;
            upBtnX[upN] = btnX;
            upBtnY[upN] = btnY;
            upSlot[upN] = s;

            int lv = runtimeData.game.player.weapons[s].level;
            int cost = rules_weapon_upgrade_cost(lv);
            if (cost <= 0) cost = (lv >= 1 && lv < WEAPON_MAX_LEVEL) ? 30 + (lv - 1) * 25 : -1;
            int maxed = (lv >= WEAPON_MAX_LEVEL) || (cost < 0);
            int affordable = (!maxed) && (runtimeData.game.player.gold >= cost);

            if (maxed) {
                setfillcolor(0x8CA9BF);
                solidrectangle(btnX, btnY, btnX + 120, btnY + 36);
                setlinecolor(0x325A82);
                rectangle(btnX, btnY, btnX + 120, btnY + 36);
                settextcolor(0x14283C);
                settextstyle(20, 0, _T("微软雅黑"));
                int bw = textwidth(L"已满级");
                outtextxy(btnX + (120 - bw) / 2, btnY + 8, L"已满级");
            }
            else {
                swprintf_s(buf, 64, L"升级 %d", cost);
                setfillcolor(affordable ? 0x468CC8 : 0x8CA9BF);
                solidrectangle(btnX, btnY, btnX + 120, btnY + 36);
                setlinecolor(0x325A82);
                rectangle(btnX, btnY, btnX + 120, btnY + 36);
                settextcolor(0x14283C);
                settextstyle(20, 0, _T("微软雅黑"));
                int bw = textwidth(buf);
                outtextxy(btnX + (120 - bw) / 2, btnY + 8, buf);
            }
            upN++;
        }
        if (upN == 0) {
            settextcolor(0x7090A8);
            settextstyle(20, 0, _T("微软雅黑"));
            outtextxy((screenW - 900) / 2, 176, L"暂无已装备武器");
        }
    }
    else {

        int total = data_shop_count();
        int col = 0, row = 0;
        int rowW = 2 * 540 + 20;
        int cardX0 = (screenW - rowW) / 2;

        for (int j = 0; j < total && cardN < 8; j++) {
            const struct ShopItemDef* item = NULL;
            item = data_get_shop_item(j);


            if (item == NULL) continue;
            if (item->category != runtimeData.game.shop.categoryTab) continue;

            int cardX = cardX0 + col * (540 + 20);
            int cardY = 156 + row * (130 + 20);
            setfillcolor(0xE6F5FA);
            solidrectangle(cardX, cardY, cardX + 540, cardY + 130);
            setlinecolor(0x325A82);
            rectangle(cardX, cardY, cardX + 540, cardY + 130);

            settextcolor(0x14283C);
            settextstyle(22, 0, _T("微软雅黑"));
            utf8_to_wide(item->name, itemName, MAX_NAME_LEN * 2);
            outtextxy(cardX + 16, cardY + 12, itemName);

            settextstyle(18, 0, _T("微软雅黑"));
            utf8_to_wide(item->desc, itemDesc, MAX_TEXT_LEN * 2);
            outtextxy(cardX + 16, cardY + 44, itemDesc);

            swprintf_s(buf, 64, L"%d 金币", item->price);
            settextcolor(0x1E8CC8);
            settextstyle(18, 0, _T("微软雅黑"));
            outtextxy(cardX + 16, cardY + 100, buf);

            int buyable = 1;
            if (runtimeData.game.shop.sold[j]) buyable = 0;
            else if (runtimeData.game.player.gold < item->price) buyable = 0;
            else if (item->category == 1 && runtimeData.game.player.hp >= runtimeData.game.player.maxHp) buyable = 0;
            else if (item->category == 0) {
                int k;
                for (k = 0; k < MAX_WEAPON_SLOTS; k++) {
                    if (runtimeData.game.player.weapons[k].weaponId == item->weaponId) { buyable = 0; break; }
                }
                if (buyable && runtimeData.game.player.weaponCount >= MAX_WEAPON_SLOTS) buyable = 0;
            }

            int btnX = cardX + 540 - 120 - 16;
            int btnY = cardY + 130 - 36 - 12;
            cardBtnX[cardN] = btnX;
            cardBtnY[cardN] = btnY;
            cardIdx[cardN] = j;

            if (runtimeData.game.shop.sold[j]) {
                setfillcolor(0x8CA9BF);
                solidrectangle(btnX, btnY, btnX + 120, btnY + 36);
                setlinecolor(0x325A82);
                rectangle(btnX, btnY, btnX + 120, btnY + 36);
                settextcolor(0x14283C);
                settextstyle(20, 0, _T("微软雅黑"));
                int bw = textwidth(L"已售空");
                outtextxy(btnX + (120 - bw) / 2, btnY + 8, L"已售空");
            }
            else if (buyable) {
                setfillcolor(0x468CC8);
                solidrectangle(btnX, btnY, btnX + 120, btnY + 36);
                setlinecolor(0x325A82);
                rectangle(btnX, btnY, btnX + 120, btnY + 36);
                settextcolor(0x14283C);
                settextstyle(20, 0, _T("微软雅黑"));
                int bw = textwidth(L"购买");
                outtextxy(btnX + (120 - bw) / 2, btnY + 8, L"购买");
            }
            else {
                setfillcolor(0x8CA9BF);
                solidrectangle(btnX, btnY, btnX + 120, btnY + 36);
                setlinecolor(0x325A82);
                rectangle(btnX, btnY, btnX + 120, btnY + 36);
                settextcolor(0x14283C);
                settextstyle(20, 0, _T("微软雅黑"));
                int bw = textwidth(L"无法购买");
                outtextxy(btnX + (120 - bw) / 2, btnY + 8, L"无法购买");
            }
            cardN++;
            col++;
            if (col >= 2) { col = 0; row++; }
        }
    }
    bottomX = (screenW - 220) / 2;
    bottomY = 644;
    setfillcolor(0x468CC8);
    solidrectangle(bottomX, bottomY, bottomX + 220, bottomY + 52);
    setlinecolor(0x325A82);
    rectangle(bottomX, bottomY, bottomX + 220, bottomY + 52);
    settextcolor(0x14283C);
    settextstyle(22, 0, _T("微软雅黑"));
    if (runtimeData.game.shop.fromLevelEnd) {
        int bw = textwidth(L"下一关");
        outtextxy(bottomX + (220 - bw) / 2, bottomY + 15, L"下一关");
    }
    else {
        int bw = textwidth(L"继续游戏");
        outtextxy(bottomX + (220 - bw) / 2, bottomY + 15, L"继续游戏");
    }

    while (peekmessage(&msg, EX_MOUSE)) {
        if (msg.message != WM_LBUTTONDOWN) continue;

        for (i = 0; i < 4; i++) {
            if (msg.x > tabX[i] && msg.x < tabX[i] + 150 && msg.y > tabY[i] && msg.y < tabY[i] + 40) {
                runtimeData.game.shop.categoryTab = i;
                //audio_play_sfx();
            }
        }

        if (runtimeData.game.shop.categoryTab != 3) {
            for (i = 0; i < cardN; i++) {
                if (msg.x > cardBtnX[i] && msg.x < cardBtnX[i] + 120 && msg.y > cardBtnY[i] && msg.y < cardBtnY[i] + 36) {
                    flow_shop_buy(cardIdx[i]);
                    //audio_play_sfx();
                }
            }
        }
        else {
            for (i = 0; i < upN; i++) {
                if (msg.x > upBtnX[i] && msg.x < upBtnX[i] + 120 && msg.y > upBtnY[i] && msg.y < upBtnY[i] + 36) {
                    flow_shop_upgrade_weapon(upSlot[i]);
                    //audio_play_sfx();
                }
            }
        }
        if (msg.x > bottomX && msg.x < bottomX + 220 && msg.y > bottomY && msg.y < bottomY + 52) {
            //audio_play_sfx();
            if (runtimeData.game.shop.fromLevelEnd) {
                flow_enter_next_level();
                view_goto(PAGE_BATTLE);
            }
            else {
                flow_close_shop();
                if (runtimeData.game.phase == PHASE_PAUSE) {
                    view_goto(PAGE_PAUSE);
                }
                else if (runtimeData.game.phase == PHASE_TUTORIAL) {
                    view_goto(PAGE_TUTORIAL);
                }
                else {
                    view_goto(PAGE_BATTLE);
                }
            }

        }
    }
}