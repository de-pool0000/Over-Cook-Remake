/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

// 【文件说明】这是游戏的场景类。引擎只会运行 Scene（场景），所以我们要写一个
// 继承 Scene 的 GameScene。下面带【讲解】的注释是专门讲“以前没学过的语法”的，
// 你看懂后可以删掉；普通注释是代码提示，建议保留。

#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__
// 【讲解·头文件保护】上面的 #ifndef + #define 和文件末尾的 #endif 是一组开关：
// 第一次包含本文件时，__GAME_SCENE_H__ 还没定义，于是定义它并读后面的内容；
// 第二次再包含时条件为假，整段跳过。这样可以防止 GameScene 被重复定义。
// 宏名可以自己取，只要不和别的头文件重名即可；这三行不是 C++ 语句，所以没有分号。

#include "cocos2d.h"

// 【讲解·继承】冒号后面的 cocos2d::Scene 是基类（父类），GameScene 是派生类（子类）。
// 读作：“GameScene 是一种 Scene”（is-a 关系）。
//   1) GameScene 自动拥有 Scene 的 public/protected 成员函数（例如 addChild、setPosition）；
//   2) GameScene 的对象可以当成 Scene 使用，例如 createScene() 可以返回 Scene*；
//   3) Scene 中的 virtual 函数（比如 init）可以被 GameScene 重写，引擎会调用到我们这一份。
// 为什么这里必须继承：Cocos 的 Director::runWithScene(Scene*) 只接受 Scene 指针，
// 不继承 Scene 的类没法交给引擎运行。
// 最常用法：继承引擎类，然后重写它的生命周期函数（init、onEnter、update 等）。
// 注意区分：GameScene “是一个” Scene 用继承；GameScene “有一个” Role/地图 用成员变量。
class GameScene : public cocos2d::Scene
{
public:
    // 【讲解·static 成员函数】static 成员函数属于“类”本身，不属于某个具体对象。
    // 调用时写 GameScene::createScene()，不用先创建 GameScene 对象。
    // 返回 Scene* 是指针；虽然实际返回的是 GameScene 对象，但用基类指针接收它，
    // 这是继承最常见的用法之一（后面学多态时还会遇到）。
    static cocos2d::Scene* createScene();

    // 【讲解·virtual + override】virtual 表示“这个函数允许子类重写”；Scene 的基类
    // Node 中 init() 是虚函数，引擎在创建场景时会调用它，GameScene 重写后执行的就是我们这份。
    // override 让编译器检查“确实在重写基类虚函数”：函数名或参数写错会直接编译报错，
    // 而不会悄悄变成另一个普通函数。重写虚函数时建议都加上 override。
    virtual bool init() override;

    // 旧 HelloWorld 示例的关闭按钮回调。等你做地图时，这个按钮和函数会删掉。
    // 回调：由引擎在某个时机（这里是按钮被点击时）反过来调用你提供的函数。
    void menuCloseCallback(cocos2d::Ref* pSender);

    // 【讲解·宏】CREATE_FUNC(GameScene) 是引擎提供的宏（编译前会展开成一段代码），
    // 它会帮我们生成一个静态函数 GameScene::create()：
    //   new 一个 GameScene 对象 -> 调用它的 init() -> 成功就把指针返回，失败返回 nullptr。
    // 所以 game_scene.cpp 里可以直接写 GameScene::create()。
    // 宏不是函数，但这里照模板写分号即可。
    CREATE_FUNC(GameScene);
};

#endif // __GAME_SCENE_H__
