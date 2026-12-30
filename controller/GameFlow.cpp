/**
 * 文件作用：游戏流程的接口骨架：只定义函数和 TODO，具体流程逻辑以后按注释补。
 * 这里只负责规划怎么改 runtimeData.game，不画图也不切页面；页面自己看 phase 去跳页。
 */

#include <string.h>
#include "GameFlow.h"
#include "Player.h"
#include "Battle.h"
#include "Rules.h"
#include "../global/GameData.h"
#include "../global/GameRunTimeData.h"

 /**
  * 作用：初始化指定关卡的战斗状态
  * 参数：level 关卡编号
  */
static void flow_begin_level(int level, int isneedSave)
{
    //获取当前游戏状态的地址
    struct GameState* state = &runtimeData.game;

    //根据关卡编号获取关卡配置
    const struct LevelDef* levelDef = data_get_level(level);
    if (levelDef == NULL)
    {
        return; // 关卡配置为空，直接返回
    }
    state->level = level;

    //根据关卡配置初始化关卡相关数据
    state->levelRemainMs = levelDef->durationMs;

    //设置是否为boss关卡
    state->isBossLevel = levelDef->isBoss;

    //清空场上的敌人
    enemy_clear_all(state);

    //清空场上的子弹
    bullet_clear_all(state);

    //重置关卡相关计时器
    state->spawnTimerMs = 0;
    state->wavesSpawned = 0;
    state->levelKillCount = 0;
    state->levelExpGained = 0;
    state->isTutorial = (level == 0);  //第0关是教程关
    state->levelGoldGained = 0;
    state->finished = 0;
    state->levelTimeMs = 0;

    //如果当前初始化的是教程关，则重置教程相关状态
    if (state->isTutorial)
    {
        //恢复到移动教学阶段
        state->tutorial.step = TUTORIAL_STEP_MOVE;

        //重置教程完成标记
        state->tutorial.done = 0;

        //重置教学步骤计时器
        state->tutorial.stepTimerMs = 0;

        //重置移动教学完成标记
        state->tutorial.moveDone = 0;

        //标记本局教程尚未完成
        state->tutorialDone = 0;

        //保留教程需求
        state->wantTutorial = 1;
    }

    //是否需要保存本关卡进度
    if (isneedSave == 1)
    {
        //从第二关开始进入新关卡回血？
        if (level > 1)
        {
            //计算应该恢复的血量
            int healAmount = rules_heal_amount(state->player.maxHp, LEVEL_START_HEAL_PERCENT);

            //给玩家回血
            player_heal(&state->player, healAmount);

        }
        //保存状态
        game_state_save_level_start(state);
    }

    //生成本关卡第一波敌人
    enemy_spawn_batch(state);

    //根据关卡类型切换游戏阶段
    if (state->isTutorial)
    {
        //进入教程阶段
        state->phase = PHASE_TUTORIAL;
    }
    else
    {
        //进入正式战斗阶段
        state->phase = PHASE_BATTLE;
    }
}
/* 作用：开始新一局：清空旧数据，初始化玩家，记下新老玩家选择，进入开场剧情 */
/* 用到的参数/数据：参数 characterId、wantTutorial；数据 runtimeData.game
   要用的函数/取数接口：game_state_init、data_get_character(characterId)、player_init
   用到的宏/枚举：STORY_ID_OPENING、PHASE_STORY_OPENING、STORY_ID_*、MAX_CHARACTERS
*/
void flow_start_new_game(int characterId, int wantTutorial) {
    /* TODO:
       1. 取 &runtimeData.game，调用 game_state_init 清空整局数据；
       2. 记下 characterId 和 wantTutorial（1 新手：剧情后进教程关；0 老玩家：直接第 1 关）；
       3. 按角色表确定初始武器 initWeaponId，调用 player_init 初始化玩家；
       4. 剧情进度重置到开场（storyId=STORY_ID_OPENING，lineIndex/charIndex/charTimerMs/finished=0，introDone=0）；
       5. 把 phase 设成 PHASE_STORY_OPENING。 */
    struct GameState* state = &runtimeData.game;

    //获取角色配置
    const struct CharacterDef* character = data_get_character(characterId);

    //判断是否为空指针
    if (character == NULL)
    {
        return; // 角色配置为空，直接返回
    }

    //初始化本局游戏数据
    game_state_init(state);


    state->characterId = characterId;
    state->wantTutorial = wantTutorial;
    state->initWeaponId = character->initWeaponId;

    //初始化玩家
    player_init(&state->player, characterId, state->initWeaponId);

    // game_state_init 已经清零了剧情进度和 introDone，从开场第一句开始
    state->story.storyId = STORY_ID_OPENING;
    state->phase = PHASE_STORY_OPENING;

    // StoryPage 的绘制和按钮接好后，把这里改成 true
    const bool storyPageReady = false;
    if (!storyPageReady || data_story_count(STORY_ID_OPENING) == 0)
    {
        // 页面或台词还没准备好时，直接走跳过剧情的流程
        flow_story_skip();
    }
}

/* 作用：根据移动和击杀进度推进教程，每帧最多切换一个步骤 */
static void flow_update_tutorial(int dlt)
{
    struct GameState* state = &runtimeData.game;
    struct TutorialState* tutorial = &state->tutorial;

    tutorial->stepTimerMs += dlt;
    switch (tutorial->step)
    {
        case TUTORIAL_STEP_MOVE:
            // 玩家移动过一次后，提示武器会自动攻击
            if (tutorial->moveDone)
            {
                tutorial->step = TUTORIAL_STEP_ATTACK;
                tutorial->stepTimerMs = 0;
            }
            break;

        case TUTORIAL_STEP_ATTACK:
            // 第一只小怪死亡后，提示击杀奖励
            if (state->levelKillCount >= 1)
            {
                tutorial->step = TUTORIAL_STEP_REWARD;
                tutorial->stepTimerMs = 0;
            }
            break;

        case TUTORIAL_STEP_REWARD:
            // 教程只刷一波，击杀全部小怪后结束教学
            if (state->levelKillCount >= TUTORIAL_ENEMY_COUNT)
            {
                tutorial->step = TUTORIAL_STEP_CLEAR;
                tutorial->stepTimerMs = 0;
            }
            break;

        case TUTORIAL_STEP_CLEAR:
            // 保留教程完成提示1.5秒，暂停时不累计时间
            if (tutorial->stepTimerMs < 1500)
            {
                break;
            }

            // 复用关卡初始化，清场、保存第一关快照并生成首波敌人
            // 自然完成和主动跳过共用同一套收尾逻辑
            flow_tutorial_skip();
            break;
    }
}

// 打字和点击补全共用同一种计数方式
static int flow_story_char_count(const struct StoryLineDef* line)
{
    // UTF-8 的一个汉字占多个字节，只数每个字符的第一个字节
    int charCount = 0;
    for (int i = 0; line->text[i] != '\0'; i++)
    {
        unsigned char byte = line->text[i];
        if (byte < 0x80 || byte >= 0xC0)
        {
            charCount++;
        }
    }
    return charCount;
}

/* 作用：每帧推进流程：按当前阶段跑该跑的逻辑 */
/* 用到的参数/数据：参数 dlt；数据 runtimeData.game 的 phase / finished / level / levelRemainMs / spawnTimerMs / wavesSpawned / tutorial / player / enemies / bullets
   要用的函数/取数接口：player_update、player_weapons_update、enemy_update_all、bullet_update_all、enemy_spawn_batch、enemy_count_alive、enemy_has_alive_boss、rules_level_pass、rules_score、rules_rating、data_get_level
   用到的宏/枚举：PHASE_TUTORIAL、PHASE_BATTLE、TUTORIAL_ENEMY_COUNT、TUTORIAL_STEP_MOVE / ATTACK / REWARD / CLEAR、STORY_ID_*
*/
void flow_update(int dlt) {
    /* TODO: 后续接入开场剧情和教程阶段
       - PHASE_STORY_OPENING：按 dlt 推进剧情打字机（累加时间，到点让 charIndex 加 1；整段播完由页面翻页）；
       - PHASE_TUTORIAL：和战斗关一样更新玩家、武器、敌人、子弹并累加 levelTimeMs；不扣倒计时；
         开局只刷一次 TUTORIAL_ENEMY_COUNT 只最简单的小怪；按 tutorial.step 推进提示：
           MOVE：玩家按方向键走过一次（tutorial.moveDone==1）→ 进入 ATTACK；
           ATTACK：第一只小怪被打死（levelKillCount>=1）→ 进入 REWARD；
           REWARD：levelKillCount>=TUTORIAL_ENEMY_COUNT → 进入 CLEAR；
           CLEAR：tutorial.done=1、tutorialDone=1、wantTutorial=0，清掉子弹，
                  设 level=1、isTutorial=0、phase=PHASE_BATTLE；
    */

    struct GameState* state = &runtimeData.game;
    if (dlt < 0)
    {
        return;
    }

    // 胜利或失败时游戏已经结束，但剧情页仍然需要逐字显示台词
    if (state->phase == PHASE_STORY_OPENING || runtimeData.currentPage == PAGE_STORY)
    {
        struct StoryState* story = &state->story;
        if (story->finished)
        {
            return;
        }

        const struct StoryLineDef* line = data_get_story_line(story->storyId, story->lineIndex);
        if (line == NULL)
        {
            return;
        }

        // 每 50 毫秒显示一个字，剩余时间留给下一帧
        const int intervalMs = 50;
        int charCount = flow_story_char_count(line);
        story->charTimerMs += dlt;
        while (story->charTimerMs >= intervalMs && story->charIndex < charCount)
        {
            story->charTimerMs -= intervalMs;
            story->charIndex++;
        }

        // 打完本句后等待玩家点击继续，不自动翻页
        if (story->charIndex == charCount)
        {
            story->charTimerMs = 0;
        }
        return;
    }

    if (state->finished) {
        return;
    }
    if (state->phase != PHASE_BATTLE && state->phase != PHASE_TUTORIAL) {
        return; // 非战斗阶段不推进战斗
    }

    // 更新玩家、武器、敌人和子弹
    player_update(state, dlt);
    player_weapons_update(state, dlt);
    enemy_update_all(state, dlt);
    bullet_update_all(state, dlt);

    // 累计本关和整局游戏的用时
    state->levelTimeMs += dlt;

    // 教程只累计本关时间，不参与整局计时、倒计时和周期刷怪
    if (!state->isTutorial)
    {
        state->totalTimeMs += dlt;

        // 普通关倒计时最低为 0，Boss 关的剩余时间始终为 0
        if (state->levelRemainMs > 0) {
            state->levelRemainMs -= dlt;
            if (state->levelRemainMs <= 0) {
                state->levelRemainMs = 0;
            }
        }

        // 获取当前关卡配置
        const struct LevelDef* levelDef = data_get_level(state->level);
        if (!levelDef) {
            return;
        }

        // 只有普通关尚未刷完所有波次时，才继续累计刷怪时间
        if (!state->isBossLevel && state->wavesSpawned < levelDef->totalWaves) {
            state->spawnTimerMs += dlt;
            if (state->spawnTimerMs >= levelDef->spawnIntervalMs) {
                // 扣除一次刷怪间隔，多出的时间留给下一波
                state->spawnTimerMs -= levelDef->spawnIntervalMs;
                enemy_spawn_batch(state);
            }
        }
    }

    // 先判断玩家是否死亡，避免同一帧又判定过关
    if (state->player.hp <= 0) {
        state->finished = 1;
        state->phase = PHASE_DEFEAT;
    }
    else if (state->isTutorial)
    {
        flow_update_tutorial(dlt);
    }
    else if (rules_level_pass(state)) {
        if (game_state_has_next_level(state)) {
            // 还有下一关，先进入本关结算
            state->phase = PHASE_LEVEL_RESULT;
        }
        else {
            // 通过最后一关，整局游戏胜利
            state->finished = 1;
            state->phase = PHASE_VICTORY;
            // 只在胜负确定时准备对应的剧情，是否进入剧情页由页面决定
            state->story.storyId = STORY_ID_VICTORY;
            state->story.lineIndex = 0;
            state->story.charIndex = 0;
            state->story.charTimerMs = 0;
            state->story.finished = 0;
        }
    }

    // 只有整局游戏结束时，才统计最终成绩
    if (state->finished) {
        state->result.valid = 1;
        state->result.victory = (state->phase == PHASE_VICTORY);
        state->result.levelReached = state->level;
        state->result.totalKills = state->killCount;
        state->result.goldGot = state->totalGoldEarned;
        state->result.elapsedMs = state->totalTimeMs;
        state->result.damageDealt = state->damageDealt;
        state->result.score = rules_score(state);
        state->result.rating = rules_rating(state->totalTimeMs, state->player.hitCount);
    }
}

/* 作用：按方向输入移动玩家 */
/* 用到的参数/数据：参数 dirX、dirY、dlt；读 runtimeData.game.phase
   要用的函数/取数接口：player_move(&runtimeData.game, dirX, dirY, dlt)
   用到的宏/枚举：PHASE_BATTLE、PHASE_TUTORIAL
*/
void flow_move_player(int dirX, int dirY, int dlt) {
    /* TODO: 只在 PHASE_BATTLE 或 PHASE_TUTORIAL 阶段调用 player_move(state, dirX, dirY, dlt) */
    struct GameState* state = &runtimeData.game;
    if (state->phase == PHASE_BATTLE || state->phase == PHASE_TUTORIAL)
    {
        // 记录移动前的位置
        float oldX = state->player.x;
        float oldY = state->player.y;

        player_move(state, dirX, dirY, dlt);

        // 教程中只有位置发生变化才算移动成功，贴墙向外走不算
        if (state->phase == PHASE_TUTORIAL &&
            (state->player.x != oldX || state->player.y != oldY))
        {
            state->tutorial.moveDone = 1;
        }
    }
    (void)dirX;
    (void)dirY;
    (void)dlt;
}

/* 作用：剧情翻页：没显示完先补全，显示完了下一句，最后一句结束后切阶段 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.story（storyId、lineIndex、charIndex、finished）、phase、level、wantTutorial
   要用的函数/取数接口：data_story_count、data_get_story_line、enemy_spawn_batch、enemy_clear_all、bullet_clear_all
   用到的宏/枚举：STORY_ID_OPENING / VICTORY / DEFEAT、PHASE_TUTORIAL / BATTLE / VICTORY、TUTORIAL_ENEMY_COUNT
*/
void flow_story_next(void) {
    /* TODO: story.finished 为真就直接返回；当前句没显示完就先补全整句；显示完了就 lineIndex+1；
       最后一句结束后设 finished=1，并按开场/结局把 phase 切到教程关、第 1 关战斗或对应结算页；
       进教程关时设好 level=0、isTutorial=1、不限时并刷 TUTORIAL_ENEMY_COUNT 只小怪 */

    struct StoryState* story = &runtimeData.game.story;
    if (story->finished)
    {
        return;
    }

    // 没有可播放的台词时，直接走剧情结束流程
    int lineCount = data_story_count(story->storyId);
    if (story->lineIndex >= lineCount)
    {
        flow_story_skip();
        return;
    }

    const struct StoryLineDef* line = data_get_story_line(story->storyId, story->lineIndex);
    if (line == NULL)
    {
        return;
    }

    int charCount = flow_story_char_count(line);

    story->charTimerMs = 0;
    // 这一句还没打完，本次点击只补全台词
    if (story->charIndex < charCount)
    {
        story->charIndex = charCount;
        return;
    }

    // 还有下一句，从头开始打字
    if (story->lineIndex + 1 < lineCount)
    {
        story->lineIndex++;
        story->charIndex = 0;
        return;
    }

    // 最后一句已显示完，和跳过剧情共用同一套收尾逻辑
    flow_story_skip();
}

/* 作用：跳过整段剧情：标记结束，并把阶段切到教程关或第 1 关战斗 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.story、introDone、wantTutorial、level、isTutorial、phase
   要用的函数/取数接口：enemy_clear_all、bullet_clear_all、enemy_spawn_batch
   用到的宏/枚举：PHASE_TUTORIAL、PHASE_BATTLE、TUTORIAL_STEP_MOVE、TUTORIAL_ENEMY_COUNT
*/
void flow_story_skip(void) {
    /* TODO: 设 story.finished=1、introDone=1；按 wantTutorial 判断：
       为 1（新手）就设 phase=PHASE_TUTORIAL、level=0、isTutorial=1、levelRemainMs=0、
       tutorial.step=TUTORIAL_STEP_MOVE，并刷一次 TUTORIAL_ENEMY_COUNT 只简单小怪；
       为 0（老玩家）就设 phase=PHASE_BATTLE、level=1、isTutorial=0，并刷第 1 关敌人 */

    struct GameState* state = &runtimeData.game;
    struct StoryState* story = &state->story;

    // 同一段剧情只处理一次，防止连续点击重复进入关卡
    if (story->finished)
    {
        return;
    }

    switch (story->storyId)
    {
    case STORY_ID_OPENING:
        // 开场剧情结束后，按选角前的选择进入教程关或第一关
        if (state->phase != PHASE_STORY_OPENING)
        {
            return;
        }
        //根据玩家的选择初始化关卡，并保存本关开始时的状态
        if (state->wantTutorial)
        {
            //新手玩家，进入第0关（教程关）
            flow_begin_level(0, 1);
        }
        else
        {
            //老玩家，直接进入第1关
            flow_begin_level(1, 1);
        }

        // 如果关卡数据缺失，初始化会提前返回，仍停留在开场阶段
        if (state->phase == PHASE_STORY_OPENING)
        {
            return;
        }
        state->introDone = 1;
        break;

    case STORY_ID_VICTORY:
        state->phase = PHASE_VICTORY;
        break;

    case STORY_ID_DEFEAT:
        state->phase = PHASE_DEFEAT;
        break;

    default:
        return;
    }

    story->finished = 1;
}

/* 作用：跳过教程关：标记完成并切到第 1 关战斗 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.tutorial、tutorialDone、wantTutorial、level、isTutorial、phase
   要用的函数/取数接口：enemy_clear_all、bullet_clear_all、enemy_spawn_batch
   用到的宏/枚举：PHASE_BATTLE
*/
void flow_tutorial_skip(void) {
    /* TODO: 设 tutorial.done=1、tutorialDone=1、wantTutorial=0，清掉子弹；
       设 level=1、isTutorial=0、phase=PHASE_BATTLE，并刷第 1 关敌人 */

       //获取当前游戏状态
    struct GameState* state = &runtimeData.game;

    //只允许在教程阶段跳过，避免重复点击导致第一关重新初始化
    if (state->phase != PHASE_TUTORIAL)
    {
        return;
    }

    //初始化正式第一关
    flow_begin_level(1, 1);

    //确认成功进入第一关后，再更新教程标记
    if (state->phase == PHASE_BATTLE)
    {
        state->tutorial.done = 1;
        state->tutorialDone = 1;
        state->wantTutorial = 0;
    }
}

/* 作用：暂停游戏：记下暂停前阶段，把 phase 切到 PHASE_PAUSE */
/* 用到的参数/数据：无参数；数据 runtimeData.game.phase、pausedFromPhase
   要用的函数/取数接口：写 state->pausedFromPhase / phase
   用到的宏/枚举：PHASE_BATTLE、PHASE_TUTORIAL、PHASE_PAUSE
*/
void flow_pause(void) {
    /* TODO: 只有 PHASE_BATTLE / PHASE_TUTORIAL 能暂停；先把当前 phase 记到 pausedFromPhase，
       再把 phase 设成 PHASE_PAUSE（暂停期间不计时） */
    if (runtimeData.game.phase == PHASE_BATTLE || runtimeData.game.phase == PHASE_TUTORIAL) {
        runtimeData.game.pausedFromPhase = runtimeData.game.phase;
        runtimeData.game.phase = PHASE_PAUSE;
    }
}

/* 作用：从暂停恢复：把 phase 切回暂停前的阶段 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.phase、pausedFromPhase
   要用的函数/取数接口：读/写 state->phase
   用到的宏/枚举：PHASE_PAUSE
*/
void flow_resume(void) {
    /* TODO: 当前是 PHASE_PAUSE 时，把 phase 恢复成 pausedFromPhase */
    if (runtimeData.game.phase == PHASE_PAUSE) {
        runtimeData.game.phase = runtimeData.game.pausedFromPhase;
    }
}

/* 作用：重新开始本关：用本关开始时的存档恢复，清空敌人和子弹，回到暂停前阶段 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.pausedFromPhase、phase、tutorial、level、isTutorial、levelTimeMs、levelRemainMs、spawnTimerMs、wavesSpawned、levelKillCount、levelExpGained、levelGoldGained
   要用的函数/取数接口：game_state_restore_level_start、enemy_clear_all、bullet_clear_all、enemy_spawn_batch
   用到的宏/枚举：PHASE_TUTORIAL、PHASE_BATTLE、TUTORIAL_ENEMY_COUNT、TUTORIAL_STEP_MOVE
*/
void flow_restart_level(void) {
    /* TODO: 调用 game_state_restore_level_start、enemy_clear_all、bullet_clear_all，
       把 phase 恢复到 pausedFromPhase，并重置本关计时/刷怪状态 */

       //获取当前游戏状态的地址
    struct GameState* state = &runtimeData.game;

    //根据当前关卡编号获取关卡配置
    const struct LevelDef* levelDef = data_get_level(state->level);

    //很没必要的空指针的处理，因为接口允许返回空指针
    if (levelDef == NULL)return;

    //恢复本关开始时的存档
    game_state_restore_level_start(state);

    //重新初始化当前关卡
    flow_begin_level(state->level, 0);
    //TODO: 重新生成第一波敌人，待确认波次计数的负责方
    //TODO: 待确认重开本关时商店购买状态是否需要回滚
}

/* 作用：放弃本局：标记本局结束并回到空闲阶段 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.finished、phase
   要用的函数/取数接口：写 state->finished / phase
   用到的宏/枚举：PHASE_IDLE
*/
void flow_abandon_game(void) {
    /* TODO: 设 finished=1、phase=PHASE_IDLE（具体跳哪个页面由页面负责） */
    runtimeData.game.finished = 1;
    runtimeData.game.phase = PHASE_IDLE;
}

/* 作用：确认关卡结算，准备进入下一关或结算 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.level、pendingUpgrades、shop、phase、result
   要用的函数/取数接口：game_state_has_next_level、data_get_level、enemy_clear_all、bullet_clear_all、enemy_spawn_batch
   用到的宏/枚举：PHASE_UPGRADE、PHASE_SHOP、PHASE_BATTLE、PHASE_VICTORY、TOTAL_LEVELS
*/
void flow_confirm_level_result(void) {
    /* TODO: 根据是否还有下一关决定后续 phase/页面，并重置本关临时统计 */
    struct GameState* state = &runtimeData.game;
    if (state->pendingUpgrades > 0)
    {
        //标记本次强化来自关卡结算
        state->upgrade.fromLevelEnd = 1;
        //游戏阶段切换到强化阶段
        state->phase = PHASE_UPGRADE;
    }
    else {
        //标记本次进入商店来自关卡结算
        state->shop.fromLevelEnd = 1;
        //游戏阶段切换到商店阶段
        state->phase = PHASE_SHOP;
    }
}

/* 作用：升级三选一：检查下标并应用选中的强化卡 */
/* 用到的参数/数据：参数 cardIndex；数据 runtimeData.game.upgrade.cardIds / selectedIndex / fromLevelEnd、pendingUpgrades、phase
   要用的函数/取数接口：data_upgrade_count、data_get_upgrade(cardId)、player_apply_upgrade
   用到的宏/枚举：UPGRADE_CARD_COUNT、PHASE_UPGRADE、PHASE_BATTLE、PHASE_SHOP、PHASE_VICTORY
*/
void flow_select_upgrade(int cardIndex) {
    struct GameState* state = &runtimeData.game;

    if (state->phase != PHASE_UPGRADE) {
        return;
    }
    if (state->pendingUpgrades <= 0) {
        return;
    }
    if (cardIndex < 0 || cardIndex >= UPGRADE_CARD_COUNT) {
        return;
    }

    int cardId = state->upgrade.cardIds[cardIndex];
    int cardCount = data_upgrade_count();
    if (cardId < 0 || cardId >= cardCount) {
        return;
    }
    const struct UpgradeCardDef* card = data_get_upgrade(cardId);
    if (card == NULL) {
        return;
    }

    state->upgrade.selectedIndex = cardIndex;
    int fromLevelEnd = state->upgrade.fromLevelEnd;
    player_apply_upgrade(&state->player, card->effect, card->value);
    state->pendingUpgrades--;


    if (state->pendingUpgrades > 0) {
        for (int k = 0; k < UPGRADE_CARD_COUNT;k++) {
            state->upgrade.cardIds[k] = -1;
        }
        for (int k = 0; k < UPGRADE_CARD_COUNT; k++) {
            int weights[MAX_UPGRADES];
            int totalWeight = 0;
            for (int i = 0; i < MAX_UPGRADES; i++) {
                weights[i] = 0;
            }
            for (int i = 0; i < cardCount; i++) {
                const struct UpgradeCardDef* nextCard = data_get_upgrade(i);
                if (nextCard == NULL || nextCard->weight <= 0) {
                    continue;
                }

                int alreadyChosen = 0;
                for (int j = 0; j < k; j++) {
                    if (state->upgrade.cardIds[j] == i) {
                        alreadyChosen = 1;
                        break;
                    }
                }
                if (alreadyChosen) {
                    continue;
                }
                weights[i] = nextCard->weight;
                totalWeight += weights[i];
            }
            if (totalWeight <= 0) {
                break;
            }
            int picked = rules_pick_weighted(weights, cardCount, totalWeight);
            state->upgrade.cardIds[k] = picked;
        }
        state->upgrade.selectedIndex = 0;
        return;
    }


    state->upgrade.fromLevelEnd = 0;
    if (fromLevelEnd) {

        if (!game_state_has_next_level(state)) {
            state->phase = PHASE_VICTORY;
            return;
        }
        state->shop.fromLevelEnd = 1;
        state->shop.returnPhase = PHASE_LEVEL_RESULT;
        state->shop.categoryTab = 0;
        state->phase = PHASE_SHOP;
    }
    else {

        state->phase = state->isTutorial ? PHASE_TUTORIAL : PHASE_BATTLE;
    }
}

/*-> 作用：打开商店：记下打开前阶段，把 phase 切到 PHASE_SHOP */
/* 用到的参数/数据：无参数；数据 runtimeData.game.shop.returnPhase / fromLevelEnd / categoryTab、phase
   要用的函数/取数接口：写 shop / phase
   用到的宏/枚举：PHASE_SHOP、PHASE_PAUSE
*/

void flow_open_shop(void) {
    /* TODO: 记下 returnPhase 和 fromLevelEnd，设 categoryTab=0，把 phase 切到 PHASE_SHOP */
    struct GameState* state = &runtimeData.game;
    state->shop.returnPhase = state->phase;
    state->shop.fromLevelEnd = (state->phase == PHASE_LEVEL_RESULT);
    state->shop.categoryTab = 0;
    state->phase = PHASE_SHOP;
}

/* ->作用：关闭商店：回到打开前阶段 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.shop.returnPhase / fromLevelEnd、phase
   要用的函数/取数接口：写 phase
   用到的宏/枚举：PHASE_PAUSE、PHASE_BATTLE、PHASE_LEVEL_RESULT
*/
void flow_close_shop(void) {
    /* TODO: 把 phase 恢复到 returnPhase；如果是关卡结算后进来的，按关卡结束流程走 */
    struct GameState* state = &runtimeData.game;
    if (state->shop.fromLevelEnd) {
        return;
    }
    state->phase = state->shop.returnPhase;
}

/* ->作用：商店买东西：扣金币、发货、标记已售空 */
/* 用到的参数/数据：参数 itemId；数据 runtimeData.game.player.gold / hp / maxHp / weapons、shop.sold[itemId] / categoryTab、phase
   要用的函数/取数接口：data_shop_count、data_get_shop_item(itemId)、rules_heal_amount、player_heal、player_apply_upgrade、player_add_weapon
   用到的宏/枚举：SHOP_ITEM_COUNT、SHOP_CAT_WEAPON / POTION / BOOST、MAX_WEAPON_SLOTS
*/
void flow_shop_buy(int itemId) {
    /* TODO: 查商品表并检查下标/是否已卖空/金币够不够 → 扣钱 → 按类型发货
       （武器/药品/强化剂/升级武器）→ 设置 shop.sold[itemId]=1 */
    (void)itemId;
    struct GameState* state = &runtimeData.game;
    struct Player* player = &state->player;
    if (itemId < 0 || itemId >= SHOP_ITEM_COUNT || itemId >= data_shop_count()) {
        return;
    }
    if (state->shop.sold[itemId]) {
        return;
    }
    const struct ShopItemDef* item = data_get_shop_item(itemId);
    if (player->gold < item->price) {
        return;
    }
    if (item->category == SHOP_CAT_POTION) {
        if (player->hp >= player->maxHp) {
            return;
        }
    }
    else if (item->category == SHOP_CAT_WEAPON) {
        if (player->weaponCount >= MAX_WEAPON_SLOTS)
            return;
        for (int k = 0; k < MAX_WEAPON_SLOTS; k++) {
            if (player->weapons[k].weaponId == item->weaponId)
                return;
        }
    }
    player->gold -= item->price;
    int provide = 1;
    switch (item->category) {
    case SHOP_CAT_WEAPON: {
        provide = player_add_weapon(player, item->weaponId, 1);
        break;
    }
    case SHOP_CAT_POTION: {
        int heal = rules_heal_amount(player->maxHp, item->value);
        player_heal(player, heal);
        break;
    }
    case SHOP_CAT_BOOST:
        player_apply_upgrade(player, item->effect, item->value);
        break;
    default:
        provide = 0;
        break;
    }
    if (!provide) {
        player->gold += item->price;
        return;
    }
    state->shop.sold[itemId] = 1;
}

/* ->作用：商店升级武器：扣金币并提升武器等级 */
/* 用到的参数/数据：参数 weaponSlot；数据 runtimeData.game.player.gold、player.weapons[weaponSlot]
   要用的函数/取数接口：rules_weapon_upgrade_cost(slot->level)、player_upgrade_weapon(&state->player, weaponSlot)
   用到的宏/枚举：MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL
*/
void flow_shop_upgrade_weapon(int weaponSlot) {
    /* TODO: 找武器栏里第 weaponSlot 把武器 → 用 rules_weapon_upgrade_cost 算价格 → 检查金币 → 扣钱并升级 */
    (void)weaponSlot;
    struct GameState* state = &runtimeData.game;
    struct Player* player = &state->player;
    struct WeaponSlot* slot;
    slot = &player->weapons[weaponSlot];
    if (slot->weaponId == -1)
        return;
    if (slot->level >= WEAPON_MAX_LEVEL)
        return;
    if (rules_weapon_upgrade_cost(slot->level) < 0)
        return;
    if (player->gold < rules_weapon_upgrade_cost(slot->level))
        return;
    player->gold -= rules_weapon_upgrade_cost(slot->level);
    if (!player_upgrade_weapon(player, weaponSlot)) {
        player->gold += rules_weapon_upgrade_cost(slot->level);
        return;
    }
}

/* 作用：进入下一关：关卡号加 1 并关闭结算标记 */
/* 用到的参数/数据：无参数；数据 runtimeData.game.level、player.maxHp / hp、shop.fromLevelEnd、levelTimeMs、levelRemainMs、spawnTimerMs、wavesSpawned、levelKillCount、levelExpGained、levelGoldGained
   要用的函数/取数接口：data_get_level、rules_heal_amount、player_heal、enemy_clear_all、bullet_clear_all、enemy_spawn_batch、game_state_save_level_start
   用到的宏/枚举：TOTAL_LEVELS、LEVEL_START_HEAL_PERCENT、PHASE_BATTLE
*/
void flow_enter_next_level(void) {
    /* TODO: 关卡号加 1，关闭 fromLevelEnd，按新关卡初始化敌人/子弹/倒计时并切到对应阶段 */

    //获取游戏状态
    struct GameState* state = &runtimeData.game;

    //计算下一关的编号
    int nextLevel = state->level + 1;

    //初始化下一关
    flow_begin_level(nextLevel, 1);
    state->phase = PHASE_BATTLE;

    //进入下一关之后关闭商店结算标记
    if (state->level == nextLevel)
        state->shop.fromLevelEnd = 0;
}