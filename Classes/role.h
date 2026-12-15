// 【讲解】#pragma once 让编译器保证这个头文件在一次编译中只会被包含一次，
// 效果类似 game_scene.h 里的 #ifndef/#define/#endif 头文件保护。两种写法选一种即可。
#pragma once

#include <string>

#include "ingredient.h"

class Role {
public:
    Role(const std::string& name, int x, int y);

    bool pickUp(Ingredient* it);
    void drop();
    bool checkHolding() const;
    std::string holdingState() const;
    std::string handName() const;

    int x() const;
    int y() const;
    void moveTo(int x, int y);

private:
    std::string name_;
    int x_, y_;
    // 【讲解·成员默认值】对象构造时，如果初始化列表里没有显式给 held_ 赋值，就使用这里的 nullptr；
    // nullptr 表示“没有指向任何 Ingredient”。如果初始化列表里写了，则以初始化列表为准。
    Ingredient* held_ = nullptr;
};
