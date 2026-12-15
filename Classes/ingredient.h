// 【讲解】#pragma once 让编译器保证这个头文件在一次编译中只会被包含一次，
// 效果类似 game_scene.h 里的 #ifndef/#define/#endif 头文件保护。两种写法选一种即可。
#pragma once

#include <string>

enum class State { Raw, Cooked, Burnt };

class Ingredient {
public:
    Ingredient(const std::string& name);

    void heat();
    void chop();

    State state() const;
    bool isChopped() const;
    bool isBurnt() const;

    std::string stateName() const;
    std::string name() const;

private:
    std::string name_;
    // 【讲解·成员默认值】对象构造时，如果初始化列表里没有显式给 state_ 赋值，就使用这里的 Raw；
    // 如果初始化列表里写了，则以初始化列表为准。
    State state_ = State::Raw;
    bool chopped_ = false;
};
