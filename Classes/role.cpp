#include "role.h"

Role::Role(const std::string& name, int x, int y)
    : name_(name), x_(x), y_(y), held_(nullptr)
{
}

bool Role::pickUp(Ingredient* it)
{
    if (checkHolding() || it == nullptr) {
        return false;
    }
    held_ = it;
    return true;
}

void Role::drop()
{
    held_ = nullptr;
}

bool Role::checkHolding() const
{
    return held_ != nullptr;
}

std::string Role::holdingState() const
{
    if (held_ == nullptr) {
        return "empty";
    }
    return held_->stateName();
}

std::string Role::handName() const
{
    if (held_ == nullptr) {
        return "empty";
    }
    return held_->name();
}

int Role::x() const
{
    return x_;
}

int Role::y() const
{
    return y_;
}

void Role::moveTo(int x, int y)
{
    x_ = x;
    y_ = y;
}
