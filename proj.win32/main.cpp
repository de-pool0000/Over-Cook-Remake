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

// 【文件说明】Windows 版程序的入口（相当于控制台程序的 main 函数）。
// 它只负责创建 AppDelegate 对象并启动引擎；你不用修改这里。

#include "main.h"
#include "AppDelegate.h"
#include "cocos2d.h"

USING_NS_CC;

// 【讲解】Windows 图形界面的入口函数（_tWinMain 是 Windows 的 main）。
// 你不需要理解 HINSTANCE、WINAPI 这些 Windows 专用类型，它们由系统传入。
int WINAPI _tWinMain(HINSTANCE hInstance,
                       HINSTANCE hPrevInstance,
                       LPTSTR    lpCmdLine,
                       int       nCmdShow)
{
    // 这两个宏告诉编译器“这两个参数暂时没用到”，避免未使用参数的警告。
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // 创建应用程序对象。
    // 【讲解】AppDelegate 的基类是 Application；在栈上创建这个对象后，
    // Application::getInstance() 就能取到引擎的应用程序单例，run() 会进入主循环，
    // 并触发 AppDelegate 的 applicationDidFinishLaunching() 等回调。
    AppDelegate app;
    return Application::getInstance()->run();
}
