# OverCooked（限时餐厅）

《程序设计范式》课程项目  
作者：曾睿（学号：2553905）  
技术栈：C++ / Cocos2d-x 4.0

## 项目简介

本项目以限时餐厅为业务场景，练习 C++ 面向对象设计：把角色、可携带物、加工台、食材箱、出餐口、订单和关卡数据划分为不同职责的类，并处理继承、多态、组合、对象生命周期和游戏流程控制。

本文档只说明如何构建、运行、操作以及代码放在哪里；类设计和设计取舍见[设计文档](设计文档.md)。

## 运行环境

- Windows
- Visual Studio 2026（CMake 生成器：`Visual Studio 18 2026`）
- Win32 平台，Debug 配置
- Cocos2d-x 4.0
- CMake 3.6 以上

Cocos2d-x 引擎不在本仓库中，需要在本机准备一份 Cocos2d-x 4.0。

## 构建与运行

### 1. 修改引擎路径

打开 [CMakeLists.txt](CMakeLists.txt)，找到：

```cmake
set(COCOS2DX_ROOT_PATH "C:/Users/14425/Downloads/cocos2d-x-4.0/cocos2d-x-4.0")
```

把它改为本机 Cocos2d-x 4.0 的根目录。

### 2. 配置 CMake

在项目根目录执行：

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A Win32
```

如果本机 Visual Studio 版本不同，请把生成器名称换成对应版本，例如 `Visual Studio 17 2022`。

如果 `cmake` 不在 PowerShell 的 PATH 中，请在 Visual Studio 的 Developer PowerShell 中执行，或者直接调用 Visual Studio 自带的 `cmake.exe`。

### 3. 编译

```powershell
cmake --build build --config Debug --target OverCooked --parallel
```

### 4. 运行

```powershell
.\build\bin\OverCooked\Debug\OverCooked.exe
```

CMake 在构建时会把 `Resources` 复制到可执行文件同目录下。

## 操作

| 按键 | 功能 |
|---|---|
| `1` / `2` | 在菜单中选择第一关 / 第二关 |
| `W` `A` `S` `D` 或方向键 | 移动角色 |
| `E` | 与当前格子上的物体交互（取料、拿起/放下、加工、装盘、出餐） |
| `P` | 暂停 / 恢复 |
| `R` | 重新开始当前关卡 |
| `M` | 返回菜单 |

角色与食材箱、加工台、出餐口在同一格时按 `E` 交互。

## 功能概览

- 食材：番茄、生菜、面包；
- 加工台：切菜台、加热台、装盘台；
- 菜品：沙拉、番茄吐司、生菜吐司；
- 同时等待多个订单，每个订单有独立倒计时；
- 正确出餐加分，错误菜品、食材烧焦和订单超时会显示提示；
- 两张地图和关卡选择；
- 暂停、重开和结算界面。

## 项目结构

```text
Classes/
  AppDelegate.*        应用入口，启动菜单
  menu_scene.*         菜单和关卡选择
  game_scene.*         主场景控制器：输入、对象协调、HUD、暂停/重开/结算
  item.*               Item 抽象基类
  ingredient.*         Ingredient：食材类型和加工状态
  dish.*               Dish：菜品和配方匹配
  role.*               Role：角色与手持物品
  station.*            Station：切、加热、装盘
  ingredient_crate.*   食材箱
  serving_window.*     出餐口
  order.*              Order：单个订单
  order_manager.*      OrderManager：订单集合、计时和计分
  level_data.*         关卡布局数据
  grid_config.h        地图网格常量
Resources/             资源文件
CMakeLists.txt         CMake 构建脚本
设计文档.md/.docx/.pdf  面向对象设计文档
```

## 文档

- [设计文档（Markdown）](设计文档.md)
- [设计文档（PDF）](设计文档.pdf)
- [设计文档（Word）](设计文档.docx)

设计文档包含类职责、UML 类图、继承与多态、组合与生命周期、C++ 特性、关键交互时序和设计取舍。

## 验证

当前通过运行游戏进行功能验证：菜单选关、取料、切菜、加热、装盘、出餐、订单超时、暂停/恢复、重开、结算以及两张地图。对象不变量和建议测试点见设计文档第 10 节。

## AI 使用说明

开发过程中使用 AI 编程助手作为设计讨论、接口建议、局部代码示例、错误定位、代码审查和文档草稿辅助；项目源代码由作者输入、修改、运行验证并提交。AI 参与的具体文件或模块见设计文档第 11 节。与 AI 的相关对话记录由作者从对话工具导出，作为单独附件随最终提交材料提交。
