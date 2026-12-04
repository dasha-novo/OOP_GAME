#ifndef GAME_LEVEL_PROVIDER_H_
#define GAME_LEVEL_PROVIDER_H_

#include <cstddef>

#include "levels/level_data.h"

class LevelProvider {
  public:
    virtual ~LevelProvider() = default;

    virtual bool HasNextLevel() const = 0;
    virtual bool LoadNextLevel(LevelData& level) = 0;
    virtual std::size_t GetNextLevelNumber() const = 0;
    virtual bool SetNextLevelNumber(std::size_t level_number) = 0;
};

#endif