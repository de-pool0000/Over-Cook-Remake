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
        holding_->setItemPosition(x, y);
    }
}

void Role::drop() {
    if (holding_ == nullptr) {
        return;
    }
    holding_->setLocalZOrder(0);
    holding_ = nullptr;
}

void Role::hold(Item* item) {
    if (item == nullptr) {
        return;
    }
    holding_ = item;
    holding_->setLocalZOrder(2);
}

Ingredient* Role::getHoldingIngredient() const {
    if (holding_ == nullptr) {
        return nullptr;
    }
    if (holding_->isIngredient()) {
        return static_cast<Ingredient*>(holding_);
    }
    return nullptr;
}

bool Role::checkHoldingIsIngredient() const {
    if (holding_ == nullptr) {
        return false;
    }
    return holding_->isIngredient();
}

bool Role::checkHoldingIsDish() const {
    if (holding_ == nullptr) {
        return false;
    }
    return holding_->isDish();
}
