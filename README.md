<h1 align="center">月下遗迹 · 林间迷宫 · 营救篇</h1>

<p align="center">
  <strong>Roguelike Mini Game</strong> · 代码熵增研究学院课程项目
</p>

<p align="center">
  <a href="https://github.com/DogeKing-miao/roguelike-mini-game/releases/tag/v2.1"><img src="https://img.shields.io/badge/version-v2.1-C9A227?style=flat-square" alt="Version v2.1"></a>
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square" alt="C++17">
  <img src="https://img.shields.io/badge/EasyX-Graphics-1F6FEB?style=flat-square" alt="EasyX">
  <img src="https://img.shields.io/badge/Platform-Windows%20x64-0078D6?style=flat-square" alt="Windows x64">
  <img src="https://img.shields.io/badge/Team-9%20members-C9A227?style=flat-square" alt="9 members">
</p>

<p align="center">
  <img src="screenshots/01-main-menu.png" alt="月下遗迹 · 林间迷宫 · 营救篇 主菜单" width="100%">
</p>

> 月光落在遗迹的石门上，林间深处传来微弱的求救信号。  
> 选择你的伙伴与武器，穿过十道关卡，在随机强化与商店构筑中成长，把被困的伙伴救出迷宫。

## 🌙 关于游戏

**《月下遗迹 · 林间迷宫 · 营救篇》** 是一款使用 **C++17 + EasyX** 实现的 2D 肉鸽小游戏。9 人课程小组从架构骨架出发，分工完成数据表、战斗规则、玩家与敌人、主流程、页面、剧情、音频和文档，最终整合为 **v2.1 最终版**。

在最终版中，你可以体验 3 位可选角色、10 关完整流程、三场特色 Boss 战、关卡间三选一强化、限购商店与武器升级，以及带序章和剧情回顾的叙事演出；游戏内置 6 首场景 BGM，并支持音乐、音效分别开关和调节音量。

## ✨ 玩法特色

| 内容 | 说明 |
|---|---|
| **角色** | 探险者（短剑）、重甲骑士（战锤）、吟游诗人（长弓）——3 位角色拥有不同的生命、移速、攻击、暴击与天赋。 |
| **关卡** | 共 10 关；第 4、9、10 关依次迎战东东哥、云海学姐与教官双影，包含冲刺等 Boss 机制。 |
| **战斗** | WASD / 方向键移动，武器自动锁定并攻击射程内最近的敌人；普通关坚持到倒计时结束，或清空全部波次即可过关。 |
| **成长** | 过关后升级三选一，覆盖攻击、攻速、生命上限、移速、暴击率、暴击伤害、每秒回复等强化方向；武器最高升至 4 级。 |
| **商店** | 武器、药品、强化剂、升级武器 4 类商品；最多携带 6 把武器，每件商品每局限购一次。 |
| **叙事** | 开场序章、剧情演出与剧情回顾，串联林间迷宫的营救之旅。 |
| **声音** | 6 首场景 BGM（主菜单、战斗、Boss、剧情、胜利、失败）与合成音效，音乐/音效独立设置。 |
| **体验** | 玩法说明、团队介绍、声音设置、暂停与重开本关、F12 保存当前画面。 |

## 🎮 操作方式

| 动作 | 操作 |
|---|---|
| 移动 | `W` `A` `S` `D` 或方向键 |
| 攻击 | 自动锁定并攻击射程内最近的敌人，无需额外按键 |
| 选择 / 确认 | 鼠标左键点击页面按钮 |
| 暂停 | `Esc` 或页面右上角「暂停」按钮 |
| 重开本关 | 暂停菜单「重开本关」；回到本关开始状态，并撤销本关内的交易 |
| 阅读剧情 | 点击或空格补全、翻页；`Enter` 跳过整段剧情 |
| 保存画面 | `F12` |

## 📸 运行效果

以下画面均来自 **v2.1 最终版** 的实机运行，分辨率 1280×720。

### 冒险开始

| 选择旅程 | 选择角色 |
|:---:|:---:|
| ![选择旅程](screenshots/03-journey-select.png) | ![选择角色](screenshots/04-character-select.png) |

### 剧情与战斗

| 序章剧情 | 实机战斗 |
|:---:|:---:|
| ![序章剧情](screenshots/05-story.png) | ![实机战斗](screenshots/06-battle.png) |

### 结算与商店

| 过关结算 | 遗迹商店 |
|:---:|:---:|
| ![过关结算](screenshots/07-level-result.png) | ![遗迹商店](screenshots/08-shop.png) |

### 玩法说明与团队介绍

| 玩法说明 | 团队介绍 |
|:---:|:---:|
| ![玩法说明](screenshots/02-help.png) | ![团队介绍](screenshots/09-team.png) |

## 🚀 下载与运行

### 直接游玩

前往 **[GitHub Releases · v2.1 最终版](https://github.com/DogeKing-miao/roguelike-mini-game/releases/tag/v2.1)** 下载并安装：

| 附件 | 说明 |
|---|---|
| `Rogue-like-game-v2.1-final.7z` | 最终版完整压缩包（7z 格式，内含 `setup.exe` 与 MSI 安装包） |
| `Rogue-like-game-v2.1-setup.msi` | Windows 安装包，可直接运行安装 |

> 压缩包按实际格式命名为 `.7z`，请使用 7-Zip 或 WinRAR 解压。安装完成后，在安装目录运行 `game.exe` 即可开始游戏。

### 从源码构建

当前默认分支 `v2.1` 保留了完整的 C++17 + EasyX 工程（位于 `第一版代码/`）：

```powershell
git clone -b v2.1 https://github.com/DogeKing-miao/roguelike-mini-game.git
cd roguelike-mini-game/第一版代码
```

环境要求：Windows、Visual Studio（安装「使用 C++ 的桌面开发」组件）、EasyX。

1. 用 Visual Studio 打开 `第一版代码/game.slnx` 或 `game.vcxproj`；
2. 选择 **Release | x64**，按 `Ctrl + F5` 运行；
3. 也可以在该目录运行 `build.bat` 编译，或运行 `run.bat` 编译并启动。

> 仓库里的 `第一版代码/` 是课程第一版的完整工程快照；最终发布的 v2.1 美术、音乐、剧情与可执行版本以 Release 安装包为准。

## 🗂 仓库导览

默认分支 `v2.1` 的目录结构：

```text
.
├─ 第一版代码/       C++17 + EasyX 工程源码、Visual Studio 工程与构建脚本
├─ doc/             产品需求文档、可行性分析、原型图与流程图
├─ arch/            架构骨架、接口约定与架构说明
├─ screenshots/     v2.1 实机运行截图（1280×720）
└─ README.md        项目总览
```

### 分支说明

| 分支 | 说明 |
|---|---|
| [`v2.1`](https://github.com/DogeKing-miao/roguelike-mini-game/tree/v2.1) | **默认分支** · 最终展示：第一版代码、文档、架构、截图与 README |
| [`main`](https://github.com/DogeKing-miao/roguelike-mini-game/tree/main) | 项目门面：README 与截图和 `v2.1` 保持一致 |
| [`dev-1.0.0`](https://github.com/DogeKing-miao/roguelike-mini-game/tree/dev-1.0.0) | 第一版开发主线：第一版代码、文档与架构 |
| [`dev-2.0.0`](https://github.com/DogeKing-miao/roguelike-mini-game/tree/dev-2.0.0) | 第二版代码快照：第二版代码、文档与架构 |
| [`doc`](https://github.com/DogeKing-miao/roguelike-mini-game/tree/doc) | 原始产品文档分支 |
| [`arch`](https://github.com/DogeKing-miao/roguelike-mini-game/tree/arch) | 原始架构骨架分支 |

## 🧩 技术栈

| 项目 | 说明 |
|---|---|
| 语言 | C++17 |
| 图形与界面 | EasyX |
| 构建 | Visual Studio 2026 / MSBuild，x64 |
| 画面 | 1280×720，目标 60 FPS |
| 版本管理 | Git / GitHub |

## 🧑‍🤝‍🧑 团队分工

| 成员 | 负责内容 |
|---|---|
| doge | 核心循环与结算 UI |
| tutu | 全局数据与存档 |
| eric | 战斗规则与数值 |
| 远 | 玩家角色控制 |
| 一介愚者 | 敌人与子弹逻辑 |
| 山海 | 主流程控制 |
| ye | 升级与暂停 UI |
| . | 商店与主菜单 |
| 小铭 | 战斗 HUD 与选角 |

## 📚 项目文档

- [产品需求文档（PRD）](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/doc/documents/肉鸽小游戏-产品需求文档（PRD）.md)
- [可行性分析（最终版）](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/doc/documents/肉鸽小组-可行性分析（最终版）.md)
- [产品原型图 · 前九关](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/doc/documents/产品原型图/肉鸽游戏-前九关.pdf)
- [产品原型图 · Boss 关](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/doc/documents/产品原型图/肉鸽游戏-boss关.pdf)
- [核心业务流程图](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/doc/documents/流程图/业务流程/核心业务流程图.svg) · [界面流程图](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/doc/documents/流程图/界面流程图.svg)
- [架构说明](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/arch/docs/ARCHITECTURE.md)
- [第一版源码工程说明](https://github.com/DogeKing-miao/roguelike-mini-game/blob/v2.1/第一版代码/README.md)

## ⚠️ 素材与版权

本项目为课程学习与展示作品。游戏中的角色、敌人、剧情插画、图标、背景与音乐来自团队工作区，部分为 AI 生成、自制或外部免费素材；仅用于课程展示与学习交流。如需转载、公开发行或商用，请先确认相关素材的授权与署名要求。

---

<p align="center"><sub>愿月光照亮每一段迷宫的归途。🌙</sub></p>
