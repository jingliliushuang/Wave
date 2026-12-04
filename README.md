# Wave

基于 Unreal Engine 5.8 的第三人称动作游戏工程（C++）。

本仓库**只收录代码、配置与无版权风险的内容资产**。项目所用的角色模型、动画、角色蓝图与关卡均无商业授权，因此**不在本仓库中**（包括历史记录），仅在本地工程里保留，详见下方「不含哪些内容」。

## 仓库内容

| 路径 | 说明 |
| --- | --- |
| `Wave.uproject` | 工程入口，引擎版本 5.8，启用 GAS / StateTree / ModularGameplay 等插件 |
| `Source/` | C++ 游戏模块 `Wave`：角色、GAS 能力与属性、动画实例、输入、数据资产 |
| `Source/Wave/Variant_*` | 官方模板变体示例：Combat / Platforming / SideScrolling |
| `Config/` | 引擎、游戏、编辑器与输入配置 |
| `Content/Input/` | 增强输入的 Action / MappingContext（纯配置资产，不含模型动画） |
| `Content/LevelPrototyping/` | 引擎模板的通用白模、材质与 Niagara 特效（无角色元素） |
| `.vsconfig` | Visual Studio 需要的组件清单 |

## 不含哪些内容（仅本地保留）

以下路径全部写入 `.gitignore`，不会进入仓库，也不存在于提交历史中：

| 路径 | 内容 | 原因 |
| --- | --- | --- |
| `Content/CharacterAssest/` | 角色模型、贴图、动画序列（约 956 MB） | 模型与动作无商业授权 |
| `Content/Characters/` | 第三人称模板角色资产（约 125 MB） | 同上 |
| `Content/Hero/` | 角色蓝图、动画蓝图、混合空间、GAS 能力与启动数据 | 角色相关 |
| `Content/ThirdPerson/` | 角色蓝图、默认关卡与玩法蓝图 | 角色相关 |
| `Content/__ExternalActors__`、`Content/__ExternalObjects__` | 外部 Actor 数据（属于被移除的关卡） | 随关卡一并排除 |

由于默认关卡被排除，`Config/DefaultEngine.ini` 的启动地图已改为引擎自带的 `/Engine/Maps/Entry`。本地工程若要用角色关卡，请在编辑器里把 `EditorStartupMap` / `GameDefaultMap` 改回你自己的地图路径。

## 本地还原步骤

1. 安装 Unreal Engine 5.8，并用同一版本关联 `Wave.uproject`（`EngineAssociation`）。
2. 克隆仓库后，把上述被排除的 `Content` 目录放回本地工程对应位置。
3. 右键 `Wave.uproject` → **Generate Visual Studio project files**。
4. 用 Visual Studio 打开生成的解决方案，以 `Development Editor` 配置编译 `Wave` 目标。
5. 双击 `Wave.uproject` 打开编辑器，手动打开你的角色关卡。

## 已忽略的生成物

`Binaries/`、`Intermediate/`、`Saved/`、`DerivedDataCache/`、`.vs/`、`Build/`，自动生成的 `*.sln` / `*.slnx`，以及 `Config/DefaultEditorPerProjectUserSettings.ini`、`Content/Developers/`、`Content/Collections/`。

## 依赖模块

`Core`、`CoreUObject`、`Engine`、`InputCore`、`EnhancedInput`、`AIModule`、`StateTreeModule`、`GameplayStateTreeModule`、`UMG`、`Slate`、`GameplayTags`、`GameplayTasks`、`AnimGraphRuntime`、`MotionWarping`、`Niagara`、`NavigationSystem`、`MoviePlayer`、`ModularGameplay`。
