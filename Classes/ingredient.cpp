#include "ingredient.h"

Ingredient::Ingredient(const std::string& name)
    : name_(name), state_(State::Raw), chopped_(false)
{
}

void Ingredient::heat()
{
    switch (state_) {
    case State::Raw:
        state_ = State::Cooked;
        break;
    case State::Cooked:
        state_ = State::Burnt;
        break;
    case State::Burnt:
        break;
    }
}

void Ingredient::chop()
{
    if (state_ != State::Burnt) {
        chopped_ = true;
    }
}

State Ingredient::state() const
{
    return state_;
}

bool Ingredient::isChopped() const
{
    return chopped_;
}

bool Ingredient::isBurnt() const
{
    return state_ == State::Burnt;
}

std::string Ingredient::stateName() const
{
    if (state_ == State::Raw) {
        return "raw";
    }
    if (state_ == State::Cooked) {
        return "cooked";
    }
    return "burnt";
}

std::string Ingredient::name() const
{
    return name_;
}
