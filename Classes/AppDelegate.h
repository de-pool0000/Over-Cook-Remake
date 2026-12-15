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

// 【文件说明】这是引擎的启动模板，不是你要学的重点；目前你只需要知道：
// 它负责在程序启动时创建窗口、设置分辨率、创建 GameScene、让游戏跑起来。
// 你写的游戏代码主要放在 game_scene.h / game_scene.cpp。

#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "cocos2d.h"

/**
 * 【讲解·继承】AppDelegate 继承自 cocos2d::Application，是“一种 Application”，
 * 引擎会通过 Application 里定义的几个虚函数来通知它“程序启动了/进入后台了/回到前台了”。
 * 这里的 private 继承表示：这些基类成员在 AppDelegate 内部仍可用，但外部不能把
 * AppDelegate 直接当成 Application 用；它是引擎模板的启动写法，暂时不用模仿。
 * （Cocos 模板里这样写是启动机制的需要；你后面自己写的工位继承会用 public 继承。）
 */
class  AppDelegate : private cocos2d::Application
{
public:
    AppDelegate();

    // 【讲解】析构函数：对象销毁时自动调用；前面的 virtual 表示如果通过基类指针删除对象，
    // 也能调用到正确的派生类析构函数。这里继承自引擎的 Application，所以也写成 virtual。
    virtual ~AppDelegate();

    // 这几个 virtual 函数都是重写基类 Application 的虚函数，由引擎在对应时机调用。
    // 它们不用你手动调用；你只要知道引擎会叫它们即可。
    virtual void initGLContextAttrs();

    /**
     * 【引擎回调】程序启动完成时会调用这里：
     * 在这里创建导演、窗口、分辨率，并决定第一个运行哪个场景。
     * @return true   初始化成功，程序继续运行。
     * @return false  初始化失败，程序退出。
     */
    virtual bool applicationDidFinishLaunching();

    /**
     * 【引擎回调】程序进入后台时调用（比如切到别的窗口）。
     */
    virtual void applicationDidEnterBackground();

    /**
     * 【引擎回调】程序重新回到前台时调用。
     */
    virtual void applicationWillEnterForeground();
};

#endif // _APP_DELEGATE_H_
