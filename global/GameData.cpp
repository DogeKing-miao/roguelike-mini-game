/**
 * 文件作用：配置数据表的实现：先用空数组占位，提供查表函数；具体数值以后按设计表填进来。
 */

#include "GameData.h"

static struct CharacterDef g_characters[MAX_CHARACTERS];
static int g_characterCount = 0;

static void initCharacters(void) {
	g_characters[0] = { 0, "探险者", 100, 200, 100, 10, 10, 150, 1, 0, "均衡，易上手" };
	g_characters[1] = { 1, "重甲骑士", 160, 120, 90, 14, 5, 130, 2, 1, "生命高，回血快" };
	g_characters[2] = { 2, "吟游诗人", 70, 280, 130, 7, 25, 200, 0, 2, "高爆高速，容错低" };
	g_characterCount = 3;
}

static struct WeaponDef g_weapons[MAX_WEAPONS];
static int g_weaponCount = 0;

static void initWeapons(void) {
	g_weapons[0] = { 0, "短剑", 10, 500, 50.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "近战武器，均衡" };
	g_weapons[1] = { 1, "战锤", 14, 600, 60.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "近战武器，伤害高" };
	g_weapons[2] = { 2, "长弓", 7, 400, 200.0f, 1, 300.0f, WEAPON_MAX_LEVEL, "远程武器，攻速快" };
<<<<<<< Updated upstream
	g_weapons[3] = { 3, "幽牙短刃", 8, 500, 50.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "幽光短刃，攻速快" };
	g_weapons[4] = { 4, "赤骨长矛", 14, 600, 70.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "长柄骨矛，攻击距离更远" };
	g_weapons[5] = { 5, "暗影斩刀", 22, 650, 55.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "暗影之力，伤害凌厉" };
	g_weapons[6] = { 6, "荒古妖斧", 35, 700, 60.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "妖斧，重击造成高额伤害" };
	g_weapons[7] = { 7, "影幽矢", 16, 400, 200.0f, 1, 300.0f, WEAPON_MAX_LEVEL, "远程暗影箭矢，适合高速高暴击" };
=======
	g_weapons[3] = { 3, "幽牙短刃", 8, 350, 45.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "幽光短刃，攻速快" };
	g_weapons[4] = { 4, "赤骨长矛", 14, 600, 100.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "长柄骨矛，攻击距离更远" };
	g_weapons[5] = { 5, "暗影斩刀", 22, 650, 55.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "暗影之力，伤害凌厉" };
	g_weapons[6] = { 6, "荒古妖斧", 35, 900, 70.0f, 0, 0.0f, WEAPON_MAX_LEVEL, "妖斧，重击造成高额伤害" };
	g_weapons[7] = { 7, "影幽矢", 16, 350, 220.0f, 1, 350.0f, WEAPON_MAX_LEVEL, "远程暗影箭矢，适合高速高暴击" };
>>>>>>> Stashed changes
	g_weaponCount = 8;
}

static struct EnemyDef g_enemies[MAX_ENEMIES_DEF];
static int g_enemyCount = 0;

static void initEnemies(void) {
	g_enemies[0] = { 0, "小怪", ENEMY_KIND_MELEE, 30, 5, 80.0f, 15.0f, 10, 5, 0, "最简单的小怪" };
	g_enemies[1] = { 1, "弓箭手", ENEMY_KIND_RANGED, 20, 4, 60.0f, 15.0f, 12, 6, 0, "远程攻击的小怪" };
	g_enemies[2] = { 2, "Boss", ENEMY_KIND_BOSS, 200, 20, 40.0f, 30.0f, 100, 50, 1, "最终 Boss，血厚攻高" };
	g_enemyCount = 3;
}

struct bossdash dashState;//该结构公开给Battle.cpp使用，记录Boss冲撞的状态
static void initbossdash(void) {
	dashState.dashSpeed = BOSS_DASH_SPEED;
	dashState.dashDurationMs = 0;
	dashState.cooldownMs = BOSS_DASH_COOLDOWN_MS;
	dashState.isDashing = 0;
	dashState.exdamage = BOSS_DASH_DAMAGE;
}

static struct LevelDef g_levels[MAX_LEVELS] = {
	{ 0, 0, 0, 0, TUTORIAL_ENEMY_COUNT, { 0 }, 1, 0 },
	{ 1, 0, 25000, 3500, 2, { 0, 1 }, 2, 5 },
	{ 2, 0, 30000, 3000, 3, { 0, 1 }, 2, 5 },
	{ 3, 0, 35000, 2500, 4, { 0, 1 }, 2, 7 },
	{ 4, 1, 25000, 2500, 1, { 2 }, 1, 1 },
	{ 5, 0, 40000, 2200, 3, { 0, 1 }, 2, 7 },
	{ 6, 0, 45000, 2200, 3, { 0, 1 }, 2, 8 },
	{ 7, 0, 50000, 2000, 4, { 0, 1 }, 2, 8 },
	{ 8, 0, 55000, 1800, 4, { 0, 1 }, 2, 9 },
	{ 9, 1, 60000, 1800, 1, { 0, 1, 2 }, 3, 7 },
	{ 10, 1, 6000, 1800, 2, { 2 }, 1, 5 }
};
static int g_levelCount = 0;

static void initLevels(void) {
	g_levelCount = 11;
}

static struct UpgradeCardDef g_upgrades[MAX_UPGRADES];
static int g_upgradeCount = 0;

static void initUpgrades(void) {
	g_upgrades[0] = { 0, "锋利打磨", 10, UPGRADE_ATTACK, 15, 0, "攻击力 +15%" };
	g_upgrades[1] = { 1, "狂暴战意", 5, UPGRADE_ATTACK, 30, 2, "攻击力 +30%" };
	g_upgrades[2] = { 2, "疾风连击", 10, UPGRADE_ATTACK_SPEED, 15, 0, "攻击速度 +15%" };
	g_upgrades[3] = { 3, "迅捷如风", 6, UPGRADE_ATTACK_SPEED, 30, 1, "攻击速度 +30%" };
	g_upgrades[4] = { 4, "强壮体魄", 10, UPGRADE_MAX_HP, 25, 0, "生命上限 +25，并回复 25 点生命" };
	g_upgrades[5] = { 5, "巨人之心", 4, UPGRADE_MAX_HP, 60, 2, "生命上限 +60，并回复 60 点生命" };
	g_upgrades[6] = { 6, "轻盈步伐", 8, UPGRADE_MOVE_SPEED, 10, 0, "移动速度 +10%" };
	g_upgrades[7] = { 7, "致命直觉", 8, UPGRADE_CRIT_RATE, 8, 0, "暴击率 +8%（最高 100%）" };
	g_upgrades[8] = { 8, "鹰眼", 4, UPGRADE_CRIT_RATE, 15, 1, "暴击率 +15%（最高 100%）" };
	g_upgrades[9] = { 9, "残暴打击", 8, UPGRADE_CRIT_DAMAGE, 25, 0, "暴击伤害 +25%" };
	g_upgrades[10] = { 10, "处决者", 4, UPGRADE_CRIT_DAMAGE, 60, 2, "暴击伤害 +60%" };
	g_upgrades[11] = { 11, "生命汲取", 7, UPGRADE_HP_REGEN, 1, 1, "每秒回复 +1 点生命" };
	g_upgrades[12] = { 12, "不息生机", 4, UPGRADE_HP_REGEN, 2, 2, "每秒回复 +2 点生命" };
	g_upgradeCount = 13;
}

static struct ShopItemDef g_shopItems[MAX_SHOP_ITEMS];
static int g_shopCount = 0;

static void initShopItems(void) {
	g_shopItems[0] = { 0, "生命药水", 1, 15, UPGRADE_MAX_HP, 20, -1, "恢复生命上限" };
	g_shopItems[1] = { 1, "强化剂", 2, 25, UPGRADE_ATTACK, 5, -1, "提升攻击力" };
	g_shopItems[2] = { 2, "臻品强化剂", 2, 60, UPGRADE_ATTACK, 15, -1, "大幅提升攻击力" };
	g_shopItems[3] = { 3, "幽牙短刃", 0, 80, UPGRADE_ATTACK, 8, 3, "幽光短刃，攻速快" };
	g_shopItems[4] = { 4, "赤骨长矛", 0, 120, UPGRADE_ATTACK, 14, 4, "长柄骨矛，攻击距离更远" };
	g_shopItems[5] = { 5, "暗影斩刀", 0, 180, UPGRADE_ATTACK, 22, 5, "暗影之力，伤害凌厉" };
	g_shopItems[6] = { 6, "荒古妖斧", 0, 280, UPGRADE_ATTACK, 35, 6, "妖斧，重击造成高额伤害" };
	g_shopItems[7] = { 7, "影幽矢", 0, 220, UPGRADE_ATTACK, 16, 7, "远程暗影箭矢，适合高速高暴击" };
	g_shopCount = 8;

}

static struct TutorialStepDef g_tutorialSteps[MAX_TUTORIAL_STEPS];
static int g_tutorialCount = 0;

static void initTutorialSteps(void) {
	g_tutorialSteps[0] = { 0, "用 WASD移动" };
	g_tutorialSteps[1] = { 1, "自动攻击最近的敌人" };
	g_tutorialSteps[2] = { 2, "自动获得经验和金币" };
	g_tutorialSteps[3] = { 3, "通关后可在商城购买商品" };
	g_tutorialCount = 4;
}

static struct StoryLineDef g_storyLines[3][MAX_STORY_LINES];
static int g_storyCount[3] = { 0, 0, 0 };

static void initStoryLines(void) {
	g_storyLines[0][0] = { 0, "旁白", "欢迎来到肉鸽小游戏！" };
	g_storyLines[1][0] = { 1, "姗", "烤鱼，有件事我瞒了你很久。你一直知道我是云海的闺蜜，也清楚很多见面的机会都是我帮你牵的线。我看着你朝着喜欢的人努力，一直真心盼着你能如愿。" };
	g_storyLines[1][1] = { 1,"姗", "可是我喜欢你很久了。看着你奔赴云海的时候，我只能把这份心意收好，只以朋友的身份陪着你。我来这里，一开始仅仅是想把你救出去。但走到这里我才明白——我不想再只做那个成全你的人了。" };
	g_storyLines[2][0] = { 2, "教官", "明明胜算渺茫，为什么还要一路打过来？" };
	g_storyLines[2][1] = { 2, "姗", "我……只想让他平安。" };
	g_storyCount[0] = 1;
	g_storyCount[1] = 2;
	g_storyCount[2] = 2;
}

static struct TeamMemberDef g_teamMembers[MAX_TEAM_MEMBERS];
static int g_teamCount = 0;

static void initTeamMembers(void) {
	g_teamMembers[0] = { "doge", "核心循环与结算UI" };
	g_teamMembers[1] = { "tutu", "全局数据与存档" };
	g_teamMembers[2] = { "eric", "战斗规则与数值" };
	g_teamMembers[3] = { "远", "玩家角色控制" };
	g_teamMembers[4] = { "一介愚者", "敌人与子弹逻辑" };
	g_teamMembers[5] = { "山海", "主流程控制" };
	g_teamMembers[6] = { "ye", "升级与暂停UI" };
	g_teamMembers[7] = { ".", "商店与主菜单" };
	g_teamMembers[8] = { "小铭", "战斗HUD与选角" };
	g_teamCount = 9;
}

/* 作用：初始化并检查所有数据表 */
int data_init(void) {
	initCharacters();
	initEnemies();
	initWeapons();
	initLevels();
	initUpgrades();
	initTutorialSteps();
	initStoryLines();
	initShopItems();
	initTeamMembers();
	initbossdash();
	return 1;
}

/* 作用：返回现在有几个角色 */
int data_character_count(void) {
	return g_characterCount;
}

/* 作用：按编号找角色配置 */
const struct CharacterDef* data_get_character(int id) {
	for (int i = 0; i < g_characterCount; i++) {
		if (g_characters[i].id == id) {
			return &g_characters[i];
		}
	}
	return 0;
}

/* 作用：返回现在有几把武器 */
int data_weapon_count(void) {
	return g_weaponCount;
}

/* 作用：按编号找武器配置 */
const struct WeaponDef* data_get_weapon(int id) {
	for (int i = 0; i < g_weaponCount; i++) {
		if (g_weapons[i].id == id) {
			return &g_weapons[i];
		}
	}
	return 0;
}

/* 作用：返回现在有几种敌人 */
int data_enemy_count(void) {
	return g_enemyCount;
}

/* 作用：按编号找敌人配置 */
const struct EnemyDef* data_get_enemy(int id) {
	for (int i = 0; i < g_enemyCount; i++) {
		if (g_enemies[i].id == id) {
			return &g_enemies[i];
		}
	}
	return 0;
}
/*zuo用：查找boss冲刺的状态*/
struct bossdash* data_get_boss_dash_state(void) {
	return &dashState;
}

/* 作用：按关卡编号找关卡配置 */
const struct LevelDef* data_get_level(int level) {
	for (int i = 0; i < g_levelCount; i++) {
		if (g_levels[i].id == level) {
			return &g_levels[i];
		}
	}
	return 0;
}

/* 作用：返回现在有几张强化卡 */
int data_upgrade_count(void) {
	return g_upgradeCount;
}

/* 作用：按编号找强化卡配置 */
const struct UpgradeCardDef* data_get_upgrade(int id) {
	for (int i = 0; i < g_upgradeCount; i++) {
		if (g_upgrades[i].id == id) {
			return &g_upgrades[i];
		}
	}
	return 0;
}

/* 作用：返回现在有几种商品 */
int data_shop_count(void) {
	return g_shopCount;
}

/* 作用：按编号找商品 */
const struct ShopItemDef* data_get_shop_item(int id) {
	for (int i = 0; i < g_shopCount; i++) {
		if (g_shopItems[i].id == id) {
			return &g_shopItems[i];
		}
	}
	return 0;
}

/* 作用：返回教程现在有几步 */
int data_tutorial_count(void) {
	return g_tutorialCount;
}

/* 作用：按步骤编号找教程步骤 */
const struct TutorialStepDef* data_get_tutorial_step(int step) {
	for (int i = 0; i < g_tutorialCount; i++) {
		if (g_tutorialSteps[i].step == step) {
			return &g_tutorialSteps[i];
		}
	}
	return 0;
}

/* 作用：返回某段剧情现在有几句话（storyId 不对返回 0）,剧情待定 */
int data_story_count(int storyId) {
	if (storyId < 0 || storyId >= 3) {
		return 0;
	}
	return g_storyCount[storyId];
}

/* 作用：取某段剧情的第 lineIndex 句话（越界返回 NULL） */
const struct StoryLineDef* data_get_story_line(int storyId, int lineIndex) {
	if (storyId < 0 || storyId >= 3 || lineIndex < 0 || lineIndex >= MAX_STORY_LINES) {
		return 0;
	}
	return &g_storyLines[storyId][lineIndex];
}

/* 作用：返回团队现在有几个人 */
int data_team_count(void) {
	return g_teamCount;
}

/* 作用：按顺序取第 index 个团队成员（越界返回 NULL） */
const struct TeamMemberDef* data_get_team_member(int index) {
	if (index < 0 || index >= g_teamCount) {
		return 0;
	}
	return &g_teamMembers[index];
}
