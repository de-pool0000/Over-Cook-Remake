#ifndef __SERVING_WINDOW_H__
#define __SERVING_WINDOW_H__

#include "order_manager.h"

class ServingWindow : public cocos2d::Sprite {
public:
    CREATE_FUNC(ServingWindow);
    bool init() override;

    int getServingWindowX() const { return x_; }
    int getServingWindowY() const { return y_; }
    void setServingWindowPosition(int x, int y);
private:
    int x_ = -1;
    int y_ = -1;
};

#endif // !__SERVING_WINDOW_H__

