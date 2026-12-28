/**
 * 文件作用：配置数据表的实现：先用空数组占位，提供查表函数；具体数值以后按设计表填进来。
 */
# include<string.h>
#include "GameData.h"
# include"GameState.h"
 /* 下面都是占位的空表，以后按《角色/武器/敌人/关卡设计表》逐项填 */
static struct CharacterDef g_characters[MAX_CHARACTERS];
static int g_characterCount = 0;
static void initCharacters(void) {
	g_characters[0] = (struct CharacterDef){
		.id = 0,
		.name = "探险者",
		.maxHp = 100,
		.moveSpeed = 150,
		.attackSpeedPercent = 100,
		.damage = 10,
		.critRate = 10,
		.critDamage = 150,
		.hpRegen = 1,
		.initWeaponId = 0,
		.talentDesc = "均衡，易上手"
	};
	g_characters[1] = (struct CharacterDef){
	   .id = 1,
	   .name = "重甲骑士",
	   .maxHp = 160,
	   .moveSpeed = 110,
	   .attackSpeedPercent = 90,
	   .damage = 14,
	   .critRate = 5,
	   .critDamage = 130,
	   .hpRegen = 2,
	   .initWeaponId = 1,
	   .talentDesc = "生命高，回血快"
	};
	g_characters[2] = (struct CharacterDef){
	   .id = 2,
	   .name = "吟游诗人",
	   .maxHp = 70,
	   .moveSpeed = 180,
	   .attackSpeedPercent = 130,
	   .damage = 7,
	   .critRate = 25,
	   .critDamage = 200,
	   .hpRegen = 0,
   .initWeaponId = 2,
   .talentDesc = "高爆高速，容错低"
	};
	g_characterCount = 3;
}

static struct WeaponDef g_weapons[MAX_WEAPONS];
static int g_weaponCount = 0;
static void initWeapons(void) {
	g_weapons[0] = (struct WeaponDef){
		.id = 0,
		.name = "短剑",
		.damage = 10,
		.cooldownMs = 500,
		.range = 50.0f,
		.isRanged = 0,
		.bulletSpeed = 0.0f,
		.maxLevel = WEAPON_MAX_LEVEL,
		.desc = "近战武器，均衡"
	};
	g_weapons[1] = (struct WeaponDef){
	   .id = 1,
	   .name = "战锤",
	   .damage = 14,
	   .cooldownMs = 600,
	   .range = 60.0f,
	   .isRanged = 0,
	   .bulletSpeed = 0.0f,
	   .maxLevel = WEAPON_MAX_LEVEL,
	   .desc = "近战武器，伤害高"
	};
	g_weapons[2] = (struct WeaponDef){
	   .id = 2,
	   .name = "长弓",
	   .damage = 7,
	   .cooldownMs = 400,
	   .range = 200.0f,
	   .isRanged = 1,
	   .bulletSpeed = 300.0f,
	   .maxLevel = WEAPON_MAX_LEVEL,
	   .desc = "远程武器，攻速快"
	};
	g_weaponCount = 3;
}

static struct EnemyDef g_enemies[MAX_ENEMIES_DEF];
static int g_enemyCount = 0;
static void initEnemies(void) {
	g_enemies[0] = (struct EnemyDef){
		.id = 0,
		.name = "小怪",
		.kind = ENEMY_KIND_MELEE,
		.maxHp = 30,
		.atk = 5,
		.moveSpeed = 2.0f,
		.radius = 15.0f,
		.expReward = 10,
		.goldReward = 5,
		.isBoss = 0,
		.desc = "最简单的小怪"
	};
	g_enemies[1] = (struct EnemyDef){
	   .id = 1,
	   .name = "弓箭手",
	   .kind = ENEMY_KIND_RANGED,
	   .maxHp = 20,
	   .atk = 4,
	   .moveSpeed = 1.5f,
	   .radius = 15.0f,
	   .expReward = 12,
	   .goldReward = 6,
	   .isBoss = 0,
	   .desc = "远程攻击的小怪"
	};
	g_enemies[2] = (struct EnemyDef){
	   .id = 2,
	   .name = "Boss",
	   .kind = ENEMY_KIND_BOSS,
	   .maxHp = 200,
	   .atk = 20,
	   .moveSpeed = 1.0f,
	   .radius = 30.0f,
	   .expReward = 100,
	   .goldReward = 50,
	   .isBoss = 1,
	   .desc = "最终 Boss，血厚攻高"
	};
	g_enemyCount = 3;
}

static struct LevelDef g_levels[MAX_LEVELS];
static int g_levelCount = 0;
static void initLevels(void) {
	g_levels[0] = (struct LevelDef){
		.id = 0,
		.isBoss = 0,
		.durationMs = 0,
		.spawnIntervalMs = 0,
		.spawnCount = TUTORIAL_ENEMY_COUNT,
		.totalWaves = 0,
		.enemyTypeCount = 1,
		.enemyTypeIds = { 0 }
	};
	g_levels[1] = (struct LevelDef){
		.id = 1,
		.isBoss = 0,
		.durationMs =25000,
		.spawnIntervalMs = 3500,
		.spawnCount = 2,
		.totalWaves = 5,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[2] = (struct LevelDef){
		.id = 2,
		.isBoss = 0,
		.durationMs = 30000,
		.spawnIntervalMs = 3000,
		.spawnCount = 3,
		.totalWaves = 5,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[3] = (struct LevelDef){
		.id = 3,
		.isBoss = 0,
		.durationMs = 35000,
		.spawnIntervalMs = 2800,
		.spawnCount = 2,
		.totalWaves = 6,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[4] = (struct LevelDef){
		.id = 4,
		.isBoss = 1,
		.durationMs = 25000,
		.spawnIntervalMs = 0,
		.spawnCount = 1,
		.totalWaves = 1,
		.enemyTypeCount = 1,
		.enemyTypeIds = { 2 }
	};
	g_levels[5] = (struct LevelDef){
		.id = 5,
		.isBoss = 0,
		.durationMs = 40000,
		.spawnIntervalMs = 2200,
		.spawnCount = 3,
		.totalWaves = 7,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[6] = (struct LevelDef){
		.id = 6,
		.isBoss = 0,
		.durationMs = 45000,
		.spawnIntervalMs = 2200,
		.spawnCount = 3,
		.totalWaves = 8,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[7] = (struct LevelDef){
		.id = 7,
		.isBoss = 0,
		.durationMs = 50000,
		.spawnIntervalMs = 2000,
		.spawnCount = 4,
		.totalWaves = 9,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[8] = (struct LevelDef){
		.id = 8,
		.isBoss = 0,
		.durationMs = 55000,
		.spawnIntervalMs = 2000,
		.spawnCount = 4,
		.totalWaves = 10,
		.enemyTypeCount = 2,
		.enemyTypeIds = { 0, 1 }
	};
	g_levels[9] = (struct LevelDef){
		.id = 9,
		.isBoss = 1,
		.durationMs = 60000,
		.spawnIntervalMs = 1800,
		.spawnCount = 1,
		.totalWaves = 7,
		.enemyTypeCount = 3,
		.enemyTypeIds = { 0, 1 ,2}
	};
	g_levels[10] = (struct LevelDef){
		.id = 10,
		.isBoss = 1,
		.durationMs = 6000,
		.spawnIntervalMs = 1800,
		.spawnCount = 2,
		.totalWaves = 5,
		.enemyTypeCount = 1,
		.enemyTypeIds = { 2 }
	};
#
	g_levelCount = TOTAL_LEVELS + 1;
}

struct UpgradeCardDef g_upgrades[MAX_UPGRADES];
static int g_upgradeCount = 0;
static void initUpgrades(void) {
	struct UpgradeCardDef g_upgradeCards[] = {
		{
			.id = 0,
			.name = "利爪",
			.weight = 25,
			.effect = EFFECT_ADD_DAMAGE,
			.value = 3,
			.rarity = 0,
			.desc = "攻击力 +3"
		},
		{
			.id = 1,
			.name = "坚韧外壳",
			.weight = 15,
			.effect = EFFECT_ADD_MAX_HP,
			.value = 15,
			.rarity = 1,
			.desc = "最大生命值 +15"
		},
		{
			.id = 2,
			.name = "疾风步",
			.weight = 10,
			.effect = EFFECT_ADD_MOVE_SPEED,
			.value = 1,
			.rarity = 2,
			.desc = "移动速度 +1"
		},
		{
			.id = 3,
			.name = "锐齿",
			.weight = 22,
			.effect = EFFECT_ADD_DAMAGE,
			.value = 5,
			.rarity = 0,
			.desc = "攻击力 +5"
		},
		{
			.id = 4,
			.name = "厚皮",
			.weight = 14,
			.effect = EFFECT_ADD_MAX_HP,
			.value = 25,
			.rarity = 1,
			.desc = "最大生命值 +25"
		},
		{
			.id = 5,
			.name = "踏风",
			.weight = 9,
			.effect = EFFECT_ADD_MOVE_SPEED,
			.value = 2,
			.rarity = 2,
			.desc = "移动速度 +2"
		},
		{
			.id = 6,
			.name = "破甲刃",
			.weight = 12,
			.effect = EFFECT_ADD_DAMAGE,
			.value = 8,
			.rarity = 1,
			.desc = "攻击力 +8"
		},
		{
			.id = 7,
			.name = "生命结晶",
			.weight = 11,
			.effect = EFFECT_ADD_MAX_HP,
			.value = 40,
			.rarity = 2,
			.desc = "最大生命值 +40"
		},
		{
			.id = 8,
			.name = "瞬步",
			.weight = 6,
			.effect = EFFECT_ADD_MOVE_SPEED,
			.value = 3,
			.rarity = 3,
			.desc = "移动速度 +3"
		},
		{
			.id = 9,
			.name = "狂爪",
			.weight = 10,
			.effect = EFFECT_ADD_DAMAGE,
			.value = 12,
			.rarity = 2,
			.desc = "攻击力 +12"
		},
		{
			.id = 10,
			.name = "磐石护甲",
			.weight = 8,
			.effect = EFFECT_ADD_MAX_HP,
			.value = 60,
			.rarity = 3,
			.desc = "最大生命值 +60"
		},
		{
			.id = 11,
			.name = "追风靴",
			.weight = 5,
			.effect = EFFECT_ADD_MOVE_SPEED,
			.value = 4,
			.rarity = 3,
			.desc = "移动速度 +4"
		},
		{
			.id = 12,
			.name = "弑敌锋刃",
			.weight = 7,
			.effect = EFFECT_ADD_DAMAGE,
			.value = 18,
			.rarity = 3,
			.desc = "攻击力 +18"
		},
		{
			.id = 13,
			.name = "远古血脉",
			.weight = 4,
			.effect = EFFECT_ADD_MAX_HP,
			.value = 100,
			.rarity = 4,
			.desc = "最大生命值 +100"
		},
		{
			.id = 14,
			.name = "流云",
			.weight = 3,
			.effect = EFFECT_ADD_MOVE_SPEED,
			.value = 5,
			.rarity = 4,
			.desc = "移动速度 +5"
		},
		{
			.id = 15,
			.name = "万钧之刺",
			.weight = 3,
			.effect = EFFECT_ADD_DAMAGE,
			.value = 25,
			.rarity = 4,
			.desc = "攻击力 +25"
		}
	};
	g_upgradeCount = 16;
}


static struct ShopItemDef g_shopItems[MAX_SHOP_ITEMS];
static int g_shopCount = 0;

static void initShopItems(void)
{
	g_shopItems[0] = (struct ShopItemDef){
		.id = 0,
		.name = "生命药水",
		.category = 1,
		.price = 15,
		.effect = UPGRADE_MAX_HP,
		.value = 20,
		.weaponId = -1,
		.desc = "恢复生命上限"
	};
	g_shopItems[1] = (struct ShopItemDef){
		.id = 1,
		.name = "强化剂",
		.category = 2,
		.price = 25,
		.effect = UPGRADE_ATTACK,
		.value = 5,
		.weaponId = -1,
		.desc = "提升攻击力"
	};
	g_shopItems[2] = (struct ShopItemDef){
		.id = 2,
		.name = "臻品强化剂",
		.category = 2,
		.price = 60,
		.effect = UPGRADE_ATTACK,
		.value = 15,
		.weaponId = -1,
		.desc = "大幅提升攻击力"
	};
	g_shopItems[3] = (struct ShopItemDef){
		.id = 3,
		.name = "幽牙短刃",
		.category = 0,
		.price = 80,
		.effect = UPGRADE_ATTACK,
		.value = 8,
		.weaponId = 0,
		.desc = "幽光短刃，攻速快"
	};
	g_shopItems[4] = (struct ShopItemDef){
		.id = 4,
		.name = "赤骨长矛",
		.category = 0,
		.price = 120,
		.effect = UPGRADE_ATTACK,
		.value = 14,
		.weaponId = 1,
		.desc = "长柄骨矛，攻击距离更远"
	};
	g_shopItems[5] = (struct ShopItemDef){
		.id = 5,
		.name = "暗影斩刀",
		.category = 0,
		.price = 180,
		.effect = UPGRADE_ATTACK,
		.value = 22,
		.weaponId = 2,
		.desc = "暗影之力，伤害凌厉"
	};
	g_shopItems[6] = (struct ShopItemDef){
		.id = 6,
		.name = "荒古妖斧",
		.category = 0,
		.price = 280,
		.effect = UPGRADE_ATTACK,
		.value = 35,
		.weaponId = 3,
		.desc = "妖斧，重击造成高额伤害"
	};
	g_shopItems[7] = (struct ShopItemDef){
		.id = 7,
		.name = "影幽矢",
		.category = 0,
		.price = 220,
		.effect = UPGRADE_ATTACK,
		.value = 16,
		.weaponId = 4,
		.desc = "远程暗影箭矢，适合高速高暴击"
	};

	g_shopCount = 8;
}


static struct TutorialStepDef g_tutorialSteps[MAX_TUTORIAL_STEPS];
static int g_tutorialCount = 0;
static void initTutorialSteps(void) {
	g_tutorialSteps[0] = (struct TutorialStepDef){
		.step = 0,
		.hint = "用 WASD移动"
	};
	g_tutorialSteps[1] = (struct TutorialStepDef){
		.step = 1,
		.hint = "自动攻击最近的敌人"
	};
	g_tutorialSteps[2] = (struct TutorialStepDef){
		.step = 2,
		.hint = "自动获得经验和金币"
	};
	g_tutorialSteps[3] = (struct TutorialStepDef){
		.step = 3,
		.hint = "通关后可在商城购买商品"
	};
	g_tutorialCount = 4;
}
static struct StoryLineDef g_storyLines[3][MAX_STORY_LINES];
static int g_storyCount[3] = { 0, 0, 0 };
static void initStoryLines(void) {
	g_storyLines[0][0] = (struct StoryLineDef){
		.storyId = 0,
		.speaker = "旁白",
		.text = "欢迎来到肉鸽小游戏！"
	};
	g_storyLines[1][0] = (struct StoryLineDef){
		.storyId = 1,
		.speaker = "旁白",
		.text = "恭喜你通关了！"
	};
	g_storyLines[2][0] = (struct StoryLineDef){
		.storyId = 2,
		.speaker = "旁白",
		.text = "我还会再回来的！"
	};
	g_storyCount[0] = 1;
	g_storyCount[1] = 1;
	g_storyCount[2] = 1;
}

static struct TeamMemberDef g_teamMembers[MAX_TEAM_MEMBERS];
static int g_teamCount = 0;
static void initTeamMembers(void) {
	g_teamMembers[0] = (struct TeamMemberDef){
		.name = "doge",
		.duty = "核心循环与结算UI"
	};
	g_teamMembers[1] = (struct TeamMemberDef){
		.name = "tutu",
		.duty = "全局数据与存档"
	};
	g_teamMembers[2] = (struct TeamMemberDef){
		.name = "eric",
		.duty = "战斗规则与数值"
	};
	g_teamMembers[3] = (struct TeamMemberDef){
		.name = "远",
		.duty = "玩家角色控制"
	};g_teamMembers[4] = (struct TeamMemberDef){
		.name = "一介愚者",
		.duty = "敌人与子弹逻辑"
	};g_teamMembers[5] = (struct TeamMemberDef){
		.name = "山海",
		.duty = "主流程控制"
	};g_teamMembers[6] = (struct TeamMemberDef){
		.name = "ye",
		.duty = "升级与暂停UI"
	};g_teamMembers[7] = (struct TeamMemberDef){
		.name = ".",
		.duty = "商店与主菜单"
	};g_teamMembers[8] = (struct TeamMemberDef){
		.name = "小铭",
		.duty = "战斗HUD与选角"
	};
	g_teamCount = 9;
}

/* 作用：初始化并检查所有数据表 */
int data_init(void) {
	initCharacters();
	initEnemies();
	initWeapons();
	initLevels();
	initTutorialSteps();
	initStoryLines();
	initShopItems();
	initTeamMembers();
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

/* 作用：按编号找敌人配置（现在还是空壳，先返回 NULL） */
const struct EnemyDef* data_get_enemy(int id) {
	for (int i = 0; i < g_enemyCount; i++) {
		if (g_enemies[i].id == id) {
			return &g_enemies[i];
		}
	}
	return 0;
}

/* 作用：按关卡编号找关卡配置（现在还是空壳，先返回 NULL） */
const struct LevelDef* data_get_level(int level) {
	for (int i = 0; i < g_levelCount; i++) {
		if (g_levels[i].id == level) {
			return &g_levels[i];
		}
	}
	return 0;
}



/* 作用：返回现在有几种商品 */
int data_shop_count(void) {
	return g_shopCount;
}

/* 作用：按编号找商品（现在还是空壳，先返回 NULL） */
const struct ShopItemDef* data_get_shop_item(int id) {
	for (int i = 0; i < g_shopCount; i++) {
		if (g_shopItems[i].id == id) {
			return &g_shopItems[i];
		}
	}
	(void)id;
	return 0;
}

/* 作用：返回教程现在有几步 */
int data_tutorial_count(void) {
	return g_tutorialCount;
}

/* 作用：按步骤编号找教程步骤（现在还是空壳，先返回 NULL） */
const struct TutorialStepDef* data_get_tutorial_step(int step) {
	/* TODO: 返回 g_tutorialSteps[step]// */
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
