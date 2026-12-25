/**
 * 文件作用：商店页：只卖 4 类东西——武器、药品、强化剂、升级武器；每件商品限购一次，买完标「已售空」；局内从暂停页点「商店」打开，也可以关卡结算后进；全部用鼠标点击购买（买完立刻生效，不放进背包）、切分类、升级武器、返回或进入下一关。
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

/* 作用：刚进入本页时调用一次，把分类页签恢复成默认（0 武器） */
/* 用到的参数/数据：无参数；把 runtimeData.game.shop.categoryTab 重置为 0
*/
void shop_page_enter(void) {
    /* TODO: 把 runtimeData.game.shop.categoryTab 重置为 0（默认显示武器分类） */
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.shop.categoryTab / sold[] / fromLevelEnd / returnPhase、runtimeData.game.player.gold / weapons[0..5] / weaponCount / hp / maxHp
   要用的函数/取数接口：data_shop_count、data_get_shop_item(i)、data_get_weapon(weaponId)、rules_weapon_upgrade_cost(level)、flow_shop_buy(i)、flow_shop_upgrade_weapon(slot)、flow_close_shop、flow_enter_next_level、view_goto(PAGE_BATTLE / PAUSE / TUTORIAL)、audio_play_sfx、peekmessage、swprintf、EasyX 绘制函数
   用到的宏/枚举：SHOP_ITEM_COUNT、MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL、SHOP_CAT_WEAPON / POTION / BOOST / WEAPON_UPGRADE、PHASE_PAUSE、PHASE_TUTORIAL
*/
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
}