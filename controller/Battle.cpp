/**
 * 文件作用：战斗模块的接口骨架：敌人和子弹的打理、伤害结算都只留函数和 TODO。
 */

#include <math.h>
#include <string.h>
#include "Battle.h"
#include "Rules.h"
#include "Player.h"
#include "../global/GameData.h"

 //这里放一些宏定义方便之后修改数据和调试，也便于提高可读性

#define ENEMY_ATTACK_COOLDOWN_MS 800        /* 近战 / Boss 贴身攻击间隔（毫秒） */
#define ENEMY_RANGED_COOLDOWN_MS 1500       /* 远程敌人开枪间隔（毫秒） */
#define ENEMY_RANGED_STOP_DISTANCE 250.0f   /* 远程敌人射击距离（像素） */
#define ENEMY_BULLET_SPEED 260.0f           /* 敌人子弹速度（像素/秒） */
#define ENEMY_BULLET_RADIUS 6               /* 敌人子弹碰撞半径（像素） */
#define ENEMY_SPAWN_MIN_DISTANCE 150.0f     /* 最小刷怪点距离（像素） */


 //这里放一个我的函数，方便在战斗模块里挑敌人类型。只在内部使用。
 /*
  * 从关卡表的 enemyTypeIds 里挑一个类型。
  * bossOnly=1：只挑 Boss；bossOnly=0：排除 Boss，只挑普通怪。
  * 没有可选类型返回 -1。
  */
static int pick_enemy_type(const struct LevelDef* levelDef, int bossOnly) {
    int ids[8];
    int count = 0;
    int typeCount = levelDef->enemyTypeCount;
	//遍历关卡表的 enemyTypeIds，按 bossOnly 过滤掉不符合条件的类型，放进 ids[]，最后随机挑一个返回。
    for (int i = 0; i < typeCount; i++) {
		//得到第i个敌人类型的配置
        const struct EnemyDef* def = data_get_enemy(levelDef->enemyTypeIds[i]);
        if (def == nullptr) {
            continue;
        }

        int isBoss = (def->isBoss || def->kind == ENEMY_KIND_BOSS) ? 1 : 0;
        if (bossOnly) {
            if (!isBoss) {
                continue;
            }
        }
        else {
            if (isBoss) {
                continue;
            }
        }
        ids[count++] = def->id;
    }

    if (count == 0) {
        return -1;
    }
    return ids[rules_rand(0, count - 1)];
}
/* ---------- 敌人 ---------- */

/* 作用：把所有敌人设成空位（alive=0） */
/* 用到的参数/数据：参数 state；遍历 state->enemies[] 的 alive
   用到的宏/枚举：MAX_ENEMIES
*/
void enemy_clear_all(struct GameState* state) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        state->enemies[i].alive = 0;
    }
    /* TODO: 遍历 MAX_ENEMIES 个敌人槽，把 alive 设为 0 */
    (void)state;
}

/* 作用：按当前关卡刷一批敌人 */
/* 用到的参数/数据：参数 state；读取 state->level、state->player.x / y、state->wavesSpawned、state->enemies[]
   要用的函数/取数接口：data_get_level(state->level)、data_get_enemy(typeId)、rules_rand、rules_distance_sq、rules_clamp_to_field
   用到的宏/枚举：MAX_ENEMIES、TUTORIAL_ENEMY_COUNT、ENEMY_KIND_BOSS / ENEMY_KIND_MELEE / ENEMY_KIND_RANGED
*/
int enemy_spawn_batch(struct GameState* state) {
    const struct LevelDef* levelDef = data_get_level(state->level);
    if (levelDef == nullptr) {
        return 0;
    }
    int isTutorial = (state->level == 0 || state->isTutorial) ? 1 : 0;
    int isBossLevel = (state->isBossLevel || levelDef->isBoss) ? 1 : 0;
    int NumOfEnemies = 0;
    if (isTutorial) {
        //教程关只刷一波怪
        if (state->wavesSpawned > 0) {
            return 0;
        }
        NumOfEnemies = TUTORIAL_ENEMY_COUNT;
    }
    else if (isBossLevel) {
        //boss关只刷一波boss
        if (state->wavesSpawned > 0) {
            return 0;
        }
        NumOfEnemies = levelDef->spawnCount > 0 ? levelDef->spawnCount : 1;
    }
    else {
        if (levelDef->totalWaves <= 0 || state->wavesSpawned >= levelDef->totalWaves) {
            return 0;
        }
        NumOfEnemies = levelDef->spawnCount;
        if (NumOfEnemies <= 0) {
            return 0;
        }
    }
    /* 每升一关，血量和攻击同时乘这个百分比；教程关和第 1 关是 100%，后续每关加20%，增加难度 */
    int levelPercent = 100 + (state->level > 1 ? (state->level - 1) * 20 : 0);
    int spawned = 0;
    for (int n = 0; n < NumOfEnemies; n++) {
        int slot = -1;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (!state->enemies[i].alive) {
                slot = i;
                break;
            }
        }
        if (slot < 0) {
            break;
        }

        int typeId;
        if (isTutorial) {
			//直接刷教程关的第一个敌人类型，最简单的小怪
            typeId =levelDef->enemyTypeIds[0];
        }
        else {
            typeId = pick_enemy_type(levelDef, isBossLevel);
        }
        if (typeId < 0) {
            break;
        }

        const struct EnemyDef* def = data_get_enemy(typeId);
        if (def == nullptr) {
            break;
        }
		//大于零就用配置表的半径，否则默认 15 像素
        float radius = def->radius > 0.0f ? def->radius : 15.0f;
        int minX = (int)(FIELD_LEFT + radius);
        int maxX = (int)(FIELD_RIGHT - radius);
        int minY = (int)(FIELD_TOP + radius);
        int maxY = (int)(FIELD_BOTTOM - radius);
        float x = (float)minX;
        float y = (float)minY;

        /* 在四条边上随机找点，最多试 8 次，尽量离玩家远一点 */
        for (int tries = 0; tries < 8; tries++) {
            int edge = rules_rand(0, 3);
            if (edge == 0) {
                x = (float)rules_rand(minX, maxX);
                y = FIELD_TOP + radius;
            }
            else if (edge == 1) {
                x = (float)rules_rand(minX, maxX);
                y = FIELD_BOTTOM - radius;
            }
            else if (edge == 2) {
                x = FIELD_LEFT + radius;
                y = (float)rules_rand(minY, maxY);
            }
            else {
                x = FIELD_RIGHT - radius;
                y = (float)rules_rand(minY, maxY);
            }
            rules_clamp_to_field(&x, &y, radius);
			//判断距离玩家是否足够远，避免刷在玩家旁边
            if (rules_distance_sq(x, y, state->player.x, state->player.y) >=
                ENEMY_SPAWN_MIN_DISTANCE * ENEMY_SPAWN_MIN_DISTANCE) {
                break;
            }
        }

        struct Enemy* enemy = &state->enemies[slot];
        memset(enemy, 0, sizeof(*enemy));

        enemy->alive = 1;
        enemy->typeId = def->id;
        enemy->kind = def->kind;
        enemy->x = x;
        enemy->y = y;
        enemy->radius = radius;
        enemy->moveSpeed = def->moveSpeed;

        enemy->maxHp = def->maxHp * levelPercent / 100;
        
        enemy->hp = enemy->maxHp;
        enemy->atk = def->atk * levelPercent / 100;

        enemy->isBoss = (def->isBoss || def->kind == ENEMY_KIND_BOSS) ? 1 : 0;
        enemy->state = def->kind;
        enemy->expReward = def->expReward;
        enemy->goldReward = def->goldReward;

        spawned++;
    }
    if (spawned > 0) {
        state->wavesSpawned++;
    }
    //返回召唤的个数
    return spawned;
    /* TODO: 读关卡表 → 按 enemyTypeIds/enemyTypeCount 随机挑种类（只有近战和远程两种，Boss 关只刷 Boss）
       → 找空位 → 在场地边缘离玩家远的位置刷 spawnCount 只 → 按敌人表和关卡倍率填属性 */
    (void)state;
}

/* 作用：每帧更新所有活着的敌人 */
/* 用到的参数/数据：参数 state、dlt；遍历 state->enemies[]（kind、x、y、radius、moveSpeed、atk、attackCooldownMs、state、stateTimerMs）及 state->player.x / y
   要用的函数/取数接口：rules_distance_sq、rules_move_dir、rules_clamp_to_field、bullet_spawn、player_take_damage
   用到的宏/枚举：MAX_ENEMIES、ENEMY_KIND_MELEE / RANGED / BOSS、FIELD_*
*/
void enemy_update_all(struct GameState* state, int dlt) {
    if (state == nullptr || dlt <= 0 || !state->player.alive) {
        return;
    }
    //把毫秒换算成喵
    float dt = (float)dlt / 1000.0f;
    for (int i = 0;i < MAX_ENEMIES;i++) {
        struct Enemy* enemy = &state->enemies[i];
        if (!enemy->alive) {
            continue;
        }

        enemy->attackCooldownMs -= dlt;
        if (enemy->attackCooldownMs < 0) {
            enemy->attackCooldownMs = 0;
        }
        enemy->hitFlashMs -= dlt;
        if (enemy->hitFlashMs < 0) {
            enemy->hitFlashMs = 0;
        }

        float dx = state->player.x - enemy->x;
        float dy = state->player.y - enemy->y;
        float distSq = rules_distance_sq(enemy->x, enemy->y, state->player.x, state->player.y);

        /* 玩家与敌人的相对方向：-1 / 0 / 1 ，配合函数rules_move_dir得到敌人下一帧路径*/
        int dirX = (dx > 0.5f) - (dx < -0.5f);
        int dirY = (dy > 0.5f) - (dy < -0.5f);

        if (enemy->kind == ENEMY_KIND_RANGED) {
            if (distSq > ENEMY_RANGED_STOP_DISTANCE * ENEMY_RANGED_STOP_DISTANCE) {
                float ux = 0.0f;
                float uy = 0.0f;
                if (rules_move_dir(dirX, dirY, &ux, &uy)) {
                    enemy->x += ux * enemy->moveSpeed * dt;
                    enemy->y += uy * enemy->moveSpeed * dt;
                    rules_clamp_to_field(&enemy->x, &enemy->y, enemy->radius);
                }
                continue;
            }

            if (enemy->attackCooldownMs <= 0) {
                if (bullet_spawn(state, 1, enemy->x, enemy->y, dx, dy,
                    ENEMY_BULLET_SPEED, enemy->atk, ENEMY_BULLET_RADIUS) >= 0) {
                    enemy->attackCooldownMs = ENEMY_RANGED_COOLDOWN_MS;
                }
            }
            continue;
            continue;
        }

        /* 近战Boss：追玩家，贴身后攻击 */
        float contact = enemy->radius + state->player.radius;//最小接触距离 = 敌人半径 + 玩家半径
        if (enemy->kind == ENEMY_KIND_MELEE) {
            if (distSq > contact * contact) {
                float ux = 0.0f;
                float uy = 0.0f;
                if (rules_move_dir(dirX, dirY, &ux, &uy)) {
                    enemy->x += ux * enemy->moveSpeed * dt;
                    enemy->y += uy * enemy->moveSpeed * dt;
                    rules_clamp_to_field(&enemy->x, &enemy->y, enemy->radius);
                }
            }

            if (rules_circle_hit(enemy->x, enemy->y, enemy->radius,
                state->player.x, state->player.y, state->player.radius) &&
                enemy->attackCooldownMs <= 0) {
                player_take_damage(state, enemy->atk);
                enemy->attackCooldownMs = ENEMY_ATTACK_COOLDOWN_MS;

                if (!state->player.alive) {
                    return;
                }
            }
        }
		if (enemy->kind == ENEMY_KIND_BOSS) {
			// Boss 冲撞逻辑
			struct  bossdash* dashState = data_get_boss_dash_state();
            if (dashState->cooldownMs <= 0 && !dashState->isDashing) {
                dashState->isDashing = 1;
                dashState->dashDurationMs = BOSS_DASH_DURATION_MS;
                float ux = 0.0f;
                float uy = 0.0f;
                if (rules_move_dir(dirX, dirY, &ux, &uy)) {
					dashState->dashDirX = ux;
					dashState->dashDirY = uy;
                }
            }
            if (dashState->isDashing) {
                float ux = 0.0f;
                float uy = 0.0f;
                enemy->x += dashState->dashDirX * dashState->dashSpeed * dt;
                enemy->y += dashState->dashDirY * dashState->dashSpeed * dt;
                    rules_clamp_to_field(&enemy->x, &enemy->y, enemy->radius);
                if (rules_circle_hit(enemy->x, enemy->y, enemy->radius,
                    state->player.x, state->player.y, state->player.radius) &&
                    enemy->attackCooldownMs <= 0) {
                    player_take_damage(state, enemy->atk+dashState->exdamage);
                    enemy->attackCooldownMs = ENEMY_ATTACK_COOLDOWN_MS;
                    if (!state->player.alive) {
                        return;
                    }
                }
                dashState->dashDurationMs -= dlt;
                if (dashState->dashDurationMs <= 0) {
                    dashState->isDashing = 0;
                    dashState->cooldownMs = BOSS_DASH_COOLDOWN_MS;
                }
            }
            else {
                dashState->cooldownMs -= dlt;
                if (dashState->cooldownMs < 0) {
                    dashState->cooldownMs = 0;
                }
            }
            if (rules_circle_hit(enemy->x, enemy->y, enemy->radius,
                state->player.x, state->player.y, state->player.radius) &&
                enemy->attackCooldownMs <= 0) {
                player_take_damage(state, enemy->atk);
                enemy->attackCooldownMs = ENEMY_ATTACK_COOLDOWN_MS;
                if (!state->player.alive) {
                    return;
                }
            }
			if (distSq > contact * contact && !dashState->isDashing) {
				float ux = 0.0f;
				float uy = 0.0f;
				if (rules_move_dir(dirX, dirY, &ux, &uy)) {
					enemy->x += ux * enemy->moveSpeed * dt;
					enemy->y += uy * enemy->moveSpeed * dt;
					rules_clamp_to_field(&enemy->x, &enemy->y, enemy->radius);
				}
			}
		}
    }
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
    struct Enemy* enemy = &state->enemies[enemyIndex];
    if (!enemy->alive || damage <= 0) {
        return 0;
    }
    if (enemy->hp <= 0) {
        enemy_die(state, enemyIndex);
        return 0;
    }
    enemy->hp -= damage;
    state->damageDealt += damage;
    enemy->hitFlashMs = isCrit ? 200 : 100;
    if (enemy->hp <= 0) {
        enemy->hp = 0;
        enemy_die(state, enemyIndex);
    }
    return damage;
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
    struct Enemy* enemy = &state->enemies[enemyIndex];
    if (!enemy->alive) {
        return;
    }

    int exp = enemy->expReward > 0 ? enemy->expReward : 0;
    int gold = enemy->goldReward > 0 ? enemy->goldReward : 0;
    int isBoss = enemy->isBoss;

    enemy->alive = 0;
    enemy->hp = 0;

    player_add_exp(state, exp);
    player_add_gold(&state->player, gold);

    state->levelExpGained += exp;
    state->levelGoldGained += gold;
    state->totalGoldEarned += gold;
    state->killCount++;
    state->levelKillCount++;

    if (isBoss && state->level >= TOTAL_LEVELS && state->player.alive &&
        !enemy_has_alive_boss(state)) {
        state->phase = PHASE_VICTORY;
    }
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
    int count = 0;
    for (int i = 0;i < MAX_ENEMIES;i++) {
        if (state->enemies[i].alive) {
            count++;
        }
    }
    return count;
    /* TODO: 遍历 MAX_ENEMIES 个敌人槽，统计 alive 为真的个数并返回 */
    (void)state;
    return 0;
}

/* 作用：检查场上有没有活着的 Boss */
/* 用到的参数/数据：参数 state；遍历 state->enemies[] 的 alive / isBoss
   用到的宏/枚举：MAX_ENEMIES
*/
int enemy_has_alive_boss(const struct GameState* state) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (state->enemies[i].alive && state->enemies[i].isBoss) {
            return 1;
        }
    }
    return 0;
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
    for (int i = 0; i < MAX_BULLETS; i++) {
        state->bullets[i].alive = 0;
    }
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
    float length = sqrtf(dirX * dirX + dirY * dirY);
    if (length <= 0.0001f) {
        return -1;
    }
    int slot = -1;
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!state->bullets[i].alive) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return -1;
    }
    struct Bullet* bullet = &state->bullets[slot];
    memset(bullet, 0, sizeof(*bullet));

    bullet->alive = 1;
    bullet->owner = owner;
    bullet->x = x;
    bullet->y = y;
    bullet->dirX = dirX / length;
    bullet->dirY = dirY / length;
    bullet->speed = speed;
    bullet->damage = damage > 0 ? damage : 0;
    bullet->radius = radius > 0 ? radius : 0;
    bullet->pierce = 0;

    return slot;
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
    float dt = (float)dlt / 1000.0f;
    for (int i = 0;i < MAX_BULLETS;i++) {
        struct Bullet* bullet = &state->bullets[i];
        if (!bullet->alive) {
            continue;
        }
        bullet->x += bullet->dirX * bullet->speed * dt;
        bullet->y += bullet->dirY * bullet->speed * dt;

        /*越界或则删除并处理下一个*/
        if (bullet->x < FIELD_LEFT || bullet->x > FIELD_RIGHT ||
            bullet->y < FIELD_TOP || bullet->y > FIELD_BOTTOM) {
            bullet->alive = 0;
            continue;
        }
        //玩家发射的子弹，检测是否打中敌人并进行伤害处理
        if (bullet->owner == 0) {
            for (int j = 0; j < MAX_ENEMIES; j++) {
                struct Enemy* enemy = &state->enemies[j];
                if (!enemy->alive) {
                    continue;
                }
                if (!rules_circle_hit(bullet->x, bullet->y, (float)bullet->radius,
                    enemy->x, enemy->y, enemy->radius)) {
                    continue;
                }

                enemy_take_damage(state, j, bullet->damage, 0);
                if (bullet->pierce > 0) {
                    bullet->pierce--;
                }
                else {
                    bullet->alive = 0;
                }
                break;
            }
        }
        //若是敌人发射的子弹，检测是否打中玩家并进行伤害处理
        else if (state->player.alive &&
            rules_circle_hit(bullet->x, bullet->y, (float)bullet->radius,
                state->player.x, state->player.y, state->player.radius)) {
            player_take_damage(state, bullet->damage);
            bullet->alive = 0;
        }
    }
    /* TODO: 遍历活子弹：移动 → 出界/超时回收 → 按 owner 和敌人/玩家做圆碰撞结算 */
    (void)state;
    (void)dlt;
}