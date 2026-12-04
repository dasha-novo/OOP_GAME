#include "levels/fixed_level_generator.h"

#include <utility>

namespace {

    constexpr std::size_t kFirstLevelNumber = 1;

}

FixedLevelGenerator::FixedLevelGenerator(std::vector<std::string> level_files)
    : level_files_(std::move(level_files)) {}

bool FixedLevelGenerator::GenerateLevel(std::size_t level_number, LevelData& level) const {
    if (level_number < kFirstLevelNumber || level_number > level_files_.size()) {
        return false;
    }

    const std::size_t file_index = level_number - kFirstLevelNumber;
    return loader_.Load(level_files_[file_index], level);
}

std::size_t FixedLevelGenerator::GetLevelCount() const {
    return level_files_.size();
}