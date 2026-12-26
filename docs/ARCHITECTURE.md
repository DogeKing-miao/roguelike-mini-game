# 架构说明（骨架版）

> 当前工程是 **TODO 架构骨架**：结构体、函数声明、流程接口已经定好，具体算法、绘图和文件读写都留在各函数与页面的 `TODO` 注释里。下面写接口怎么配合，以及已确认的玩法规则。

## 1. 整体分层

```text
App.cpp
  └─ controller/GameCore.cpp（C++ 调 EasyX：窗口 + 主循环）
       ├─ controller/GameFlow.cpp（每帧推进流程；暂停/恢复/剧情/升级/商店/下一关）
       ├─ global（Const 常量、GameRunTimeData 共用数据、GameState 总状态、GameData 配置表）
       ├─ views（PageId + 15 个页面，直接调 EasyX 画图）
       └─ utils（Settings 设置读写、Audio 声音占位）
```

规则很简单：

- `views` 只负责画画面和收鼠标点击 / 键盘移动，**不直接改游戏数据**，要改就调用 `flow_*`。
- `controller` 里的 `GameFlow / Player / Battle / Rules` 只负责算和改 `runtimeData.game`，**不画图、不管窗口**。
- `global` 只放数据结构和公共数据；`utils` 只放设置和声音。

## 2. 文件分工

| 文件 | 负责什么 |
| --- | --- |
| `global/Const.h` | 窗口大小、帧间隔、各种数量上限 |
| `global/GameData.h/.cpp` | 配置表结构 + 查表函数（3 个角色/武器/敌人/关卡/强化卡/商店/教程/剧情/团队） |
| `global/GameState.h/.cpp` | 一整局用到的所有结构体（Player、Enemy、Bullet、GameState 等）+ 初始化/本关存档 |
| `global/GameRunTimeData.h/.cpp` | 全局唯一 `runtimeData`：选中角色、当前页/下一页、这一局 `game` |
| `controller/GameCore.h/.cpp` | 开窗口、每帧 `flow_update → 画当前页 → 切页`、关窗口 |
| `controller/GameFlow.h/.cpp` | 页面能调用的流程函数：开始新局、移动、剧情、暂停（Esc 或右上角按钮）/重开本关、升级选卡（无刷新无跳过）、商店（4 类、限购已售空、无刷新）、结算、下一关 |
| `controller/Player.h/.cpp` | 玩家属性、移动、受伤、回血、升级、金币/经验、装备栏（武器栏）、自动攻击 |
| `controller/Battle.h/.cpp` | 敌人、子弹 |
| `controller/Rules.h/.cpp` | 不算状态的纯计算：随机、碰撞、伤害、冷却、经验、评级、边界、抽卡 |
| `views/View.h/.cpp` | `enum PageId`、`view_goto`、`view_apply_pending`、`view_draw_current` |
| `views/Pages.h` | 集中声明 15 个页面的 `enter` 和 `draw` |
| `views/pages/*.cpp` | 每个页面一个 cpp，只写 `xxx_page_enter()` 和 `xxx_page_draw(dlt)` |
| `utils/Settings.h/.cpp` | 4 项声音设置结构与读写 `settings.cfg` 接口 |
| `utils/Audio.h/.cpp` | 声音接口占位 |

## 3. 主循环（GameCore.cpp）

1. 启动：`game_runtime_init()` 清零 → `initgraph(1280, 720)` 开窗口 → 设置窗口标题、接管关闭消息 → 设背景色。
2. 每帧：
   - 算 `dlt`（距离上一帧多少毫秒）；
   - `flow_update(dlt)` 推进当前阶段的逻辑；
   - `BeginBatchDraw` → `cleardevice` → `view_draw_current(dlt)` → `EndBatchDraw`；
   - `view_apply_pending()` 处理本帧里的 `view_goto`；
   - 不够 16ms 就 `Sleep` 补足。
3. 关窗口：窗口过程收到 `WM_CLOSE` 时只把 `runtimeData.isExit` 设成 1，主循环退出后 `closegraph()`。

## 4. 页面切换

- 每个页面是一个编号（`PAGE_MAIN_MENU` … `PAGE_TEAM`）。
- 页面想切页就调 `view_goto(PAGE_XXX)`，它只写 `runtimeData.nextPage`。
- 主循环帧末调 `view_apply_pending()`，把 `nextPage` 变成 `currentPage`，并调用目标页的 `enter()`。
- `view_draw_current(dlt)` 用 `switch` 找到当前页，调用它的 `draw()`。
- 新增页面：`View.h` 加一个 `PageId` → `Pages.h` 加两个声明 → `views/pages` 新建一个 `.cpp` → `View.cpp` 的两个 `switch` 各加一行。

## 5. 操作与数据约定（写页面前先看）

- **页面按钮全部用鼠标左键点击**：主菜单、新老玩家选择、角色选择、设置、暂停、升级、商店、结算等页面都不写 `Enter`、`Esc`、W/S 选菜单这类键盘操作。EasyX 里用 `peekmessage(&msg, EX_MOUSE)` 取消息，判断 `msg.message == WM_LBUTTONDOWN`，再用 `msg.x / msg.y` 看点在哪个按钮矩形里。
- **三个键盘菜单键例外**：
  - **Esc 暂停（也可以点右上角「暂停」按钮）**：战斗页/教程页按 `Esc`（`WM_KEYDOWN` + `VK_ESCAPE`）或用鼠标左键点右上角「暂停」按钮 → `flow_pause(); view_goto(PAGE_PAUSE)`，两种方式效果一样；暂停页用鼠标选菜单。
  - **Enter 跳过剧情**：剧情页按 `Enter`（`WM_KEYDOWN` + `VK_RETURN`）→ `flow_story_skip()`。
  - **WASD / 方向键移动**：战斗页/教程页算出 `dirX / dirY`（-1 / 0 / 1），调用 `flow_move_player(dirX, dirY, dlt)`。
- **自动攻击最近的敌人**：武器由 `flow_update()` 每帧调用 `player_weapons_update()`，自动找射程内最近的活敌人开火；页面里不写攻击键，也不用鼠标瞄准。
- **默认无限子弹**：武器没有弹药数量、弹匣和换弹，只看冷却时间；冷却好了就自动开火。只有远程武器会生成子弹，近战武器直接扣血。
- **关卡时间与波次**：普通关倒计时 30~60 秒（`LevelDef.durationMs` 取 `LEVEL_TIME_MIN_MS`~`LEVEL_TIME_MAX_MS`，即 30000~60000 毫秒，每帧减少 `levelRemainMs`），关卡表 `totalWaves` 写本关总波数（第 1 关 5 波到第 9 关 10 波左右递增，`enemyTypeIds` 里只放近战、远程、Boss 三类敌人），`state->wavesSpawned` 记已经刷了几波。**刷完所有波次并把场上敌人清光可提前过关，或者倒计时归零且玩家存活也过关**（`rules_level_pass`）。**Boss 关没有时间限制**，`durationMs` 填 0、`levelRemainMs` 一直是 0 不减少，只有把 Boss 打死才过关。
- **开局先选新手/老玩家**：主菜单「开始游戏」→ `PAGE_PLAYER_MODE`（我是新手 / 我是老玩家）→ `PAGE_CHARACTER_SELECT` 从 3 个角色里选一个（`MAX_CHARACTERS` = 3，编号 0~2；**每个角色固定 1 把初始武器，不选武器**）→ 开场剧情 `PAGE_STORY`。新手把 `runtimeData.wantTutorial` 设为 1，剧情结束后进教程关；老玩家设为 0，剧情结束后直接进第 1 关。角色选择页点「确认」时调用 `flow_start_new_game(角色编号, runtimeData.wantTutorial)`，初始武器取角色表的 `initWeaponId`。
- **教程关（第 0 关）**：选「我是新手」才会进，先打几只最简单的小怪（`TUTORIAL_ENEMY_COUNT` = 3 只），**不限时**：不扣 `levelRemainMs`，不重复刷怪，也不走普通关的倒计时过关。顶部按 `tutorial.step` 依次提示玩法：移动 → 武器自动攻击最近的敌人 → 打怪自动获得经验和金币 → 小怪全清后进入第 1 关；可以用鼠标点「跳过」按钮或按 `Esc` 暂停后从暂停页进商店。
- **战斗页/教程页**：不画「商店」按钮；右上角画「暂停」按钮（和 `Esc` 两种暂停方式），教程页还有「跳过」按钮；商店从暂停页打开。
- **商店随时可以打开（从暂停页进）、限购已售空、无刷新**：战斗中/教程中按 `Esc` 或点右上角「暂停」→ 暂停页点「商店」→ `flow_open_shop()` 进 `PAGE_SHOP`，打开商店时战斗逻辑和计时停住；点「继续游戏」→ `flow_close_shop()` 回到暂停页。只有关卡结算后的商店（`shop.fromLevelEnd == 1`）才点「下一关」→ `flow_enter_next_level()`。商店买完立刻生效，不存进背包。
- **商店只卖 4 类东西，按页签过滤**：页签下标存在 `state->shop.categoryTab`：0 武器、1 药品、2 强化剂（前 3 个只遍历 `g_shopItems` 中 `category` 等于当前页签的商品，不传固定 `0~3` 编号给购买，而是传商品真实下标 `i` 调 `flow_shop_buy(i)`），3 升级武器（不查商品表，直接列 `player.weapons[0~5]` 已装备武器，点升级调 `flow_shop_upgrade_weapon(武器槽下标)`，价格用 `rules_weapon_upgrade_cost` 算）。**每件商品限购一次**：`state->shop.sold[i]` 为 1 表示已买过，页面显示「已售空」且不能再买；还受金币、武器栏满/已拥有、满血等条件限制；**商店没有刷新功能**。升级武器（第 4 页签）可以重复升级到满级，不算「已售空」。
- **只有两样核心数据：经验 + 金币**：
  - 经验：`player.exp`、`player.nextExp`、`player.level`，满了升级并触发强化三选一。
  - 金币：`player.gold`，开局送 `START_GOLD`（50），用来在商店买东西、升级武器。
  - **没有掉落物和背包**：击败敌人后，经验和金币直接加到玩家身上，不会在地上掉东西，也不掉武器/道具/宝箱；没有道具栏/背包。商店买完立刻生效，不存进背包。
  - **装备栏保留**：`player.weapons[6]` 和 `weaponCount` 保留，用来装备和升级最多 6 把武器；取消的只是背包/道具栏。

## 6. 流程（GameFlow）

- 页面输入 → 调 `flow_*` 函数（例如 `flow_start_new_game`、`flow_move_player`、`flow_pause`、`flow_open_shop`、`flow_close_shop`、`flow_select_upgrade`、`flow_shop_buy`、`flow_enter_next_level`）。
- `runtimeData.game.phase` 记录当前阶段：`PHASE_STORY_OPENING / TUTORIAL / BATTLE / UPGRADE / LEVEL_RESULT / SHOP / PAUSE / DEFEAT / VICTORY`。
- `flow_update(dlt)` 每帧由 `GameCore` 调用：剧情阶段（`PHASE_STORY_OPENING`，以及失败自动剧情时的 `PHASE_DEFEAT`）推进打字机，战斗/教程阶段更新玩家、武器、敌人、子弹并判断刷波次/过关/失败，暂停阶段（`PHASE_PAUSE`）什么都不更新不计时，其它阶段不做事。
- 页面不负责推进逻辑，只负责画 `runtimeData.game` 并根据 `phase` 跳到对应页面。

补充几条已定口径（字段/TODO 里都有）：

- **升级强化三选一没有刷新、没有跳过**：`UpgradeState` 只存 `cardIds[3]`、`pendingUpgrades`、`fromLevelEnd`；玩家必须 `flow_select_upgrade(0~2)` 选一张，没有跳过按钮也没有跳过补偿金币。7 种强化卡：攻击力 / 攻速 / 生命上限 / 移速 / 暴击率 / 暴击伤害 / 每秒回复（`UPGRADE_HP_REGEN`）。暴击率最高 `MAX_CRIT_RATE`（100）。
- **过关不发额外金币奖励**：`LevelDef` 没有 `clearRewardGold`，金币只靠击杀怪物获得。进第 2 关起每次进新关回 `LEVEL_START_HEAL_PERCENT`（30%）最大生命（重开本关和教程关重开时不重复叠加）。
- **暂停**：战斗/教程中按 `Esc` 或点右上角「暂停」按钮 → `flow_pause()`，记下 `pausedFromPhase = phase` 后设成 `PHASE_PAUSE`；暂停期间不扣 `levelRemainMs`/`levelTimeMs`/`totalTimeMs`、不冷却不更新任何逻辑，恢复后接着暂停前的数继续（**暂停时间不算进关卡时间**）。暂停页 5 个按钮：继续游戏 / 重开本关 / 商店 / 设置 / 返回主菜单；只有「返回主菜单」弹 `abandonDialogVisible` 确认框。「重开本关」调 `flow_restart_level()`，用 `LevelSnapshot`（存 `level`、玩家完整状态含 `totalGoldEarned`、`totalTimeMs`）回滚玩家和统计，清空敌人与子弹，重置波次后按 `phase`（`PHASE_TUTORIAL` 或 `PHASE_BATTLE`）回对应页；重开不重复吃开局回血。
- **失败鼓励剧情自动弹出**：玩家死亡时 `player_take_damage` 把 `phase` 设成 `PHASE_DEFEAT` 并把 `state->story` 设成 `STORY_ID_DEFEAT`（重置打字机进度），战斗页/教程页看到 `PHASE_DEFEAT` 自动 `view_goto(PAGE_STORY)`；打字机照常走，播完或按 `Enter`/点「跳过」后 `story.finished = 1`，由 StoryPage 跳回 `PAGE_DEFEAT`（失败页只有「回主菜单」「重新开始本关」两个按钮），不会改动 `level`。
- **敌人只有 3 种**：`ENEMY_KIND_MELEE`（近战，追击玩家）、`ENEMY_KIND_RANGED`（远程，保持距离放弹）、`ENEMY_KIND_BOSS`（Boss，放大冲撞）；没有自爆、精英、分裂怪、宝箱怪。
- **设置页只有 4 项**：音乐开关、音乐音量、音效开关、音效音量。`SettingsData` 只有这 4 个字段；改设置即时调 `audio_set_enabled` / `audio_set_volume`，返回时 `settings_save` 写文件；启动时 `GameCore` 负责读 `settings.cfg` 并应用，关闭前 `audio_shutdown()`（这三处在代码里以 TODO 标出）。

## 7. 后续实现顺序建议

1. 先把 `GameData.cpp` 里的配置表按最终设计表填好（`data_get_*` 能查出来，3 种敌人、9 个普通关 + 1 个 Boss 关写 `totalWaves`、4 件商店商品写对 `category`、剧情补到 `g_storyLines[2]` 失败鼓励段）。
2. 写 `Rules.cpp` 的简单规则：随机、距离、碰撞、伤害（暴击率按 `MAX_CRIT_RATE` 封顶）、冷却、经验、过关判定 `rules_level_pass`。
3. 写 `GameState.cpp` 的 `game_state_save_level_start` / `game_state_restore_level_start`（含 `totalGoldEarned`）和 `GameData` 查表函数。
4. 写 `Player.cpp`：初始化（送 `START_GOLD` 50 金币）→ 移动 → 受伤/无敌（死亡设失败剧情）→ 加金币/经验 → 升级（暴击率封顶）→ 武器自动打最近敌人 → 7 种强化卡效果。
5. 写 `Battle.cpp`：刷怪（普通关按波次、Boss 关只刷 Boss、教程关只刷一次）→ 敌人移动（近战追击、远程保持距离、Boss 冲撞）→ 敌人死亡（经验金币直接入账、最终 Boss 死触发胜利）。
6. 写 `GameFlow.cpp` 里的各个 TODO：开局选新手/老玩家分流、普通关按 `wavesSpawned < totalWaves` 刷波次和倒计时过关（不发额外金币）、下一关回 30% 血并存快照、重开本关回滚、剧情打字机三剧情结束分流（开场按 `wantTutorial`、胜利结局、失败鼓励回失败页）、强化选卡（无刷新无跳过）、商店分类限购已售空购买、暂停不计时。
7. 补 `Settings.cpp` / `Audio.cpp` 文件和声音实现，连上 `GameCore.cpp` 启动/退出的 TODO，最后按页面补 `views/pages/*.cpp` 里的绘图与鼠标点击 TODO。