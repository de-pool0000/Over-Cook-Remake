#ifndef __INGREDIENT_H__
#define __INGREDIENT_H__

#include "cocos2d.h"

enum class IngredientType { None, Tomato, Lettuce, Bread };
enum class IngredientStatus {Raw, Chopped, Cooked, Burnt};

class Ingredient : public cocos2d::Sprite {
public:
    CREATE_FUNC(Ingredient);
    bool init() override;
    void setIngredientPosition(int x, int y);
    void setType(IngredientType type);
    int getIngredientX() const { return x_; }
    int getIngredientY() const { return y_; }
    IngredientType getIngredientType() const { return type_; }
    void setIngredientColor(const IngredientType& type);
    IngredientStatus getIngredientStatus() const { return status_; }
    void setIngredientStatus(IngredientStatus status);

private:
    int x_ = -1;
    int y_ = -1;
    IngredientType type_ = IngredientType::None;
    cocos2d::Color3B color_ = cocos2d::Color3B(0, 0, 0);
    IngredientStatus status_ = IngredientStatus::Raw;
};

#endif
