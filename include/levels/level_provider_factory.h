#ifndef GAME_LEVEL_PROVIDER_FACTORY_H_
#define GAME_LEVEL_PROVIDER_FACTORY_H_

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "game/game_mode.h"
#include "levels/level_provider.h"
#include "game/game_loop.h"

class ILogger;

class LevelProviderFactory {
  public:
    static std::unique_ptr<IGameLoop> CreateGameLoop(GameMode mode, std::vector<std::string> fixed_level_files,
              int field_width, int field_height, ILogger& logger);

    static constexpr std::size_t kFixedLevelCount = 2;
    static constexpr std::size_t kRandomLevelCount = 3;
    static constexpr std::size_t kInfiniteLevelCount = 0;
};

#endif