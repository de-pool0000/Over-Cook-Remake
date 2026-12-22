#ifndef __MENU_SCENE_H__
#define __MENU_SCENE_H__

#include"game_scene.h"

class MenuScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    CREATE_FUNC(MenuScene);
    bool init() override;
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);
private:
    cocos2d::Label* titleLabel_;
    cocos2d::Label* levelLabel_;
    cocos2d::Label* tipLabel_;
};

#endif // !__MENU_SCENE_H__

