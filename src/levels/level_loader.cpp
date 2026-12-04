#include "levels/level_loader.h"
#include "levels/level_symbol.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

bool LevelLoader::Load(const std::string& filename, LevelData& level) const {
    std::ifstream file(filename);

    if (!file.is_open()) return false;

    LevelData loaded_level;
    std::string line;

    if (!std::getline(file, line)) return false;

    std::istringstream header(line);
    std::string extra_text;

    if (!(header >> loaded_level.width >> loaded_level.height) || (header >> extra_text)) {
        return false;
    }

    if (loaded_level.width <= 0 || loaded_level.height <= 0) {
        return false;
    }

    loaded_level.cells.reserve(loaded_level.height);

    for (int y = 0; y < loaded_level.height; ++y) {
        if (!std::getline(file, line)) {
            return false;
        }

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (static_cast<int>(line.size()) != loaded_level.width) {
            return false;
        }

        std::vector<LevelCellData> row;
        row.reserve(loaded_level.width);

        for (char symbol : line) {
            LevelCellData cell;
            if (!ParseCell(symbol, cell)) return false;
            row.push_back(cell);
        }

        loaded_level.cells.push_back(row);
    }

    std::string section_name;
    bool statuses_loaded = false;
    bool robots_loaded = false;
    int player_count = 0;

    while (file >> section_name) {
        if (section_name == level_symbol::kStatusesSectionName) {
            if (statuses_loaded) return false;

            statuses_loaded = true;
            int status_count = 0;

            if (!(file >> status_count) || status_count < 0) {
                return false;
            }

            for (int status_index = 0; status_index < status_count; ++status_index) {
                int x = 0;
                int y = 0;
                int amount = 0;
                std::string status_name;

                if (!(file >> x >> y >> status_name >> amount)) {
                    return false;
                }

                if (x < 0 || x >= loaded_level.width || y < 0 || y >= loaded_level.height ||
                    amount <= 0) { return false; }

                if (!loaded_level.cells[y][x].passable) return false;

                StatusType status_type;

                if (!ParseStatusType(status_name, status_type)) {
                    return false;
                }

                loaded_level.cells[y][x].statuses.push_back(CellStatus{status_type, amount});
            }

        } else if (section_name == level_symbol::kRobotsSectionName) {
            if (robots_loaded) return false;
            robots_loaded = true;

            int robot_count = 0;
            if (!(file >> robot_count) || robot_count < 0) {
                return false;
            }

            for (int robot_index = 0; robot_index < robot_count; ++robot_index) {
                std::string robot_name;
                int x = 0;
                int y = 0;

                if (!(file >> robot_name >> x >> y)) {
                    return false;
                }

                RobotType robot_type;

                if (!ParseRobotType(robot_name, robot_type)) {
                    return false;
                }

                if (x < 0 || x >= loaded_level.width || y < 0 || y >= loaded_level.height) {
                    return false;
                }

                if (!loaded_level.cells[y][x].passable) {
                    return false;
                }

                for (const RobotPlacement& existing_robot : loaded_level.robot_placements) {
                    if (existing_robot.x == x && existing_robot.y == y) {
                        return false;
                    }
                }

                if (robot_type == RobotType::kPlayer) {
                    ++player_count;

                    if (player_count > 1) {
                        return false;
                    }
                }

                loaded_level.robot_placements.push_back(RobotPlacement{robot_type, x, y});
            }
        } else {
            return false;
        }
    }

    if (robots_loaded && player_count != 1) {
        return false;
    }

    level = loaded_level;
    return true;
}

bool LevelLoader::ParseCell(char symbol, LevelCellData& cell) {
    switch (symbol) {
        case level_symbol::kPassableCellSymbol:
            cell.passable = true;
            cell.slowdown = level_symbol::kNoSlowdown;
            return true;

        case level_symbol::kBlockedCellSymbol:
            cell.passable = false;
            cell.slowdown = level_symbol::kNoSlowdown;
            return true;

        case level_symbol::kSlowdownOneSymbol:
            cell.passable = true;
            cell.slowdown = level_symbol::kSlowdownOne;
            return true;

        case level_symbol::kSlowdownTwoSymbol:
            cell.passable = true;
            cell.slowdown = level_symbol::kSlowdownTwo;
            return true;

        case level_symbol::kSlowdownThreeSymbol:
            cell.passable = true;
            cell.slowdown = level_symbol::kSlowdownThree;
            return true;

        default:
            return false;
    }
}

bool LevelLoader::ParseStatusType(const std::string& text, StatusType& type) {
    if (text == "Slowdown") {
        type = StatusType::kSlowdown;
    } else if (text == "Overload") {
        type = StatusType::kOverload;
    } else if (text == "Burn") {
        type = StatusType::kBurn;
    } else if (text == "Shield") {
        type = StatusType::kShield;
    } else {
        return false;
    }

    return true;
}

bool LevelLoader::ParseRobotType(const std::string& text, RobotType& type) {
    if (text == "Player") {
        type = RobotType::kPlayer;
    } else if (text == "Enemy") {
        type = RobotType::kEnemy;
    } else if (text == "Healer") {
        type = RobotType::kHealer;
    } else {
        return false;
    }

    return true;
}