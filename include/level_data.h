#ifndef GAME_LEVEL_DATA_H_
#define GAME_LEVEL_DATA_H_

#include <vector>

#include "cell_status.h"
#include "robot_type.h"

struct RobotPlacement {
    RobotType type;
    int x = 0;
    int y = 0;
    int rank = 1;
};

struct LevelCellData {
    bool passable = true;
    int slowdown = 0;
    std::vector<CellStatus> statuses;
};

struct LevelData {
    int width = 0;
    int height = 0;
    std::vector<std::vector<LevelCellData>> cells;
    std::vector<RobotPlacement> robot_placements;
};

#endif