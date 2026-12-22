#include"level_data.h"

LevelData getLevelData(int level) {
    LevelData levelData;
    if (level == 1) {
        levelData.crateData.push_back({ IngredientType::Tomato,4,2 });
        levelData.crateData.push_back({ IngredientType::Lettuce,6,4 });
        levelData.crateData.push_back({ IngredientType::Bread,8,2 });
        levelData.stationData.push_back({ StationType::Cut,5,5 });
        levelData.stationData.push_back({ StationType::Heat,8,5 });
        levelData.stationData.push_back({ StationType::Plate,7,3 });
    }
    else if (level == 2) {
        levelData.roleX = 2, levelData.roleY = 5;
        levelData.servingX = 10, levelData.servingY = 5;
        levelData.timeLimit = 79.99999f;
        levelData.crateData.push_back({ IngredientType::Tomato,2,2 });
        levelData.crateData.push_back({ IngredientType::Lettuce,3,2 });
        levelData.crateData.push_back({ IngredientType::Bread,4,2 });
        levelData.stationData.push_back({ StationType::Cut,5,3 });
        levelData.stationData.push_back({ StationType::Heat,6,3 });
        levelData.stationData.push_back({ StationType::Plate,7,3 });
    }
    return levelData;
}
