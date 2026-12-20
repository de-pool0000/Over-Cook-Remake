#ifndef __STATION_H__
#define __STATION_H__

#include "cocos2d.h"
#include "ingredient.h"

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
    void acceptIngredient(Ingredient* ingredient);
    void removeIngredient();
private:
    int x_ = -1;
    int y_ = -1;
    StationType type_ = StationType::Cut;
    Ingredient* ingredient_ = nullptr;
};

#endif

