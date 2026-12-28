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

#include "game_scene.h"
#include "role.h"
#include "ingredient.h"
#include "station.h"
#include "ingredient_crate.h"
#include "level_data.h"
#include "menu_scene.h"

USING_NS_CC;

int GameScene::selectedLevel_ = 1;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

class Cell {
public:
    Cell() : xx_(-1.0f), yy_(-1.0f), color_(Black), type_(CellType::None), x_(-1), y_(-1) {}
    Cell(const float& xx, const float& yy, const CellType& type) :
        xx_(xx), yy_(yy), type_(type) {
        color_ = (type_ == CellType::Wall ? White : Orange);
        x_ = int(xx_) / CellWidth;
        y_ = int(yy_) / CellHeight;
    }
    CellType type() const { return type_; }
    auto cellDraw() {
        auto draw = DrawNode::create();
        draw->drawSolidRect(
            Vec2(xx_, yy_),
            Vec2(xx_ + CellWidth, yy_ + CellHeight),
            color_
        );
        draw->drawRect(
            Vec2(xx_, yy_),
            Vec2(xx_ + CellWidth, yy_ + CellHeight),
            Black
        );
        //draw->setPosition(Vec2(float(xx_), float(yy_)));
        return draw;
    }
    
private:
    float xx_;
    float yy_;
    Color4F color_;
    CellType type_;
    int x_;
    int y_;

};

class GameMap : public cocos2d::Node {
public:
    CREATE_FUNC(GameMap);
    GameMap() {
        for (int i = 0; i < MapWidthCell * MapHeightCell; i++) {
            int xx = (i % MapWidthCell) * CellWidth;
            int yy = (i / MapWidthCell) * CellHeight;
            int x = i % MapWidthCell;
            int y = i / MapWidthCell;
            //Color4F color = Orange;
            CellType type = CellType::Floor;
            if (x == 0 || y == 0 || x == MapWidthCell - 1 || y == MapHeightCell - 1) {
                type = CellType::Wall;
            }
            gameMap_[x][y] = Cell(float(xx), float(yy), type);
            auto cellDraw = gameMap_[x][y].cellDraw();
            addChild(cellDraw);
        }
    }
    bool isWalkable(const int& x, const int& y) const {
        if (x < 0 || y < 0 || x >= MapWidthCell || y >= MapHeightCell)
            return false;
        return (gameMap_[x][y].type() == CellType::Floor);
    }

private:
    Cell gameMap_[MapWidthCell][MapHeightCell];
};

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    LevelData levelData = getLevelData(selectedLevel_);

    auto gameMap = GameMap::create();
    addChild(gameMap);
    gameMap_ = gameMap;

    auto role = Role::create();
    role->setGridPosition(levelData.roleX, levelData.roleY);
    role->setLocalZOrder(1);
    addChild(role);
    role_ = role;

    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    auto ingredientCrate1 = IngredientCrate::create();
    ingredientCrate1->setIngredientCrateType(levelData.crateData[0].type);
    ingredientCrate1->setIngredientCratePosition(levelData.crateData[0].x, levelData.crateData[0].y);
    addChild(ingredientCrate1);
    ingredientCrates_.push_back(ingredientCrate1);
    tomatoCrateLabel_ = Label::createWithSystemFont("Tomato\nCrate", "Arial", 22);
    tomatoCrateLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    tomatoCrateLabel_->setPosition((levelData.crateData[0].x + 0.5f) * CellWidth,
        (levelData.crateData[0].y + 0.5f) * CellHeight);
    addChild(tomatoCrateLabel_);

    auto ingredientCrate2 = IngredientCrate::create();
    ingredientCrate2->setIngredientCrateType(levelData.crateData[1].type);
    ingredientCrate2->setIngredientCratePosition(levelData.crateData[1].x, levelData.crateData[1].y);
    addChild(ingredientCrate2);
    ingredientCrates_.push_back(ingredientCrate2);
    lettuceCrateLabel_ = Label::createWithSystemFont("Lettuce\nCrate", "Arial", 22);
    lettuceCrateLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    lettuceCrateLabel_->setPosition((levelData.crateData[1].x + 0.5f) * CellWidth,
        (levelData.crateData[1].y + 0.5f) * CellHeight);
    addChild(lettuceCrateLabel_);

    auto ingredientCrate3 = IngredientCrate::create();
    ingredientCrate3->setIngredientCrateType(levelData.crateData[2].type);
    ingredientCrate3->setIngredientCratePosition(levelData.crateData[2].x, levelData.crateData[2].y);
    addChild(ingredientCrate3);
    ingredientCrates_.push_back(ingredientCrate3);
    breadCrateLabel_ = Label::createWithSystemFont("Bread\nCrate", "Arial", 22);
    breadCrateLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    breadCrateLabel_->setPosition((levelData.crateData[2].x + 0.5f) * CellWidth,
        (levelData.crateData[2].y + 0.5f) * CellHeight);
    addChild(breadCrateLabel_);

    auto cutStation = Station::create();
    cutStation->setStationType(levelData.stationData[0].type);
    cutStation->setStationPosition(levelData.stationData[0].x, levelData.stationData[0].y);
    addChild(cutStation);
    stations_.push_back(cutStation);
    cutStationLabel_ = Label::createWithSystemFont("Cut\nStation", "Arial", 22);
    cutStationLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    cutStationLabel_->setPosition((levelData.stationData[0].x + 0.5f) * CellWidth,
        (levelData.stationData[0].y + 0.5f) * CellHeight);
    addChild(cutStationLabel_);

    auto heatStation = Station::create();
    heatStation->setStationType(levelData.stationData[1].type);
    heatStation->setStationPosition(levelData.stationData[1].x, levelData.stationData[1].y);
    addChild(heatStation);
    stations_.push_back(heatStation);
    heatStationLabel_ = Label::createWithSystemFont("Heat\nStation", "Arial", 22);
    heatStationLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    heatStationLabel_->setPosition((levelData.stationData[1].x + 0.5f) * CellWidth,
        (levelData.stationData[1].y + 0.5f) * CellHeight);
    addChild(heatStationLabel_);

    auto plateStation = Station::create();
    plateStation->setStationType(levelData.stationData[2].type);
    plateStation->setStationPosition(levelData.stationData[2].x, levelData.stationData[2].y);
    addChild(plateStation);
    stations_.push_back(plateStation);
    plateStationLabel_ = Label::createWithSystemFont("Plate\nStation", "Arial", 22);
    plateStationLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    plateStationLabel_->setPosition((levelData.stationData[2].x + 0.5f) * CellWidth,
        (levelData.stationData[2].y + 0.5f) * CellHeight);
    addChild(plateStationLabel_);

    scoreLabel_ = Label::createWithSystemFont("Score: 0", "Arial", 22);
    scoreLabel_->setAnchorPoint(Vec2(0, 1));
    scoreLabel_->setPosition(780, 620);
    ordersLabel_ = Label::createWithSystemFont("Orders: \nNone\n", "Arial", 18);
    ordersLabel_->setAnchorPoint(Vec2(0, 1));
    ordersLabel_->setPosition(780, 590);
    messageLabel_ = Label::createWithSystemFont("", "Arial", 40);
    messageLabel_->setAnchorPoint(Vec2(0, 1));
    messageLabel_->setPosition(10, 620);
    addChild(scoreLabel_, 10);
    addChild(ordersLabel_, 10);
    addChild(messageLabel_, 10);

    auto servingWindow = ServingWindow::create();
    servingWindow->setServingWindowPosition(levelData.servingX, levelData.servingY);
    addChild(servingWindow);
    servingWindow_ = servingWindow;
    servingWindowLabel_ = Label::createWithSystemFont("Serving\nWindow", "Arial", 22);
    servingWindowLabel_->setAnchorPoint(Vec2(0.5f, 0.5f));
    servingWindowLabel_->setPosition((levelData.servingX + 0.5f)* CellWidth,
        (levelData.servingY + 0.5f)* CellHeight);
    addChild(servingWindowLabel_);

    gameTimeLeft_ = levelData.timeLimit;

    timeLabel_ = Label::createWithSystemFont("Time: 90s", "Arial", 22);
    timeLabel_->setAnchorPoint(Vec2(0.5, 1));
    timeLabel_->setPosition(400, 620);
    stateLabel_ = Label::createWithSystemFont("", "Arial", 80);
    stateLabel_->setAnchorPoint(Vec2(0.5, 1));
    stateLabel_->setPosition(400, 310);
    stateLabel_->_setLocalZOrder(20);
    addChild(timeLabel_);
    addChild(stateLabel_);

    scheduleUpdate();
    return true;
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event) {
    if (keyCode == EventKeyboard::KeyCode::KEY_M) {
        Director::getInstance()->resume();
        Director::getInstance()->replaceScene(MenuScene::createScene());
        return;
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_R) {
        restartGame();
        return;
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_P) {
        togglePause();
        return;
    }
    else if (paused_ || gameOver_) {
        return;
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_W
        || keyCode == EventKeyboard::KeyCode::KEY_UP_ARROW) {
        int x = role_->getGridX();
        int y = role_->getGridY();
        if (gameMap_->isWalkable(x, y + 1)) {
            role_->moveRole(x, y + 1);
        }
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_A
        || keyCode == EventKeyboard::KeyCode::KEY_LEFT_ARROW) {
        int x = role_->getGridX();
        int y = role_->getGridY();
        if (gameMap_->isWalkable(x - 1, y)) {
            role_->moveRole(x - 1, y);
        }
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_S
        || keyCode == EventKeyboard::KeyCode::KEY_DOWN_ARROW) {
        int x = role_->getGridX();
        int y = role_->getGridY();
        if (gameMap_->isWalkable(x, y - 1)) {
            role_->moveRole(x, y - 1);
        }
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_D
        || keyCode == EventKeyboard::KeyCode::KEY_RIGHT_ARROW) {
        int x = role_->getGridX();
        int y = role_->getGridY();
        if (gameMap_->isWalkable(x + 1, y)) {
            role_->moveRole(x + 1, y);
        }
    }
    else if (keyCode == EventKeyboard::KeyCode::KEY_E) {
        handleKeyCodeE();
    }
}

Ingredient* GameScene::findIngredientAt(int x, int y, Ingredient* holdingIngredient) {
    for (auto ingredient : ingredients_) {
        if (ingredient != holdingIngredient
            && x == ingredient->getIngredientX()
            && y == ingredient->getIngredientY()) {
            return ingredient;
        }
    }
    return nullptr;
}

void GameScene::handleKeyCodeE() {
    int x = role_->getGridX();
    int y = role_->getGridY();
    Ingredient* holdingIngredient = role_->getHoldingIngredient();
    Ingredient* floorIngredient = findIngredientAt(x, y, holdingIngredient);
    Station* station = findStationAt(x, y);
    IngredientCrate* ingredientCrate = findIngredientCrateAt(x, y);
    ServingWindow* servingWindow = findServingWindowAt(x, y);
    if (!servingWindow) {
        if (!ingredientCrate) {
            if (!station) {
                if (role_->checkHolding()) {
                    if (!floorIngredient && !role_->checkHoldingIsDish()) {
                        role_->drop();
                    }
                }
                else {
                    if (floorIngredient) {
                        role_->hold(floorIngredient);
                    }
                }
            }
            else {
                if (role_->checkHolding() && role_->checkHoldingIsIngredient()) {
                    if (station->checkAcceptIngredient(holdingIngredient)) {
                        role_->drop();
                        Ingredient* firstIngredient = station->getStationIngredient();
                        Dish* dish = station->acceptIngredient(holdingIngredient);
                        if (dish) {
                            destroyIngredient(firstIngredient);
                            destroyIngredient(holdingIngredient);
                            dish->setItemPosition(station->getStationX(), station->getStationY());
                            addChild(dish);
                            dishes_.push_back(dish);
                        }
                    }
                }
                else if (role_->checkHolding() && role_->checkHoldingIsDish()) {

                }
                else if (!role_->checkHolding() && station->checkRemoveIngredient()) {
                    role_->hold(station->getStationIngredient());
                    station->removeIngredient();
                }
                else if (!role_->checkHolding() && station->checkRemoveDish()) {
                    role_->hold(station->getStationDish());
                    station->removeDish();
                }
            }
        }
        else {
            if (!role_->checkHolding()) {
                Ingredient* ingredient = ingredientCrate->createIngredient();
                ingredient->setItemPosition(x, y);
                addChild(ingredient);
                ingredients_.push_back(ingredient);
                role_->hold(ingredient);
            }
        }
    }
    else {
        if (role_->checkHolding() && !role_->checkHoldingIsDish()) {
            showMessage("Only dishes can be served!");
        }
        else if(role_->checkHolding() && role_->checkHoldingIsDish()) {
            Dish* holdingDish = static_cast<Dish*>(role_->getHoldingItem());
            DishType dishType = holdingDish->getDishType();
            if (orderManager_.checkDishOrder(dishType)) {
                role_->drop();
                orderManager_.deliverDish(dishType);
                destroyDish(holdingDish);
                showMessage("Correct dish");
            }
            else {
                showMessage("No order for this dish!");
            }
        }
    }
}

Station* GameScene::findStationAt(int x, int y) {
    for (auto station : stations_) {
        if (station->getStationX() == x 
            && station->getStationY() == y) {
            return station;
        }
    }
    return nullptr;
}

void GameScene::destroyIngredient(Ingredient* ingredient) {
    if (ingredient == nullptr) {
        return;
    }
    std::vector<Ingredient*> ingredients;
    for (auto it : ingredients_) {
        if (it != ingredient) {
            ingredients.push_back(it);
        }
    }
    ingredients_ = ingredients;
    ingredient->removeFromParent();
}

IngredientCrate* GameScene::findIngredientCrateAt(int x, int y) {
    for (auto ingredientCrate : ingredientCrates_) {
        if (ingredientCrate->getIngredientCrateX() == x
            && ingredientCrate->getIngredientCrateY() == y) {
            return ingredientCrate;
        }
    }
    return nullptr;
}

void GameScene::update(float timeBetweenFps) {
    if (paused_ || gameOver_) {
        return;
    }
    gameTimeLeft_ -= timeBetweenFps;
    if (gameTimeLeft_ <= 0.0f) {
        timeLabel_->setString("Time: 0s");
        endGame();
        return;
    }
    int outDateOrderNum = orderManager_.update(timeBetweenFps);
    if (outDateOrderNum > 0) {
        showMessage("Order expired!");
    }
    scoreLabel_->setString("Score: " + std::to_string(orderManager_.getScoreSum()));
    std::string ordersLabel = "Orders: \n";
    for (auto order : orderManager_.getOrders()) {
        ordersLabel += Dish::getDishName(order.getOrderDishType());
        ordersLabel += " ";
        ordersLabel += std::to_string(static_cast<int>(order.getOrderTimeLeft()) + 1);
        ordersLabel += "s\n(";
        ordersLabel += Dish::getDishIngredientsName(order.getOrderDishType());
        ordersLabel += ")\n\n\n";
    }
    ordersLabel_->setString(ordersLabel);
    messageTimer_ -= timeBetweenFps;
    if (messageTimer_ < 0.0f) {
        messageLabel_->setString("");
    }
    if (checkIngredientBurnt()) {
        showMessage("Something is burnt!");
    }
    timeLabel_->setString(
        "Time: " + std::to_string(static_cast<int>(gameTimeLeft_) + 1) + "s");
}

void GameScene::showMessage(const std::string& message) {
    messageLabel_->setString(message);
    messageTimer_ = 3.0f;
}

ServingWindow* GameScene::findServingWindowAt(int x, int y) {
    if (x == servingWindow_->getServingWindowX()
        && y == servingWindow_->getServingWindowY()) {
        return servingWindow_;
    }
    return nullptr;
}

void GameScene::destroyDish(Dish* dish) {
    if (dish == nullptr) {
        return;
    }
    for (auto ds = dishes_.begin(); ds != dishes_.end(); ) {
        if (*ds == dish) {
            ds = dishes_.erase(ds);
        }
        else {
            ds++;
        }
    }
    dish->removeFromParent();
}

bool GameScene::checkIngredientBurnt() {
    for (auto station : stations_) {
        if (station->getStationType() == StationType::Heat) {
            return station->checkIngredientBurnt();
        }
    }
    return false;
}

void GameScene::togglePause() {
    if (gameOver_) {
        return;
    }
    paused_ = !paused_;
    if (paused_) {
        Director::getInstance()->pause();
        stateLabel_->setString("PAUSED.\nPress P to resume.\nPress M to back to menu.");
        stateLabel_->setVisible(true);
    }
    else {
        Director::getInstance()->resume();
        stateLabel_->setVisible(false);
    }
}

void GameScene::restartGame() {
    Director::getInstance()->resume();
    Director::getInstance()->replaceScene(GameScene::createScene());
}

void GameScene::endGame() {
    gameOver_ = true;
    Director::getInstance()->pause();
    stateLabel_->setString("Time's up.\nScore: "
        + std::to_string(orderManager_.getScoreSum()) + "\n"
        + "Press R to restart.\nPress M to back to menu.");
    stateLabel_->setVisible(true);
}

void GameScene::setSelectedLevel(int level) {
    selectedLevel_ = level;
}
