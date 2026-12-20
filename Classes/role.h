#ifndef __ROLE_H__
#define __ROLE_H__

#include "cocos2d.h"

class Ingredient;

class Role : public cocos2d::Sprite {
public:
    CREATE_FUNC(Role);
    virtual bool init() override;
    void setGridPosition(int x, int y);
    int getGridX() const;
    int getGridY() const;
    Ingredient* getHoldingIngredient() const { return holding_; }
    void moveRole(int x, int y);
    bool checkHolding() { return holding_ != nullptr; }
    void drop();
    void hold(Ingredient* ingredient);
private:
    int x_ = -1;
    int y_ = -1;
    Ingredient* holding_ = nullptr;
};

#endif
