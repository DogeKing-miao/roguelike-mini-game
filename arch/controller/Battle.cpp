/**
 * 文件作用：战斗模块的接口骨架：敌人和子弹的打理、伤害结算都只留函数和 TODO。
 */

#include <math.h>
#include <string.h>
#include "Battle.h"
#include "Rules.h"
#include "Player.h"
#include "../global/GameData.h"

/* ---------- 敌人 ---------- */

/* 作用：把所有敌人设成空位（alive=0） */
/* 用到的参数/数据：参数 state；遍历 state->enemies[] 的 alive
   用到的宏/枚举：MAX_ENEMIES
*/
void enemy_clear_all(struct GameState* state) {
    /* TODO: 遍历 MAX_ENEMIES 个敌人槽，把 alive 设为 0 */
    (void)state;
}

/* 作用：按当前关卡刷一批敌人 */
/* 用到的参数/数据：参数 state；读取 state->level、state->player.x / y、state->wavesSpawned、state->enemies[]
   要用的函数/取数接口：data_get_level(state->level)、data_get_enemy(typeId)、rules_rand、rules_distance_sq、rules_clamp_to_field
   用到的宏/枚举：MAX_ENEMIES、TUTORIAL_ENEMY_COUNT、ENEMY_KIND_BOSS / ENEMY_KIND_MELEE / ENEMY_KIND_RANGED
*/
int enemy_spawn_batch(struct GameState* state) {
    /* TODO: 读关卡表 → 按 enemyTypeIds/enemyTypeCount 随机挑种类（只有近战和远程两种，Boss 关只刷 Boss）
       → 找空位 → 在场地边缘离玩家远的位置刷 spawnCount 只 → 按敌人表和关卡倍率填属性 */
    (void)state;
    return 0;
}

/* 作用：每帧更新所有活着的敌人 */
/* 用到的参数/数据：参数 state、dlt；遍历 state->enemies[]（kind、x、y、radius、moveSpeed、atk、attackCooldownMs、state、stateTimerMs）及 state->player.x / y
   要用的函数/取数接口：rules_distance_sq、rules_move_dir、rules_clamp_to_field、bullet_spawn、player_take_damage
   用到的宏/枚举：MAX_ENEMIES、ENEMY_KIND_MELEE / RANGED / BOSS、FIELD_*
*/
void enemy_update_all(struct GameState* state, int dlt) {
    /* TODO: 遍历活敌人：按 kind 处理移动和攻击——近战直接追玩家，远程保持距离射子弹，
       Boss 追着玩家冲撞（最后都用 rules_clamp_to_field 限制在场内） */
    (void)state;
    (void)dlt;
}

/* 作用：对一个敌人扣血，血扣完就死亡 */
/* 用到的参数/数据：参数 state、enemyIndex、damage、isCrit；读取/修改 state->enemies[enemyIndex].hp / hitFlashMs，写 state->damageDealt
   要用的函数/取数接口：enemy_die（血量归零时）
   用到的宏/枚举：MAX_ENEMIES
*/
int enemy_take_damage(struct GameState* state, int enemyIndex, int damage, int isCrit) {
    /* TODO: 检查下标和存活 → 扣血 → 累加 damageDealt → 血≤0 调 enemy_die */
    (void)state;
    (void)enemyIndex;
    (void)damage;
    (void)isCrit;
    return 0;
}

/* 作用：敌人死亡处理：把经验和金币自动给玩家、空出位置、加击杀、Boss 胜利判定 */
/* 用到的参数/数据：参数 state、enemyIndex；读取 enemy.expReward / goldReward / isBoss / alive
   要用的函数/取数接口：player_add_exp、player_add_gold
   用到的宏/枚举：MAX_ENEMIES、TOTAL_LEVELS（Boss 胜利判定）、PHASE_VICTORY
*/
void enemy_die(struct GameState* state, int enemyIndex) {
    /* TODO: 先把 expReward、goldReward 直接加到玩家（player_add_exp / player_add_gold，
       同时累加 levelExpGained / levelGoldGained / state->totalGoldEarned，不生成地上掉落物），
       再 alive=0、killCount++/levelKillCount++；Boss 死亡且是第 10 关就触发胜利 */
    (void)state;
    (void)enemyIndex;
}

/* 作用：数一数场上还有几个活着的敌人 */
/* 用到的参数/数据：参数 state；遍历 state->enemies[] 的 alive
   用到的宏/枚举：MAX_ENEMIES
*/
int enemy_count_alive(const struct GameState* state) {
    /* TODO: 遍历 MAX_ENEMIES 个敌人槽，统计 alive 为真的个数并返回 */
    (void)state;
    return 0;
}

/* 作用：检查场上有没有活着的 Boss */
/* 用到的参数/数据：参数 state；遍历 state->enemies[] 的 alive / isBoss
   用到的宏/枚举：MAX_ENEMIES
*/
int enemy_has_alive_boss(const struct GameState* state) {
    /* TODO: 遍历敌人槽，找到 alive 且 isBoss 为真的就返回 1，否则返回 0 */
    (void)state;
    return 0;
}

/* ---------- 子弹 ---------- */

/* 作用：把所有子弹设成空位（alive=0） */
/* 用到的参数/数据：参数 state；遍历 state->bullets[] 的 alive
   用到的宏/枚举：MAX_BULLETS
*/
void bullet_clear_all(struct GameState* state) {
    /* TODO: 遍历 MAX_BULLETS 个子弹槽，把 alive 设为 0 */
    (void)state;
}

/* 作用：生成一颗子弹放进空位 */
/* 用到的参数/数据：参数 state、owner、x、y、dirX、dirY、speed、damage、radius；写入 state->bullets[]（alive、owner、x、y、dirX、dirY、speed、damage、radius、lifeMs）
   要用的函数/取数接口：sqrtf（math.h，方向归一化时可用）
   用到的宏/枚举：MAX_BULLETS
*/
int bullet_spawn(struct GameState* state, int owner, float x, float y,
                 float dirX, float dirY, float speed, int damage, int radius) {
    /* TODO: 找空槽写入子弹属性，alive=1，lifeMs 设默认存活时间（比如 3000ms），返回槽位下标；没空位返回 -1 */
    (void)state;
    (void)owner;
    (void)x;
    (void)y;
    (void)dirX;
    (void)dirY;
    (void)speed;
    (void)damage;
    (void)radius;
    return -1;
}

/* 作用：每帧更新所有子弹：移动、回收、打中敌人或玩家 */
/* 用到的参数/数据：参数 state、dlt；遍历 state->bullets[]（owner、x、y、dirX、dirY、speed、radius、damage、pierce、lifeMs）
   要用的函数/取数接口：rules_circle_hit、enemy_take_damage、player_take_damage
   用到的宏/枚举：MAX_BULLETS、MAX_ENEMIES、FIELD_LEFT / FIELD_RIGHT / FIELD_TOP / FIELD_BOTTOM
*/
void bullet_update_all(struct GameState* state, int dlt) {
    /* TODO: 遍历活子弹：移动 → 出界/超时回收 → 按 owner 和敌人/玩家做圆碰撞结算 */
    (void)state;
    (void)dlt;
}