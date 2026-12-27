/**
 * 文件作用：一整局游戏的所有数据都在这里：游戏阶段、玩家（含武器栏）、敌人、子弹、升级、商店、剧情、教程、结算，以及 GameState 总结构。
 */

#pragma once

#include "Const.h"
#ifdef __cplusplus
extern "C" {
#endif
/* 游戏现在进行到哪一步 */
enum GamePhase {
    PHASE_IDLE = 0,          /* 还没开局 */
    PHASE_STORY_OPENING,     /* 正在播开场剧情 */
    PHASE_TUTORIAL,          /* 正在打教程关 */
    PHASE_BATTLE,            /* 正在打正式关卡 */
    PHASE_UPGRADE,           /* 正在升级三选一 */
    PHASE_LEVEL_RESULT,      /* 正在看关卡结算 */
    PHASE_SHOP,              /* 正在逛商店 */
    PHASE_PAUSE,             /* 正在暂停 */
    PHASE_DEFEAT,            /* 正在看失败结算 */
    PHASE_VICTORY            /* 正在看胜利结算 */
};

/* 剧情编号 */
enum StoryId {
    STORY_ID_OPENING = 0,   /* 开场剧情 */
    STORY_ID_VICTORY = 1,   /* 胜利结局剧情 */
    STORY_ID_DEFEAT = 2     /* 失败后的鼓励剧情 */
};

/* 教程关的 4 个步骤（教程关不限时，打 TUTORIAL_ENEMY_COUNT 只最简单的小怪） */
enum TutorialStep {
    TUTORIAL_STEP_MOVE = 0,     /* 按 WASD 或方向键移动，告诉玩家怎么走 */
    TUTORIAL_STEP_ATTACK = 1,   /* 靠近小怪，武器会自动攻击最近的敌人 */
    TUTORIAL_STEP_REWARD = 2,   /* 打死小怪自动拿经验和金币，不用捡东西 */
    TUTORIAL_STEP_CLEAR = 3     /* 小怪全清，教程完成，准备进入第 1 关 */
};

/* 装备栏（武器栏）的一格：一把武器 */
struct WeaponSlot {
    int weaponId;       /* 武器编号；-1 表示空格 */
    int level;          /* 武器等级 1~WEAPON_MAX_LEVEL */
    int cooldownMs;     /* 还要等多久才能再次开火（毫秒） */
};

/* 玩家：位置、血量、属性、等级、经验、金币、装备栏（武器栏） */
struct Player {
    float x;                        /* 圆心横坐标（像素） */
    float y;                        /* 圆心纵坐标（像素） */
    float radius;                   /* 碰撞半径（像素） */
    float moveSpeed;                /* 移动速度（像素/秒） */
    int facing;                     /* 朝向：0 上 1 下 2 左 3 右（画图用） */
    int hp;                         /* 当前血量 */
    int maxHp;                      /* 血量上限 */
    int alive;                      /* 1 活着；0 死了 */
    int invincibleMs;               /* 还要无敌多久（毫秒） */
    int hitCount;                   /* 这一局挨了几次打 */
    int damage;                     /* 基础伤害 */
    int damagePercent;              /* 伤害加成（%） */
    int attackSpeedPercent;         /* 攻速加成（%） */
    int critRate;                   /* 暴击率（%） */
    int critDamage;                 /* 暴击伤害（%，比如 150） */
    int hpRegen;                    /* 每秒回血（点/秒） */
    int regenTimerMs;               /* 回血累计计时（毫秒） */
    int weaponRangeBonus;           /* 武器射程加成（像素，和武器表 range 相加） */
    int level;                      /* 当前等级（从 1 开始） */
    int exp;                        /* 当前经验 */
    int nextExp;                    /* 升到下一级还要多少经验 */
    int gold;                       /* 当前金币（商店货币） */
    struct WeaponSlot weapons[MAX_WEAPON_SLOTS];  /* 装备栏（武器栏）：最多 6 把 */
    int weaponCount;                /* 已经装了几把武器 */
};

/* 一个敌人：alive=0 表示这个位置空着 */
struct Enemy {
    int alive;              /* 1 活着；0 空格 */
    int typeId;             /* 敌人种类编号 */
    int kind;               /* 行为类型，取值见 enum EnemyKind */
    float x;                /* 圆心横坐标（像素） */
    float y;                /* 圆心纵坐标（像素） */
    float radius;           /* 碰撞半径（像素） */
    float moveSpeed;        /* 移动速度（像素/秒） */
    int hp;                 /* 当前血量 */
    int maxHp;              /* 血量上限 */
    int atk;                /* 攻击力 */
    int isBoss;             /* 1 是 Boss；0 是普通敌人 */
    int state;              /* 行为编号：近战 0 追击，远程 1 保持距离，Boss 2 冲撞 */
    int stateTimerMs;       /* 这个行为持续了多久（毫秒） */
    int attackCooldownMs;   /* 还要等多久才能再攻击（毫秒） */
    int hitFlashMs;         /* 受击闪白还剩多久（毫秒，画图用） */
    int expReward;          /* 打死直接给多少经验 */
    int goldReward;         /* 打死直接给多少金币 */
};

/* 一颗子弹：alive=0 表示这个位置空着 */
struct Bullet {
    int alive;          /* 1 正在飞；0 空格 */
    int owner;          /* 0 玩家武器发的；1 敌人发的 */
    float x;            /* 横坐标（像素） */
    float y;            /* 纵坐标（像素） */
    float dirX;         /* 单位方向 X */
    float dirY;         /* 单位方向 Y */
    float speed;        /* 速度（像素/秒） */
    int radius;         /* 碰撞半径（像素） */
    int damage;         /* 命中扣多少血 */
    int pierce;         /* 还能穿透几个敌人（0 表示打中一个就消失） */
    int lifeMs;         /* 还能飞多久（毫秒） */
};

/* 升级三选一的状态（没有刷新、没有跳过：卡抽好就是固定的 3 张，只能三选一） */
struct UpgradeState {
    int cardIds[UPGRADE_CARD_COUNT];    /* 面前的 3 张强化卡编号；-1 表示没卡 */
    int selectedIndex;                  /* 当前选中的下标 0~2 */
    int fromLevelEnd;                   /* 1 关卡结算后触发；0 战斗里经验满触发 */
};

/* 商店状态（商品从商品表读，每件限购一次，买完 sold 标记为 1、界面显示「已售空」） */
struct ShopState {
    int categoryTab;                /* 当前分类页签：0 武器 1 药品 2 强化剂 3 升级武器；前 3 个页签只显示 category 等于它的商品 */
    int returnPhase;                /* 打开商店时从暂停页来的，关店后回暂停阶段 */
    int fromLevelEnd;               /* 1 关卡结算后进的商店（显示下一关）；0 暂停里随时打开的商店（显示继续游戏） */
    int sold[SHOP_ITEM_COUNT];      /* 商品有没有买过：0 还能买，1 已买过（界面显示「已售空」，不能再买） */
};

/* 剧情播放状态 */
struct StoryState {
    int storyId;        /* 正在播哪段剧情 */
    int lineIndex;      /* 现在播到第几句（从 0 开始） */
    int charIndex;      /* 这一句显示了几个字（打字机效果） */
    int charTimerMs;    /* 打字机计时（毫秒） */
    int finished;       /* 1 表示播完了或跳过了 */
};

/* 教程关状态（小怪总数看 TUTORIAL_ENEMY_COUNT，已经杀了几只看 state.levelKillCount） */
struct TutorialState {
    int step;           /* 第几步，取值见 enum TutorialStep */
    int done;           /* 1 表示教程完成或跳过 */
    int stepTimerMs;    /* 这一步做了多久（毫秒） */
    int moveDone;       /* 1 表示玩家按 WASD 走过一次 */
};

/* 结算成绩（失败/胜利页只读） */
struct GameResult {
    int valid;              /* 1 已经存了结算数据；0 还没结算 */
    int victory;            /* 1 胜利；0 失败 */
    int levelReached;       /* 打到第几关 */
    int totalKills;         /* 一共杀多少敌人 */
    int goldGot;            /* 一共拿多少金币 */
    int elapsedMs;          /* 这一局用了多久（毫秒） */
    int damageDealt;        /* 一共打多少伤害 */
    int score;              /* 得分 */
    int rating;             /* 评级：0=S 1=A 2=B 3=C */
};

/* 本关开始时的存档：重开本关用（字段和 GameState 一一对应） */
struct LevelSnapshot {
    struct Player player;   /* 刚进本关时的玩家数据（存 player） */
    int level;              /* 刚进本关时的关卡编号（存 level） */
    int killCount;          /* 刚进本关时的总击杀（存 killCount） */
    int damageDealt;        /* 刚进本关时的总伤害（存 damageDealt） */
    int score;              /* 刚进本关时的得分（存 result.score） */
    int totalTimeMs;        /* 刚进本关时的这一局总用时（存 totalTimeMs，毫秒） */
    int totalGoldEarned;    /* 刚进本关时这一局累计赚到的金币（存 totalGoldEarned，重开回滚用） */
};

/* 一整局游戏的数据，全部放在这个结构里 */
struct GameState {
    int phase;                  /* 当前阶段，取值见 enum GamePhase */
    int characterId;            /* 选的角色编号 */
    int initWeaponId;           /* 选的初始武器编号 */
    int level;                  /* 当前关卡：0 教程关，1~10 正式关 */
    int isTutorial;             /* 1 现在在教程关；0 正式关 */
    int tutorialDone;           /* 1 教程过了或跳过了 */
    int wantTutorial;           /* 1 新手：开场剧情后进教程关；0 老玩家：直接进第 1 关 */
    int introDone;              /* 1 开场剧情播过或跳过了 */
    int isBossLevel;            /* 1 当前是 Boss 关 */
    int levelTimeMs;            /* 这一关打了多久（毫秒） */
    int totalTimeMs;            /* 这一局总共打了多久（毫秒，重开本关回滚用） */
    int levelRemainMs;          /* 普通关还剩多少时间（毫秒）；教程关和 Boss 关固定 0，不限时 */
    int spawnTimerMs;           /* 距离下次刷怪累计了多少毫秒 */
    int wavesSpawned;           /* 普通关已经刷了几波怪（开局第 1 波算 1）；刷到 totalWaves 就不再刷 */
    int levelKillCount;         /* 这一关杀了几只 */
    int levelExpGained;         /* 这一关拿了多少经验 */
    int levelGoldGained;        /* 这一关拿了多少金币 */
    int totalGoldEarned;        /* 这一局累计赚到的金币（击杀怪物获得的金币都累加到这里，重开本关回滚用） */
    int killCount;              /* 这一局总共杀了几只 */
    int damageDealt;            /* 这一局总共打了多少伤害 */
    int pendingUpgrades;        /* 还有几次升级机会没选 */
    int pausedFromPhase;        /* 暂停前在哪个阶段 */
    int finished;               /* 1 这一局结束了（赢或输） */
    unsigned int rngState;      /* 随机数当前状态 */
    struct Player player;               /* 玩家 */
    struct Enemy enemies[MAX_ENEMIES];  /* 敌人数组 */
    struct Bullet bullets[MAX_BULLETS]; /* 子弹数组 */
    struct UpgradeState upgrade;        /* 升级三选一 */
    struct ShopState shop;              /* 商店 */
    struct StoryState story;            /* 剧情 */
    struct TutorialState tutorial;      /* 教程 */
    struct LevelSnapshot levelStart;    /* 本关开始存档 */
    struct GameResult result;           /* 结算成绩 */
};

/*
    负责人：
    作用：开新一局前把整份状态清零，并把阶段设成“未开局”、关卡设成 1、wantTutorial 设成 1（默认新手，开始新局时按玩家选择改写）。
    怎么用：开始新一局时由 flow_start_new_game 调用。
    参数：state - 这一局的状态。
    返回：无。
*/
void game_state_init(struct GameState* state);

/*
    负责人：
    作用：把当前玩家和统计复制一份存进 levelStart，当作“本关开始时的存档”。
    怎么用：刚进一关时调用；重开本关时读出来恢复。
    参数：state - 这一局的状态。
    返回：无。
*/
void game_state_save_level_start(struct GameState* state);

/*
    负责人：
    作用：把玩家和统计恢复成“本关开始时”的样子，关卡编号不变。
    怎么用：重开本关时调用；敌人和子弹清空由流程另外做。
    参数：state - 这一局的状态。
    返回：无。
*/
void game_state_restore_level_start(struct GameState* state);

/*
    负责人：
    作用：判断现在是不是正在战斗中。
    参数：state - 这一局的状态。
    返回：阶段是 PHASE_BATTLE 返回 1；否则返回 0。
*/
int game_state_is_battle(const struct GameState* state);

/*
    负责人：
    作用：判断当前关卡后面还有没有下一关。
    参数：state - 这一局的状态。
    返回：还没到第 10 关返回 1；否则返回 0。
*/
int game_state_has_next_level(const struct GameState* state);
#ifdef __cplusplus
}
#endif