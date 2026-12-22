#ifndef __LEVEL_DATA_H__
#define __LEVEL_DATA_H__

#include"ingredient_crate.h"
#include"station.h"
#include<vector>

struct CrateData
{
    IngredientType type;
    int x;
    int y;
};

struct StationData
{
    StationType type;
    int x;
    int y;
};

struct LevelData
{
    int roleX = 2;
    int roleY = 2;
    int servingX = 10;
    int servingY = 3;
    float timeLimit = 89.99999f;
    std::vector<CrateData> crateData;
    std::vector<StationData> stationData;
};

LevelData getLevelData(int level);

#endif // !__LEVEL_DATA_H__

