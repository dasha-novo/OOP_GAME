#ifndef GAME_LEVEL_LOADER_H_
#define GAME_LEVEL_LOADER_H_

#include <string>

#include "level_data.h"
#include "status_type.h"
#include "robot_type.h"

class LevelLoader {
  public:
    bool Load(const std::string& filename, LevelData& level) const;

  private:
    static bool ParseCell(char symbol, LevelCellData& cell);
    static bool ParseStatusType(const std::string& text, StatusType& type);
    static bool ParseRobotType(const std::string& text, RobotType& type);
};

#endif