#ifndef __DISH_H__
#define __DISH_H__

#include <string>
#include "cocos2d.h"
#include "item.h"

class Ingredient;

enum class DishType { None, Salad, TomatoToast, LettuceToast };

class Dish : public Item {
public:
    CREATE_FUNC(Dish);
    bool init() override;
    DishType getDishType() const { return type_; }
    void setDishType(DishType type);
    bool isIngredient() const override { return false; }
    bool isDish() const override { return true; }
    static DishType getDishTypeForIngredients(Ingredient* it1, Ingredient* it2);
    static std::string getDishName(DishType type);
    static std::string getDishIngredientsName(DishType type);
private:
    DishType type_ = DishType::None;
};

#endif // !__DISH_H__

