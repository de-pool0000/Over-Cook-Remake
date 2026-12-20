#include "cocos2d.h"
#include "role.h"
#include "grid_config.h"
#include "ingredient.h"

USING_NS_CC;

bool Role::init() {
    if (!Sprite::initWithFile("white.png"))
    {
        return false;
    }
    setColor(Color3B(0, 160, 255));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setScale(0.75f);
    return true;
}

void Role::setGridPosition(int x, int y) {
    x_ = x;
    y_ = y;
    setPosition(Vec2((x_ + 0.5f) * CellWidth, (y_ + 0.5f) * CellHeight));
}

int Role::getGridX() const { return x_; }

int Role::getGridY() const { return y_; }

void Role::moveRole(int x, int y) {
    setGridPosition(x, y);
    if (holding_) {
        holding_->setIngredientPosition(x, y);
    }
}

void Role::drop() {
    holding_->setLocalZOrder(0);
    holding_ = nullptr;
}

void Role::hold(Ingredient* ingredient) {
    holding_ = ingredient;
    holding_->setLocalZOrder(2);
}
