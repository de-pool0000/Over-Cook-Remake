#ifndef __ORDER_H__
#define __ORDER_H__

#include "dish.h"

const int ScoreForOneOrder = 10;

class Order {
public:
    Order() : type_(DishType::None),timeLeft_(29.99999f),score_(ScoreForOneOrder) {}
    void setOrderDishType(DishType type);
    DishType getOrderDishType() const { return type_; }
    float getOrderTimeLeft() const { return timeLeft_; }
    int getOrderScore() const { return score_; }
    void update(float timeBetweenFps);
private:
    DishType type_ = DishType::None;
    float timeLeft_ = 29.99999f;
    int score_ = ScoreForOneOrder;
};

#endif // !__ORDER_H__

