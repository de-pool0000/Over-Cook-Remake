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
    if (type_ == StationType::Cut) {
        setColor(Color3B(128, 128, 128));
    }
    else if (type_ == StationType::Heat) {
        setColor(Color3B(190, 70, 40));
    }
    else if (type_ == StationType::Plate) {
        setColor(Color3B(230, 230, 230));
    }
}

void Station::setStationIngredient(Ingredient* ingredient) {
    ingredient_ = ingredient;
}

bool Station::checkAcceptIngredient(Ingredient* ingredient) {
    if (ingredient == nullptr) {
        return false;
    }
    if (type_ == StationType::Cut) {
        return checkCutAcceptIngredient(ingredient);
    }
    else if (type_ == StationType::Heat) {
        return checkHeatAcceptIngredient(ingredient);
    }
    else {
        return checkPlateAcceptIngredient(ingredient);
    }
    
}

Dish* Station::acceptIngredient(Ingredient* ingredient) {
    if (type_ == StationType::Cut) {
        cutAcceptIngredient(ingredient);
        return nullptr;
    }
    else if (type_ == StationType::Heat) {
        heatAcceptIngredient(ingredient);
        return nullptr;
    }
    else {
        return plateAcceptIngredient(ingredient);
    }
    
}

void Station::removeIngredient() {
    if (type_ == StationType::Cut) {
        cutRemoveIngredient();
    }
    else if (type_ == StationType::Heat) {
        heatRemoveIngredient();
    }
    else {
        plateRemoveIngredient();
    }
    
}

bool Station::checkCutAcceptIngredient(Ingredient* ingredient) {
    if (ingredient_ != nullptr) {
        return false;
    }
    if (ingredient->getIngredientType() != IngredientType::Tomato
        && ingredient->getIngredientType() != IngredientType::Lettuce) {
        return false;
    }
    if (ingredient->getIngredientStatus() != IngredientStatus::Raw) {
        return false;
    }
    return true;
}

bool Station::checkHeatAcceptIngredient(Ingredient* ingredient) {
    if (ingredient_ != nullptr) {
        return false;
    }
    if ((ingredient->getIngredientType() == IngredientType::Tomato
        || ingredient->getIngredientType() == IngredientType::Lettuce)
        && ingredient->getIngredientStatus() == IngredientStatus::Chopped) {
        return true;
    }
    if (ingredient->getIngredientType() == IngredientType::Bread 
        && ingredient->getIngredientStatus() == IngredientStatus::Raw) {
        return true;
    }
    return false;
}

bool Station::checkPlateAcceptIngredient(Ingredient* ingredient) {
    if (dish_ != nullptr) {
        return false;
    }
    if (ingredient_ == nullptr) {
        return true;
    }
    else {
        if (Dish::getDishTypeForIngredients(ingredient_, ingredient) != DishType::None) {
            return true;
        }
    }
    return false;
}

void Station::cutAcceptIngredient(Ingredient* ingredient) {
    ingredient_ = ingredient;
    ingredient_->setIngredientStatus(IngredientStatus::Chopped);
}

void Station::heatAcceptIngredient(Ingredient* ingredient) {
    ingredient_ = ingredient;
    cookingTime_ = 0.0f;
    scheduleUpdate();
}

Dish* Station::plateAcceptIngredient(Ingredient* ingredient) {
    if (ingredient_ == nullptr) {
        ingredient_ = ingredient;
        return nullptr;
    }
    else {
        auto dish = Dish::create();
        dish_ = dish;
        dish_->setDishType(Dish::getDishTypeForIngredients(ingredient_, ingredient));
        ingredient_ = nullptr;
        return dish_;
    }
}

void Station::update(float timeBetweenFps) {
    cookingTime_ += timeBetweenFps;
    IngredientStatus status = ingredient_->getIngredientStatus();
    if (cookingTime_ >= 6.0f) {
        ingredient_->setIngredientStatus(IngredientStatus::Burnt);
        unscheduleUpdate();
    }
    else if (cookingTime_ >= 3.0f && status != IngredientStatus::Cooked) {
        ingredient_->setIngredientStatus(IngredientStatus::Cooked);
    }
}

void Station::cutRemoveIngredient() {
    ingredient_ = nullptr;
}

void Station::heatRemoveIngredient() {
    unscheduleUpdate();
    cookingTime_ = 0.0f;
    ingredient_ = nullptr;
}

void Station::plateRemoveIngredient() {
    ingredient_ = nullptr;
}

bool Station::checkRemoveIngredient() const {
    if (ingredient_ != nullptr) {
        return true;
    }
    return false;
}

bool Station::checkRemoveDish() const {
    if (dish_ != nullptr) {
        return true;
    }
    return false;
}

void Station::removeDish() {
    dish_ = nullptr;
}

bool Station::checkIngredientBurnt() {
    if (ingredient_ == nullptr) {
        nowIngredientBurntOrNot = false;
        return false;
    }
    if (nowIngredientBurntOrNot == true) {
        return false;
    }
    if (ingredient_->getIngredientStatus() == IngredientStatus::Burnt) {
        nowIngredientBurntOrNot = true;
        return true;
    }
    return false;
}
