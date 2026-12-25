/**
 * 文件作用：配置数据表的实现：先用空数组占位，提供查表函数；具体数值以后按设计表填进来。
 */

#include <string.h>
#include "GameData.h"
#include "GameState.h"

/* 下面都是占位的空表，以后按《角色/武器/敌人/关卡设计表》逐项填 */
static struct CharacterDef g_characters[MAX_CHARACTERS];
static int g_characterCount = 0;

static struct WeaponDef g_weapons[MAX_WEAPONS];
static int g_weaponCount = 0;

static struct EnemyDef g_enemies[MAX_ENEMIES_DEF];
static int g_enemyCount = 0;

static struct LevelDef g_levels[MAX_LEVELS];

static struct UpgradeCardDef g_upgrades[MAX_UPGRADES];
static int g_upgradeCount = 0;

static struct ShopItemDef g_shopItems[MAX_SHOP_ITEMS];
static int g_shopCount = 0;

static struct TutorialStepDef g_tutorialSteps[MAX_TUTORIAL_STEPS];
static int g_tutorialCount = 0;

static struct StoryLineDef g_storyLines[3][MAX_STORY_LINES];
static int g_storyCount[3] = { 0, 0, 0 };

static struct TeamMemberDef g_teamMembers[MAX_TEAM_MEMBERS];
static int g_teamCount = 0;

/* 作用：初始化并检查所有数据表（现在还是空壳） */
/* 用到的参数/数据：各配置表数组 g_characters / g_weapons / g_enemies / g_levels / g_upgrades / g_shopItems / g_tutorialSteps / g_storyLines / g_teamMembers 及对应计数
   要用的函数/取数接口：strcpy / strncpy（用于填名字和说明，string.h）
   用到的宏/枚举：MAX_CHARACTERS、MAX_WEAPONS、MAX_ENEMIES_DEF、MAX_LEVELS、MAX_UPGRADES、MAX_SHOP_ITEMS、MAX_TUTORIAL_STEPS、MAX_STORY_LINES、MAX_TEAM_MEMBERS、SHOP_ITEM_COUNT、TUTORIAL_ENEMY_COUNT、LEVEL_TIME_MIN_MS、LEVEL_TIME_MAX_MS、UPGRADE_*、SHOP_CAT_*、ENEMY_KIND_*、STORY_ID_*
*/
int data_init(void) {
    /* TODO: 按最终设计表填上面这些数组和计数，并检查编号连续、数量没超上限：
       - 角色表：填 3 个角色（编号 0~2，g_characterCount = 3，不超过 MAX_CHARACTERS），每个角色固定 1 把初始武器 initWeaponId；
       - 敌人表：只规划 3 种：近战（ENEMY_KIND_MELEE）、远程（ENEMY_KIND_RANGED）、Boss（ENEMY_KIND_BOSS，就是普通怪放大：血量/攻击/体形填大一些，isBoss=1）；
       - 关卡表：level 0 教程关 durationMs=0、spawnIntervalMs=0、spawnCount=TUTORIAL_ENEMY_COUNT、totalWaves=0，敌人只放最简单近战小怪；
         level 1~9 普通关 durationMs 在 LEVEL_TIME_MIN_MS~LEVEL_TIME_MAX_MS（30~60 秒）之间，totalWaves 大于 0（例如第 1 关 5 波递增到第 9 关 10 波），enemyTypeIds 只放近战和远程（enemyTypeCount 不超过 8）；level 10 Boss 关 isBoss=1、durationMs=0、totalWaves=0，只放 Boss；
         关卡表不再填“过关奖励金币”（过关不发额外金币，金币只来自击杀）；
       - 商品表：只放武器、药品、强化剂三类商品共 SHOP_ITEM_COUNT（4）件（category 0/1/2，按 categoryTab 过滤显示；每件限购一次，买完标「已售空」）；第 4 类“升级武器”不进商品表；
       - 剧情表：g_storyLines[0] 开场前情、g_storyLines[1] 胜利结局、g_storyLines[2] 失败鼓励剧情（玩家死亡时自动播放，播完回失败页）；
       - 强化卡表：effect 只填 7 种（UPGRADE_ATTACK 攻击力 / UPGRADE_ATTACK_SPEED 攻速 / UPGRADE_MAX_HP 生命上限 / UPGRADE_MOVE_SPEED 移速 / UPGRADE_CRIT_RATE 暴击率 / UPGRADE_CRIT_DAMAGE 暴击伤害 / UPGRADE_HP_REGEN 每秒回复），权重和数值按设计表填；
       - g_tutorialSteps 按 0 移动、1 自动攻击、2 自动获得奖励、3 教程完成填写提示文字 */
    return 1;
}

/* 作用：返回现在有几个角色 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_characterCount
*/
int data_character_count(void) {
    return g_characterCount;
}

/* 作用：按编号找角色配置（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 id
   要用的函数/取数接口：查 g_characters[]、g_characterCount
   用到的宏/枚举：MAX_CHARACTERS（越界返回 NULL）
*/
const struct CharacterDef* data_get_character(int id) {
    /* TODO: 按 id 在 g_characters 里找；找不到返回 NULL */
    (void)id;
    return 0;
}

/* 作用：返回现在有几把武器 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_weaponCount
*/
int data_weapon_count(void) {
    return g_weaponCount;
}

/* 作用：按编号找武器配置（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 id
   要用的函数/取数接口：查 g_weapons[]、g_weaponCount
   用到的宏/枚举：MAX_WEAPONS（越界返回 NULL）
*/
const struct WeaponDef* data_get_weapon(int id) {
    /* TODO: 按 id 在 g_weapons 里找 */
    (void)id;
    return 0;
}

/* 作用：返回现在有几种敌人 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_enemyCount
*/
int data_enemy_count(void) {
    return g_enemyCount;
}

/* 作用：按编号找敌人配置（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 id
   要用的函数/取数接口：查 g_enemies[]、g_enemyCount
   用到的宏/枚举：MAX_ENEMIES_DEF（越界返回 NULL）
*/
const struct EnemyDef* data_get_enemy(int id) {
    /* TODO: 按 id 在 g_enemies 里找 */
    (void)id;
    return 0;
}

/* 作用：按关卡编号找关卡配置（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 level（0 教程关，1~10 正式关）
   要用的函数/取数接口：查 g_levels[level]
   用到的宏/枚举：MAX_LEVELS、TOTAL_LEVELS（越界返回 NULL）
*/
const struct LevelDef* data_get_level(int level) {
    /* TODO: 返回 g_levels[level]；越界返回 NULL */
    (void)level;
    return 0;
}

/* 作用：返回现在有几张强化卡 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_upgradeCount
*/
int data_upgrade_count(void) {
    return g_upgradeCount;
}

/* 作用：按编号找强化卡（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 id
   要用的函数/取数接口：查 g_upgrades[]、g_upgradeCount
   用到的宏/枚举：MAX_UPGRADES（越界返回 NULL）
*/
const struct UpgradeCardDef* data_get_upgrade(int id) {
    /* TODO: 按 id 在 g_upgrades 里找 */
    (void)id;
    return 0;
}

/* 作用：返回现在有几种商品 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_shopCount
*/
int data_shop_count(void) {
    return g_shopCount;
}

/* 作用：按编号找商品（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 id
   要用的函数/取数接口：查 g_shopItems[]、g_shopCount
   用到的宏/枚举：MAX_SHOP_ITEMS（越界返回 NULL）
*/
const struct ShopItemDef* data_get_shop_item(int id) {
    /* TODO: 按 id 在 g_shopItems 里找 */
    (void)id;
    return 0;
}

/* 作用：返回教程现在有几步 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_tutorialCount
*/
int data_tutorial_count(void) {
    return g_tutorialCount;
}

/* 作用：按步骤编号找教程步骤（现在还是空壳，先返回 NULL） */
/* 用到的参数/数据：参数 step
   要用的函数/取数接口：查 g_tutorialSteps[]、g_tutorialCount
   用到的宏/枚举：MAX_TUTORIAL_STEPS（越界返回 NULL）
*/
const struct TutorialStepDef* data_get_tutorial_step(int step) {
    /* TODO: 返回 g_tutorialSteps[step]；越界返回 NULL */
    (void)step;
    return 0;
}

/* 作用：返回某段剧情现在有几句话（storyId 不对返回 0） */
/* 用到的参数/数据：参数 storyId
   要用的函数/取数接口：读 g_storyCount[storyId]
   用到的宏/枚举：STORY_ID_OPENING / STORY_ID_VICTORY / STORY_ID_DEFEAT（0~2）
*/
int data_story_count(int storyId) {
    if (storyId < 0 || storyId >= 3) {
        return 0;
    }
    return g_storyCount[storyId];
}

/* 作用：取某段剧情的第 lineIndex 句话（越界返回 NULL） */
/* 用到的参数/数据：参数 storyId、lineIndex
   要用的函数/取数接口：读 g_storyLines[storyId][lineIndex]
   用到的宏/枚举：MAX_STORY_LINES（越界返回 NULL）
*/
const struct StoryLineDef* data_get_story_line(int storyId, int lineIndex) {
    if (storyId < 0 || storyId >= 3 || lineIndex < 0 || lineIndex >= MAX_STORY_LINES) {
        return 0;
    }
    return &g_storyLines[storyId][lineIndex];
}

/* 作用：返回团队现在有几个人 */
/* 用到的参数/数据：无
   要用的函数/取数接口：读取全局计数 g_teamCount
*/
int data_team_count(void) {
    return g_teamCount;
}

/* 作用：按顺序取第 index 个团队成员（越界返回 NULL） */
/* 用到的参数/数据：参数 index
   要用的函数/取数接口：读 g_teamMembers[index]、g_teamCount
   用到的宏/枚举：MAX_TEAM_MEMBERS（越界返回 NULL）
*/
const struct TeamMemberDef* data_get_team_member(int index) {
    if (index < 0 || index >= g_teamCount) {
        return 0;
    }
    return &g_teamMembers[index];
}
