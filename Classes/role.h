#ifndef __ROLE_H__
#define __ROLE_H__

#include "cocos2d.h"

class Item;

class Ingredient;

class Role : public cocos2d::Sprite {
public:
    CREATE_FUNC(Role);
    virtual bool init() override;
    void setGridPosition(int x, int y);
    int getGridX() const;
    int getGridY() const;
    Item* getHoldingItem() const { return holding_; }
    Ingredient* getHoldingIngredient() const;
    void moveRole(int x, int y);
    bool checkHolding() { return holding_ != nullptr; }
    bool checkHoldingIsIngredient() const;
    bool checkHoldingIsDish() const;
    void drop();
    void hold(Item* item);
private:
    int x_ = -1;
    int y_ = -1;
    Item* holding_ = nullptr;
};

#endif
