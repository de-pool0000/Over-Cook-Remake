#ifndef __INGREDIENT_H__
#define __INGREDIENT_H__

#include "cocos2d.h"
#include "item.h"

enum class IngredientType { None, Tomato, Lettuce, Bread };
enum class IngredientStatus {Raw, Chopped, Cooked, Burnt};

class Ingredient : public Item {
public:
    CREATE_FUNC(Ingredient);
    bool init() override;
    void setIngredientPosition(int x, int y);
    void setType(IngredientType type);
    int getIngredientX() const { return getItemX(); }
    int getIngredientY() const { return getItemY(); }
    IngredientType getIngredientType() const { return type_; }
    void setIngredientColor(const IngredientType& type);
    IngredientStatus getIngredientStatus() const { return status_; }
    void setIngredientStatus(IngredientStatus status);
    bool isIngredient() const override { return true; }
    bool isDish() const override { return false; }
private:
    IngredientType type_ = IngredientType::None;
    cocos2d::Color3B color_ = cocos2d::Color3B(0, 0, 0);
    IngredientStatus status_ = IngredientStatus::Raw;
};

#endif
