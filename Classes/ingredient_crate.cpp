#include"ingredient_crate.h"

USING_NS_CC;

bool IngredientCrate::init() {
    if (!Sprite::initWithFile("white.png"))
    {
        return false;
    }
    setColor(Color3B(140, 40, 35));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setScale(0.875f);
    return true;
}

void IngredientCrate::setIngredientCratePosition(int x, int y) {
    x_ = x;
    y_ = y;
    setPosition(Vec2((x_ + 0.5f) * CellWidth, (y_ + 0.5f) * CellHeight));
}

void IngredientCrate::setIngredientCrateType(IngredientType type) {
    type_ = type;
    if (type_ == IngredientType::Tomato) {
        setColor(Color3B(140, 40, 35));
    }
    else if (type_ == IngredientType::Lettuce) {
        setColor(Color3B(35, 120, 55));
    }
    else if (type_ == IngredientType::Bread) {
        setColor(Color3B(150, 115, 40));
    }
}

Ingredient* IngredientCrate::createIngredient() {
    auto ingredient = Ingredient::create();
    ingredient->setType(type_);
    return ingredient;
}
