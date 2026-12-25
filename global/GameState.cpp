/**
 * 文件作用：GameState 的基础操作接口：初始化整局状态、保存/恢复本关开始存档、判断战斗和下一关，全部先留 TODO。
 */

#include "GameState.h"

/* 作用：开新一局前把整份状态清零，并设好初始值 */
void game_state_init(struct GameState* state) {
    /* TODO: state 为空直接返回；整块 memset 清零；
       设默认 phase=PHASE_IDLE、level=1、wantTutorial=1、characterId=0、initWeaponId=0；
       新局时在这里给随机数设一个默认种子 */
    (void)state;
}

/* 作用：把玩家和统计复制一份存进 levelStart */
void game_state_save_level_start(struct GameState* state) {
    /* TODO: state 为空直接返回；把 player、level、killCount、damageDealt、score、elapsedMs 复制到 levelStart */
    (void)state;
}

/* 作用：用 levelStart 里的存档恢复玩家和统计 */
void game_state_restore_level_start(struct GameState* state) {
    /* TODO: state 为空直接返回；用 levelStart 恢复 player 和各项统计，level 保持当前值 */
    (void)state;
}

/* 作用：判断现在是不是战斗阶段 */
int game_state_is_battle(const struct GameState* state) {
    /* TODO: state 非空且 phase == PHASE_BATTLE 时返回 1，否则返回 0 */
    (void)state;
    return 0;
}

/* 作用：判断后面还有没有下一关 */
int game_state_has_next_level(const struct GameState* state) {
    /* TODO: state 非空且 level < TOTAL_LEVELS 时返回 1，否则返回 0 */
    (void)state;
    return 0;
}