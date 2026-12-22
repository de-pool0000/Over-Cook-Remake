#include "order_manager.h"
#include "cocos2d.h"

USING_NS_CC;

void OrderManager::createOrder() {
    Order order;
    DishType type;
    if (lastOrderDishType_ == DishType::None
        || lastOrderDishType_ == DishType::LettuceToast) {
        type = DishType::Salad;
    }
    else if (lastOrderDishType_ == DishType::Salad) {
        type = DishType::TomatoToast;
    }
    else {
        type = DishType::LettuceToast;
    }
    order.setOrderDishType(type);
    orders_.push_back(order);
    orderNum_++;
    lastOrderDishType_ = type;
}

int OrderManager::update(float timeBetweenFps) {
    waitingTime_ += timeBetweenFps;
    if (waitingTime_ >= 8.0f && orderNum_ < 3) {
        createOrder();
        waitingTime_ = 0.0f;
    }
    int outDateOrderNum = 0;
    for (auto order = orders_.begin(); order != orders_.end(); ) {
        order->update(timeBetweenFps);
        if (order->getOrderTimeLeft() <= 0.0f) {
            //addScoreSum(-ScoreForOneOrder);
            order = orders_.erase(order);
            orderNum_--;
            outDateOrderNum++;
        }
        else {
            order++;
        }
    }
    return outDateOrderNum;
}

void OrderManager::addScoreSum(int addScore) {
    scoreSum_ += addScore;
}
