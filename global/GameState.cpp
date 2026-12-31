/**
 * 文件作用：GameState 的基础操作接口：初始化整局状态、保存/恢复本关开始存档、判断战斗和下一关，全部先留 TODO。
 */

#include <string.h>
#include <time.h>
#include "GameState.h"
#include "GameData.h"
#include "../controller/Rules.h"

/* 作用：开新一局前把整份状态清零，并设好初始值 */
/* 用到的参数/数据：参数 state（整份 GameState）
   要用的函数/取数接口：memset（清零整块）、rules_seed（默认随机种子）
   用到的宏/枚举：PHASE_IDLE、TOTAL_LEVELS（默认 level=1、wantTutorial=1）
*/
void game_state_init(struct GameState* state) {
    if (state == NULL)
        return;
    // 整块内存清零
    memset(state, 0, sizeof(struct GameState));
    // 按要求设置初始值
    state->phase = PHASE_IDLE;
    state->level = 1;
    state->wantTutorial = 1;
    state->characterId = 0;
    state->initWeaponId = 0;
    // 设置随机种子
    rules_seed(123);
}

/* 作用：把玩家和统计复制一份存进 levelStart */
/* 用到的参数/数据：参数 state；要存 state->player、level、killCount、damageDealt、result.score、totalTimeMs、totalGoldEarned
   要用的函数/取数接口：写入 state->levelStart（LevelSnapshot）
*/
void game_state_save_level_start(struct GameState* state) {
    if (state == NULL)
        return;
	state->levelStart.player = state->player;
    state->levelStart.level = state->level;
    state->levelStart.killCount = state->killCount;
    state->levelStart.damageDealt = state->damageDealt;
    state->levelStart.score = state->result.score;
    state->levelStart.totalTimeMs = state->totalTimeMs;
    state->levelStart.totalGoldEarned = state->totalGoldEarned;
}

/* 作用：用 levelStart 里的存档恢复玩家和统计 */
/* 用到的参数/数据：参数 state；要读 state->levelStart.player / level / killCount / damageDealt / score / totalTimeMs / totalGoldEarned
   要用的函数/取数接口：写回 state->player 和相关统计；state->level 保持当前值
*/
void game_state_restore_level_start(struct GameState* state) {
    /* state 为空直接返回；用 levelStart 恢复 player 和各项统计，level 保持当前值 */
    if (state == NULL)
        return;
    state->player = state->levelStart.player;
    state->level = state->levelStart.level;
    state->killCount = state->levelStart.killCount;
    state->damageDealt = state->levelStart.damageDealt;
    state->result.score = state->levelStart.score;
    state->totalTimeMs = state->levelStart.totalTimeMs;
    state->totalGoldEarned = state->levelStart.totalGoldEarned;
}

/* 作用：判断现在是不是战斗阶段 */
/* 用到的参数/数据：参数 state
   要用的函数/取数接口：读 state->phase
   用到的宏/枚举：PHASE_BATTLE
*/
int game_state_is_battle(const struct GameState* state) {
    /* TODO: state 非空且 phase == PHASE_BATTLE 时返回 1，否则返回 0 */
    if (state == NULL)
        return 0;
    if (state->phase == PHASE_BATTLE)
        return 1;
    return 0;
}

/* 作用：判断后面还有没有下一关 */
/* 用到的参数/数据：参数 state
   要用的函数/取数接口：读 state->level
   用到的宏/枚举：TOTAL_LEVELS（level < TOTAL_LEVELS 返回 1）
*/
int game_state_has_next_level(const struct GameState* state) {
    /* TODO: state 非空且 level < TOTAL_LEVELS 时返回 1，否则返回 0 */
    if (state == NULL)
        return 0;
    if (state->level < TOTAL_LEVELS)
        return 1;
    return 0;
}