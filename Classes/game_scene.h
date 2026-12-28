/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include <vector>
#include <string>
#include "cocos2d.h"
#include "grid_config.h"
#include "order_manager.h"
#include "serving_window.h"

const cocos2d::Color4F White = cocos2d::Color4F(1.0f, 1.0f, 1.0f, 1.0f);
const cocos2d::Color4F Black = cocos2d::Color4F(0.0f, 0.0f, 0.0f, 1.0f);
const cocos2d::Color4F Orange = cocos2d::Color4F(1.0f, 0.5f, 0.0f, 1.0f);

enum class CellType { None, Floor, Wall };

class GameMap;

class Role;

class Ingredient;

class Station;

class Dish;

class IngredientCrate;

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(GameScene);
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);
    Ingredient* findIngredientAt(int x, int y, Ingredient* holdingIngredient);
    void handleKeyCodeE();
    Station* findStationAt(int x, int y);
    void destroyIngredient(Ingredient* ingredient);
    IngredientCrate* findIngredientCrateAt(int x, int y);
    void update(float timeBetweenFps) override;
    void showMessage(const std::string& message);
    ServingWindow* findServingWindowAt(int x, int y);
    void destroyDish(Dish* dish);
    bool checkIngredientBurnt();
    void togglePause();
    void restartGame();
    void endGame();
    static void setSelectedLevel(int level);
private:
    GameMap* gameMap_ = nullptr;
    Role* role_ = nullptr;
    std::vector<Ingredient*> ingredients_;
    std::vector<Station*> stations_;
    cocos2d::Label* cutStationLabel_ = nullptr;
    cocos2d::Label* heatStationLabel_ = nullptr;
    cocos2d::Label* plateStationLabel_ = nullptr;
    std::vector<Dish*> dishes_;
    std::vector<IngredientCrate*> ingredientCrates_;
    cocos2d::Label* tomatoCrateLabel_ = nullptr;
    cocos2d::Label* lettuceCrateLabel_ = nullptr;
    cocos2d::Label* breadCrateLabel_ = nullptr;
    OrderManager orderManager_;
    cocos2d::Label* scoreLabel_ = nullptr;
    cocos2d::Label* ordersLabel_ = nullptr;
    cocos2d::Label* messageLabel_ = nullptr;
    float messageTimer_ = 0.0f;
    ServingWindow* servingWindow_;
    cocos2d::Label* servingWindowLabel_ = nullptr;
    float gameTimeLeft_ = 89.99999f;
    bool paused_ = false;
    bool gameOver_ = false;
    cocos2d::Label* timeLabel_ = nullptr;
    cocos2d::Label* stateLabel_ = nullptr;
    static int selectedLevel_;
};

#endif // __GAME_SCENE_H__
