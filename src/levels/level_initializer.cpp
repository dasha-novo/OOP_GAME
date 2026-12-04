#include "levels/level_initializer.h"

#include <cstddef>

bool LevelInitializer::Initialize(const LevelData& level, GameField& field, PlayerRobot& player, std::vector<EnemyRobot>& enemies,
                                  std::vector<HealerRobot>& healers) const {
    std::size_t player_count = 0;
    std::size_t enemy_count = 0;
    std::size_t healer_count = 0;

    for (const RobotPlacement& placement : level.robot_placements) {
        switch (placement.type) {
            case RobotType::kPlayer:
                ++player_count;
                break;

            case RobotType::kEnemy:
                ++enemy_count;
                break;

            case RobotType::kHealer:
                ++healer_count;
                break;
        }
    }

    if (player_count != 1) {
        return false;
    }

    if (!field.ApplyLevel(level)) {
        return false;
    }

    enemies.clear();
    healers.clear();
    enemies.reserve(enemy_count);
    healers.reserve(healer_count);

    for (const RobotPlacement& placement : level.robot_placements) {
        bool placed = false;

        switch (placement.type) {
            case RobotType::kPlayer:
                placed = field.PlaceRobot(player, placement.x, placement.y);
                break;

            case RobotType::kEnemy:
                enemies.emplace_back(kEnemyHealth, kEnemyAttack, kEnemyEnergy, kEnemyExperienceToRankUp, placement.rank);
                placed = field.PlaceRobot(enemies.back(), placement.x, placement.y);
                break;

            case RobotType::kHealer:
                healers.emplace_back(kHealerHealth, kHealerAttack, kHealerEnergy, kHealerExperienceToRankUp, placement.rank);
                placed = field.PlaceRobot(healers.back(), placement.x, placement.y);
                break;
        }

        if (!placed) return false;
    }

    return true;
}