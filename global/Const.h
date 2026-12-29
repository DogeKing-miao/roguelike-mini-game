/**
 * 文件作用：全局常量表：窗口大小、帧间隔、各种数量上限都集中放这里，改数值只改这个文件。
 */

#pragma once

/* ---------- 窗口和主循环 ---------- */
#define WINDOW_WIDTH 1280       /* 窗口宽度（像素） */
#define WINDOW_HEIGHT 720       /* 窗口高度（像素） */
#define HEARTBEAT_MS 16         /* 每帧目标时间 16 毫秒，约每秒 60 帧 */
#define GAME_WINDOW_TITLE L"肉鸽小游戏"  /* 窗口标题 */
#define GAME_VERSION L"v2.0"    /* 游戏版本号 */

/* ---------- 战斗场地边界（像素） ---------- */
#define FIELD_LEFT 20                           /* 场地左边界 */
#define FIELD_RIGHT (WINDOW_WIDTH - 20)         /* 场地右边界 */
#define FIELD_TOP 88                            /* 场地上边界（顶部状态栏下面） */
#define FIELD_BOTTOM (WINDOW_HEIGHT - 20)       /* 场地下边界 */

/* ---------- 敌人 / 子弹最多有几个 ---------- */
/* 都是提前开好的固定数组，alive=0 表示这个位置空着 */
#define MAX_ENEMIES 256         /* 最多同时有 256 个敌人 */
#define MAX_BULLETS 512         /* 最多同时有 512 颗子弹 */

/* ---------- 栏位和关卡 ---------- */
#define MAX_WEAPON_SLOTS 6      /* 最多同时带 6 把武器（装备栏） */
#define TOTAL_LEVELS 10         /* 一共 10 个正式关卡，第 10 关是 Boss */
#define LEVEL_TIME_MIN_MS 30000 /* 普通关倒计时最短 30 秒 */
#define LEVEL_TIME_MAX_MS 60000 /* 普通关倒计时最长 60 秒 */
#define UPGRADE_CARD_COUNT 3    /* 每次升级给 3 张卡 */
#define SHOP_ITEM_COUNT 8       /* 商店商品表当前规划 8 件商品；按分类页签过滤显示，每件限购一次，买完标「已售空」；「升级武器」直接列装备栏 */
#define TUTORIAL_ENEMY_COUNT 3  /* 教程关一共只刷 3 只最简单的小怪，打完就结束；教程关不限时 */
#define WEAPON_MAX_LEVEL 4      /* 武器最高升到 4 级 */

/* ---------- 时间和数值规则 ---------- */
#define INVINCIBLE_MS 550              /* 受伤后约 0.55 秒内不会再次受伤 */
#define START_GOLD 50                  /* 新开一局初始送 50 金币 */
#define MAX_CRIT_RATE 100              /* 暴击率上限 100%，抽卡和算伤害时都按它封顶 */
#define LEVEL_START_HEAL_PERCENT 30    /* 进入第 2 关及以后的正式关时，开局回复最大生命的 30%（过关本身不发金币奖励） */
#define MAX_NAME_LEN 32                /* 名字最长 32 字节 */
#define MAX_TEXT_LEN 160               /* 说明文字最长 160 字节 */
