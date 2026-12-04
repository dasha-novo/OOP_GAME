#ifndef GAME_FIXED_LEVEL_GENERATOR_H_
#define GAME_FIXED_LEVEL_GENERATOR_H_

#include <cstddef>
#include <string>
#include <vector>

#include "levels/level_data.h"
#include "levels/level_loader.h"

class FixedLevelGenerator {
  public:
    explicit FixedLevelGenerator(std::vector<std::string> level_files);
    bool GenerateLevel(std::size_t level_number, LevelData& level) const;
    std::size_t GetLevelCount() const;

  private:
    LevelLoader loader_;
    std::vector<std::string> level_files_;
};

#endif