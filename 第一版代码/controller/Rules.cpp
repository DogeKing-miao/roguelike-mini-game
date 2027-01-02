/**
 * 文件作用：纯规则函数的接口骨架：只定义函数签名和 TODO，具体算法以后按注释补。
 */

#include "Rules.h"
#include "../global/Const.h"
#include "../global/GameState.h"
#include "../global/GameData.h"
#include "Battle.h"
static unsigned int g_randomState = 1u;
/* 作用：设定随机数种子：传 0 会改成 1 */
/* 用到的参数/数据：参数 seed
   要用的函数/取数接口：写模块内 static 随机数状态（seed 为 0 时改成 1）
*/

void rules_seed(unsigned int seed) {
    if (seed == 0u) {
        seed = 1u;
    }

    g_randomState = seed;
}

/* 作用：随机取 minValue 到 maxValue 之间的整数 */
/* 用到的参数/数据：参数 minValue、maxValue
   要用的函数/取数接口：用模块内随机数状态生成并映射到 [low, high]
*/
int rules_rand(int minValue, int maxValue) {
    int low = minValue;
    int high = maxValue;
    if (low > high) {
        int temp = high;
        high = low;
        low = temp;
    }

    g_randomState = g_randomState * 1664525u + 1013904223u;

    unsigned int range =
        static_cast<unsigned int>(high - low) + 1u;

    unsigned int offset = g_randomState % range;

    return low + static_cast<int>(offset);
}

/* 作用：算两点距离的平方 */
/* 用到的参数/数据：参数 x1、y1、x2、y2
   要用的函数/取数接口：算 dx、dy 后返回 dx*dx + dy*dy
*/
float rules_distance_sq(float x1, float y1, float x2, float y2) {
    /* TODO: 算 dx=x1-x2、dy=y1-y2，返回 dx*dx + dy*dy */
    float dx = x1 - x2;
    float dy = y1 - y2;

    return dx * dx + dy * dy;
}

/* 作用：判断两个圆有没有碰到 */
/* 用到的参数/数据：参数 x1、y1、r1、x2、y2、r2
   要用的函数/取数接口：调用 rules_distance_sq 比较 (r1+r2)^2
*/
int rules_circle_hit(float x1, float y1, float r1, float x2, float y2, float r2) {
    /* TODO: 比较距离平方和 (r1+r2)^2，碰到返回 1，否则返回 0 */
    float point_dis = rules_distance_sq(x1, y1, x2, y2);
    float r_dis = (r1 + r2) * (r1 + r2);
    if (point_dis > r_dis) {
        return 0;
    }
    else {
        return 1;
    }
}

/* 作用：算一次攻击最终伤害 */
/* 用到的参数/数据：参数 baseDamage、damagePercent、critRate、critDamage、outIsCrit
   要用的函数/取数接口：调用 rules_clamp_的宏/枚举：MAX_CRIT_RATE（暴击率上限 1int 限制 critRate、rules_rand 判暴击
   用到00）
*/
int rules_damage(int baseDamage, int damagePercent, int critRate, int critDamage, int* outIsCrit) {
    /* TODO: 先把 critRate 限制在 [0, MAX_CRIT_RATE]；
       伤害 = baseDamage × (100+damagePercent)/100；
       按 critRate 判暴击，暴击再乘 critDamage/100；把是否暴击写到 outIsCrit */
       // 先把暴击率限制在 0 到 100
    int safeCritRate = rules_clamp_int(critRate, 0, MAX_CRIT_RATE);

    // 默认没有暴击
    if (outIsCrit != nullptr) {
        *outIsCrit = 0;
    }

    // 计算普通伤害
    int finalDamage = baseDamage * (100 + damagePercent) / 100;

    // 用 1 到 100 的随机数判断是否暴击
    int randomValue = rules_rand(1, 100);

    if (randomValue <= safeCritRate) {
        if (outIsCrit != nullptr) {
            *outIsCrit = 1;
        }

        // 暴击伤害 = 普通伤害 × 暴击伤害百分比
        finalDamage = finalDamage * critDamage / 100;
    }

    // 最终伤害不能小于 0
    if (finalDamage < 0) {
        finalDamage = 0;
    }

    return finalDamage;
}

/* 作用：按攻速加成算武器实际攻击间隔 */
/* 用到的参数/数据：参数 baseCooldownMs、attackSpeedPercent
   要用的函数/取数接口：按公式算实际冷却（最低 50ms）
*/
int rules_cooldown(int baseCooldownMs, int attackSpeedPercent) {
    /* TODO: baseCooldownMs × 100 / (100 + attackSpeedPercent)，最低 50ms */
    int speed = baseCooldownMs * 100 / (100 + attackSpeedPercent);
    if (speed < 50) {
        speed = 50;
    }

    return speed;
}

/* 作用：算升级到下一级要多少经验 */
/* 用到的参数/数据：参数 level
   要用的函数/取数接口：按 100×level 算升级经验
*/
int rules_exp_to_next(int level) {
    /* TODO: 示例 100 × level，具体以后定 */
    int exp = 100 * level;
    return exp;
}

/* 作用：判断这一关过没过 */
/* 用到的参数/数据：参数 state；读取 state->player.alive、state->level、state->levelRemainMs、state->wavesSpawned、state->isBossLevel
   要用的函数/取数接口：data_get_level(state->level)、enemy_count_alive(state)、enemy_has_alive_boss(state)
   用到的宏/枚举：TOTAL_LEVELS（第 10 关 Boss 判定）
*/
int rules_level_pass(const struct GameState* state) {
    if (state == nullptr || state->player.alive == 0 || state->isTutorial != 0) {
        return 0;
    }

    const struct LevelDef* levelDef = data_get_level(state->level);

    int isBossLevel =
        state->isBossLevel != 0 ||
        state->level == TOTAL_LEVELS ||
        (levelDef != nullptr && levelDef->isBoss != 0);

    if (isBossLevel) {
        return enemy_has_alive_boss(state) == 0 ? 1 : 0;
    }

    if (levelDef == nullptr) {
        return 0;
    }

    if (state->levelRemainMs <= 0) {
        return 1;
    }

    if (state->wavesSpawned >= levelDef->totalWaves &&
        enemy_count_alive(state) == 0) {
        return 1;
    }

    return 0;
}

/* 作用：算评级（先返回 3=C） */
/* 用到的参数/数据：参数 elapsedMs、hitCount
   要用的函数/取数接口：按用时和受击次数分档返回 0~3
*/
int rules_rating(int elapsedMs, int hitCount) {
    if (elapsedMs < 0) {
        elapsedMs = 0;
    }

    if (hitCount < 0) {
        hitCount = 0;
    }

    if (elapsedMs <= 10 * 60 * 1000 && hitCount <= 10) {
        return 0;  // S
    }

    if (elapsedMs <= 15 * 60 * 1000 && hitCount <= 20) {
        return 1;  // A
    }

    if (elapsedMs <= 20 * 60 * 1000 && hitCount <= 40) {
        return 2;  // B
    }

    return 3;      // C
}

/* 作用：算本局得分 */
/* 用到的参数/数据：参数 state；读取 state->level、state->player.hp / maxHp、state->killCount、state->totalGoldEarned、state->totalTimeMs 等
   要用的函数/取数接口：按关卡、击杀、金币、用时加权算分
*/
int rules_score(const struct GameState* state) {
    if (state == nullptr) {
        return 0;
    }

    int score = 0;

    // 关卡分
    score += state->level * 1000;

    // 击杀分
    score += state->killCount * 100;

    // 金币分
    score += state->totalGoldEarned * 10;

    // 剩余生命分
    if (state->player.maxHp > 0) {
        int hpPercent =
            state->player.hp * 100 / state->player.maxHp;

        score += hpPercent * 10;
    }

    // 用时扣分，totalTimeMs 是毫秒
    score -= state->totalTimeMs / 1000;

    // 分数不能小于 0
    if (score < 0) {
        score = 0;
    }

    return score;
}

/* 作用：把方向输入变成单位方向 */
/* 用到的参数/数据：参数 dirX、dirY、outX、outY
   要用的函数/取数接口：斜向乘 0.7071；无输入返回 0
*/
int rules_move_dir(int dirX, int dirY, float* outX, float* outY) {
    if (outX == nullptr || outY == nullptr) {
        return 0;
    }

    *outX = 0.0f;
    *outY = 0.0f;

    if (dirX == 0 && dirY == 0) {
        return 0;
    }

    float factor = 1.0f;

    if (dirX != 0 && dirY != 0) {
        factor = 0.7071f;
    }

    *outX = dirX * factor;
    *outY = dirY * factor;

    return 1;
}

/* 作用：把整数限制在 minValue 到 maxValue 之间 */
/* 用到的参数/数据：参数 value、minValue、maxValue
   要用的函数/取数接口：把 value 限制在区间内返回
*/
int rules_clamp_int(int value, int minValue, int maxValue) {
    /* TODO: 小于 minValue 返回 minValue，大于 maxValue 返回 maxValue，否则返回 value */
    if (value < minValue) {
        return minValue;
    }
    else if (value > maxValue) {
        return maxValue;
    }
    else {
        return value;
    }
}

/* 作用：把坐标限制在场地里 */
/* 用到的参数/数据：参数 x、y、radius
   要用的函数/取数接口：按场地边界限制坐标
   用到的宏/枚举：FIELD_LEFT、FIELD_RIGHT、FIELD_TOP、FIELD_BOTTOM
*/
void rules_clamp_to_field(float* x, float* y, float radius) {
    if (x == nullptr || y == nullptr) {
        return;
    }

    float minX = FIELD_LEFT + radius;
    float maxX = FIELD_RIGHT - radius;
    float minY = FIELD_TOP + radius;
    float maxY = FIELD_BOTTOM - radius;

    if (*x < minX) {
        *x = minX;
    }
    else if (*x > maxX) {
        *x = maxX;
    }

    if (*y < minY) {
        *y = minY;
    }
    else if (*y > maxY) {
        *y = maxY;
    }
}

/* 作用：按权重随机抽一个下标 */
/* 用到的参数/数据：参数 weights、count、totalWeight
   要用的函数/取数接口：调用 rules_rand 生成随机数后按权重区间返回下标
*/
int rules_pick_weighted(const int* weights, int count, int totalWeight) {
    /* TODO: 生成 [0,totalWeight) 的随机数，按权重区间返回下标；参数不合法返回 -1 */

    if (weights == nullptr || count <= 0 || totalWeight <= 0) {
        return -1;
    }

    int randomValue = rules_rand(0, totalWeight - 1);
    int currentWeight = 0;

    for (int i = 0; i < count; i++) {
        if (weights[i] <= 0) {
            continue;
        }

        currentWeight += weights[i];

        if (randomValue < currentWeight) {
            return i;
        }
    }

    return -1;
}

/* 作用：算武器升级价格 */
/* 用到的参数/数据：参数 currentLevel
   要用的函数/取数接口：按 30 + (currentLevel-1)*25 算升级价格
   用到的宏/枚举：WEAPON_MAX_LEVEL（4 级已满）
*/
int rules_weapon_upgrade_cost(int currentLevel) {
    /* TODO: 按 currentLevel 算升级费（示例 30 + (currentLevel-1)*25，即 30、55、80……） */
    if (currentLevel < 1 || currentLevel >= WEAPON_MAX_LEVEL) {
        return 0;
    }
    int price = 30 + (currentLevel - 1) * 25;
    return price;
}

/* 作用：按生命上限百分比算回血量 */
/* 用到的参数/数据：参数 maxHp、percent
   要用的函数/取数接口：按 maxHp × percent / 100 算回血，至少 1 点
*/
int rules_heal_amount(int maxHp, int percent) {
    /* TODO: maxHp × percent / 100，至少 1 点 */
    int heal = maxHp * percent / 100;
    if (heal < 1) {
        heal = 1;
    }

    return heal;
}