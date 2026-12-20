#ifndef __INGREDIENT_CRATE_H__
#define __INGREDIENT_CRATE_H__

#include"grid_config.h"
#include"cocos2d.h"
#include"ingredient.h"

class IngredientCrate : public cocos2d::Sprite {
public:
    CREATE_FUNC(IngredientCrate);
    bool init() override;
    int getIngredientCrateX() const { return x_; }
    int getIngredientCrateY() const { return y_; }
    IngredientType getIngredientCrateType() const { return type_; }
    void setIngredientCratePosition(int x, int y);
    void setIngredientCrateType(IngredientType type);
    Ingredient* createIngredient();
private:
    int x_ = -1;
    int y_ = -1;
    IngredientType type_ = IngredientType::None;
};

#endif // !__INGREDIENT_CRATE_H__
