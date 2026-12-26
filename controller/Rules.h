/**
 * 文件作用：纯计算规则：随机数、距离、碰撞、伤害、冷却、经验、过关、评级、得分、移动方向、边界、抽卡、商店价格和回血。
 */

#pragma once

struct GameState;

/*
    负责人：
    作用：设定随机数种子：同一个种子每次会得到同一串随机数，方便复现问题。
    参数：seed - 随机种子。
    返回：无。
*/
void rules_seed(unsigned int seed);

/*
    负责人：
    作用：随机取 minValue 到 maxValue 之间的整数（两边都包含）。
    怎么用：min 比 max 大时会自动交换。
    参数：minValue - 最小值；maxValue - 最大值。
    返回：随机整数。
*/
int rules_rand(int minValue, int maxValue);

/*
    负责人：
    作用：算两点距离的平方。
    怎么用：只想比较远近时用平方就够了，不用开根号。
    参数：x1,y1 - 第一个点；x2,y2 - 第二个点。
    返回：距离平方。
*/
float rules_distance_sq(float x1, float y1, float x2, float y2);

/*
    负责人：
    作用：判断两个圆有没有碰到。
    怎么用：圆心距离 ≤ 半径和就算碰到。
    参数：x1,y1,r1 - 第一个圆；x2,y2,r2 - 第二个圆。
    返回：碰到返回 1；没碰到返回 0。
*/
int rules_circle_hit(float x1, float y1, float r1, float x2, float y2, float r2);

/*
    负责人：
    作用：算一次攻击最终打多少伤害（含伤害加成和暴击）。
    怎么用：基础伤害 × (100+伤害加成)/100，再按暴击率判断要不要暴击；暴击就再乘 暴击伤害/100。critRate 先按 MAX_CRIT_RATE（100）封顶；outIsCrit 可以传 NULL。
    参数：baseDamage - 基础伤害；damagePercent - 伤害加成（%）；critRate - 暴击率（%）；critDamage - 暴击伤害（%）；outIsCrit - 输出暴没暴击（1/0）。
    返回：最终伤害（不小于 0）。
*/
int rules_damage(int baseDamage, int damagePercent, int critRate, int critDamage, int* outIsCrit);

/*
    负责人：
    作用：按攻速加成算武器实际攻击间隔。
    怎么用：基础冷却 × 100 / (100+攻速加成)，最低 50 毫秒。
    参数：baseCooldownMs - 基础冷却（毫秒）；attackSpeedPercent - 攻速加成（%）。
    返回：实际冷却（毫秒）。
*/
int rules_cooldown(int baseCooldownMs, int attackSpeedPercent);

/*
    负责人：
    作用：算当前等级升到下一级要多少经验（示例 100×level，具体以后定）。
    参数：level - 当前等级（从 1 开始）。
    返回：升级所需经验。
*/
int rules_exp_to_next(int level);

/*
    负责人：
    作用：判断这一关过没过：普通关（倒计时 30~60 秒）玩家活着，并且「倒计时归零」或「刷完本关所有波次（wavesSpawned >= totalWaves）且场上敌人全清」就算过；Boss 关没有时间限制，只有 Boss 被打死且玩家活着才算过。
    参数：state - 这一局的状态。
    返回：过关返回 1；没过返回 0。
*/
int rules_level_pass(const struct GameState* state);

/*
    负责人：
    作用：按通关用时和受击次数算评级（0=S 1=A 2=B 3=C，分档以后定）。
    参数：elapsedMs - 通关用时（毫秒）；hitCount - 受击次数。
    返回：评级编号 0~3。
*/
int rules_rating(int elapsedMs, int hitCount);

/*
    负责人：
    作用：按关卡、击杀、金币、用时等算本局得分（权重以后定）。
    参数：state - 这一局的状态。
    返回：本局得分。
*/
int rules_score(const struct GameState* state);

/*
    负责人：
    作用：把方向输入变成单位方向：斜着走乘 0.7071，避免斜向加速。
    怎么用：dirX、dirY 只能传 -1、0、1；outX/outY 可以传 NULL。
    参数：dirX,dirY - 方向输入；outX,outY - 输出单位方向。
    返回：有输入返回 1；没输入返回 0。
*/
int rules_move_dir(int dirX, int dirY, float* outX, float* outY);

/*
    负责人：
    作用：把整数限制在 minValue 到 maxValue 之间。
    参数：value - 原来的数；minValue - 下限；maxValue - 上限。
    返回：限制后的值。
*/
int rules_clamp_int(int value, int minValue, int maxValue);

/*
    负责人：
    作用：把圆心坐标限制在场地里面，不让它跑出边界。
    怎么用：直接修改传进来的 x、y 变量。
    参数：x,y - 圆心坐标；radius - 碰撞半径。
    返回：无。
*/
void rules_clamp_to_field(float* x, float* y, float radius);

/*
    负责人：
    作用：按权重随机抽一个下标：权重越大越容易抽中。
    参数：weights - 权重数组；count - 数组长度；totalWeight - 权重总和。
    返回：抽中的下标；没数据返回 -1。
*/
int rules_pick_weighted(const int* weights, int count, int totalWeight);

/*
    负责人：
    作用：算武器从当前等级升到下一级要多少金币：30、55、80……每次加 25（示例公式）。
    参数：currentLevel - 武器当前等级（1~3；4 级已满不能再升）。
    返回：升级价格。
*/
int rules_weapon_upgrade_cost(int currentLevel);

/*
    负责人：
    作用：按生命上限百分比算回多少血（比如 30%），至少回 1 点。
    参数：maxHp - 生命上限；percent - 回复百分比（0~100）。
    返回：回复血量。
*/
int rules_heal_amount(int maxHp, int percent);
