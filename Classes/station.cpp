#include"station.h"
#include"cocos2d.h"
#include"grid_config.h"
#include"ingredient.h"

USING_NS_CC;

bool Station::init() {
    if (!Sprite::initWithFile("white.png"))
    {
        return false;
    }
    setColor(Color3B(128, 128, 128));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setScale(0.875f);
    return true;
}

void Station::setStationPosition(int x, int y) {
    x_ = x;
    y_ = y;
    setPosition((x_ + 0.5f) * CellWidth, (y_ + 0.5f) * CellHeight);
}

void Station::setStationType(StationType type) {
    type_ = type;
}

void Station::setStationIngredient(Ingredient* ingredient) {
    ingredient_ = ingredient;
}

bool Station::checkAcceptIngredient(Ingredient* ingredient) {
    if (ingredient->getIngredientType() != IngredientType::Tomato
        && ingredient->getIngredientType() != IngredientType::Lettuce) {
        return false;
    }
    if (ingredient->getIngredientStatus() != IngredientStatus::Raw) {
        return false;
    }
    return true;
}

void Station::acceptIngredient(Ingredient* ingredient) {
    ingredient_ = ingredient;
    ingredient_->setIngredientStatus(IngredientStatus::Chopped);
}

void Station::removeIngredient() {
    ingredient_ = nullptr;
}
