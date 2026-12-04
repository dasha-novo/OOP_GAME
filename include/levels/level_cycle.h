#ifndef GAME_LEVEL_CYCLE_H_
#define GAME_LEVEL_CYCLE_H_

#include <cstddef>
#include <utility>

#include "levels/level_data.h"
#include "levels/level_provider.h"

template <typename LevelGenerator, std::size_t LevelCount>
class LevelCycle : public LevelProvider {
  public:
    static constexpr std::size_t kInfiniteLevels = 0;
    static constexpr std::size_t kFirstLevelNumber = 1;

    explicit LevelCycle(LevelGenerator generator)
        : generator_(std::move(generator)),
          next_level_number_(kFirstLevelNumber) {}

    bool HasNextLevel() const override {
        return LevelCount == kInfiniteLevels || next_level_number_ <= LevelCount;
    }

    bool LoadNextLevel(LevelData& level) override {
        if (!HasNextLevel()) {
            return false;
        }

        if (!generator_.GenerateLevel(next_level_number_, level)) {
            return false;
        }

        ++next_level_number_;
        return true;
    }

    std::size_t GetNextLevelNumber() const override {
        return next_level_number_;
    }

    bool SetNextLevelNumber(std::size_t level_number) override {
        if (level_number < kFirstLevelNumber) {
            return false;
        }

        if (LevelCount != kInfiniteLevels && level_number > LevelCount + 1) {
            return false;
        }

        next_level_number_ = level_number;
        return true;
    }

  private:
    LevelGenerator generator_;
    std::size_t next_level_number_;
};

#endif