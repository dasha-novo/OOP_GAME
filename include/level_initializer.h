#ifndef GAME_LEVEL_INITIALIZER_H_
#define GAME_LEVEL_INITIALIZER_H_

#include <vector>

#include "enemy_robot.h"
#include "game_field.h"
#include "healer_robot.h"
#include "level_data.h"
#include "player_robot.h"

class LevelInitializer {
  public:
    bool Initialize(const LevelData& level, GameField& field, PlayerRobot& player,
                    std::vector<EnemyRobot>& enemies, std::vector<HealerRobot>& healers) const;

  private:
    static constexpr int kEnemyHealth = 100;
    static constexpr int kEnemyAttack = 25;
    static constexpr int kEnemyEnergy = 100;
    static constexpr int kEnemyExperienceToRankUp = 100;

    static constexpr int kHealerHealth = 70;
    static constexpr int kHealerAttack = 10;
    static constexpr int kHealerEnergy = 120;
    static constexpr int kHealerExperienceToRankUp = 100;
};

#endif