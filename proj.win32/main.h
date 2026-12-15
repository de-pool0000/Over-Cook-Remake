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

// 【文件说明】Windows 入口需要的头文件集合。这是引擎模板自带的，不用改。
// 【讲解】下面这两行和文件末尾的 #endif 是头文件保护，防止本文件被重复包含。
#ifndef __MAIN_H__
#define __MAIN_H__

// 【讲解】让 windows.h 只包含常用的部分，减少编译时间，并避免一些名字冲突。
#define WIN32_LEAN_AND_MEAN             // 从 Windows 头文件中排除较少使用的部分

// Windows 系统头文件：
#include <windows.h>
#include <tchar.h>

// C 运行时库头文件
#include "platform/CCStdC.h"

#endif    // __MAIN_H__
