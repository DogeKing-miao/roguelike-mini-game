/**
 * 文件作用：纯规则函数的接口骨架：只定义函数签名和 TODO，具体算法以后按注释补。
 */

#include "Rules.h"
#include "../global/Const.h"
#include "../global/GameState.h"
#include "../global/GameData.h"
#include "Battle.h"

/* 作用：设定随机数种子：传 0 会改成 1 */
/* 用到的参数/数据：参数 seed
   要用的函数/取数接口：写模块内 static 随机数状态（seed 为 0 时改成 1）
*/
void rules_seed(unsigned int seed) {
    /* TODO: 在模块内准备一个 static 随机数状态，把 seed（0 改成 1）存进去 */
    (void)seed;
}

/* 作用：随机取 minValue 到 maxValue 之间的整数 */
/* 用到的参数/数据：参数 minValue、maxValue
   要用的函数/取数接口：用模块内随机数状态生成并映射到 [low, high]
*/
int rules_rand(int minValue, int maxValue) {
    /* TODO: 先把 low/high 排好序，再用模块内随机数状态生成随机数并映射到 [low, high] */
    (void)minValue;
    (void)maxValue;
    return 0;
}

/* 作用：算两点距离的平方 */
/* 用到的参数/数据：参数 x1、y1、x2、y2
   要用的函数/取数接口：算 dx、dy 后返回 dx*dx + dy*dy
*/
float rules_distance_sq(float x1, float y1, float x2, float y2) {
    /* TODO: 算 dx=x1-x2、dy=y1-y2，返回 dx*dx + dy*dy */
    (void)x1;
    (void)y1;
    (void)x2;
    (void)y2;
    return 0.0f;
}

/* 作用：判断两个圆有没有碰到 */
/* 用到的参数/数据：参数 x1、y1、r1、x2、y2、r2
   要用的函数/取数接口：调用 rules_distance_sq 比较 (r1+r2)^2
*/
int rules_circle_hit(float x1, float y1, float r1, float x2, float y2, float r2) {
    /* TODO: 比较距离平方和 (r1+r2)^2，碰到返回 1，否则返回 0 */
    (void)x1;
    (void)y1;
    (void)r1;
    (void)x2;
    (void)y2;
    (void)r2;
    return 0;
}

/* 作用：算一次攻击最终伤害 */
/* 用到的参数/数据：参数 baseDamage、damagePercent、critRate、critDamage、outIsCrit
   要用的函数/取数接口：调用 rules_clamp_int 限制 critRate、rules_rand 判暴击
   用到的宏/枚举：MAX_CRIT_RATE（暴击率上限 100）
*/
int rules_damage(int baseDamage, int damagePercent, int critRate, int critDamage, int* outIsCrit) {
    /* TODO: 先把 critRate 限制在 [0, MAX_CRIT_RATE]；
       伤害 = baseDamage × (100+damagePercent)/100；
       按 critRate 判暴击，暴击再乘 critDamage/100；把是否暴击写到 outIsCrit */
    (void)baseDamage;
    (void)damagePercent;
    (void)critRate;
    (void)critDamage;
    (void)outIsCrit;
    return 0;
}

/* 作用：按攻速加成算武器实际攻击间隔 */
/* 用到的参数/数据：参数 baseCooldownMs、attackSpeedPercent
   要用的函数/取数接口：按公式算实际冷却（最低 50ms）
*/
int rules_cooldown(int baseCooldownMs, int attackSpeedPercent) {
    /* TODO: baseCooldownMs × 100 / (100 + attackSpeedPercent)，最低 50ms */
    (void)baseCooldownMs;
    (void)attackSpeedPercent;
    return 0;
}

/* 作用：算升级到下一级要多少经验 */
/* 用到的参数/数据：参数 level
   要用的函数/取数接口：按 100×level 算升级经验
*/
int rules_exp_to_next(int level) {
    /* TODO: 示例 100 × level，具体以后定 */
    (void)level;
    return 0;
}

/* 作用：判断这一关过没过 */
/* 用到的参数/数据：参数 state；读取 state->player.alive、state->level、state->levelRemainMs、state->wavesSpawned、state->isBossLevel
   要用的函数/取数接口：data_get_level(state->level)、enemy_count_alive(state)、enemy_has_alive_boss(state)
   用到的宏/枚举：TOTAL_LEVELS（第 10 关 Boss 判定）
*/
int rules_level_pass(const struct GameState* state) {
    /* TODO: 玩家活着；普通关（倒计时 30~60 秒）在 levelRemainMs 归零时过关，
       或者 wavesSpawned >= 关卡表 totalWaves 且场上无活敌时提前过关；
       Boss 关不看时间，只看 Boss 是否被击败 */
    (void)state;
    return 0;
}

/* 作用：算评级（先返回 3=C） */
/* 用到的参数/数据：参数 elapsedMs、hitCount
   要用的函数/取数接口：按用时和受击次数分档返回 0~3
*/
int rules_rating(int elapsedMs, int hitCount) {
    /* TODO: 按用时和受击次数分档返回 0=S / 1=A / 2=B / 3=C */
    (void)elapsedMs;
    (void)hitCount;
    return 3;
}

/* 作用：算本局得分 */
/* 用到的参数/数据：参数 state；读取 state->level、state->player.hp / maxHp、state->killCount、state->totalGoldEarned、state->totalTimeMs 等
   要用的函数/取数接口：按关卡、击杀、金币、用时加权算分
*/
int rules_score(const struct GameState* state) {
    /* TODO: 按关卡、击杀、金币、用时等加权算分 */
    (void)state;
    return 0;
}

/* 作用：把方向输入变成单位方向 */
/* 用到的参数/数据：参数 dirX、dirY、outX、outY
   要用的函数/取数接口：斜向乘 0.7071；无输入返回 0
*/
int rules_move_dir(int dirX, int dirY, float* outX, float* outY) {
    /* TODO: 斜向乘 0.7071；两者都为 0 返回 0；有方向返回 1，把结果写进 outX/outY */
    (void)dirX;
    (void)dirY;
    (void)outX;
    (void)outY;
    return 0;
}

/* 作用：把整数限制在 minValue 到 maxValue 之间 */
/* 用到的参数/数据：参数 value、minValue、maxValue
   要用的函数/取数接口：把 value 限制在区间内返回
*/
int rules_clamp_int(int value, int minValue, int maxValue) {
    /* TODO: 小于 minValue 返回 minValue，大于 maxValue 返回 maxValue，否则返回 value */
    (void)value;
    (void)minValue;
    (void)maxValue;
    return 0;
}

/* 作用：把坐标限制在场地里 */
/* 用到的参数/数据：参数 x、y、radius
   要用的函数/取数接口：按场地边界限制坐标
   用到的宏/枚举：FIELD_LEFT、FIELD_RIGHT、FIELD_TOP、FIELD_BOTTOM
*/
void rules_clamp_to_field(float* x, float* y, float radius) {
    /* TODO: 把 x/y 限制在 [radius, 场地宽/高 - radius] */
    (void)x;
    (void)y;
    (void)radius;
}

/* 作用：按权重随机抽一个下标 */
/* 用到的参数/数据：参数 weights、count、totalWeight
   要用的函数/取数接口：调用 rules_rand 生成随机数后按权重区间返回下标
*/
int rules_pick_weighted(const int* weights, int count, int totalWeight) {
    /* TODO: 生成 [0,totalWeight) 的随机数，按权重区间返回下标；参数不合法返回 -1 */
    (void)weights;
    (void)count;
    (void)totalWeight;
    return -1;
}

/* 作用：算武器升级价格 */
/* 用到的参数/数据：参数 currentLevel
   要用的函数/取数接口：按 30 + (currentLevel-1)*25 算升级价格
   用到的宏/枚举：WEAPON_MAX_LEVEL（4 级已满）
*/
int rules_weapon_upgrade_cost(int currentLevel) {
    /* TODO: 按 currentLevel 算升级费（示例 30 + (currentLevel-1)*25，即 30、55、80……） */
    (void)currentLevel;
    return 0;
}

/* 作用：按生命上限百分比算回血量 */
/* 用到的参数/数据：参数 maxHp、percent
   要用的函数/取数接口：按 maxHp × percent / 100 算回血，至少 1 点
*/
int rules_heal_amount(int maxHp, int percent) {
    /* TODO: maxHp × percent / 100，至少 1 点 */
    (void)maxHp;
    (void)percent;
    return 0;
}