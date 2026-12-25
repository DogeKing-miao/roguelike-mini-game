/**
 * 文件作用：游戏流程的接口骨架：只定义函数和 TODO，具体流程逻辑以后按注释补。
 * 这里只负责规划怎么改 runtimeData.game，不画图也不切页面；页面自己看 phase 去跳页。
 */

#include "GameFlow.h"

/* 作用：开始新一局：清空旧数据，初始化玩家，记下新老玩家选择，进入开场剧情 */
void flow_start_new_game(int characterId, int wantTutorial) {
    /* TODO:
       1. 取 &runtimeData.game，调用 game_state_init 清空整局数据；
       2. 记下 characterId 和 wantTutorial（1 新手：剧情后进教程关；0 老玩家：直接第 1 关）；
       3. 按角色表确定初始武器 initWeaponId，调用 player_init 初始化玩家；
       4. 剧情进度重置到开场（storyId=STORY_ID_OPENING，lineIndex/charIndex/charTimerMs/finished=0，introDone=0）；
       5. 把 phase 设成 PHASE_STORY_OPENING。 */
    (void)characterId;
    (void)wantTutorial;
}

/* 作用：每帧推进流程：按当前阶段跑该跑的逻辑 */
void flow_update(int dlt) {
    /* TODO: 取 &runtimeData.game；finished 为真或 dlt<0 就直接返回；然后按 phase 分支：
       - PHASE_STORY_OPENING：按 dlt 推进剧情打字机（累加时间，到点让 charIndex 加 1；整段播完由页面翻页）；
       - PHASE_TUTORIAL：和战斗关一样更新玩家、武器、敌人、子弹并累加 levelTimeMs；不扣倒计时；
         开局只刷一次 TUTORIAL_ENEMY_COUNT 只最简单的小怪；按 tutorial.step 推进提示：
           MOVE：玩家按方向键走过一次（tutorial.moveDone==1）→ 进入 ATTACK；
           ATTACK：第一只小怪被打死（levelKillCount>=1）→ 进入 REWARD；
           REWARD：levelKillCount>=TUTORIAL_ENEMY_COUNT → 进入 CLEAR；
           CLEAR：tutorial.done=1、tutorialDone=1、wantTutorial=0，清掉子弹，
                  设 level=1、isTutorial=0、phase=PHASE_BATTLE；
       - PHASE_BATTLE：更新玩家、武器、敌人、子弹并累加 levelTimeMs；普通关按 dlt 减少 levelRemainMs
         （每关倒计时 30~60 秒）和刷怪计时；levelRemainMs 归零且玩家存活，或者场上敌人清空，就过关；
         Boss 关没有时间限制（levelRemainMs 一直是 0），只有打死 Boss 才过关；玩家死了就失败；
       - 其他阶段默认不推进。 */
    (void)dlt;
}

/* 作用：按方向输入移动玩家 */
void flow_move_player(int dirX, int dirY, int dlt) {
    /* TODO: 只在 PHASE_BATTLE 或 PHASE_TUTORIAL 阶段调用 player_move(state, dirX, dirY, dlt) */
    (void)dirX;
    (void)dirY;
    (void)dlt;
}

/* 作用：剧情翻页：没显示完先补全，显示完了下一句，最后一句结束后切阶段 */
void flow_story_next(void) {
    /* TODO: story.finished 为真就直接返回；当前句没显示完就先补全整句；显示完了就 lineIndex+1；
       最后一句结束后设 finished=1，并按开场/结局把 phase 切到教程关、第 1 关战斗或对应结算页；
       进教程关时设好 level=0、isTutorial=1、不限时并刷 TUTORIAL_ENEMY_COUNT 只小怪 */
}

/* 作用：跳过整段剧情：标记结束，并把阶段切到教程关或第 1 关战斗 */
void flow_story_skip(void) {
    /* TODO: 设 story.finished=1、introDone=1；按 wantTutorial 判断：
       为 1（新手）就设 phase=PHASE_TUTORIAL、level=0、isTutorial=1、levelRemainMs=0、
       tutorial.step=TUTORIAL_STEP_MOVE，并刷一次 TUTORIAL_ENEMY_COUNT 只简单小怪；
       为 0（老玩家）就设 phase=PHASE_BATTLE、level=1、isTutorial=0，并刷第 1 关敌人 */
}

/* 作用：跳过教程关：标记完成并切到第 1 关战斗 */
void flow_tutorial_skip(void) {
    /* TODO: 设 tutorial.done=1、tutorialDone=1、wantTutorial=0，清掉子弹；
       设 level=1、isTutorial=0、phase=PHASE_BATTLE，并刷第 1 关敌人 */
}

/* 作用：暂停游戏：记下暂停前阶段，把 phase 切到 PHASE_PAUSE */
void flow_pause(void) {
    /* TODO: 只有 PHASE_BATTLE / PHASE_TUTORIAL 能暂停；先把当前 phase 记到 pausedFromPhase，
       再把 phase 设成 PHASE_PAUSE（暂停期间不计时） */
}

/* 作用：从暂停恢复：把 phase 切回暂停前的阶段 */
void flow_resume(void) {
    /* TODO: 当前是 PHASE_PAUSE 时，把 phase 恢复成 pausedFromPhase */
}

/* 作用：重新开始本关：用本关开始时的存档恢复，清空敌人和子弹，回到暂停前阶段 */
void flow_restart_level(void) {
    /* TODO: 调用 game_state_restore_level_start、enemy_clear_all、bullet_clear_all，
       把 phase 恢复到 pausedFromPhase，并重置本关计时/刷怪状态 */
}

/* 作用：放弃本局：标记本局结束并回到空闲阶段 */
void flow_abandon_game(void) {
    /* TODO: 设 finished=1、phase=PHASE_IDLE（具体跳哪个页面由页面负责） */
}

/* 作用：确认关卡结算，准备进入下一关或结算 */
void flow_confirm_level_result(void) {
    /* TODO: 根据是否还有下一关决定后续 phase/页面，并重置本关临时统计 */
}

/* 作用：升级三选一：检查下标并应用选中的强化卡 */
void flow_select_upgrade(int cardIndex) {
    /* TODO: 检查 cardIndex 是否在 0..data_upgrade_count()-1 之间；
       查卡表拿到卡，调用 player_apply_upgrade 应用效果；pendingUpgrades 减 1；
       减到 0 后按原流程回到战斗或打开商店 */
    (void)cardIndex;
}

/* 作用：打开商店：记下打开前阶段，把 phase 切到 PHASE_SHOP */
void flow_open_shop(void) {
    /* TODO: 记下 returnPhase 和 fromLevelEnd，设 categoryTab=0，把 phase 切到 PHASE_SHOP */
}

/* 作用：关闭商店：回到打开前阶段 */
void flow_close_shop(void) {
    /* TODO: 把 phase 恢复到 returnPhase；如果是关卡结算后进来的，按关卡结束流程走 */
}

/* 作用：商店买东西：扣金币、发货、标记已售空 */
void flow_shop_buy(int itemId) {
    /* TODO: 查商品表并检查下标/是否已卖空/金币够不够 → 扣钱 → 按类型发货
       （武器/药品/强化剂/升级武器）→ 设置 shop.sold[itemId]=1 */
    (void)itemId;
}

/* 作用：商店升级武器：扣金币并提升武器等级 */
void flow_shop_upgrade_weapon(int weaponSlot) {
    /* TODO: 找武器栏里第 weaponSlot 把武器 → 用 rules_weapon_upgrade_cost 算价格 → 检查金币 → 扣钱并升级 */
    (void)weaponSlot;
}

/* 作用：进入下一关：关卡号加 1 并关闭结算标记 */
void flow_enter_next_level(void) {
    /* TODO: 关卡号加 1，关闭 fromLevelEnd，按新关卡初始化敌人/子弹/倒计时并切到对应阶段 */
}