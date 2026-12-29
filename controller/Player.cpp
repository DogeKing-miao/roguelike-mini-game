/**
 * 文件作用：玩家模块实现：玩家初始化、每帧状态、移动、受伤、回血、金币/经验、强化卡效果、装备栏武器与自动攻击。
 * 写法：C 语言风格（结构体 + 普通函数 + 定长数组），在 VS2026 工程中按 .cpp 编译。
 */

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Player.h"
#include "Rules.h"
#include "Battle.h"
#include "../global/GameData.h"

 /* 玩家碰撞半径（像素）：敌人的接触判定、场地边界限制、战斗页画玩家都用这个值 */
#define PLAYER_INIT_RADIUS 16.0f
/* 武器每升 1 级增加的伤害百分比（%） */
#define WEAPON_LEVEL_DAMAGE_PERCENT 25
/* 玩家远程武器发出的子弹碰撞半径（像素） */
#define PLAYER_BULLET_RADIUS 6
/* 回血计时单位：每累计 1000 毫秒回复一次 hpRegen 点生命 */
#define PLAYER_REGEN_INTERVAL_MS 1000
/* 方向/朝向常量：和 struct Player.facing 的取值一一对应 */
#define PLAYER_FACE_UP 0
#define PLAYER_FACE_DOWN 1
#define PLAYER_FACE_LEFT 2
#define PLAYER_FACE_RIGHT 3

/* 作用：新一局初始化玩家：清零、清空武器栏，再填初始数值 */
/* 用到的参数/数据：参数 player、characterId、initWeaponId；字段 player->maxHp / moveSpeed / attackSpeedPercent / damage / critRate / critDamage / hpRegen / level / exp / nextExp / gold / weapons / weaponCount
   要用的函数/取数接口：data_get_character(characterId)、player_add_weapon、rules_exp_to_next(1)
   用到的宏/枚举：START_GOLD、MAX_WEAPON_SLOTS、MAX_CRIT_RATE
*/
void player_init(struct Player* player, int characterId, int initWeaponId) {
    const struct CharacterDef* character;
    int i;

    if (player == NULL) {
        return;
    }

    /* 整块清零，保证所有字段都从确定值开始 */
    memset(player, 0, sizeof(struct Player));

    /* 武器栏先全部标成空格（weaponId = -1） */
    for (i = 0; i < MAX_WEAPON_SLOTS; i++) {
        player->weapons[i].weaponId = -1;
        player->weapons[i].level = 0;
        player->weapons[i].cooldownMs = 0;
    }

    /* 取角色表；找不到就退回 0 号角色 */
    character = data_get_character(characterId);
    if (character == NULL) {
        character = data_get_character(0);
    }

    if (character != NULL) {
        player->maxHp = character->maxHp;
        player->moveSpeed = (float)character->moveSpeed;
        player->attackSpeedPercent = character->attackSpeedPercent;
        player->damage = character->damage;
        player->critRate = rules_clamp_int(character->critRate, 0, MAX_CRIT_RATE);
        player->critDamage = character->critDamage;
        player->hpRegen = character->hpRegen;
    }
    else {
        /* 数据表未初始化时的兜底（正常启动流程不会走到这里） */
        player->maxHp = 100;
        player->moveSpeed = 200.0f;
        player->attackSpeedPercent = 0;
        player->damage = 10;
        player->critRate = 5;
        player->critDamage = 150;
        player->hpRegen = 0;
    }

    /* 基础战斗属性 */
    player->hp = player->maxHp;                 /* 满血 */
    player->alive = 1;                          /* 活着 */
    player->radius = PLAYER_INIT_RADIUS;        /* 玩家碰撞半径 */
    player->facing = PLAYER_FACE_DOWN;          /* 初始朝下 */
    player->invincibleMs = 0;                   /* 开局没有无敌时间 */
    player->hitCount = 0;
    player->damagePercent = 0;
    player->regenTimerMs = 0;
    player->weaponRangeBonus = 0;

    /* 等级、经验、金币 */
    player->level = 1;
    player->exp = 0;
    player->nextExp = rules_exp_to_next(1);
    player->gold = START_GOLD;                  /* 开局送 50 金币 */

    /* 站在场地正中央出生 */
    player->x = (FIELD_LEFT + FIELD_RIGHT) * 0.5f;
    player->y = (FIELD_TOP + FIELD_BOTTOM) * 0.5f;

    /* 自动装上初始武器；传入的武器编号无效时退回角色表里的初始武器 */
    if (player_add_weapon(player, initWeaponId, 1) == 0 && character != NULL) {
        if (initWeaponId != character->initWeaponId) {
            player_add_weapon(player, character->initWeaponId, 1);
        }
    }
}

/* 作用：每帧更新玩家状态：无敌倒计时、回血 */
/* 用到的参数/数据：参数 state、dlt；读取/修改 state->player.invincibleMs、regenTimerMs、hpRegen、hp、maxHp、alive
   要用的函数/取数接口：player_heal（回血时）
*/
void player_update(struct GameState* state, int dlt) {
    struct Player* player;

    if (state == NULL || dlt <= 0) {
        return;
    }

    player = &state->player;

    /* 无敌时间递减，不允许小于 0 */
    if (player->invincibleMs > 0) {
        player->invincibleMs -= dlt;
        if (player->invincibleMs < 0) {
            player->invincibleMs = 0;
        }
    }

    /* 回血：活着、有回血属性、并且没满血时才累计；
       用 while 是为了处理一帧 dlt 很大（卡顿）跨过多个 1000ms 的情况 */
    if (player->alive && player->hpRegen > 0 && player->hp < player->maxHp) {
        player->regenTimerMs += dlt;
        while (player->regenTimerMs >= PLAYER_REGEN_INTERVAL_MS) {
            player->regenTimerMs -= PLAYER_REGEN_INTERVAL_MS;
            player_heal(player, player->hpRegen);
        }
    }
    else {
        /* 满血或没有回血属性：计时归零，免得下次掉血时“补发”一大段回血 */
        player->regenTimerMs = 0;
    }
}

/* 作用：按方向移动玩家并限制在场地里 */
/* 用到的参数/数据：参数 state、dirX、dirY、dlt；读取/修改 state->player.x / y / moveSpeed / radius / facing
   要用的函数/取数接口：rules_move_dir、rules_clamp_to_field
   用到的宏/枚举：FIELD_LEFT / FIELD_RIGHT / FIELD_TOP / FIELD_BOTTOM（经 rules_clamp_to_field 使用）
*/
void player_move(struct GameState* state, int dirX, int dirY, int dlt) {
    struct Player* player;
    float moveX;
    float moveY;
    float distance;

    if (state == NULL || dlt <= 0) {
        return;
    }

    player = &state->player;
    if (!player->alive) {
        return;                                /* 死了就不能移动 */
    }

    moveX = 0.0f;
    moveY = 0.0f;
    if (!rules_move_dir(dirX, dirY, &moveX, &moveY)) {
        return;                                /* 没有方向输入 */
    }

    /* 位移 = 单位方向 × 移速(像素/秒) × 毫秒/1000；斜向已在 rules_move_dir 里乘 0.7071，不会加速 */
    distance = player->moveSpeed * ((float)dlt / 1000.0f);
    player->x += moveX * distance;
    player->y += moveY * distance;

    /* 按碰撞半径把圆心夹在场地 [FIELD_LEFT, FIELD_RIGHT] × [FIELD_TOP, FIELD_BOTTOM] 里 */
    rules_clamp_to_field(&player->x, &player->y, player->radius);

    /* 记下朝向（画图时脸上的小点用）：横向优先，其次纵向 */
    if (dirX < 0) {
        player->facing = PLAYER_FACE_LEFT;
    }
    else if (dirX > 0) {
        player->facing = PLAYER_FACE_RIGHT;
    }
    else if (dirY < 0) {
        player->facing = PLAYER_FACE_UP;
    }
    else if (dirY > 0) {
        player->facing = PLAYER_FACE_DOWN;
    }
}

/* 作用：玩家挨打：无敌时间内不掉血，否则扣血、给无敌时间、记受击，血没了就失败 */
/* 用到的参数/数据：参数 state、damage；读取/修改 state->player.invincibleMs、hp、alive、hitCount；死亡时写 state->phase、state->story
   用到的宏/枚举：INVINCIBLE_MS、PHASE_DEFEAT、STORY_ID_DEFEAT
*/
void player_take_damage(struct GameState* state, int damage) {
    struct Player* player;

    if (state == NULL) {
        return;
    }

    player = &state->player;

    if (!player->alive) {
        return;                                /* 已经死了，不再重复结算 */
    }
    if (damage <= 0) {
        return;                                /* 非正伤害不算受击 */
    }
    if (player->invincibleMs > 0) {
        return;                                /* 无敌时间内不掉血 */
    }

    /* 扣血，血不扣成负数 */
    player->hp -= damage;
    if (player->hp < 0) {
        player->hp = 0;
    }

    /* 给无敌时间，受击次数 +1 */
    player->invincibleMs = INVINCIBLE_MS;
    player->hitCount++;

    if (player->hp <= 0) {
        /* 血扣到 0：失败并自动进入失败鼓励剧情 */
        player->hp = 0;
        player->alive = 0;
        state->phase = PHASE_DEFEAT;

        state->story.storyId = STORY_ID_DEFEAT;
        state->story.lineIndex = 0;
        state->story.charIndex = 0;
        state->story.charTimerMs = 0;
        state->story.finished = 0;
    }
}

/* 作用：给玩家回血，不超过上限 */
/* 用到的参数/数据：参数 player、amount；读取/修改 player->hp、maxHp、alive
*/
void player_heal(struct Player* player, int amount) {
    if (player == NULL || amount <= 0) {
        return;
    }
    if (!player->alive) {
        return;
    }

    /* hp = min(maxHp, hp + amount) */
    player->hp += amount;
    if (player->hp > player->maxHp) {
        player->hp = player->maxHp;
    }
}

/* 作用：给玩家加金币 */
/* 用到的参数/数据：参数 player、amount；读/写 player->gold
   说明：这里只管“玩家身上的金币”这一个数；本关/本局的金币统计（levelGoldGained、totalGoldEarned）
         由调用方 enemy_die / flow_shop_buy 负责累加，避免两处重复计数
   用到的宏/枚举：无
*/
void player_add_gold(struct Player* player, int amount) {
    if (player == NULL || amount <= 0) {
        return;
    }

    player->gold += amount;
}

/* 作用：给玩家加经验，满了就循环升级 */
/* 用到的参数/数据：参数 state、exp；读/写 state->player.exp、level、nextExp、state->pendingUpgrades
   要用的函数/取数接口：rules_exp_to_next(level)
   说明：这里只管经验池和升级；HUD 读的是 player.exp / player.nextExp，所以敌人的经验必须经由本函数进
         player.exp，只往 levelExpGained 里加的写法会导致 HUD 一直显示 0
   用到的宏/枚举：无
*/
void player_add_exp(struct GameState* state, int exp) {
    struct Player* player;

    if (state == NULL || exp <= 0) {
        return;
    }

    player = &state->player;
    if (!player->alive) {
        return;                                /* 死了不再拿经验（结算页数据已经定稿） */
    }

    player->exp += exp;

    /* 防御：等级/下一级经验被意外清零时先修好，避免下面的循环死循环 */
    if (player->level < 1) {
        player->level = 1;
    }
    if (player->nextExp <= 0) {
        player->nextExp = rules_exp_to_next(player->level);
    }

    /* 经验可能一次加很多：while 处理连续升级；每升一级，待处理的强化三选一机会 +1 */
    while (player->nextExp > 0 && player->exp >= player->nextExp) {
        player->exp -= player->nextExp;
        player->level++;
        player->nextExp = rules_exp_to_next(player->level);
        if (player->nextExp <= 0) {
            /* 配置表异常（算出 0 或负数）：跳出循环，避免无限升级 */
            break;
        }
        state->pendingUpgrades++;
    }
}

/* 作用：把武器放进武器栏空位 */
/* 用到的参数/数据：参数 player、weaponId、level；读取/写入 player->weapons[]、weaponCount
   要用的函数/取数接口：data_get_weapon(weaponId)（校验武器编号）
   用到的宏/枚举：MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL
*/
int player_add_weapon(struct Player* player, int weaponId, int level) {
    const struct WeaponDef* weapon;
    int i;
    int maxLevel;

    if (player == NULL) {
        return 0;
    }

    weapon = data_get_weapon(weaponId);
    if (weapon == NULL) {
        return 0;                              /* 武器编号不存在，失败 */
    }

    if (player->weaponCount >= MAX_WEAPON_SLOTS) {
        return 0;                              /* 武器栏已满，失败 */
    }

    /* 找第一个空槽（weaponId == -1） */
    for (i = 0; i < MAX_WEAPON_SLOTS; i++) {
        if (player->weapons[i].weaponId == -1) {
            break;
        }
    }
    if (i >= MAX_WEAPON_SLOTS) {
        return 0;                              /* 计数没满但找不到空槽，失败 */
    }

    /* 等级限制在 1 ~ 武器最高等级（武器表 maxLevel，且不超过全局 WEAPON_MAX_LEVEL） */
    maxLevel = WEAPON_MAX_LEVEL;
    if (weapon->maxLevel > 0 && weapon->maxLevel < maxLevel) {
        maxLevel = weapon->maxLevel;
    }
    if (level < 1) {
        level = 1;
    }
    if (level > maxLevel) {
        level = maxLevel;
    }

    player->weapons[i].weaponId = weaponId;
    player->weapons[i].level = level;
    player->weapons[i].cooldownMs = 0;         /* 新装备的武器可以立刻开火 */
    player->weaponCount++;
    return 1;
}

/* 作用：升级指定武器栏里的武器 */
/* 用到的参数/数据：参数 player、slotIndex；读取/修改 player->weapons[slotIndex].weaponId / level
   要用的函数/取数接口：data_get_weapon(weaponId)
   用到的宏/枚举：MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL
*/
int player_upgrade_weapon(struct Player* player, int slotIndex) {
    struct WeaponSlot* slot;
    const struct WeaponDef* weapon;
    int maxLevel;

    if (player == NULL) {
        return 0;
    }
    if (slotIndex < 0 || slotIndex >= MAX_WEAPON_SLOTS) {
        return 0;                              /* 槽位下标越界 */
    }

    slot = &player->weapons[slotIndex];
    if (slot->weaponId < 0) {
        return 0;                              /* 空槽不能升级 */
    }

    weapon = data_get_weapon(slot->weaponId);
    if (weapon == NULL) {
        return 0;                              /* 武器配置不存在 */
    }

    maxLevel = WEAPON_MAX_LEVEL;
    if (weapon->maxLevel > 0 && weapon->maxLevel < maxLevel) {
        maxLevel = weapon->maxLevel;
    }

    if (slot->level < 1) {
        return 0;                              /* 等级数据异常 */
    }
    if (slot->level >= maxLevel) {
        return 0;                              /* 已满级，失败 */
    }

    slot->level++;
    return 1;
}

/* 作用：把强化卡效果加到玩家属性上 */
/* 用到的参数/数据：参数 player、effect、value；修改 player->damagePercent / attackSpeedPercent / maxHp / hp / moveSpeed / critRate / critDamage / hpRegen
   要用的函数/取数接口：player_heal、rules_clamp_int
   用到的宏/枚举：enum UpgradeEffect、MAX_CRIT_RATE
*/
void player_apply_upgrade(struct Player* player, int effect, int value) {
    if (player == NULL) {
        return;
    }

    switch (effect) {
    case UPGRADE_ATTACK:
        /* 攻击力加成：按百分比累加到伤害加成上，由 rules_damage 生效 */
        player->damagePercent += value;
        break;

    case UPGRADE_ATTACK_SPEED:
        /* 攻速加成：按百分比累加，由 rules_cooldown 生效 */
        player->attackSpeedPercent += value;
        break;

    case UPGRADE_MAX_HP:
        /* 生命上限 +value；强化卡描述写“并回复 value 点生命”，所以同步回血 */
        if (value > 0) {
            player->maxHp += value;
            player_heal(player, value);
        }
        else if (value < 0) {
            player->maxHp += value;
            if (player->maxHp < 1) {
                player->maxHp = 1;
            }
            if (player->hp > player->maxHp) {
                player->hp = player->maxHp;
            }
        }
        break;

    case UPGRADE_MOVE_SPEED:
        /* 移速加成是百分比：在当前移速基础上增加 value% */
        player->moveSpeed += player->moveSpeed * ((float)value / 100.0f);
        break;

    case UPGRADE_CRIT_RATE:
        /* 暴击率 +value，按 MAX_CRIT_RATE（100）封顶，并不低于 0 */
        player->critRate = rules_clamp_int(player->critRate + value, 0, MAX_CRIT_RATE);
        break;

    case UPGRADE_CRIT_DAMAGE:
        /* 暴击伤害 +value（单位：%，例如 150 → 175） */
        player->critDamage += value;
        break;

    case UPGRADE_HP_REGEN:
        /* 每秒回血 +value 点 */
        player->hpRegen += value;
        if (player->hpRegen < 0) {
            player->hpRegen = 0;
        }
        break;

    default:
        /* 未知效果类型：忽略，不让属性乱掉 */
        break;
    }
}

/* 作用：每帧更新所有已装武器：减冷却，冷却到 0 就自动攻击射程内最近敌人 */
/* 用到的参数/数据：参数 state、dlt；读取 state->player.weapons[] / x / y / weaponRangeBonus / attackSpeedPercent，state->enemies[]
   要用的函数/取数接口：data_get_weapon、weapon_find_nearest_enemy、weapon_fire
   用到的宏/枚举：MAX_WEAPON_SLOTS、MAX_ENEMIES
*/
int player_weapons_update(struct GameState* state, int dlt) {
    struct Player* player;
    int shots;
    int i;

    if (state == NULL) {
        return 0;
    }

    player = &state->player;
    if (!player->alive) {
        return 0;                              /* 玩家已死亡：武器不再开火 */
    }
    if (dlt < 0) {
        dlt = 0;
    }

    shots = 0;

    /* 遍历全部 6 个武器槽：weaponId == -1 的是空槽 */
    for (i = 0; i < MAX_WEAPON_SLOTS; i++) {
        struct WeaponSlot* slot;
        const struct WeaponDef* weapon;
        int targetIndex;
        float searchRange;

        slot = &player->weapons[i];
        if (slot->weaponId < 0) {
            continue;
        }

        weapon = data_get_weapon(slot->weaponId);
        if (weapon == NULL) {
            continue;
        }

        /* 冷却按这一帧的毫秒数减少，不小于 0 */
        if (dlt > 0 && slot->cooldownMs > 0) {
            slot->cooldownMs -= dlt;
            if (slot->cooldownMs < 0) {
                slot->cooldownMs = 0;
            }
        }

        if (slot->cooldownMs > 0) {
            continue;                          /* 还没冷却好 */
        }

        /* 搜索半径 = 武器表 range + 玩家射程加成；
           敌人身体边缘算够得着，所以 weapon_find_nearest_enemy 内部会再加 enemy->radius */
        searchRange = weapon->range + (float)player->weaponRangeBonus;

        /* 自动锁定射程内最近的活敌人 */
        targetIndex = weapon_find_nearest_enemy(state, player->x, player->y, searchRange);
        if (targetIndex < 0) {
            continue;                          /* 射程内没有敌人：冷却保持 0，敌人进来立刻开火 */
        }

        /* weapon_fire 内部成功开火后会重置这把武器的冷却，这里不再重复设置 */
        if (weapon_fire(state, i, targetIndex)) {
            shots++;
        }
    }

    return shots;                              /* 返回本帧一共开了几次火 */
}

/* 作用：在以 (x,y) 为圆心、range 为半径的范围里找最近的活敌人 */
/* 用到的参数/数据：参数 state、x、y、range；遍历 state->enemies[]（alive、x、y、radius）
   要用的函数/取数接口：rules_distance_sq
   用到的宏/枚举：MAX_ENEMIES
   说明：判定口径 = 圆心距离 ≤ range + 敌人半径（敌人身体边缘进圈就算够得着），
         与 weapon_fire 里的 attackRange 完全一致，避免“锁定了却打不出去”的漏打
*/
int weapon_find_nearest_enemy(const struct GameState* state, float x, float y, float range) {
    int bestIndex;
    float bestDistanceSq;
    int i;

    if (state == NULL || range < 0.0f) {
        return -1;
    }

    bestIndex = -1;
    bestDistanceSq = 0.0f;

    /* 遍历敌人对象池：alive 为 1 的才是活敌人，用距离平方比较（不开根号更快） */
    for (i = 0; i < MAX_ENEMIES; i++) {
        const struct Enemy* enemy;
        float distanceSq;
        float reach;
        float maxDistanceSq;

        enemy = &state->enemies[i];
        if (!enemy->alive) {
            continue;
        }

        distanceSq = rules_distance_sq(x, y, enemy->x, enemy->y);
        reach = range + enemy->radius;
        maxDistanceSq = reach * reach;
        if (distanceSq > maxDistanceSq) {
            continue;                          /* 超出射程（含敌人半径） */
        }

        if (bestIndex < 0 || distanceSq < bestDistanceSq) {
            bestIndex = i;
            bestDistanceSq = distanceSq;
        }
    }

    return bestIndex;                          /* 没找到返回 -1 */
}

/* 作用：让武器栏里第 slotIndex 把武器朝目标敌人开火一次 */
/* 用到的参数/数据：参数 state、slotIndex、targetEnemyIndex；读取 player.weapons[slotIndex]、player 属性、state->enemies[targetEnemyIndex]
   要用的函数/取数接口：data_get_weapon、weapon_cooldown、rules_damage、bullet_spawn（远程）、enemy_take_damage（近战）
   用到的宏/枚举：MAX_WEAPON_SLOTS、MAX_ENEMIES、WEAPON_MAX_LEVEL、PLAYER_BULLET_RADIUS
*/
int weapon_fire(struct GameState* state, int slotIndex, int targetEnemyIndex) {
    struct Player* player;
    struct WeaponSlot* slot;
    const struct WeaponDef* weapon;
    const struct Enemy* target;
    float dx;
    float dy;
    float distance;
    float dirX;
    float dirY;
    float attackRange;
    int weaponLevel;
    int levelBonusPercent;
    int baseDamage;
    int damage;
    int isCrit;
    int bulletIndex;

    if (state == NULL) {
        return 0;
    }

    player = &state->player;

    /* 1) 检查武器槽下标与武器编号 */
    if (slotIndex < 0 || slotIndex >= MAX_WEAPON_SLOTS) {
        return 0;
    }
    slot = &player->weapons[slotIndex];
    if (slot->weaponId < 0) {
        return 0;
    }
    weapon = data_get_weapon(slot->weaponId);
    if (weapon == NULL) {
        return 0;
    }

    /* 2) 检查目标敌人下标、是否活着 */
    if (targetEnemyIndex < 0 || targetEnemyIndex >= MAX_ENEMIES) {
        return 0;
    }
    target = &state->enemies[targetEnemyIndex];
    if (!target->alive) {
        return 0;
    }

    /* 3) 算玩家到目标的距离和单位方向；两点重合时用朝向兜底，避免除 0 得到 NaN */
    dx = target->x - player->x;
    dy = target->y - player->y;
    distance = sqrtf(dx * dx + dy * dy);

    /* 攻击范围 = 武器射程 + 玩家射程加成 + 目标敌人半径（和 weapon_find_nearest_enemy 口径一致） */
    attackRange = weapon->range + (float)player->weaponRangeBonus + target->radius;
    if (distance > attackRange) {
        return 0;                              /* 超出射程：这次开火失败，不重置冷却 */
    }

    if (distance > 0.0001f) {
        dirX = dx / distance;
        dirY = dy / distance;
    }
    else {
        switch (player->facing) {
        case PLAYER_FACE_UP:    dirX = 0.0f;  dirY = -1.0f; break;
        case PLAYER_FACE_LEFT:  dirX = -1.0f; dirY = 0.0f;  break;
        case PLAYER_FACE_RIGHT: dirX = 1.0f;  dirY = 0.0f;  break;
        case PLAYER_FACE_DOWN:
        default:                dirX = 0.0f;  dirY = 1.0f;  break;
        }
    }

    /* 4) 算伤害：基础伤害 = 角色基础伤害 + 武器基础伤害；
          攻击力加成 = 玩家 damagePercent + 武器等级加成（每级 +25%）；
          暴击率、暴击伤害交给 rules_damage，传 &isCrit 拿到是否暴击 */
    weaponLevel = slot->level;
    if (weaponLevel < 1) {
        weaponLevel = 1;
    }
    if (weaponLevel > WEAPON_MAX_LEVEL) {
        weaponLevel = WEAPON_MAX_LEVEL;
    }
    levelBonusPercent = (weaponLevel - 1) * WEAPON_LEVEL_DAMAGE_PERCENT;
    baseDamage = player->damage + weapon->damage;
    isCrit = 0;
    damage = rules_damage(baseDamage,
        player->damagePercent + levelBonusPercent,
        player->critRate,
        player->critDamage,
        &isCrit);

    /* 5) 远程武器发一颗玩家子弹（owner=0）；近战武器直接结算目标伤害 */
    if (weapon->isRanged) {
        bulletIndex = bullet_spawn(state, 0, player->x, player->y,
            dirX, dirY, weapon->bulletSpeed,
            damage, PLAYER_BULLET_RADIUS);
        if (bulletIndex < 0) {
            return 0;                          /* 子弹池满：这次开火失败，不重置冷却 */
        }
    }
    else {
        enemy_take_damage(state, targetEnemyIndex, damage, isCrit);
    }

    /* 6) 开火成功：按玩家攻速加成重置这把武器的冷却（只在这里设一次） */
    slot->cooldownMs = weapon_cooldown(player, weapon->id);
    return 1;
}

/* 作用：算某把武器按玩家攻速加成后的实际攻击间隔 */
/* 用到的参数/数据：参数 player、weaponId；读 player->attackSpeedPercent、武器表 cooldownMs
   要用的函数/取数接口：data_get_weapon(weaponId)、rules_cooldown(weapon->cooldownMs, player->attackSpeedPercent)
*/
int weapon_cooldown(const struct Player* player, int weaponId) {
    const struct WeaponDef* weapon;

    if (player == NULL) {
        return 0;
    }

    weapon = data_get_weapon(weaponId);
    if (weapon == NULL) {
        return 0;
    }

    return rules_cooldown(weapon->cooldownMs, player->attackSpeedPercent);
}