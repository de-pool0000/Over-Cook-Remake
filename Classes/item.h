#ifndef __ITEM_H__
#define __ITEM_H__

#include"cocos2d.h"
#include"grid_config.h"

class Item : public cocos2d::Sprite {
public:
    virtual bool init() = 0;
    void setItemPosition(int x, int y);
    int getItemX() const { return x_; }
    int getItemY() const { return y_; }
    virtual bool isIngredient() const = 0;
    virtual bool isDish() const = 0;
private:
    int x_ = -1;
    int y_ = -1;
};

#endif // !__ITEM_H__

