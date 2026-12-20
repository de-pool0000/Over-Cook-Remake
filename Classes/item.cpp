#include"item.h"
#include"cocos2d.h"

USING_NS_CC;

void Item::setItemPosition(int x, int y) {
    x_ = x;
    y_ = y;
    setPosition(Vec2((x_ + 0.5f) * CellWidth, (y_ + 0.5f) * CellHeight));
}
