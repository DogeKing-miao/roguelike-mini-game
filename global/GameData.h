/**
 * 文件作用：配置数据表：定义角色、武器、敌人、关卡、强化卡、商店商品、教程、剧情、团队的表结构，并提供查表函数。
 */

#pragma once

#include "Const.h"

/*----------- boss冲撞状态-------------- */
#define BOSS_DASH_SPEED 400.0f              /* Boss 冲撞速度（像素/秒） */
#define BOSS_DASH_COOLDOWN_MS 3000          /* Boss 冲撞冷却时间（毫秒） */
#define BOSS_DASH_DAMAGE 20                /* Boss 冲撞伤害 */
#define BOSS_DASH_DURATION_MS 500          /* Boss 冲撞持续时间（毫秒） */

/* ---------- 每张表最多放几条 ---------- */
#define MAX_CHARACTERS 3            /* 角色最多 3 个 */
#define MAX_WEAPONS 8               /* 武器最多 8 把 */
#define MAX_ENEMIES_DEF 12          /* 敌人种类最多 12 种 */
#define MAX_LEVELS (TOTAL_LEVELS + 1)   /* 关卡表最多 11 条：0 教程关，1~10 正式关 */
#define MAX_UPGRADES 16             /* 强化卡最多 16 张 */
#define MAX_SHOP_ITEMS 16           /* 商品最多 16 种 */
#define MAX_TUTORIAL_STEPS 4        /* 教程最多 4 步 */
#define MAX_STORY_LINES 8           /* 每段剧情最多 8 句 */
#define MAX_TEAM_MEMBERS 12         /* 制作团队最多 12 人 */

/* 商品的效果类型（UpgradeCardDef.effect 只填这 7 种：攻击力、攻速、生命上限、移速、暴击率、暴击伤害、每秒回复） */
enum UpgradeEffect {
    UPGRADE_ATTACK = 0,        /* 攻击力加成（%） */
    UPGRADE_ATTACK_SPEED = 1,  /* 攻速加成（%） */
    UPGRADE_MAX_HP = 2,        /* 生命上限加成（点） */
    UPGRADE_MOVE_SPEED = 3,    /* 移速加成（%） */
    UPGRADE_CRIT_RATE = 4,     /* 暴击率加成（%） */
    UPGRADE_CRIT_DAMAGE = 5,   /* 暴击伤害加成（%） */
    UPGRADE_HP_REGEN = 6       /* 每秒回复加成（点/秒） */
};

/* 商店卖的 4 类东西：前 3 类是商品（从商品表读，每件限购一次），第 4 类是升级武器服务（直接操作装备栏里的武器） */
enum ShopCategory {
    SHOP_CAT_WEAPON = 0,        /* 武器（买完直接拿到装备栏） */
    SHOP_CAT_POTION = 1,        /* 药品（买完直接回血） */
    SHOP_CAT_BOOST = 2,         /* 强化剂（买完直接加属性） */
    SHOP_CAT_WEAPON_UPGRADE = 3 /* 升级武器（花金币把已装备的武器升一级，不是商品表里的商品） */
};

/* 敌人的行为类型：只有近战、远程、Boss（Boss 就是普通怪放大，血厚攻高） */
enum EnemyKind {
    ENEMY_KIND_MELEE = 0,     /* 近战：追着玩家打 */
    ENEMY_KIND_RANGED = 1,    /* 远程：保持距离射子弹 */
    ENEMY_KIND_BOSS = 2       /* Boss：普通怪放大（近战冲撞，数值更高） */
};

/* 角色配置 */
struct CharacterDef {
    int id;                         /* 角色编号（从 0 开始） */
    char name[MAX_NAME_LEN];        /* 角色名字 */
    int maxHp;                      /* 初始生命上限 */
    int moveSpeed;                  /* 初始移速（像素/秒） */
    int attackSpeedPercent;         /* 初始攻速加成（%） */
    int damage;                     /* 初始伤害 */
    int critRate;                   /* 初始暴击率（%） */
    int critDamage;                 /* 初始暴击伤害（%，比如 150） */
    int hpRegen;                    /* 初始每秒回血（点/秒） */
    int initWeaponId;               /* 初始武器编号（每个角色固定给 1 把初始武器，进入游戏自动装上） */
    char talentDesc[MAX_TEXT_LEN];  /* 天赋说明（界面显示） */
};

/* 武器配置（默认无限子弹：没有弹药数量、弹匣和换弹） */
struct WeaponDef {
    int id;                         /* 武器编号 */
    char name[MAX_NAME_LEN];        /* 武器名字 */
    int damage;                     /* 基础伤害 */
    int cooldownMs;                 /* 基础攻击间隔（毫秒） */
    float range;                    /* 攻击距离（像素） */
    int isRanged;                   /* 1 远程（发子弹）；0 近战（直接扣血） */
    float bulletSpeed;              /* 子弹速度（像素/秒，远程才用） */
    int maxLevel;                   /* 最高等级（WEAPON_MAX_LEVEL） */
    char desc[MAX_TEXT_LEN];        /* 武器说明 */
};

/* 敌人配置 */
struct EnemyDef {
    int id;                         /* 敌人编号 */
    char name[MAX_NAME_LEN];        /* 敌人名字 */
    int kind;                       /* 行为类型，取值见 enum EnemyKind */
    int maxHp;                      /* 基础血量 */
    int atk;                        /* 基础攻击 */
    float moveSpeed;                /* 移动速度（像素/秒） */
    float radius;                   /* 碰撞半径（像素） */
    int expReward;                  /* 打死直接给玩家多少经验 */
    int goldReward;                 /* 打死直接给玩家多少金币 */
    int isBoss;                     /* 1 是 Boss；0 是普通敌人 */
    char desc[MAX_TEXT_LEN];        /* 敌人说明 */
};
/*boss冲刺的行为状态记录*/
struct bossdash {
    float dashSpeed;                /*冲刺速度*/
    int dashDurationMs;             /*冲刺持续时间*/
    int cooldownMs;                 /*冷却时间*/
    int isDashing;                  /*是否在冲刺*/
    int exdamage;                   /*额外伤害*/
	float dashDirX;                   /*冲刺方向X*/
	float dashDirY;                   /*冲刺方向Y*/
};
/* 关卡配置 */
struct LevelDef {
    int id;                         /* 关卡编号：0 教程关，1~10 正式关 */
    int isBoss;                     /* 1 是 Boss 关；0 是普通关（教程关也填 0） */
    int durationMs;                 /* 普通关倒计时（毫秒），范围 30000~60000（30~60 秒）；教程关和 Boss 关都填 0，不限时 */
    int spawnIntervalMs;            /* 每隔多久刷一波怪（毫秒）；教程关填 0，表示不重复刷 */
    int spawnCount;                 /* 每波刷几只；教程关填 TUTORIAL_ENEMY_COUNT 只最简单的小怪 */
    int enemyTypeIds[8];            /* 这关能刷哪些敌人（只放近战/远程/Boss 三类敌人的编号） */
    int enemyTypeCount;             /* 实际填了几个敌人编号（0~8） */
    int totalWaves;                 /* 普通关一共刷多少波怪：刷完所有波次且场上敌人全清可提前过关；教程关和 Boss 关填 0 */
};

/* 强化卡配置 */
struct UpgradeCardDef {
    int id;                         /* 强化卡编号 */
    char name[MAX_NAME_LEN];        /* 卡片名字 */
    int weight;                     /* 抽卡权重：越大越容易抽到 */
    int effect;                     /* 效果类型，取值见 enum UpgradeEffect */
    int value;                      /* 效果数值（% 还是点数看 effect） */
    int rarity;                     /* 稀有度：0 普通，1 稀有，2 史诗 */
    char desc[MAX_TEXT_LEN];        /* 效果说明 */
};

/* 商店商品配置（买完直接生效，不放进背包；每件限购一次，买完由 ShopState.sold 标成「已售空」） */
struct ShopItemDef {
    int id;                         /* 商品编号 */
    char name[MAX_NAME_LEN];        /* 商品名字 */
    int category;                   /* 类别：0 武器，1 药品，2 强化剂；升级武器直接看装备栏，不填商品表 */
    int price;                      /* 卖多少金币 */
    int effect;                     /* 效果编号 */
    int value;                      /* 效果数值 */
    int weaponId;                   /* 武器类商品对应的武器编号；其他填 -1 */
    char desc[MAX_TEXT_LEN];        /* 商品说明 */
};

/* 教程步骤配置（每一步告诉玩家一个操作，提示文字按 TutorialStep 的顺序填） */
struct TutorialStepDef {
    int step;                       /* 步骤编号：0 移动，1 自动攻击，2 自动获得奖励，3 教程完成 */
    char hint[MAX_TEXT_LEN];        /* 这一步的提示文字，比如“用 WASD 或方向键移动” */
};

/* 剧情句子配置 */
struct StoryLineDef {
    int storyId;                    /* 剧情编号：0 开场，1 胜利，2 失败 */
    char speaker[MAX_NAME_LEN];     /* 说话人（可以留空） */
    char text[MAX_TEXT_LEN];        /* 台词内容 */
};

/* 团队成员配置 */
struct TeamMemberDef {
    char name[MAX_NAME_LEN];        /* 成员名字 */
    char duty[64];                  /* 负责什么 */
};

/*
    负责人：
    作用：初始化并检查所有配置表（编号连续、数量没超上限、权重填好）。
    怎么用：程序启动时调用一次；具体内容以后按最终设计表填。
    参数：无。
    返回：1 正常；0 数据有问题。
*/
int data_init(void);

/* 角色表：有几个角色 / 按编号取角色，找不到返回 NULL */
int data_character_count(void);
const struct CharacterDef* data_get_character(int id);

/* 武器表：有几把武器 / 按编号取武器 */
int data_weapon_count(void);
const struct WeaponDef* data_get_weapon(int id);

/* 敌人表：有几种敌人 / 按编号取敌人 */
int data_enemy_count(void);
const struct EnemyDef* data_get_enemy(int id);

/*boss冲刺状态表*/
struct bossdash* data_get_boss_dash_state(void);

/* 关卡表：按编号取关卡（0 教程关，1~10 正式关），越界返回 NULL */
const struct LevelDef* data_get_level(int level);

/* 强化卡表：有几张卡 / 按编号取卡 */
int data_upgrade_count(void);
const struct UpgradeCardDef* data_get_upgrade(int id);

/* 商品表：有几种商品 / 按编号取商品 */
int data_shop_count(void);
const struct ShopItemDef* data_get_shop_item(int id);

/* 教程表：有几步 / 按编号取步骤 */
int data_tutorial_count(void);
const struct TutorialStepDef* data_get_tutorial_step(int step);

/* 剧情表：某段剧情有几句话 / 取某段剧情的第几句（越界返回 NULL） */
int data_story_count(int storyId);
const struct StoryLineDef* data_get_story_line(int storyId, int lineIndex);

/* 团队表：有几个人 / 按顺序取第几个人 */
int data_team_count(void);
const struct TeamMemberDef* data_get_team_member(int index);
