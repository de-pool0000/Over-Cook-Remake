#ifndef __ORDER_MANAGER_H__
#define __ORDER_MANAGER_H__

#include "order.h"
#include <vector>

class OrderManager {
public:
    int getScoreSum() const { return scoreSum_; }
    int getOrderNum() const { return orderNum_; }
    float getWaitingTime() const { return waitingTime_; }
    void createOrder();
    int update(float timeBetweenFps);
    void addScoreSum(int addScore);
    const std::vector<Order>& getOrders() const { return orders_; }
    bool checkDishOrder(DishType type);
    void deliverDish(DishType type);
private:
    std::vector<Order> orders_;
    int orderNum_ = 0;
    float waitingTime_ = 8.0f;
    int scoreSum_ = 0;
    DishType lastOrderDishType_ = DishType::None;
};

#endif // !__ORDER_MANAGER_H__
