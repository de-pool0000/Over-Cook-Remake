#include "order.h"
#include "cocos2d.h"

USING_NS_CC;

void Order::setOrderDishType(DishType type) {
    type_ = type;
}

void Order::update(float timeBetweenFps) {
    timeLeft_ -= timeBetweenFps;
}
