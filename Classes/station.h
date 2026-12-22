#ifndef __STATION_H__
#define __STATION_H__

#include "cocos2d.h"
#include "ingredient.h"
#include "dish.h"

enum class StationType { Cut, Heat, Plate };

class Station : public cocos2d::Sprite {
public:
    CREATE_FUNC(Station);
    bool init() override;
    int getStationX() const { return x_; }
    int getStationY() const { return y_; }
    StationType getStationType() const { return type_; }
    Ingredient* getStationIngredient() const { return ingredient_; }
    void setStationPosition(int x, int y);
    void setStationType(StationType type);
    void setStationIngredient(Ingredient* ingredient);
    bool checkAcceptIngredient(Ingredient* ingredient);
    Dish* acceptIngredient(Ingredient* ingredient);
    bool checkRemoveIngredient() const;
    void removeIngredient();
    bool checkCutAcceptIngredient(Ingredient* ingredient);
    bool checkHeatAcceptIngredient(Ingredient* ingredient);
    bool checkPlateAcceptIngredient(Ingredient* ingredient);
    void cutAcceptIngredient(Ingredient* ingredient);
    void heatAcceptIngredient(Ingredient* ingredient);
    Dish* plateAcceptIngredient(Ingredient* ingredient);
    void update(float timeBetweenFps) override;
    void cutRemoveIngredient();
    void heatRemoveIngredient();
    void plateRemoveIngredient();
    Dish* getStationDish() const { return dish_; }
    bool checkRemoveDish() const;
    void removeDish();
    bool checkIngredientBurnt();
private:
    int x_ = -1;
    int y_ = -1;
    StationType type_ = StationType::Cut;
    Ingredient* ingredient_ = nullptr;
    float cookingTime_ = 0.0f;
    Dish* dish_ = nullptr;
    bool nowIngredientBurntOrNot = false;
};

#endif

