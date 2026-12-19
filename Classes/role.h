#ifndef __ROLE_H__
#define __ROLE_H__

#include "cocos2d.h"

class Role : public cocos2d::Sprite {
public:
    CREATE_FUNC(Role);
    virtual bool init() override;
    void setGridPosition(int x, int y);
    int getGridX() const;
    int getGridY() const;
    void moveRole(int x, int y);
private:
    int x_ = -1;
    int y_ = -1;
};

#endif
