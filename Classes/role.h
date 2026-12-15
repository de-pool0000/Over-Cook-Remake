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
    Ingredient* held_ = nullptr;
};
