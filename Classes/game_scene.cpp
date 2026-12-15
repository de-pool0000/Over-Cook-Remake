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

// 【文件说明】这里实现 game_scene.h 里声明的函数。
// 现在文件里还是引擎生成的 HelloWorld 示例（关闭按钮 + 一张图片）；
// 你接下来的任务是把 init() 里的内容换成一个 12×8 地图和一个厨师。
// 带【讲解】的注释专门解释以前没学过的语法，看懂后可以删掉。

#include "game_scene.h"

// 【讲解】USING_NS_CC; 是 Cocos 提供的宏，展开后就是 using namespace cocos2d;
// 这样下面可以写 Scene、Director、Sprite，而不用写 cocos2d::Scene 这种前缀。
// 它放在 .cpp 里而不是 .h 里，是为了不把“using namespace”传染给所有包含头文件的文件。
USING_NS_CC;

// 【讲解】createScene 是 GameScene 的静态成员函数（类本身就能调用）。
// GameScene::create() 是 CREATE_FUNC(GameScene) 自动生成的：
// 它会 new 一个 GameScene、调用 init()。这里的函数名、返回类型必须和头文件声明一致。
Scene* GameScene::createScene()
{
    return GameScene::create();
}

// 【讲解·文件级 static】这里的 static 加在普通函数前面，和类里的 static 成员函数不同。
// 它表示这个函数只在当前 .cpp 文件内可见，别的 .cpp 文件调不到它。
// 这个函数只在图片加载失败时打印错误，不属于游戏逻辑。
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in game_scene.cpp\n");
}

// 【讲解】引擎在创建场景时会调用 init()。我们在 GameScene 里重写了它，
// 所以引擎实际执行的是这里这一份。等会儿把旧示例内容换成地图和厨师，就是在这个函数里做。
bool GameScene::init()
{
    // 【讲解·调用基类函数】因为 GameScene 继承自 Scene，所以要先调用基类的 Scene::init()
    // 完成场景本体初始化。如果它失败了，就返回 false，后面的代码不能继续执行。
    // 函数名前面的 Scene:: 是作用域运算符，表示“明确调用基类 Scene 的那一份 init”。
    if (!Scene::init())
    {
        return false;
    }

    // 【讲解·auto】auto 让编译器根据等号右边的表达式，自动推断左边变量的类型。
    // Director::getInstance()->getVisibleSize() 的返回类型是 cocos2d::Size，
    // 所以这里 visibleSize 的真实类型就是 cocos2d::Size；它等价于：
    //   cocos2d::Size visibleSize = Director::getInstance()->getVisibleSize();
    // 用 auto 只是不想写这么长的类型名。auto 不是“运行时任意类型”，编译时类型已经确定，
    // 也没有额外运行开销。注意：auto 必须初始化；直接写 auto x = 得到一份拷贝，
    // 如果要引用要写 auto&，如果要指针要写 auto*。
    // Director 是引擎的“导演”对象，全游戏只有一个（单例）：
    // 用 Director::getInstance() 取出它，再用 -> 调用它的成员函数。
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 下面第 2 部分是旧 HelloWorld 示例的关闭按钮。你写地图时可以把整段删掉。

    // 添加一个用 "X" 图片做的菜单项，点击后退出程序；你可以修改它。
    // 【讲解·回调】CC_CALLBACK_1 是引擎宏：把“对象 this”和成员函数
    // GameScene::menuCloseCallback 绑定成一个可调用的回调函数。按钮被点击时，
    // 引擎就会调用它，并把菜单项自己作为参数传进来。末尾的 1 表示回调接收 1 个参数。
    // （展开后底层用了 std::bind，现在不用深究，知道“按钮点击 -> 调用哪个函数”即可。）
    // create 返回的是指针，所以后面用 closeItem-> 访问它的成员函数。
    // 【讲解·Cocos 对象内存】Cocos 的节点对象内部带引用计数，create 出来的对象通常由
    // 自动释放池和父节点管理；addChild 之后由场景持有，一般不需要自己 delete。
    // 这和普通 C++ 里“new 出来的对象要自己 delete”的写法不同，是引擎帮你管理了。
    auto closeItem = MenuItemImage::create(
                                           "CloseNormal.png",
                                           "CloseSelected.png",
                                           CC_CALLBACK_1(GameScene::menuCloseCallback, this));

    if (closeItem == nullptr ||
        closeItem->getContentSize().width <= 0 ||
        closeItem->getContentSize().height <= 0)
    {
        problemLoading("'CloseNormal.png' and 'CloseSelected.png'");
    }
    else
    {
        float x = origin.x + visibleSize.width - closeItem->getContentSize().width/2;
        float y = origin.y + closeItem->getContentSize().height/2;
        closeItem->setPosition(Vec2(x,y));
    }

    // 创建菜单并把关闭按钮放进去。
    // Menu::create(closeItem, NULL) 是一个可变参数函数，最后要用空指针结尾；
    // NULL 是 C 语言里的空指针写法，现在 C++ 更推荐写 nullptr（效果一样）。
    auto menu = Menu::create(closeItem, NULL);
    menu->setPosition(Vec2::ZERO);
    // 【讲解】this 指向“当前这个 GameScene 对象”，用 this-> 调用它的成员函数。
    // addChild 是 GameScene 从 Node 继承来的函数，作用是把 menu 挂到当前场景的节点树上；
    // 第二个参数 1 是 Z 顺序：值越大，绘制得越靠上层。
    this->addChild(menu, 1);

    // 下面第 3 部分也是旧示例：一个 Hello World 文字和一张 HelloWorld 图片。

    // 添加显示 "Hello World" 的标签（文字）。
    auto label = Label::createWithTTF("Hello World", "fonts/Marker Felt.ttf", 24);
    if (label == nullptr)
    {
        problemLoading("'fonts/Marker Felt.ttf'");
    }
    else
    {
        // 把标签放在屏幕上方中间。
        label->setPosition(Vec2(origin.x + visibleSize.width/2,
                                origin.y + visibleSize.height - label->getContentSize().height));
        // 把标签作为子节点加入当前场景。
        this->addChild(label, 1);
    }

    // 添加 "HelloWorld" 启动图片。
    auto sprite = Sprite::create("HelloWorld.png");
    if (sprite == nullptr)
    {
        problemLoading("'HelloWorld.png'");
    }
    else
    {
        // 把图片放在屏幕正中间。
        sprite->setPosition(Vec2(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));
        // 把图片作为子节点加入当前场景；0 表示放在较底层。
        this->addChild(sprite, 0);
    }
    return true;
}


// 旧示例的关闭按钮回调：点击后退出游戏。
void GameScene::menuCloseCallback(Ref* pSender)
{
    // 关闭这个 Cocos 场景并退出程序。
    Director::getInstance()->end();

    /* 如果是在 iOS 上想返回原生界面而不退出程序，不要用上面的 end()，
       而是要在 RootViewController.mm 里触发自定义事件（我们只做 Windows，这段可以忽略）。
    */
    // EventCustom customEndEvent("game_scene_close_event");
    // _eventDispatcher->dispatchEvent(&customEndEvent);
}
