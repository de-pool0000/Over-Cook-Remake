#include"serving_window.h"
#include"grid_config.h"

USING_NS_CC;

bool ServingWindow::init() {
    if (!Sprite::initWithFile("white.png"))
    {
        return false;
    }
    setColor(Color3B(120, 80, 190));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setScale(0.875f);
    return true;
}

void ServingWindow::setServingWindowPosition(int x, int y) {
    x_ = x;
    y_ = y;
    setPosition(Vec2((x_ + 0.5f) * CellWidth, (y_ + 0.5f) * CellHeight));
}
