/**
 * 文件作用：玩家模块的接口骨架：只定义函数和 TODO，玩家初始化、移动、战斗、升级等逻辑以后按注释补。
 */

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Player.h"
#include "Rules.h"
#include "Battle.h"
#include "../global/GameData.h"

/* 作用：新一局初始化玩家：清零、清空武器栏，再填初始数值 */
/* 用到的参数/数据：参数 player、characterId、initWeaponId；字段 player->maxHp / moveSpeed / damage / critRate / critDamage / hpRegen / level / exp / nextExp / gold / weapons / weaponCount
   要用的函数/取数接口：data_get_character(characterId)、player_add_weapon、rules_exp_to_next(1)
   用到的宏/枚举：START_GOLD、MAX_WEAPON_SLOTS、INVINCIBLE_MS（初始为 0）
*/
void player_init(struct Player* player, int characterId, int initWeaponId) {
    /* TODO:
       1. player 为空直接返回；
       2. 整块清零，并把 MAX_WEAPON_SLOTS 个武器栏的 weaponId 设为 -1（空格）；
       3. 用 data_get_character(characterId) 取角色表，把 maxHp/moveSpeed/damage 等属性填进去；
       4. 装上 initWeaponId，位置放在场地中央，level=1、alive=1；
       5. nextExp = rules_exp_to_next(1)。 */
    const struct CharacterDef* character;

    if (player == NULL) {
        return;
    }

    memset(player, 0, sizeof(*player));
    for (int i = 0; i < MAX_WEAPON_SLOTS; i++) {
        player->weapons[i].weaponId = -1;
    }

    character = data_get_character(characterId);
    if (character == NULL) {
        return;
    }

    player->x = (FIELD_LEFT + FIELD_RIGHT) / 2.0f;
    player->y = (FIELD_TOP + FIELD_BOTTOM) / 2.0f;
    player->radius = 16.0f;
    player->moveSpeed = (float)character->moveSpeed;
    player->facing = 0;
    player->maxHp = character->maxHp;
    player->hp = player->maxHp;
    player->alive = 1;
    player->damage = character->damage;
    player->attackSpeedPercent = character->attackSpeedPercent;
    player->critRate = character->critRate;
    player->critDamage = character->critDamage;
    player->hpRegen = character->hpRegen;
    player->level = 1;
    player->exp = 0;
    player->nextExp = rules_exp_to_next(player->level);
    player->gold = START_GOLD;

    player->weapons[0].weaponId = initWeaponId;
    player->weapons[0].level = 1;
    player->weapons[0].cooldownMs = 0;
    player->weaponCount = 1;
}

/* 作用：每帧更新玩家状态：无敌倒计时、回血 */
/* 用到的参数/数据：参数 state、dlt；读取 state->player.invincibleMs、hpRegen、regenTimerMs、hp、maxHp、alive
   要用的函数/取数接口：player_heal（回血时）
*/
void player_update(struct GameState* state, int dlt) {
    struct Player* player;

    if (state == NULL || dlt <= 0 || !state->player.alive) {
        return;
    }

    player = &state->player;

    player->invincibleMs -= dlt;
    if (player->invincibleMs < 0) {
        player->invincibleMs = 0;
    }

    if (player->hpRegen <= 0 || player->hp >= player->maxHp) {
        player->regenTimerMs = 0;
        return;
    }

    player->regenTimerMs += dlt;
    while (player->regenTimerMs >= 1000) {
        player->regenTimerMs -= 1000;
        player_heal(player, player->hpRegen);
        if (player->hp >= player->maxHp) {
            player->regenTimerMs = 0;
            break;
        }
    }
}

/* 作用：按方向移动玩家并限制在场地里 */
/* 用到的参数/数据：参数 state、dirX、dirY、dlt；读取 state->player.x / y / moveSpeed / radius
   要用的函数/取数接口：rules_move_dir、rules_clamp_to_field
   用到的宏/枚举：FIELD_LEFT / FIELD_RIGHT / FIELD_TOP / FIELD_BOTTOM（经 rules_clamp_to_field 使用）
*/
void player_move(struct GameState* state, int dirX, int dirY, int dlt) {
    struct Player* player;
    float unitX = 0.0f;
    float unitY = 0.0f;

    if (state == NULL || dlt <= 0 || !state->player.alive) {
        return;
    }

    player = &state->player;
    if (!rules_move_dir(dirX, dirY, &unitX, &unitY)) {
        return;
    }

    player->x += unitX * player->moveSpeed * ((float)dlt / 1000.0f);
    player->y += unitY * player->moveSpeed * ((float)dlt / 1000.0f);
    rules_clamp_to_field(&player->x, &player->y, player->radius);

    if (dirY < 0) {
        player->facing = 0;
    } else if (dirY > 0) {
        player->facing = 1;
    } else if (dirX < 0) {
        player->facing = 2;
    } else if (dirX > 0) {
        player->facing = 3;
    }
}

/* 作用：玩家挨打：无敌时间内不掉血，否则扣血、给无敌时间、记受击，血没了就失败 */
/* 用到的参数/数据：参数 state、damage；读取/修改 state->player.invincibleMs、hp、alive、hitCount
   要用的函数/取数接口：死亡分支写 state->phase
   用到的宏/枚举：INVINCIBLE_MS、PHASE_DEFEAT
*/
void player_take_damage(struct GameState* state, int damage) {
    struct Player* player;

    if (state == NULL || damage <= 0 || !state->player.alive) {
        return;
    }

    player = &state->player;
    if (player->invincibleMs > 0) {
        return;
    }

    player->hp -= damage;
    player->invincibleMs = INVINCIBLE_MS;
    player->hitCount++;

    if (player->hp <= 0) {
        player->hp = 0;
        player->alive = 0;
        state->phase = PHASE_DEFEAT;
    }
}

/* 作用：给玩家回血，不超过上限 */
/* 用到的参数/数据：参数 player、amount；读取 player->hp、maxHp、alive
*/
void player_heal(struct Player* player, int amount) {
    if (player == NULL || !player->alive || amount <= 0) {
        return;
    }

    player->hp += amount;
    if (player->hp > player->maxHp) {
        player->hp = player->maxHp;
    }
}

/* 作用：给玩家加金币 */
/* 用到的参数/数据：参数 player、amount；读/写 player->gold（注意：当前 Player 结构没有 TODO 里提到的 goldGainPercent 字段，直接加 amount）
*/
void player_add_gold(struct Player* player, int amount) {
    /* TODO: 按 goldGainPercent 加成后加到 gold 上 */
    (void)player;
    (void)amount;
}

/* 作用：给玩家加经验，满了就循环升级 */
/* 用到的参数/数据：参数 state、exp；读/写 state->player.exp、level、nextExp、state->pendingUpgrades
   要用的函数/取数接口：rules_exp_to_next(level)（注意：当前 Player 结构没有 TODO 里提到的 expGainPercent 字段）
*/
void player_add_exp(struct GameState* state, int exp) {
    /* TODO: 按 expGainPercent 加成加 exp；while 处理升级、nextExp 重算、pendingUpgrades++ */
    (void)state;
    (void)exp;
}

/* 作用：把武器放进武器栏空位 */
/* 用到的参数/数据：参数 player、weaponId、level；读取/写入 player->weapons[]、weaponCount
   要用的函数/取数接口：data_get_weapon(weaponId)（可选校验）
   用到的宏/枚举：MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL
*/
int player_add_weapon(struct Player* player, int weaponId, int level) {
    /* TODO: 找空槽；满栏返回 0，成功返回 1 */
    (void)player;
    (void)weaponId;
    (void)level;
    return 0;
}

/* 作用：升级指定武器栏里的武器 */
/* 用到的参数/数据：参数 player、slotIndex；读取/修改 player->weapons[slotIndex].weaponId / level
   要用的函数/取数接口：data_get_weapon(weaponId)
   用到的宏/枚举：MAX_WEAPON_SLOTS、WEAPON_MAX_LEVEL
*/
int player_upgrade_weapon(struct Player* player, int slotIndex) {
    /* TODO: 检查槽位和武器等级上限 → 等级加 1（不超过 WEAPON_MAX_LEVEL）→ 成功返回 1 */
    (void)player;
    (void)slotIndex;
    return 0;
}

/* 作用：把强化卡效果加到玩家属性上 */
/* 用到的参数/数据：参数 player、effect、value；修改 player->damagePercent / attackSpeedPercent / maxHp / moveSpeed / critRate / critDamage / hpRegen
   要用的函数/取数接口：按 effect 分支处理 7 种强化效果
   用到的宏/枚举：enum UpgradeEffect（UPGRADE_ATTACK / ATTACK_SPEED / MAX_HP / MOVE_SPEED / CRIT_RATE / CRIT_DAMAGE / HP_REGEN）、MAX_CRIT_RATE
*/
void player_apply_upgrade(struct Player* player, int effect, int value) {
    /* TODO: 按 effect 类型（7 种：攻击力、攻速、生命上限、移速、暴击率、暴击伤害、每秒回复）给玩家加对应属性，数值用 value */
    (void)player;
    (void)effect;
    (void)value;
}

/* 作用：每帧更新所有已装武器：减冷却，冷却到 0 就自动攻击射程内最近敌人 */
/* 用到的参数/数据：参数 state、dlt；读取 state->player.weapons[] / weaponCount / x / y，state->enemies[]
   要用的函数/取数接口：data_get_weapon、weapon_cooldown、weapon_find_nearest_enemy、weapon_fire
   用到的宏/枚举：MAX_WEAPON_SLOTS、MAX_ENEMIES
*/
int player_weapons_update(struct GameState* state, int dlt) {
    /* TODO: 遍历武器栏里的武器：冷却时间按 dlt 减少（不小于 0）；为 0 时找射程内最近敌人并调用 weapon_fire，重置冷却；
       返回这一帧一共开了几次火 */
    (void)state;
    (void)dlt;
    return 0;
}

/* 作用：在以 (x,y) 为圆心、range 为半径的范围里找最近的活敌人 */
/* 用到的参数/数据：参数 state、x、y、range；遍历 state->enemies[]（alive、x、y）
   要用的函数/取数接口：rules_distance_sq
   用到的宏/枚举：MAX_ENEMIES
*/
int weapon_find_nearest_enemy(const struct GameState* state, float x, float y, float range) {
    /* TODO: 遍历活敌人，用 rules_distance_sq 比距离并检查是否在 range 内，返回最近的下标，没有就返回 -1 */
    (void)state;
    (void)x;
    (void)y;
    (void)range;
    return -1;
}

/* 作用：让武器栏里第 slotIndex 把武器朝目标敌人开火一次 */
/* 用到的参数/数据：参数 state、slotIndex、targetEnemyIndex；读取 player.weapons[slotIndex]、state->enemies[targetEnemyIndex]
   要用的函数/取数接口：data_get_weapon、weapon_cooldown、rules_damage、bullet_spawn（远程）、enemy_take_damage（近战）
   用到的宏/枚举：MAX_WEAPON_SLOTS、MAX_ENEMIES
*/
int weapon_fire(struct GameState* state, int slotIndex, int targetEnemyIndex) {
    /* TODO: 算方向 → 调 rules_damage 算伤害和暴击 → 远程武器调 bullet_spawn 生成玩家子弹，近战武器直接扣目标血
       → 重置这把武器的冷却；开火成功返回 1，失败返回 0 */
    (void)state;
    (void)slotIndex;
    (void)targetEnemyIndex;
    return 0;
}

/* 作用：算某把武器按玩家攻速加成后的实际攻击间隔 */
/* 用到的参数/数据：参数 player、weaponId
   要用的函数/取数接口：data_get_weapon(weaponId)、rules_cooldown(weapon->cooldownMs, player->attackSpeedPercent)
   用到的宏/枚举：WEAPON_MAX_LEVEL（仅配置表字段，此处不直接用）
*/
int weapon_cooldown(const struct Player* player, int weaponId) {
    /* TODO: 取武器基础冷却和玩家 attackSpeedPercent，交给 rules_cooldown 计算并返回 */
    (void)player;
    (void)weaponId;
    return 0;
}
