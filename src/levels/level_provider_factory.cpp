#include <utility>

#include "levels/fixed_level_generator.h"
#include "levels/random_level_generator.h"
#include "levels/level_provider_factory.h"

std::unique_ptr<IGameLoop>
LevelProviderFactory::CreateGameLoop(GameMode mode, std::vector<std::string> fixed_level_files, int field_width, int field_height, ILogger& logger) {
    switch (mode) {
        case GameMode::kFixed:
            if (fixed_level_files.size() != kFixedLevelCount) {
                return nullptr;
            }

            return std::make_unique<GameLoop<FixedLevelGenerator, kFixedLevelCount>>(FixedLevelGenerator(std::move(fixed_level_files)), mode, logger);

        case GameMode::kRandom:
            return std::make_unique<GameLoop<RandomLevelGenerator, kRandomLevelCount>>(RandomLevelGenerator(field_width, field_height), mode, logger);

        case GameMode::kInfinite:
            return std::make_unique<GameLoop<RandomLevelGenerator, kInfiniteLevelCount>>(RandomLevelGenerator(field_width, field_height), mode, logger);
    }

    return nullptr;
}