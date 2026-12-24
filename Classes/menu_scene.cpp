#include"cocos2d.h"
#include"menu_scene.h"

USING_NS_CC;

Scene* MenuScene::createScene() {
    return MenuScene::create();
}

bool MenuScene::init() {
    if (!Scene::init())
    {
        return false;
    }
    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(MenuScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    titleLabel_ = Label::createWithSystemFont("OverCooked", "Arial", 100);
    titleLabel_->setAnchorPoint(Vec2(0, 1));
    titleLabel_->setPosition(100, 620);
    addChild(titleLabel_);
    levelLabel_ = Label::createWithSystemFont("Press 1 for Level 1\nPress 2 for Level 2", "Arial", 60);
    levelLabel_->setAnchorPoint(Vec2(0, 1));
    levelLabel_->setPosition(100, 460);
    addChild(levelLabel_);
    tipLabel_ = Label::createWithSystemFont("Use WASD or Arrow Keys to move\nUse E to interact\nUse P to pause\n"
        "Use R to restart", "Arial", 40);
    tipLabel_->setAnchorPoint(Vec2(0, 1));
    tipLabel_->setPosition(100, 300);
    addChild(tipLabel_);
    return true;
}

void MenuScene::onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event) {
    if (keyCode == EventKeyboard::KeyCode::KEY_1) {
        GameScene::setSelectedLevel(1);
        Director::getInstance()->replaceScene(GameScene::createScene());
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_2) {
        GameScene::setSelectedLevel(2);
        Director::getInstance()->replaceScene(GameScene::createScene());
    }
}
