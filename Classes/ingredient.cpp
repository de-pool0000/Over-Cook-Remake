#include "cocos2d.h"
#include "ingredient.h"
#include "grid_config.h"

USING_NS_CC;

bool Ingredient::init() {
    if (!Sprite::initWithFile("white.png"))
    {
        return false;
    }
    setColor(Color3B(220, 60, 50));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setScale(0.5f);
    return true;
}

void Ingredient::setType(IngredientType type) {
    type_ = type;
    setIngredientColor(type_);
}

void Ingredient::setIngredientPosition(int x, int y) {
    x_ = x;
    y_ = y;
    setPosition(Vec2((x_ + 0.5f) * CellWidth, (y_ + 0.5f) * CellHeight));
}

void Ingredient::setIngredientColor(const IngredientType& type) {
    if(type == IngredientType::Tomato) { setColor(Color3B(220, 60, 50)); }
    else if (type == IngredientType::Lettuce) { setColor(Color3B(60, 180, 75)); }
    else if (type == IngredientType::Bread) { setColor(Color3B(230, 190, 80)); }
}

void Ingredient::setIngredientStatus(IngredientStatus status) {
    status_ = status;
    if (status_ == IngredientStatus::Raw) {
        setScale(0.5f);
    }
    else if (status_ == IngredientStatus::Chopped) {
        setScale(0.4f);
    }
    else if (status_ == IngredientStatus::Cooked) {
        setScale(0.3f);
    }
    else if (status_ == IngredientStatus::Burnt) {
        setScale(0.2f);
    }
}
