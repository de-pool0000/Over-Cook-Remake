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

// 【文件说明】这是引擎的启动代码，负责“创建窗口 -> 设置分辨率 -> 创建 GameScene -> 运行”。
// 你暂时不用修改这个文件；游戏内容都在 game_scene.cpp 里写。
// 下面只解释你会遇到的关键语法，其余英文注释已译成中文。

#include "AppDelegate.h"
#include "game_scene.h"

// 想要使用音频引擎时，把下面这行的注释去掉，改成 #define USE_AUDIO_ENGINE 1。
// 【讲解·条件编译】#if 是预处理指令：在真正编译前判断条件。现在 USE_AUDIO_ENGINE 没有定义，
// 编译器会把它当成 0，所以下面到 #endif 之间的代码不会被编译。
// #else 表示“否则”；#endif 表示这段条件编译结束。
// #define USE_AUDIO_ENGINE 1

#if USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#endif

USING_NS_CC;

// 【讲解·文件级 static 变量】这三个变量前的 static 表示它们只在当前 .cpp 文件内可见，
// 其他 .cpp 文件无法访问它们。设计分辨率是游戏内部的坐标尺寸，后面两个用于高清屏适配。
static cocos2d::Size designResolutionSize = cocos2d::Size(960, 640);
static cocos2d::Size smallResolutionSize = cocos2d::Size(960, 640);
static cocos2d::Size mediumResolutionSize = cocos2d::Size(1920, 1280);
static cocos2d::Size largeResolutionSize = cocos2d::Size(3840, 2560);

// 构造函数和析构函数由引擎自动调用，这里暂时没有要做的初始化。
AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate() 
{
#if USE_AUDIO_ENGINE
    AudioEngine::end();
#endif
}

// 如果你想改 OpenGL 上下文（显卡绘图相关的设置），可以改 glContextAttrs；
// 它会影响所有平台。
void AppDelegate::initGLContextAttrs()
{
    // 设置 OpenGL 上下文属性：红、绿、蓝、透明的位数，深度，模板，多重采样数量。
    // 【讲解】花括号 {8, 8, 8, 8, 24, 8, 0} 是按成员顺序给这个结构体的各个字段赋初值。
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};

    GLView::setGLContextAttrs(glContextAttrs);
}

// 如果你要用包管理器安装更多包，不要修改或删除这个函数。
// 【讲解】文件级 static 函数，只在当前 .cpp 文件内可见，作用同上。
static int register_all_packages()
{
    return 0; // 包管理器的标志位（现在没有安装额外包）
}

// 【讲解】引擎在程序启动完成时调用这个函数。整个启动流程都在这里安排。
bool AppDelegate::applicationDidFinishLaunching() {
    // 初始化导演。Director 是引擎的“导演”对象，全游戏只有一个（单例），
    // Director::getInstance() 用来取出这个唯一对象；auto 自动推断它的类型是指针。
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();

    // 【讲解】指针可以直接当条件用：nullptr（空指针）为假，非空指针为真。
    // 这里表示“如果还没有创建 OpenGL 窗口，就创建一个”。
    if(!glview) {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32) || (CC_TARGET_PLATFORM == CC_PLATFORM_MAC) || (CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
        // 【讲解·条件编译】预处理阶段按平台选代码：Windows/Mac/Linux 用固定大小的创建函数，
        // 手机平台用另一个创建函数。编译时只会保留符合当前平台的一支。
        // 这里创建标题为 "OverCooked"、初始大小 960×640 的窗口。
        glview = GLViewImpl::createWithRect("OverCooked", cocos2d::Rect(0, 0, designResolutionSize.width, designResolutionSize.height));
#else
        glview = GLViewImpl::create("OverCooked");
#endif
        director->setOpenGLView(glview);
    }

    // 打开左下角的 FPS 等调试信息显示（最终发布时可以关掉）。
    director->setDisplayStats(true);

    // 设置每一帧的时间间隔，默认是 1.0/60；这里设置成约 60 帧每秒。
    director->setAnimationInterval(1.0f / 60);

    // 设置设计分辨率：游戏内部按 960×640 的坐标来布局，实际窗口大小由引擎按策略缩放。
    glview->setDesignResolutionSize(designResolutionSize.width, designResolutionSize.height, ResolutionPolicy::NO_BORDER);
    // 取得当前窗口实际大小。
    auto frameSize = glview->getFrameSize();
    // 如果窗口高度大于中等分辨率的高度，就按大分辨率的比例放大。
    // 【讲解】MIN(...) 是取两个值中较小的那一个（引擎/系统提供的宏）。
    if (frameSize.height > mediumResolutionSize.height)
    {        
        director->setContentScaleFactor(MIN(largeResolutionSize.height/designResolutionSize.height, largeResolutionSize.width/designResolutionSize.width));
    }
    // 如果窗口高度大于小分辨率的高度，就按中等分辨率的比例放大。
    else if (frameSize.height > smallResolutionSize.height)
    {        
        director->setContentScaleFactor(MIN(mediumResolutionSize.height/designResolutionSize.height, mediumResolutionSize.width/designResolutionSize.width));
    }
    // 否则按小分辨率的比例放大。
    else
    {        
        director->setContentScaleFactor(MIN(smallResolutionSize.height/designResolutionSize.height, smallResolutionSize.width/designResolutionSize.width));
    }

    register_all_packages();

    // 创建一个场景，这个场景会被自动管理内存。
    // GameScene::createScene() 返回的是 Scene*（基类指针），实际对象是 GameScene。
    auto scene = GameScene::createScene();

    // 把场景交给导演运行：显示窗口并进入游戏主循环。
    director->runWithScene(scene);

    return true;
}

// 当应用变为不活跃时调用（例如收到电话或其他程序切到前台）。
void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();

#if USE_AUDIO_ENGINE
    AudioEngine::pauseAll();
#endif
}

// 当应用重新回到前台时调用。
void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();

#if USE_AUDIO_ENGINE
    AudioEngine::resumeAll();
#endif
}
