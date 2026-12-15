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
    State state_ = State::Raw;
    bool chopped_ = false;
};
