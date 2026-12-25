/**
 * 文件作用：玩家模块：声明玩家初始化、每帧更新、移动、受伤、回血、加金币/经验、武器栏和自动攻击、强化卡效果。
 */

#pragma once

#include "../global/GameState.h"

/*
    负责人：
    作用：新一局初始化玩家：先全部清零，再按角色表填属性、装初始武器，等级 1、满血活着。
    怎么用：开始新局时调用；找不到角色就用 0 号角色。
    参数：player - 玩家；characterId - 角色编号；initWeaponId - 初始武器编号。
    返回：无。
*/
void player_init(struct Player* player, int characterId, int initWeaponId);

/*
    负责人：
    作用：玩家每帧状态：无敌时间变短、按每秒回血慢慢回血。
    怎么用：每帧调用；每秒回 1 点，最多回到上限。
    参数：state - 这一局的状态；dlt - 这一帧过了多少毫秒。
    返回：无。
*/
void player_update(struct GameState* state, int dlt);

/*
    负责人：
    作用：按键盘方向输入移动玩家（八方向），并限制在场地内。
    怎么用：战斗页/教程页读键盘 WASD 或方向键后调用；dirX、dirY 传 -1、0、1；斜着走不会加速。
    参数：state - 这一局的状态；dirX - 左右输入；dirY - 上下输入；dlt - 这一帧过了多少毫秒。
    返回：无。
*/
void player_move(struct GameState* state, int dirX, int dirY, int dlt);

/*
    负责人：
    作用：玩家挨打：无敌时间内不掉血；否则扣血、给一段无敌时间、受击次数加 1；血扣到 0 就失败（自动播失败剧情）。
    参数：state - 这一局的状态；damage - 这次受多少伤害。
    返回：无。
*/
void player_take_damage(struct GameState* state, int damage);

/*
    负责人：
    作用：给玩家回血，最多回到血量上限。
    参数：player - 玩家；amount - 回多少血。
    返回：无。
*/
void player_heal(struct Player* player, int amount);

/*
    负责人：
    作用：给玩家加金币。
    参数：player - 玩家；amount - 加多少金币。
    返回：无。
*/
void player_add_gold(struct Player* player, int amount);

/*
    负责人：
    作用：给玩家加经验，经验满了就循环升级，并让待处理升级次数加 1。
    参数：state - 这一局的状态；exp - 加多少经验。
    返回：无。
*/
void player_add_exp(struct GameState* state, int exp);

/*
    负责人：
    作用：把一把武器放进武器栏的空位。
    怎么用：武器栏满了就失败；以后可以在这里做同名同级武器合成。
    参数：player - 玩家；weaponId - 武器编号；level - 武器等级。
    返回：成功返回 1；失败返回 0。
*/
int player_add_weapon(struct Player* player, int weaponId, int level);

/*
    负责人：
    作用：把武器栏里第 slotIndex 把武器升 1 级。
    怎么用：下标要对、武器没满级；满了就失败。
    参数：player - 玩家；slotIndex - 武器栏下标。
    返回：成功返回 1；失败返回 0。
*/
int player_upgrade_weapon(struct Player* player, int slotIndex);

/*
    负责人：
    作用：把强化卡效果加到玩家属性上（一直管到这一局结束）。
    怎么用：按 effect 类型改对应属性，只处理 7 种：攻击力、攻速、生命上限、移速、暴击率、暴击伤害、每秒回复。
    参数：player - 玩家；effect - 效果类型（见 enum UpgradeEffect）；value - 效果数值。
    返回：无。
*/
void player_apply_upgrade(struct Player* player, int effect, int value);

/*
    负责人：
    作用：每帧更新所有已装备的武器：冷却变短，好了且射程内有敌人就自动开火。
    怎么用：每帧由 flow_update 调用；最多 6 把武器各算各的冷却，自动打射程内最近的活敌人，不需要玩家按键。武器默认无限子弹，不用管弹药数量。
    参数：state - 这一局的状态；dlt - 这一帧过了多少毫秒。
    返回：这一帧一共开了几次火。
*/
int player_weapons_update(struct GameState* state, int dlt);

/*
    负责人：
    作用：在以 (x,y) 为圆心、range 为半径的范围里找最近的活敌人。
    参数：state - 这一局的状态；x,y - 圆心坐标；range - 搜索半径（像素）。
    返回：最近的敌人下标；没有返回 -1。
*/
int weapon_find_nearest_enemy(const struct GameState* state, float x, float y, float range);

/*
    负责人：
    作用：让武器栏里第 slotIndex 把武器朝目标敌人开火一次。
    怎么用：远程武器生成一颗玩家子弹，近战武器直接扣目标血；开火后重置这把武器的冷却。默认无限子弹，不扣弹药。
    参数：state - 这一局的状态；slotIndex - 武器栏下标；targetEnemyIndex - 目标敌人下标。
    返回：开火成功返回 1；失败返回 0。
*/
int weapon_fire(struct GameState* state, int slotIndex, int targetEnemyIndex);

/*
    负责人：
    作用：算某把武器按玩家攻速加成后的实际攻击间隔。
    参数：player - 玩家；weaponId - 武器编号。
    返回：实际冷却（毫秒）。
*/
int weapon_cooldown(const struct Player* player, int weaponId);
