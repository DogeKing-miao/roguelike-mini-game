/**
 * 文件作用：战斗模块：声明敌人、子弹的清空、生成、每帧更新、受伤、死亡、统计等函数。
 */

#pragma once

#include "../global/GameState.h"

/* ---------- 敌人 ---------- */

/*
    负责人：
    作用：把敌人数组里所有敌人清掉（alive 全部设成 0）。
    怎么用：进新关卡、重开本关、玩家死亡或过关时调用。
    参数：state - 这一局的状态。
    返回：无。
*/
void enemy_clear_all(struct GameState* state);

/*
    负责人：
    作用：按当前关卡配置刷一批敌人。
    怎么用：每波数量看关卡表 spawnCount，波次进度看 state->wavesSpawned（普通关最多刷到 totalWaves 波）；属性按关卡倍率放大；刷在场地边缘、离玩家远一点。Boss 关只刷 Boss（刷完不再重复刷）；教程关（level 0）开局只调用一次，刷 TUTORIAL_ENEMY_COUNT 只最简单的小怪，不重复刷。
    参数：state - 这一局的状态。
    返回：这一批实际刷了几只。
*/
int enemy_spawn_batch(struct GameState* state);

/*
    负责人：
    作用：每帧更新所有活着的敌人，让它们按各自类型行动。
    怎么用：近战直接追玩家；远程保持距离射子弹；Boss（ENEMY_KIND_BOSS）是普通怪放大，追着玩家冲撞，血厚攻高。
    参数：state - 这一局的状态；dlt - 这一帧过了多少毫秒。
    返回：无。
*/
void enemy_update_all(struct GameState* state, int dlt);

/*
    负责人：
    作用：对一个敌人结算一次伤害（武器或子弹打中时调用）。
    怎么用：先扣血；打开受击闪白；血扣到 0 就调用 enemy_die；把伤害加到 state->damageDealt。
    参数：state - 这一局的状态；enemyIndex - 敌人下标；damage - 伤害；isCrit - 是不是暴击（1 是 / 0 不是）。
    返回：实际打掉的伤害；目标无效返回 0。
*/
int enemy_take_damage(struct GameState* state, int enemyIndex, int damage, int isCrit);

/*
    负责人：
    作用：敌人死亡处理：把经验和金币自动加给玩家、空出位置、击杀数加 1、看看 Boss 是不是被打败了。
    怎么用：敌人血量归零时调用；不给地上掉落物，经验和金币直接进玩家；第 10 关 Boss 死亡触发胜利。
    参数：state - 这一局的状态；enemyIndex - 敌人下标。
    返回：无。
*/
void enemy_die(struct GameState* state, int enemyIndex);

/*
    负责人：
    作用：数一数场上还有几个活敌人。
    参数：state - 这一局的状态。
    返回：活敌人数量。
*/
int enemy_count_alive(const struct GameState* state);

/*
    负责人：
    作用：看看场上还有没有活着的 Boss。
    参数：state - 这一局的状态。
    返回：有返回 1；没有返回 0。
*/
int enemy_has_alive_boss(const struct GameState* state);

/* ---------- 子弹 ---------- */

/*
    负责人：
    作用：把所有子弹清掉（alive 全部设成 0）。
    参数：state - 这一局的状态。
    返回：无。
*/
void bullet_clear_all(struct GameState* state);

/*
    负责人：
    作用：生成一颗子弹（玩家武器或敌人射击时调用）。
    怎么用：找第一个空位；owner 填 0 是玩家子弹打敌人，填 1 是敌人子弹打玩家；方向要先变成长度约 1；满了就忽略。
    参数：state - 这一局的状态；owner - 谁发的（0 玩家 / 1 敌人）；x,y - 出生位置；dirX,dirY - 方向；speed - 速度；damage - 伤害；radius - 碰撞半径。
    返回：成功返回子弹下标；失败返回 -1。
*/
int bullet_spawn(struct GameState* state, int owner, float x, float y,
                 float dirX, float dirY, float speed, int damage, int radius);

/*
    负责人：
    作用：每帧更新所有子弹：往前飞、出界或超时回收、打中目标结算伤害。
    怎么用：位置 += 方向 × 速度 × dlt/1000；玩家子弹打敌人调用 enemy_take_damage（穿透次数减 1）；敌人子弹打玩家调用 player_take_damage。
    参数：state - 这一局的状态；dlt - 这一帧过了多少毫秒。
    返回：无。
*/
void bullet_update_all(struct GameState* state, int dlt);
