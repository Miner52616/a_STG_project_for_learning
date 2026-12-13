# 使用 C++20 + SFML3.0.2 搭建的 2D STG（弹幕射击游戏） 游戏框架

**这是一个学习项目**

**项目最开始主要用于学习C++和面向对象**

**项目现在也被用来学习各种杂七杂八的东西，并且作为实验场地尝试各种想法**

**2026.12.13**


## 简介
一个使用 **C++** 和 **SFML** 编写的2D STG游戏框架

**重要事件节点！：**

已完成游戏的页面系统。拥有基本的可扩展UI，

已完成基本的STG游戏玩法和系统。

已完成模块化敌人、Boss、阶段创建。

已完成包括通过脚本构建固定流程道中、状态驱动多阶段Boss战和空白阶段的游戏基本流程。

已完成经过优化的碰撞检测

已完成包括batch批管理、全局函数表、特殊自定义行为函数在内的弹幕射击方法

已完成游戏内无延迟动态插帧

已完成游戏回放保存与播放

已完成开发者配置文件调试功能和游戏内可保存设置页

已完成存档保存/读取与存档管理系统。最高分与通关状态保存在 `lua_files/save.lua`

已完成自制的较高精度帧率限制器

初步完成引擎、SDK、内容三层拆分。允许外部仅依赖 SDK 使用 C++ 编写内容

**近期任务：**

继续增强游戏调试的易操作性。增加开发者功能与设置项，在程序关键部分输出或打印程序运行情况

整个项目进一步优化明确代码架构，删除冗余代码，解决学习过程中架构设计的遗留问题

继续增强内容开发的便利性。目前 引擎 + DLL内容插件 + 声明式内容加载与编排 路线可提供 C++ 原生表达能力，但是需要进一步提供内容表达工具从而使内容开发不再过于纯代码描述

加入其它子弹类型（包括真激光、移动硬激光、软激光（曲线激光）），增强弹幕表达力

加入音频系统，完善游戏声音表现


**重要阶段目标：**

达到进行内容开发使用起来比较顺手的程度，然后尝试使用此框架设计一个包含道中和boss战全流程、弹幕、演出、特效都较为完善的闭环关卡

稳定代码架构，并且使程序闭环后依然具备强可扩展性

......

**此外**

后续将继续完善和优化页面系统和游戏系统的框架。

后续若需要，将继续优化框架的游戏性能。目前性能冗余极多（实测重载场景中程序运行（纯CPU部分）Release构建模式下仅需0.5ms左右。而游戏逻辑帧率为60，一帧约有16.7ms用于程序运行；考虑插帧场景，一帧也有8.3ms可供使用），后续CPU性能不足时考虑VertexArray合批draw call

会逐步实现游戏的各种机制直至完全

会将程序中出现的bug见到一个修一个

（可以）（可能）同时进行内容创作。在现有表达体系下尝试设计多种弹幕，探索封装弹幕设计工具的方向，并逐步加入更多特效/演出，从而推动特效/演出系统的细化和完善



## 核心架构与主要设计

**游戏初始化与主循环：**

游戏启动->建立游戏application类，包含窗口，同时加载各种资源->窗口存在时，每帧进行：处理输入、更新信息、渲染对象

**页面系统：**

使用State + StateStack

页面堆叠与聚焦采用页面栈，从而保护低级页面和确定优先级

处理输入、更新和渲染由通过页面栈根据优先级依次调用各页面的处理、更新和渲染方法（以下“处理、更新和渲染方法”将简称“方法”）

**创建游戏页面对象**

使用 比对象高一级的Manager + 自下而上的申请方法，对象在需要时向Manager发送申请

方法中涉及创建对象的操作的，向对应的Manager发送申请与配置信息

Factory负责创建对象。由一个配置信息返回一个对象

Manager申请到申请后，将申请交给Factory创建对象，并将返回的对象纳入管理

**游戏页面的对象管理：**

游戏页面中每个最小对象持有自己的方法

所有同类对象由一个对应的Manager统一管理，从而统一调用方法

每帧对所有Manager和独立对象调用方法

**游戏页面中信息的传递：**

同一类型的信息，一起打包为一个struct类型的Package

大部分信息传递通过传递Package实现

**表达游戏流程**

使用多层状态机来表达流程

游戏的每一个阶段是一个状态。每个阶段自己可以再持有多个状态

使用 比状态高一级的PhaseController + 自上而下的检查方法，PhaseController检查状态是否结束 统一管理状态切换

**游戏性能的优化：**

短生命周期、高频创建对象使用对象池

对象池对象通过索引全局函数表确定行为优化性能；需要对少数对象特别定义行为时可以传递行为lambda

碰撞检测采用“粗判”（距离与碰撞半径判定）+细判（离散帧的连线连续碰撞检测）多级检测方式

算法中只涉及加减乘除以及向量点乘操作

**模块化游戏内对象**

对象本身不持有方法，方法写在Behavior中

对象根据需要绑定对应的Behavior

**脚本设计游戏内容**

现在各种方法仍需要写在.cpp文件中

脚本中存有对象的基本配置信息，同时包含对象间的上下级关系

在游戏开始时就完成所有对象的递归式创建、绑定上下级

**保存游戏回放**

游戏运行不依赖真实时间，而是在固定的逻辑帧进行固定的步进

使用记录随机种子+输入，重新运行游戏的方式进行游戏回放

直接使用二进制记录游戏数据，空间利用精确到bit，大幅压缩回放文件体积

**逻辑与渲染分离**

在逻辑帧运行时接收输入，更新游戏状态

逻辑帧与逻辑帧之间计算出若干中间帧用于渲染保证视觉流畅

目前的帧率限制手段首先保证逻辑帧率及逻辑帧时长稳定，优先保证稳定的输入采样频率以及更小的操控延迟

**引擎，DLL插件式内容与Lua声明式编排/配置**

引擎提供游戏运行环境，并提供各种内容开发必须的接口

DLL 插件获得引擎提供的接口和资源完成内容设计

引擎与 DLL 共同单向依赖 SDK ，SDK 提供接口形式、公共基类与基本工具。上文提到的“ DLL 插件获得引擎提供的接口和资源”均为句柄

Lua 通过声明式编排/配置调整参数、顺序、范围等，提供选择与组合的能力

---

## 项目开发环境

- 操作系统：Windows 10 / 11
- 编译器：MinGW-w64（支持 C++20）
- IDE：Visual Studio Code
- C++ 标准：C++20

---

## 项目依赖库

- **SFML 3.0.2**
  - sfml-graphics
  - sfml-window
  - sfml-system
- **Lua 5.4**
  - Lua 头文件与 `liblua.dll.a`
- **sol2**
  - header-only，已随项目放置在 `include/sol/` 中，无需额外安装

确保安装 SFML 与 Lua，并在 CMake 中配置好对应的 include/lib 路径。

---

## 项目编译方式

使用 CMake 进行构建和编译：

**务必检查修改 CMakeLists.txt 中设置的依赖库路径为自己安装的路径！**

- `CMAKE_PREFIX_PATH`
- `SFML_DIR`
- `LUA_INCLUDE_DIR` 与 `LUA_LIBRARY`

**要求CMake ≥ 3.20，支持 C++20 的编译器（MinGW / MSVC），支持SFML 3.0.2**

此外，MinGW 下 CMake 已自动启用 `-Wa,-mbig-obj`，因为Lua/sol2 的模板注册代码较多，单个编译单元容易超出 PE/COFF 的 section 数量限制，启用大对象格式可避免由此产生的链接异常


创建构建目录与生成构建文件
```bash
mkdir build
cd build
cmake ..
```


编译
```bash
cmake --build .
```

`main.exe` 将生成于项目根目录，`Content.dll` 将生成于 `content/bin/`。

--- 

## 运行方式

编译成功后，在根目录运行生成的可执行文件(可以直接双击main.exe)
./main.exe

程序使用相对路径读取 `assets/`、`lua_files/`、`replay/`，请确保从项目根目录运行，并保证这些目录存在。

---

## 操作说明

主菜单
- Up / Down： 选择按钮
- Z： 确定
- X / Esc： 选择“Quit”按钮

Replay回放播放时
- LCtrl： 2倍速播放回放
- LShift： 0.25倍速播放回放

Manual说明书页
- Up / Down： 翻页
- X / Esc： 返回上一级菜单

游戏内
- Up / Down / Left / Right: 自机移动
- LShift: 按下时低速移动并显示判定点
- Z: 射击
- X: 使用bomb
- Esc：游戏暂停

暂停页面/游戏结束页面/回放结束页面
- Up / Down： 选择按钮
- Z： 确定
- X / Esc： 选择最后一个按钮

Replay回放保存及读取页面
- Up / Down： 选择回放槽位
- Z： 读取选中的回放（读取回放时）/ 进入回放命名（保存回放时）
- 保存回放命名时 Up / Down / Left / Right:  虚拟键盘按键选择
- 保存回放命名时 Z： 输入所选字符。选中右下角End时保存回放
- 保存回放命名时 X / Esc： 返回回放槽位选择
- X / Esc： 取消/返回上一级菜单

Option设置页面
- Up / Down： 选择设置选项
- Z： 修改设置项状态/确定
- X： 选中“保存并退出”按钮
- Esc： 返回上一级菜单（不保存设置修改）

Ending剧情页面
- Z：下一句对话。最后一句对话后将自动退出

---

## 内容开发说明，如何用SDK编写一个外部行为

content内的dll源码可作为编写示例

**1）继承 `EngineBehavior`，实现 `update()`**

```cpp
// content/include/MyBehavior.h
#pragma once
#include "sdk/EngineBehavior.h"
#include "sdk/EngineBulletConfig.h"

class MyBehavior : public EngineBehavior
{
private:
    EngineBulletConfig bulletconfig_;

public:
    MyBehavior(EngineResource resource, EngineRunTimeAPI api)
        : EngineBehavior(resource, api),
          bulletconfig_(api.getAssetResource(resource.resource_, "bullet_sheet"))
    {
        // 填写子弹参数
    }

    void update() override
    {
        // 使用 api_.createBullet(...) / api_.getRandomNum(...) 等
    }

    // 声明为static，表示这个只是这一类的注册函数，与具体的对象无关
    static void registerBehavior(const EngineRegisterAPI* engineAPI);
};

// 自身的创建函数，见下一标题
EngineBehavior* createMyBehavior(EngineResource resource, EngineRunTimeAPI api,
const sol::table& table);
// 自身的销毁函数，见下一标题
void destroyMyBehavior(EngineBehavior* behavior);
```

**2）实现创建/销毁函数和注册函数（后续将注册）**

```cpp
void MyBehavior::registerBehavior(const EngineRegisterAPI* engineAPI)
{
    engineAPI->registerBehavior_(engineAPI->scriptloader_, "MyBehavior",
                                 createMyBehavior, destroyMyBehavior);
}

EngineBehavior* createMyBehavior(EngineResource resource, EngineRunTimeAPI api,
                                 const sol::table& table)
{
    return new MyBehavior(resource, api);
}

void destroyMyBehavior(EngineBehavior* behavior)
{
    delete behavior;
}
```

> 因为行为对象在 DLL 内 `new`也就必须由 DLL 提供的 `destroy` 释放，跨模块 `delete` 会导致释放的位置错误。

**3）导出 `getContentAPI`**

```cpp
#include "sdk/ContentAPI.h"
#include "MyBehavior.h"

static void registerAll(const EngineRegisterAPI* engineAPI)
{
    MyBehavior::registerBehavior(engineAPI);
}

extern "C" __declspec(dllexport)
const ContentAPI* getContentAPI()
{
    static ContentAPI api;
    api.registerBehavior_ = registerAll;
    return &api;
}
```

**4）在 Lua 声明中接入**

`lua_files/dlls.lua`：

```lua
dll =
{
    "content/bin/Content.dll"
}
```

`lua_files/assets.lua`（内容用名字取贴图）：

```lua
assettable =
{
    {
        name = "bullet_sheet",
        path = "assets/textures/sheets/bullet_sheet.png"
    }
}
```

`lua_files/phases.lua`（把 DLL 行为编排进符卡）：

```lua
behaviortable =
{
    { type = "MyBehavior" },
    { type = "ScoreDrop1", dropconfig = { droptype = "Score", dropnum = 10 } }
}
```

**重要的内容 DLL 接口协议**

- 每个内容 DLL 都必须提供接口结构体导出函数

```cpp
extern "C" __declspec(dllexport)
const ContentAPI* getContentAPI();
```

- 内容编写通过继承SDK中的基类行为重写虚函数完成。使用引擎接口时注意传递正确的句柄（目前没有防炸）。派生类需要提供自身的销毁函数、创建函数，以及静态的自身注册函数。

```cpp
// content/include/MyBehavior.h
#pragma once
#include "sdk/EngineBehavior.h"
#include "sdk/EngineBulletConfig.h"

class MyBehavior : public EngineBehavior
{
private:
    EngineBulletConfig bulletconfig_;

public:
    MyBehavior(EngineResource resource, EngineRunTimeAPI api)
        : EngineBehavior(resource, api),
          bulletconfig_(api.getAssetResource(resource.resource_, "bullet_sheet"))
    {
        // 填写子弹参数
    }

    void update() override
    {
        // 使用 api_.createBullet(...) / api_.getRandomNum(...) 等
    }

    static void registerBehavior(const EngineRegisterAPI* engineAPI);
};

EngineBehavior* createMyBehavior(EngineResource resource, EngineRunTimeAPI api,
                                 const sol::table& table);
void destroyMyBehavior(EngineBehavior* behavior);
```

## 项目结构

```
root/
├─ .vscode/                     # VS Code 配置
├─ assets/                      # 游戏资源（不进版本库）
│  ├─ fonts/
│  ├─ shaders/
│  └─ textures/
│
├─ include/
│  ├─ engine/                   # 引擎内部头文件（内容 DLL 不应包含）
│  │  ├─ basicstates/           # 基础状态类
│  │  ├─ batch/                 # 弹幕批管理
│  │  ├─ behaviors/             # 引擎内置行为与 DllBehavior 包装
│  │  ├─ bullets/               # 子弹类型
│  │  ├─ collision/             # 碰撞检测
│  │  ├─ core/                  # Application / StateStack / Lua / 帧率 / 性能
│  │  ├─ dll_port/              # DLL 与资源表加载、SDK 配置转换
│  │  ├─ effects/               # 特效
│  │  ├─ enemies/               # 敌人
│  │  ├─ entities/              # 实体（玩家、子弹、Boss、掉落物等）
│  │  ├─ manager/               # 各类 Manager、Factory、CollisionSystem、ScriptLoader
│  │  ├─ mathematics/           # 数学工具与 FPS_Monitor
│  │  ├─ overlays/              # 演出效果与转场
│  │  ├─ packages/              # 配置与运行时信息包（Resource、YellowPage、AssetsResource 等）
│  │  ├─ phases/                # 阶段与符卡流程
│  │  ├─ states/                # 各级页面（菜单、设置、回放、游戏页等）
│  │  └─ ui/                    # UI（Button、Switch、KeyBoard、NumLine 等）
│  │
│  ├─ sdk/                      # 外部内容可依赖的 SDK
│  │  ├─ ContentAPI.h           # DLL 导出协议
│  │  ├─ EngineBehavior.h       # 内容行为基类
│  │  ├─ EngineBulletConfig.h
│  │  ├─ EngineEffectConfig.h
│  │  ├─ EngineBatchConfig.h
│  │  ├─ EngineMathematics.h
│  │  └─ tools/Clock.h
│  │
│  └─ sol/                      # sol2（header-only）
│
├─ src/
│  ├─ engine/                   # 与 include/engine 一一对应的实现
│  │  └─ main.cpp               # 程序入口
│  └─ sdk/                      # SDK 实现（引擎与内容共同编译）
│
├─ content/                     # 外部内容模块
│  ├─ include/                  # 内容头文件（DLLSpells.h 等）
│  ├─ src/                      # 内容实现（Content.cpp、DLLSpells.cpp）
│  └─ bin/                      # 构建产物 Content.dll（不进版本库）
│
├─ lua_files/                   # 声明、配置与存档
│  ├─ setting.lua               # 设置项
│  ├─ save.lua                  # 最高分与通关状态
│  ├─ debug.lua                 # 调试开关
│  ├─ manual.lua                # 说明书文本
│  ├─ endstory.lua              # 剧情文本
│  ├─ phases.lua                # 道中 / Boss / 符卡流程编排
│  ├─ assets.lua                # 贴图名字与路径注册表
│  └─ dlls.lua                  # 内容 DLL 列表
│
├─ replay/                      # 回放文件（不进版本库）
├─ build/                       # CMake 构建目录（不进版本库）
├─ CMakeLists.txt               # 构建配置（main + Content 两个目标）
├─ README.md                    # 旧版说明文档
├─ README2.md                   # 本版说明文档
└─ main.exe                     # 编译生成的可执行文件
```
