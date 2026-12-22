#/****************************************************************************
# Copyright (c) 2013-2014 cocos2d-x.org
# Copyright (c) 2015-2017 Chukong Technologies Inc.
#
# http://www.cocos2d-x.org
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:

# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.

# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
# ****************************************************************************/

# 【文件说明】这是构建脚本（CMake），负责告诉编译器：引擎在哪里、要编译哪些 .cpp、
# 资源放在哪里。它已经由我配好，你不需要学 CMake；你主要改 Classes 目录里的 C++ 代码。
# 说明文字我都翻成了中文，方便你看；许可证原文必须保留。

cmake_minimum_required(VERSION 3.6)

# 生成的可执行文件名字叫 OverCooked（在 build\bin\OverCooked\Debug 下）。
set(APP_NAME OverCooked)

project(${APP_NAME})

if(XCODE)
    if(NOT DEFINED CMAKE_XCODE_ATTRIBUTE_IPHONEOS_DEPLOYMENT_TARGET)
        SET (CMAKE_XCODE_ATTRIBUTE_IPHONEOS_DEPLOYMENT_TARGET 8.0)
    endif()
endif()

# 这一行在本项目中为真（没有定义 BUILD_ENGINE_DONE），所以会加载引擎。
# （引擎模板里保留了一句“用于测试把示例工程当根工程”的说明。）
if(NOT DEFINED BUILD_ENGINE_DONE) # 测试把 HelloCpp 当作根工程
    # 本机 Cocos2d-x 引擎所在目录；换电脑时要改这里。
    set(COCOS2DX_ROOT_PATH "C:/Users/14425/Downloads/cocos2d-x-4.0/cocos2d-x-4.0")
    set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

    include(CocosBuildSet)
    add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)
endif()

# 记录源文件、头文件、资源...
set(GAME_SOURCE)
set(GAME_HEADER)

set(GAME_RES_FOLDER
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
    )
if(APPLE OR WINDOWS)
    cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})
endif()

# 添加跨平台的源文件和头文件。
# 以后你每新增一个 .cpp/.h，都要把文件加到这个列表里（这部分交给我做即可，不用你记）。
list(APPEND GAME_SOURCE
     Classes/AppDelegate.cpp
     Classes/game_scene.cpp
     Classes/role.cpp
     Classes/ingredient.cpp
     Classes/station.cpp
     Classes/item.cpp
     Classes/dish.cpp
     Classes/ingredient_crate.cpp
     Classes/order.cpp
     Classes/order_manager.cpp
     Classes/serving_window.cpp
     Classes/menu_scene.cpp
     Classes/level_data.cpp
     )
list(APPEND GAME_HEADER
     Classes/AppDelegate.h
     Classes/game_scene.h
     Classes/grid_config.h
     Classes/role.h
     Classes/ingredient.h
     Classes/station.h
     Classes/item.h
     Classes/dish.h
     Classes/ingredient_crate.h
     Classes/order.h
     Classes/order_manager.h
     Classes/serving_window.h
     Classes/menu_scene.h
     Classes/level_data.h
     )

if(ANDROID)
    # 把 APP_NAME 改成共享库的名字，它的值取决于 AndroidManifest.xml
    set(APP_NAME MyGame)
    list(APPEND GAME_SOURCE
         proj.android/app/jni/hellocpp/main.cpp
         )
elseif(LINUX)
    list(APPEND GAME_SOURCE
         proj.linux/main.cpp
         )
elseif(WINDOWS)
    list(APPEND GAME_HEADER
         proj.win32/main.h
         proj.win32/resource.h
         )
    list(APPEND GAME_SOURCE
         proj.win32/main.cpp
         proj.win32/game.rc
         ${common_res_files}
         )
elseif(APPLE)
    if(IOS)
        list(APPEND GAME_HEADER
             proj.ios_mac/ios/AppController.h
             proj.ios_mac/ios/RootViewController.h
             )
        set(APP_UI_RES
            proj.ios_mac/ios/LaunchScreen.storyboard
            proj.ios_mac/ios/LaunchScreenBackground.png
            proj.ios_mac/ios/Images.xcassets
            )
        list(APPEND GAME_SOURCE
             proj.ios_mac/ios/main.m
             proj.ios_mac/ios/AppController.mm
             proj.ios_mac/ios/RootViewController.mm
             proj.ios_mac/ios/Prefix.pch
             ${APP_UI_RES}
             )
    elseif(MACOSX)
        set(APP_UI_RES
            proj.ios_mac/mac/Icon.icns
            proj.ios_mac/mac/Info.plist
            )
        list(APPEND GAME_SOURCE
             proj.ios_mac/mac/main.cpp
             proj.ios_mac/mac/Prefix.pch
             ${APP_UI_RES}
             )
    endif()
    list(APPEND GAME_SOURCE ${common_res_files})
endif()

# 标记应用的编译信息和库信息。
set(all_code_files
    ${GAME_HEADER}
    ${GAME_SOURCE}
    )
if(NOT ANDROID)
    # 生成可执行文件。
    add_executable(${APP_NAME} ${all_code_files})
else()
    add_library(${APP_NAME} SHARED ${all_code_files})
    add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos/platform/android ${ENGINE_BINARY_PATH}/cocos/platform)
    target_link_libraries(${APP_NAME} -Wl,--whole-archive cpp_android_spec -Wl,--no-whole-archive)
endif()

# 链接 Cocos2d-x 引擎库。
target_link_libraries(${APP_NAME} cocos2d)
# 把 Classes 目录加入头文件搜索路径。
target_include_directories(${APP_NAME}
        PRIVATE Classes
        PRIVATE ${COCOS2DX_ROOT_PATH}/cocos/audio/include/
)
if(MSVC)
    # 让 MSVC（Visual Studio 的编译器）按 UTF-8 读取源代码，中文注释和字符串才不会乱码。
    target_compile_options(${APP_NAME} PRIVATE /utf-8)
endif()

# 标记应用资源。
setup_cocos_app_config(${APP_NAME})
if(APPLE)
    set_target_properties(${APP_NAME} PROPERTIES RESOURCE "${APP_UI_RES}")

    if(MACOSX)
        set_xcode_property(${APP_NAME} INFOPLIST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/mac/Info.plist")
    elseif(IOS)
        set_xcode_property(${APP_NAME} INFOPLIST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/ios/Info.plist")
        set_xcode_property(${APP_NAME} ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon")
    endif()

    # 如果需要苹果代码签名，设置 DEVELOPMENT_TEAM：
    #set_xcode_property(${APP_NAME} DEVELOPMENT_TEAM "GRLXXXX2K9")
elseif(WINDOWS)
    # 复制引擎需要的 DLL 到输出目录。
    cocos_copy_target_dll(${APP_NAME})
endif()

if(LINUX OR WINDOWS)
    cocos_get_resource_path(APP_RES_DIR ${APP_NAME})
    # 复制 Resources 目录到可执行文件旁边。
    cocos_copy_target_res(${APP_NAME} LINK_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})
endif()
