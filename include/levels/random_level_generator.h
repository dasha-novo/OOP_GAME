#ifndef GAME_RANDOM_LEVEL_GENERATOR_H_
#define GAME_RANDOM_LEVEL_GENERATOR_H_

#include <cstddef>
#include <random>
#include <vector>

#include "levels/level_data.h"

class RandomLevelGenerator {
  public:
    RandomLevelGenerator(int width, int height);

    bool GenerateLevel(std::size_t level_number, LevelData& level);

  private:
    int width_;
    int height_;
    std::mt19937 rng_;

    void GenerateCells(LevelData& level, std::size_t level_number);
    bool GenerateRobots(LevelData& level, std::size_t level_number);
    bool PlaceRandomRobot(LevelData& level, RobotType type, std::vector<std::vector<bool>>& occupied, std::size_t level_number);
    
    static constexpr std::size_t kFirstLevelNumber = 1;

    static constexpr double kBlockedCellProbability = 0.10;

    static constexpr int kRandomValueMin = 0;
    static constexpr int kRandomValueMax = 99;

    static constexpr int kNoSlowdownLimit = 85;
    static constexpr int kSlowdownOneLimit = 97;
    static constexpr int kSlowdownTwoLimit = 99;

    static constexpr int kStatusOneLimit = 80;
    static constexpr int kStatusTwoLimit = 95;
    static constexpr int kStatusBonusPerLevel = 5;
    static constexpr int kMaximumStatusBonus = 20;

    static constexpr int kStatusTypeCount = 4;

    static constexpr int kOverloadAmount = 1;
    static constexpr int kBurnAmount = 5;
    static constexpr int kShieldAmount = 50;

    static constexpr std::size_t kInitialEnemyCount = 3;
    static constexpr std::size_t kEnemiesPerLevel = 1;
    static constexpr std::size_t kHealerCount = 1;

    static constexpr int kInitialEnemyRank = 2;
    static constexpr int kEnemyRankPerLevel = 1;
};

#endif