#include"cocos2d.h"
#include"dish.h"
#include"ingredient.h"

USING_NS_CC;

bool Dish::init() {
    if (!Sprite::initWithFile("white.png"))
    {
        return false;
    }
    setColor(Color3B(200, 200, 200));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setScale(0.55f);
    return true;
}

void Dish::setDishType(DishType type) {
    type_ = type;
    if (type_ == DishType::Salad) {
        setColor(Color3B(110, 200, 120));
    }
    else if (type_ == DishType::TomatoToast) {
        setColor(Color3B(235, 120, 70));
    }
    else if(type_ == DishType::LettuceToast) {
        setColor(Color3B(180, 200, 80));
    }
    else {
        setColor(Color3B(200, 200, 200));
    }
}

DishType Dish::getDishTypeForIngredients(Ingredient* it1, Ingredient* it2) {
    if (it1 == nullptr || it2 == nullptr) {
        return DishType::None;
    }
    if (it1->getIngredientType() == IngredientType::Tomato
        && it1->getIngredientStatus() == IngredientStatus::Chopped
        && it2->getIngredientType() == IngredientType::Lettuce
        && it2->getIngredientStatus() == IngredientStatus::Chopped) {
        return DishType::Salad;
    }
    else if (it2->getIngredientType() == IngredientType::Tomato
        && it2->getIngredientStatus() == IngredientStatus::Chopped
        && it1->getIngredientType() == IngredientType::Lettuce
        && it1->getIngredientStatus() == IngredientStatus::Chopped) {
        return DishType::Salad;
    }
    else if (it1->getIngredientType() == IngredientType::Tomato
        && it1->getIngredientStatus() == IngredientStatus::Cooked
        && it2->getIngredientType() == IngredientType::Bread
        && it2->getIngredientStatus() == IngredientStatus::Raw) {
        return DishType::TomatoToast;
    }
    else if (it2->getIngredientType() == IngredientType::Tomato
        && it2->getIngredientStatus() == IngredientStatus::Cooked
        && it1->getIngredientType() == IngredientType::Bread
        && it1->getIngredientStatus() == IngredientStatus::Raw) {
        return DishType::TomatoToast;
    }
    else if (it1->getIngredientType() == IngredientType::Lettuce
        && it1->getIngredientStatus() == IngredientStatus::Cooked
        && it2->getIngredientType() == IngredientType::Bread
        && it2->getIngredientStatus() == IngredientStatus::Raw) {
        return DishType::LettuceToast;
    }
    else if (it2->getIngredientType() == IngredientType::Lettuce
        && it2->getIngredientStatus() == IngredientStatus::Cooked
        && it1->getIngredientType() == IngredientType::Bread
        && it1->getIngredientStatus() == IngredientStatus::Raw) {
        return DishType::LettuceToast;
    }
    else {
        return DishType::None;
    }
}

std::string Dish::getDishName(DishType type) {
    if (type == DishType::Salad) {
        return "Salad";
    }
    else if (type == DishType::TomatoToast) {
        return "TomatoToast";
    }
    else if (type == DishType::LettuceToast) {
        return "LettuceToast";
    }
    else {
        return "None";
    }
}

std::string Dish::getDishIngredientsName(DishType type) {
    if (type == DishType::Salad) {
        return "Chopped Tomato\nand Chopped Lettuce";
    }
    else if (type == DishType::TomatoToast) {
        return "Cooked Tomato\nand Raw Bread";
    }
    else if (type == DishType::LettuceToast) {
        return "Cooked Lettuce\nand Raw Bread";
    }
    else {
        return "None";
    }
}
