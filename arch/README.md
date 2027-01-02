# 肉鸽小游戏 · 架构骨架（Visual Studio 工程）

这是**架构骨架版**，不是写好了具体玩法的完整版：结构体字段、函数声明和 TODO 说明已经搭好，玩法函数体只保留让工程能编译的最小占位，具体代码按各函数里的 `/* TODO: ... */` 注释自己补。

整个工程统一用 C++ 编写（按 C++17 编译）：

- 所有源码文件都是 `.cpp`，头文件都是 `.h`；
- 去掉了 `extern "C"`，逻辑层和页面层直接按 C++ 方式互相调用。

## 打开与编译（Visual Studio）

- 环境：Windows + Visual Studio 2026（安装「使用 C++ 的桌面开发」）+ EasyX，窗口 1280×720、60FPS（`FRAME_INTERVAL_MS = 16`）。
- 双击 `game.slnx`（或 `game.vcxproj`）用 VS 打开，选 **Release | x64**，按 `Ctrl+F5` 运行。
- 也可以在目录里双击 `build.bat` 编译、`run.bat` 编译并运行。
- **注意**：当前是 TODO 骨架，`GameData.cpp` 的配置表还是空表，大部分函数只有 TODO 注释。编译能通过，但运行起来只会显示空白/底色窗口或走空状态，这是骨架的正常状态，按下面顺序补 `TODO` 就会变成完整游戏。

## 补代码的顺序

1. 填 `global/GameData.cpp` 配置表（3 个角色、武器、敌人、关卡、强化卡、商店、教程步骤、3 段剧情、团队介绍），看 `data_init` 的 TODO。
2. 填 `controller/Rules.cpp` 纯计算规则（距离、碰撞、伤害与暴击封顶、冷却、经验、评级、边界限制）。
3. 填 `controller/Player.cpp`（开局属性含送 `START_GOLD` 50 金币、移动、受伤、加经验升级、装备栏武器与自动攻击最近敌人）。
4. 填 `controller/Battle.cpp`（刷怪、敌人移动与攻击、自动打最近敌人、死亡直接给经验和金币、Boss 死亡胜利）。
5. 填 `global/GameState.cpp` 本关开始快照存档/恢复（`LevelSnapshot`，供重开本关回滚）。
6. 填 `controller/GameFlow.cpp` 里的各个 `TODO`（开局分流、普通关刷波次与过关判定、剧情打字机与结束分流、强化三选一选卡无跳过、商店分类限购已售空、下一关回血 30%）。
7. 填 `views/pages/*.cpp` 每个页面 `xxx_page_draw` 里的 `TODO`（直接用 `outtextxy` / `solidrectangle` / `fillcircle` 画，按钮用 `peekmessage(&msg, EX_MOUSE)` 判断 `WM_LBUTTONDOWN`）。
8. 最后补 `utils/Settings.cpp`（`settings.cfg` 文件读写）和 `utils/Audio.cpp`（背景音乐与音效），并把 `GameCore.cpp` 启动/退出处的两个接线 TODO 连上。

## 已确定的玩法规则（骨架字段和 TODO 已按这套写好）

- **页面按钮全用鼠标左键点**：菜单、商店、升级、暂停、结算等页面都用鼠标点击选择；键盘额外支持：`Esc` 暂停、`Enter` 跳过剧情、`WASD/方向键` 移动。EasyX 用 `peekmessage(&msg, EX_MOUSE)`（`EX_MOUSE`，不是 `EM_MOUSE`）。
- **移动用键盘，攻击全自动**：WASD / 方向键移动；武器自动找**最近的活敌人**开火，**默认无限子弹**，无弹药和换弹概念。
- **开局流程**：主菜单「开始游戏」→ 新手/老玩家选择（`wantTutorial`）→ 选角色（共 3 个角色，每个角色固定 1 把初始武器，不选武器）→ 开场剧情 → 新手进不限时教程关（3 只简单小怪），老玩家直接进第 1 关。开局送 50 金币。
- **核心数据只有经验和金币**：击败敌人后经验和金币**直接到账**，没有地上掉落物、不掉武器/道具；**取消背包**，保留 6 格**装备栏**（`player.weapons`）。
- **普通关与 Boss 关**：普通关 30~60 秒倒计时，**刷完本关所有波次并清场可提前过关**，或**倒计时归零且存活也过关**；第 10 关 Boss 关**不限时**，打死 Boss 才赢。
- **关卡经济与回血**：过关本身**不发额外金币奖励**；从第 2 关起每次进新关回 30% 最大生命（`LEVEL_START_HEAL_PERCENT`）。
- **升级三选一（无刷新、无跳过）**：升级时抽 3 张卡，必须点选 1 张，没有刷新也没有跳过。强化卡 7 种：攻击力 / 攻速 / 生命上限 / 移速 / 暴击率 / 暴击伤害 / 每秒回复；暴击率上限 `MAX_CRIT_RATE` = 100。
- **商店（无刷新、限购已售空）**：4 个分类「武器 / 药品 / 强化剂 / 升级武器」；前 3 个页签只显示本分类商品，第 4 个列装备栏武器升级。每件商品**限购一次**，买完标「已售空」不能再买（`shop.sold[]`）。从暂停页点「商店」打开（关卡结算后的商店除外），打开时战斗和计时停住；商店没有刷新功能。
- **暂停与失败**：战斗/教程中有两种暂停方式：按 `Esc` 或鼠标点右上角「暂停」按钮，都会进暂停页（暂停期间不更新任何东西，计时也暂停）；暂停页 5 个按钮（继续游戏、重开本关、商店、设置、返回主菜单）用鼠标点，只有「返回主菜单」弹放弃确认框；「重开本关」用本关开始快照回滚玩家、击杀、伤害、用时、累计赚金，教程关也能重开。死亡后**自动进入并播放失败鼓励剧情**（`STORY_ID_DEFEAT`），播完或按 `Enter` 跳过后进失败页，失败页只有「回主菜单」「重新开始本关」两个按钮。
- **剧情**：开场/胜利/失败剧情都可以按 `Enter` 跳过，也可以点页面上的「跳过」按钮。
- **敌人只有 3 种**：近战（追击）、远程（保持距离放弹）、Boss（放大）；没有自爆、精英、分裂怪、宝箱怪。
- **设置页只有 4 项**：音乐开关、音乐音量、音效开关、音效音量（没有窗口模式、分辨率、画质、伤害数字、屏幕震动）。

## 目录结构

```text
肉鸽小游戏-架构-VS/
├─ App.cpp                        入口 main：直接 game_core_start(PAGE_MAIN_MENU)
├─ global/
│  ├─ Const.h                   常量：窗口、上限、START_GOLD、LEVEL_START_HEAL_PERCENT 等
│  ├─ GameData.h/.cpp             配置表结构和查表函数（表数据待填，目前是空表骨架）
│  ├─ GameState.h/.cpp            所有运行时结构体（含 ShopState / LevelSnapshot）和初始化/存档接口
│  └─ GameRunTimeData.h/.cpp      全局唯一 runtimeData（当前页、nextPage、本局 game、settingsOrigin 等）
├─ controller/
│  ├─ GameCore.h/.cpp           开窗口、主循环（flow_update → 画当前页 → 切页）、WM_CLOSE 退出
│  ├─ GameFlow.h/.cpp             页面只调这里的流程接口（flow_*）
│  ├─ Player.h/.cpp               玩家、装备栏、自动攻击（接口 + TODO 骨架）
│  ├─ Battle.h/.cpp               敌人、子弹、刷怪（接口 + TODO 骨架）
│  └─ Rules.h/.cpp                纯计算规则（接口 + TODO 骨架）
├─ views/
│  ├─ View.h/.cpp               PageId 枚举、view_goto / view_apply_pending / view_draw_current
│  ├─ Pages.h                   15 个页面的 enter / draw 声明
│  └─ pages/*.cpp               每页一个文件，enter 重置本页变量，draw 里写 TODO 说明
├─ utils/
│  ├─ Settings.h/.cpp             4 项设置结构与 settings.cfg 读写接口（TODO 骨架）
│  └─ Audio.h/.cpp                声音接口（含 audio_set_enabled，TODO 骨架）
├─ docs/ARCHITECTURE.md         架构说明
├─ game.slnx / game.vcxproj*    Visual Studio 工程文件
└─ build.bat / run.bat          命令行编译 / 运行脚本
```