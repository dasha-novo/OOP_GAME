#include "levels/random_level_generator.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "levels/level_symbol.h"

RandomLevelGenerator::RandomLevelGenerator(int width, int height)
    : width_(width),
      height_(height),
      rng_(std::random_device{}()) {}

bool RandomLevelGenerator::GenerateLevel(std::size_t level_number, LevelData& level) {
    if (level_number < kFirstLevelNumber || width_ <= 0 || height_ <= 0) {
        return false;
    }

    LevelData generated_level;
    generated_level.width = width_;
    generated_level.height = height_;
    generated_level.cells.assign(height_, std::vector<LevelCellData>(width_));

    GenerateCells(generated_level, level_number);
    if (!GenerateRobots(generated_level, level_number)) {
        return false;
    }
    level = std::move(generated_level);
    return true;
}

void RandomLevelGenerator::GenerateCells(LevelData& level, std::size_t level_number) {
    std::bernoulli_distribution blocked_cells(kBlockedCellProbability);
    std::uniform_int_distribution<int> random_value(kRandomValueMin, kRandomValueMax);
    std::uniform_int_distribution<int> random_status_type(kRandomValueMin, kStatusTypeCount - 1);

    const std::size_t level_offset = level_number - kFirstLevelNumber;
    const std::size_t raw_status_bonus = level_offset * kStatusBonusPerLevel;

    const int status_bonus = static_cast<int>(std::min(raw_status_bonus, static_cast<std::size_t>(kMaximumStatusBonus)));

    for (int y = 0; y < level.height; ++y) {
        for (int x = 0; x < level.width; ++x) {
            LevelCellData& cell = level.cells[y][x];

            if (blocked_cells(rng_)) {
                cell.passable = false;
                cell.slowdown = level_symbol::kNoSlowdown;
                continue;
            }
            cell.passable = true;

            const int slowdown_value = random_value(rng_);

            if (slowdown_value < kNoSlowdownLimit) {
                cell.slowdown = level_symbol::kNoSlowdown;
            } else if (slowdown_value < kSlowdownOneLimit) {
                cell.slowdown = level_symbol::kSlowdownOne;
            } else if (slowdown_value < kSlowdownTwoLimit) {
                cell.slowdown = level_symbol::kSlowdownTwo;
            } else {
                cell.slowdown = level_symbol::kSlowdownThree;
            }

            const int status_random_value = random_value(rng_);

            int status_count = 0;
            if (status_random_value >= kStatusTwoLimit - status_bonus) {
                status_count = 2;
            } else if (status_random_value >= kStatusOneLimit - status_bonus) {
                status_count = 1;
            }

            for (int status_index = 0; status_index < status_count; ++status_index) {
                switch (random_status_type(rng_)) {
                    case 0:
                        cell.statuses.push_back(CellStatus{StatusType::kSlowdown, level_symbol::kSlowdownOne});
                        break;

                    case 1:
                        cell.statuses.push_back(CellStatus{StatusType::kOverload, kOverloadAmount});
                        break;

                    case 2:
                        cell.statuses.push_back(CellStatus{StatusType::kBurn, kBurnAmount});
                        break;

                    case 3:
                        cell.statuses.push_back(CellStatus{StatusType::kShield, kShieldAmount});
                        break;
                }
            }
        }
    }
}

bool RandomLevelGenerator::GenerateRobots(LevelData& level, std::size_t level_number) {
    std::vector<std::vector<bool>> occupied(level.height, std::vector<bool>(level.width, false));

    if (!PlaceRandomRobot(level, RobotType::kPlayer, occupied, level_number)) {
        return false;
    }

    if (!PlaceRandomRobot(level, RobotType::kHealer, occupied, level_number)) {
        return false;
    }

    const std::size_t enemy_count = kInitialEnemyCount + (level_number - kFirstLevelNumber) * kEnemiesPerLevel;

    for (std::size_t enemy_index = 0; enemy_index < enemy_count; ++enemy_index) {
        if (!PlaceRandomRobot(level, RobotType::kEnemy, occupied, level_number)) {
            return false;
        }
    }

    return true;
}

bool RandomLevelGenerator::PlaceRandomRobot(LevelData& level, RobotType type, std::vector<std::vector<bool>>& occupied, std::size_t level_number) {
    std::vector<std::pair<int, int>> free_cells;

    for (int y = 0; y < level.height; ++y) {
        for (int x = 0; x < level.width; ++x) {
            const LevelCellData& cell = level.cells[y][x];

            if (cell.passable && cell.slowdown < level_symbol::kSlowdownThree && !occupied[y][x]) {
                free_cells.push_back({x, y});
            }
        }
    }

    if (free_cells.empty()) return false;

    std::uniform_int_distribution<std::size_t> distribution(0, free_cells.size() - 1);

    const auto position = free_cells[distribution(rng_)];
    const int x = position.first;
    const int y = position.second;
    occupied[y][x] = true;
    int robot_rank = 1;

    if (type == RobotType::kEnemy) {
        robot_rank = kInitialEnemyRank + static_cast<int>(level_number - kFirstLevelNumber) * kEnemyRankPerLevel;
    }
    level.robot_placements.push_back(RobotPlacement{type, x, y, robot_rank});

    return true;
}