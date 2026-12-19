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

USING_NS_CC;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

class Cell {
public:
    Cell() : xx_(-1.0f), yy_(-1.0f), color_(Black), type_(0), x_(-1), y_(-1) {}
    Cell(const float& xx, const float& yy, const Color4F& color) :
        xx_(xx), yy_(yy), color_(color) {
        type_ = (color_ == White ? -1 : 1);
        x_ = int(xx_) / CellWeight;
        y_ = int(yy_) / CellHeight;
    }
    auto cellDraw() {
        auto draw = DrawNode::create();
        draw->drawSolidRect(
            Vec2(xx_, yy_),
            Vec2(xx_ + CellWeight, yy_ + CellHeight),
            color_
        );
        draw->drawRect(
            Vec2(xx_, yy_),
            Vec2(xx_ + CellWeight, yy_ + CellHeight),
            Black
        );
        //draw->setPosition(Vec2(float(xx_), float(yy_)));
        return draw;
    }
private:
    float xx_;
    float yy_;
    Color4F color_;
    int type_;
    int x_;
    int y_;

};

class GameMap : public cocos2d::Node {
public:
    CREATE_FUNC(GameMap);
    GameMap() {
        for (int i = 0; i < MapWeightCell * MapHeightCell; i++) {
            int xx = (i % MapWeightCell) * CellWeight;
            int yy = (i / MapWeightCell) * CellHeight;
            int x = i % MapWeightCell;
            int y = i / MapWeightCell;
            Color4F color = Orange;
            if (xx == 0 || yy == 0 || xx == (MapWeightCell - 1) * CellWeight || yy == (MapHeightCell - 1) * CellHeight) {
                color = White;
            }
            gameMap_[x][y] = Cell(float(xx), float(yy), color);
            auto cellDraw = gameMap_[x][y].cellDraw();
            addChild(cellDraw);
        }
    }

private:
    Cell gameMap_[MapWeightCell + 1][MapHeightCell + 1];
};

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }
    auto gameMap = GameMap::create();
    addChild(gameMap);
    return true;
}
